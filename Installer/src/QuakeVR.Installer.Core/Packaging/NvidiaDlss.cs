using QuakeVR.Installer.Core.Prerequisites;

namespace QuakeVR.Installer.Core.Packaging;

public enum DlssOutcomeKind
{
    /// <summary>Downloaded, checked and placed beside the exe.</summary>
    Installed,
    /// <summary>Already there: Setup's copy unchanged, or a copy of the player's signed by NVIDIA (kept, not recorded).</summary>
    AlreadyThere,
    /// <summary>Not asked for, NVIDIA's licence not accepted, offline or unreachable: nothing changed.</summary>
    Skipped,
    /// <summary>The download is not NVIDIA's file (wrong size, SHA-256 or signature): refused, nothing placed.</summary>
    Rejected,
    Cancelled,
    /// <summary>Only said what it would do.</summary>
    DryRun,
}

/// <summary>What the DLSS step did (never an exception: the rest of the install stays as it is).</summary>
public sealed record DlssOutcome(DlssOutcomeKind Kind, string Message)
{
    public bool Present => Kind is DlssOutcomeKind.Installed or DlssOutcomeKind.AlreadyThere;
}

public sealed class DlssOptions
{
    /// <summary>The player accepted NVIDIA's licence terms (<see cref="NvidiaDlss.LicenseUrl"/>): without it nothing is downloaded.</summary>
    public bool AcceptedLicense { get; init; }
    /// <summary>Say what would be done; download nothing, place nothing.</summary>
    public bool DryRun { get; init; }
    /// <summary>Never download (skipped cleanly).</summary>
    public bool Offline { get; init; }
    /// <summary>Where the file is downloaded from, in order (NVIDIA's GitHub; tests: a local server).</summary>
    public IReadOnlyList<Uri> Mirrors { get; init; } = NvidiaDlss.Mirrors;
    /// <summary>The pinned size and SHA-256 (tests pin their own small file).</summary>
    public long Size { get; init; } = NvidiaDlss.Size;
    public string Sha256 { get; init; } = NvidiaDlss.Sha256;
    public required string DownloadDir { get; init; }
    public int AttemptsPerMirror { get; init; } = 2;
    /// <summary>Frame generation's DLL, fetched the same way after the main one (<see cref="NvidiaDlss.FrameGeneration"/>; null: not
    /// fetched, as the self-tests' fake files).</summary>
    public DlssFile? FrameGeneration { get; init; }
}

/// <summary>One more NVIDIA file of the DLSS SDK release: its name, pinned size and SHA-256, and where it comes from.</summary>
public sealed record DlssFile(string FileName, long Size, string Sha256, IReadOnlyList<Uri> Mirrors);

/// <summary>
/// NVIDIA DLSS for flat-screen play (docs/vr-port/TEMPORAL.md 9a.7, question 9: "Fetched by the installer, optionally").
/// Quake VR ships its own DLSS module (<c>qvr_dlss.dll</c>, our MIT code) but never NVIDIA's runtime,
/// <c>nvngx_dlss.dll</c>: this optional, unticked-by-default component downloads it from NVIDIA's own GitHub repository
/// (the DLSS SDK release the module is built against, <see cref="Version"/>), once the player has accepted NVIDIA's
/// licence terms. The file must be exactly the pinned one (size, then SHA-256) and carry NVIDIA Corporation's valid
/// Authenticode signature; anything else is refused and nothing is placed. It goes beside <c>ironwail.exe</c> in the
/// install, recorded in install.json as component <c>dlss</c>: updates keep it, the uninstall removes it. A copy of the
/// player's already there (any NVIDIA-signed version) is kept and never overwritten. Offline, or with NVIDIA's host
/// unreachable, the step is skipped and the install goes on; the game's DLSS Mode row says the DLL is missing.
/// </summary>
public sealed class NvidiaDlss(ISignatureVerifier verifier, HttpClient? http)
{
    public const bool OnByDefault = false;
    public const string Title = "NVIDIA DLSS (downloads from NVIDIA)";
    public const string FileName = "nvngx_dlss.dll";
    /// <summary>The DLSS SDK release qvr_dlss.dll is built against (C:\OHWorkspace\tools\DLSS, tag v310.9.16).</summary>
    public const string Version = "310.9.16";
    /// <summary>lib/Windows_x86_64/rel/nvngx_dlss.dll at tag v310.9.16 (checked 2026-11-30: NVIDIA's signature valid).</summary>
    public const long Size = 58_956_912;
    public const string Sha256 = "d00b5b0ab29c3ca101b70c3a5ecb3a01b7ef33766a3383a28a18623083e6123e";
    /// <summary>DLSS Frame Generation's runtime (TEMPORAL.md 9b): lib/Windows_x86_64/rel/nvngx_dlssg.dll at the same tag (its size
    /// and SHA-256 those of the SDK's copy on the build machine, 2026-12-01; NVIDIA-signed like nvngx_dlss.dll).</summary>
    public static readonly DlssFile FrameGeneration = new("nvngx_dlssg.dll", 7_506_544,
        "8d59d49b36410dd6b62fef2503a5871d347415bd85d943fa0848563a95dd50c7",
        [
            new($"https://raw.githubusercontent.com/NVIDIA/DLSS/v{Version}/lib/Windows_x86_64/rel/nvngx_dlssg.dll"),
            new($"https://github.com/NVIDIA/DLSS/raw/v{Version}/lib/Windows_x86_64/rel/nvngx_dlssg.dll"),
        ]);

