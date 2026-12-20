namespace QuakeVR.Installer.Core.Shortcuts;

public sealed class ShortcutOptions
{
    public bool Desktop { get; set; } = true;
    public bool StartMenu { get; set; } = true;
    public bool Flat { get; set; } = true;
    /// <summary>A flat-screen shortcut on the desktop too (needs <see cref="Desktop"/>).</summary>
    public bool DesktopFlat { get; set; } = true;
    public bool Log { get; set; } = true;
    /// <summary>Where the desktop shortcut goes (the real desktop, or a test folder).</summary>
    public string? DesktopDir { get; set; }
    /// <summary>The Start menu's Programs folder (the real one, or a test folder); a "Quake VR UNLEASHED" folder is made in it.</summary>
    public string? StartMenuDir { get; set; }
}

/// <summary>The shortcuts of section 7 of docs/vr-port/INSTALLER.md, for a given install.</summary>
public static class ShortcutPlanner
{
    /// <summary>The product's name, "Quake VR: UNLEASHED", as a file name (Windows refuses ':' in names).</summary>
    public const string Name = "Quake VR UNLEASHED";
    public const string StartMenuFolder = Name;
    /// <summary>The Start menu folder of installs made before the "Unleashed" name (removed once empty).</summary>
    public const string LegacyStartMenuFolder = "Quake VR";

    public static IReadOnlyList<ShortcutSpec> Plan(ShortcutOptions o, string quakeDir, string qvrDir)
    {
        var exe = Path.Combine(qvrDir, LaunchCommand.Exe);
        ShortcutSpec Launch(string folder, string name, LaunchVariant v, string description) =>
            new(Path.Combine(folder, name + ".lnk"), exe, LaunchCommand.Arguments(quakeDir, qvrDir, v), qvrDir, description, exe);

        var list = new List<ShortcutSpec>();
        o = new ShortcutOptions
        {
            Desktop = o.Desktop, StartMenu = o.StartMenu, Flat = o.Flat, DesktopFlat = o.DesktopFlat, Log = o.Log,
            DesktopDir = o.DesktopDir is null ? null : PathUtil.TryNormalize(o.DesktopDir),
            StartMenuDir = o.StartMenuDir is null ? null : PathUtil.TryNormalize(o.StartMenuDir),
        };
        if (o.Desktop && o.DesktopDir is not null)
        {
            list.Add(Launch(o.DesktopDir, Name, LaunchVariant.Vr, "Play Quake VR: UNLEASHED in your headset"));
            if (o.DesktopFlat)
            {
                list.Add(Launch(o.DesktopDir, Name + " (Flat Screen)", LaunchVariant.Flat, "Play Quake VR: UNLEASHED on the monitor, without a headset"));
            }
        }
        // The variants go in the Start menu; without one, beside the desktop shortcut.
        var variants = o.StartMenu && o.StartMenuDir is not null ? Path.Combine(o.StartMenuDir, StartMenuFolder)
            : o.Desktop ? o.DesktopDir : null;
        if (o.StartMenu && o.StartMenuDir is not null)
        {
            list.Add(Launch(variants!, Name, LaunchVariant.Vr, "Play Quake VR: UNLEASHED in your headset"));
        }
        if (variants is not null)
        {
            // Beside the desktop shortcut, the flat one is already there when DesktopFlat is on.
            if (o.Flat && !(o.DesktopFlat && variants == o.DesktopDir))
            {
                list.Add(Launch(variants, Name + " (Flat Screen)", LaunchVariant.Flat, "Play Quake VR: UNLEASHED on the monitor, without a headset"));
            }
            if (o.Log)
            {
                list.Add(Launch(variants, Name + " (log for bug reports)", LaunchVariant.Log,
                    "Play Quake VR: UNLEASHED and write qconsole.log for a bug report"));
            }
        }
        if (o.StartMenu && o.StartMenuDir is not null)
        {
            // Diagnostics mode, for a bug report: in the Start menu only (never on the desktop).
            list.Add(Launch(variants!, Name + " (diagnostics)", LaunchVariant.Diagnostics,
                "Play Quake VR: UNLEASHED in diagnostics mode: every log for a bug report in quakevr\\diagnostics"));
            // The bug report from the last run (after a crash), without starting the game: in the Start menu only.
            list.Add(Launch(variants!, Name + " (Create Bug Report)", LaunchVariant.BugReport,
                "Zip the last run's logs into quakevr\\bugreports for a bug report (the game is not started)"));
            var files = Path.Combine(qvrDir, "quakevr");
            list.Add(new ShortcutSpec(Path.Combine(variants!, Name + " files.lnk"), files, "", files,
                "Screenshots, notes, saves and settings"));
        }
        return list;
    }

    /// <summary>An update that keeps the shortcuts as they are: the ones an older Setup wrote say VR now.</summary>
    public static void Refresh(IEnumerable<string> links, string quakeDir, string qvrDir)
    {
        foreach (var link in links.Where(File.Exists))
        {
            try
            {
                var spec = ShellLink.Load(link);
                if (PathUtil.IsInside(spec.TargetPath, qvrDir) && LaunchCommand.Upgraded(spec.Arguments, quakeDir, qvrDir) is { } args)
                {
                    ShellLink.Save(spec with { Arguments = args });
                }
            }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException or System.Runtime.InteropServices.COMException)
            {
                // (it stays as it was: the game asks, and can remember the answer)
            }
        }
    }
}
