namespace QuakeVR.Installer.Core.Packaging;

// Both imports and restores share the same verified, non-destructive copy path.
public static class Recovery
{
    internal static string CheckPath(string root, string relative)
    {
        var path = PathUtil.SafeCombine(root, relative);
        for (string? p = path; p != null && PathUtil.IsInside(p, root); p = Path.GetDirectoryName(p))
        {
            try
            {
                if ((File.GetAttributes(p) & FileAttributes.ReparsePoint) != 0)
                    throw new InstallException($"Cannot transfer files through a link at {p}.");
            }
            catch (FileNotFoundException) { }
            catch (DirectoryNotFoundException) { }
        }
        return path;
    }

    public static IEnumerable<BackupEntry> PlayerFiles(Backup backup) =>
        backup.Files.Where(f => Enum.TryParse<UserDataKind>(f.Kind, true, out var kind) &&
            kind != UserDataKind.Other && (kind == UserData.Classify(f.Path) ||
                (kind == UserDataKind.Personal && UserData.Classify(f.Path) == UserDataKind.Settings) ||
                (kind == UserDataKind.Maps && UserData.Classify(f.Path) == UserDataKind.Saves)));

    public static Backup? Transfer(string target, string source, Backup? snapshot, IReadOnlySet<UserDataKind> selected,
        CancellationToken token)
    {
        if (PathUtil.SamePath(target, source) || PathUtil.IsInside(target, source) ||
            (snapshot == null && PathUtil.IsInside(source, target)))
            throw new InstallException("Choose separate installation folders.");
        if (snapshot != null && !PathUtil.SamePath(snapshot.Dir, source))
            throw new InstallException("The selected backup and source folder do not match.");
        var record = InstallRecord.Load(target);
        var owned = record?.Files.Select(f => f.Path).ToHashSet(StringComparer.OrdinalIgnoreCase) ?? [];
        var entries = snapshot == null
            ? UserData.Find(source, InstallRecord.Load(source) ?? throw new InstallException("Missing source installation."))
                .Where(f => f.Kind is UserDataKind.Settings or UserDataKind.Saves or UserDataKind.Maps)
                .Select(f => new BackupEntry { Path = f.Path })
            : PlayerFiles(snapshot);
        var pending = new List<(string Temp, string Dest, string Hash, string? Original)>();
        var paths = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        Backup? before = null;
        try
        {
            foreach (var file in entries)
            {
                token.ThrowIfCancellationRequested();
                var rel = file.Path.Replace('\\', '/');
                var kind = UserData.Classify(rel);
                if (!selected.Contains(kind)) continue;
                var top = rel.Split('/')[0];
                if (!paths.Add(rel) || owned.Contains(rel) || top.Equals(UserData.BackupsFolder, StringComparison.OrdinalIgnoreCase)
                    || top.Equals(SetupCopy.Folder, StringComparison.OrdinalIgnoreCase) || top.Equals(InstallRecord.FileName, StringComparison.OrdinalIgnoreCase)
                    || rel.EndsWith(".qvrnew", StringComparison.OrdinalIgnoreCase))
                    throw new InstallException($"Conflicting or reserved file {rel}.");
                var src = CheckPath(source, rel);
                var dest = CheckPath(target, rel);
                var sha = snapshot == null ? PackageManifest.HashFile(src) : file.Sha256;
                if (snapshot != null && new FileInfo(src).Length != file.Size)
                    throw new InstallException($"Backup size mismatch for {rel}.");
                Directory.CreateDirectory(Path.GetDirectoryName(dest)!);
                var temp = dest + "." + Guid.NewGuid().ToString("N") + ".qvrnew";
                pending.Add((temp, dest, sha, null));
                File.Copy(src, temp);
                if (!StringComparer.OrdinalIgnoreCase.Equals(PackageManifest.HashFile(temp), sha))
                    throw new InstallException($"Backup hash mismatch for {rel}.");
                if (File.Exists(dest))
                {
                    before ??= Backup.Create(target, snapshot == null ? "import" : "restore", record?.Version, DateTimeOffset.Now);
                    before.Copy(rel, kind.ToString().ToLowerInvariant());
                    pending[^1] = (temp, dest, sha, before.Files[^1].Sha256);
                }
            }
            token.ThrowIfCancellationRequested();
            // No destination is replaced until every source and every safety copy has passed verification.
            foreach (var (temp, dest, sha, original) in pending)
            {
                PathUtil.MoveInto(temp, dest, original != null, () =>
                {
                    if (original != null && PackageManifest.HashFile(dest) != original)
                        throw new InstallException($"The destination changed during restore. Left it alone at {dest}.");
                });
                if (!StringComparer.OrdinalIgnoreCase.Equals(PackageManifest.HashFile(dest), sha))
                    throw new InstallException($"Restore verification failed for {dest}.");
            }
            return before;
        }
        finally
        {
            foreach (var item in pending)
                if (File.Exists(item.Temp)) File.Delete(item.Temp);
        }
    }
}