    public const string LicenseUrl = "https://github.com/NVIDIA/DLSS/blob/v310.9.16/LICENSE.txt";
    public const string HomeUrl = "https://github.com/NVIDIA/DLSS";

    /// <summary>NVIDIA's own repository, the release tag's file (raw.githubusercontent.com first, then github.com's raw link).</summary>
    public static readonly IReadOnlyList<Uri> Mirrors =
    [
        new($"https://raw.githubusercontent.com/NVIDIA/DLSS/v{Version}/lib/Windows_x86_64/rel/{FileName}"),
        new($"https://github.com/NVIDIA/DLSS/raw/v{Version}/lib/Windows_x86_64/rel/{FileName}"),
    ];

    /// <summary>The terms shown before anything is downloaded (Options page, the CLI), with <see cref="LicenseUrl"/>.</summary>
    public const string LicenseText =
        "DLSS sharpens and smooths flat-screen play on NVIDIA RTX graphics cards (Options > Display and Graphics > Upscaling). " +
        "Quake VR does not include NVIDIA's DLSS file: ticked, Setup downloads nvngx_dlss.dll (DLSS " + Version + ") from NVIDIA's own " +
        "GitHub, checks NVIDIA's signature, and puts it beside the game. The file is NVIDIA's, under NVIDIA's licence (the NVIDIA RTX " +
        "SDKs License): for use with NVIDIA graphics cards only, no reverse engineering, and NVIDIA's terms apply. Ticking this box " +
        "accepts them.";

    /// <summary>The real machine's: WinVerifyTrust.</summary>
    public static NvidiaDlss ForWindows(HttpClient? http) => new(new AuthenticodeVerifier(), http);

    /// <summary>Why a file must not be used (null: it may): NVIDIA Corporation's valid signature.</summary>
    public string? Reject(string path)
    {
        var signature = verifier.Verify(path);
        return signature.IsNvidia ? null
            : $"{Path.GetFileName(path)} is not signed by NVIDIA ({signature.Detail}{(signature.Signer is { } s ? "; signer " + s : "")})";
    }

    /// <summary>The whole optional step, after the main install: nvngx_dlss.dll, then (when the options name it) frame
    /// generation's nvngx_dlssg.dll the same way. Never throws.</summary>
    public async Task<DlssOutcome> AddAsync(string installDir, DlssOptions options, IProgress<InstallProgress>? progress, CancellationToken ct)
    {
        var main = await AddFileAsync(installDir, options, FileName, progress, ct).ConfigureAwait(false);
        if (options.FrameGeneration is not { } fg || main.Kind is not (DlssOutcomeKind.Installed or DlssOutcomeKind.AlreadyThere or DlssOutcomeKind.DryRun))
        {
            return main;
        }
        var fgOptions = new DlssOptions
        {
            AcceptedLicense = options.AcceptedLicense, DryRun = options.DryRun, Offline = options.Offline, Mirrors = fg.Mirrors,
            Size = fg.Size, Sha256 = fg.Sha256, DownloadDir = options.DownloadDir, AttemptsPerMirror = options.AttemptsPerMirror,
        };
        var extra = await AddFileAsync(installDir, fgOptions, fg.FileName, progress, ct).ConfigureAwait(false);
        return main with { Message = $"{main.Message} Frame Generation ({fg.FileName}): {extra.Message}" };
    }

    async Task<DlssOutcome> AddFileAsync(string installDir, DlssOptions options, string fileName, IProgress<InstallProgress>? progress, CancellationToken ct)
    {
        void Log(string text, LogLevel level = LogLevel.Info) => progress?.Report(new InstallProgress(0, "NVIDIA DLSS", text, level));
        const string later = "Quake VR itself is installed; DLSS stays off (the game uses FSR). To add it later, run Setup again and tick NVIDIA DLSS.";

        if (!options.AcceptedLicense)
        {
            return new DlssOutcome(DlssOutcomeKind.Skipped, $"NVIDIA DLSS not downloaded: NVIDIA's licence terms were not accepted ({LicenseUrl}).");
        }
        var target = PathUtil.TryNormalize(installDir);
        InstallRecord? record;
        try
        {
            record = target is null ? null : InstallRecord.Load(target);
        }
        catch (Exception e) when (e is IOException or InvalidDataException or System.Text.Json.JsonException)
        {
            record = null;
        }
        if (target is null || record is null)
        {
            return new DlssOutcome(DlssOutcomeKind.Skipped, $"NVIDIA DLSS not added: no Quake VR install in {installDir}.");
        }
        var dest = Path.Combine(target, fileName);
        var ours = record.Files.FirstOrDefault(f => f.Component == Components.NvidiaDlss && f.Path.Equals(fileName, StringComparison.OrdinalIgnoreCase));
        if (File.Exists(dest))
        {
            if (ours is not null && string.Equals(PackageManifest.HashFile(dest), ours.Sha256, StringComparison.OrdinalIgnoreCase) &&
                string.Equals(ours.Sha256, options.Sha256, StringComparison.OrdinalIgnoreCase))
            {
                return new DlssOutcome(DlssOutcomeKind.AlreadyThere, $"NVIDIA DLSS {Version}: already beside the game, unchanged.");
            }
            if (ours is null)
            {
                // The player's own copy (put there by hand): never overwritten, whatever its version.
                return Reject(dest) is null
                    ? new DlssOutcome(DlssOutcomeKind.AlreadyThere, $"NVIDIA DLSS: your own {fileName} (signed by NVIDIA) is beside the game: kept.")
                    : new DlssOutcome(DlssOutcomeKind.Skipped, $"NVIDIA DLSS not added: {dest} is already there, Setup did not put it there and it is not signed by NVIDIA. Move it away, then run Setup again.");
            }
        }
        var download = Path.Combine(options.DownloadDir, fileName);
        if (options.DryRun)
        {
            return new DlssOutcome(DlssOutcomeKind.DryRun,
                $"Would download {options.Mirrors.FirstOrDefault()} to {download} ({PathUtil.FormatSize(options.Size)}), check its size, " +
                $"SHA-256 ({options.Sha256[..12]}...) and NVIDIA's signature, and put it at {dest}.");
        }
        if (options.Offline || http is null)
        {
            return new DlssOutcome(DlssOutcomeKind.Skipped, $"NVIDIA DLSS not downloaded: offline. {later}");
        }
        try
        {
            Log($"Downloading NVIDIA DLSS {Version} ({fileName}, {PathUtil.FormatSize(options.Size)}) from {options.Mirrors.FirstOrDefault()?.Host} (NVIDIA's GitHub).");
            await new Downloader(http).DownloadAsync(options.Mirrors, download, options.Size, options.Sha256, null, ct, options.AttemptsPerMirror).ConfigureAwait(false);
        }
        catch (OperationCanceledException)
        {
            return new DlssOutcome(DlssOutcomeKind.Cancelled, $"NVIDIA DLSS: cancelled, nothing placed. {later}");
        }
        catch (InstallException e) when (e.Message.Contains("SHA-256 or size is wrong", StringComparison.Ordinal))
        {
            return new DlssOutcome(DlssOutcomeKind.Rejected, $"NVIDIA DLSS refused: the download is not NVIDIA's file ({e.Message.TrimEnd('.')}). {later}");
        }
        catch (Exception e) when (e is InstallException or HttpRequestException or IOException or UnauthorizedAccessException)
        {
            return new DlssOutcome(DlssOutcomeKind.Skipped, $"NVIDIA DLSS not downloaded ({e.Message.TrimEnd('.')}). {later}");
        }
        if (Reject(download) is { } why)
        {
            TryDelete(download);
            return new DlssOutcome(DlssOutcomeKind.Rejected, $"NVIDIA DLSS refused: {why}. {later}");
        }
        Log("Its size, SHA-256 and signature are NVIDIA's.", LogLevel.Success);
        try
        {
            var temp = dest + ".qvrnew";
            File.Copy(download, temp, overwrite: true);
            File.Move(temp, dest, overwrite: true);
            record.Files.RemoveAll(f => f.Component == Components.NvidiaDlss && f.Path.Equals(fileName, StringComparison.OrdinalIgnoreCase));
            record.Files.Add(new InstalledFile { Path = fileName, Size = new FileInfo(dest).Length, Sha256 = options.Sha256.ToLowerInvariant(), Component = Components.NvidiaDlss });
            record.Choices.NvidiaDlss = true;
            record.Save(target);
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException)
        {
            TryDelete(dest + ".qvrnew");
            return new DlssOutcome(DlssOutcomeKind.Skipped, $"NVIDIA DLSS not placed ({e.Message.TrimEnd('.')}). {later}");
        }
        return new DlssOutcome(DlssOutcomeKind.Installed,
            $"NVIDIA DLSS {Version} downloaded from NVIDIA and put beside the game: choose Options > Display and Graphics > Upscaling > DLSS in flat-screen play.");
    }

    static void TryDelete(string path)
    {
        try
        {
            File.Delete(path);
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException)
        {
        }
    }
}
