namespace QuakeVR.Installer.Core.Shortcuts;

public enum LaunchVariant
{
    /// <summary>In the headset (<c>-vrmode</c>: the game doesn't ask, Quake/vr/vr_startmode.cpp).</summary>
    Vr,
    /// <summary>On the monitor, no headset (<c>-flatscreenmode</c>: the game's flat-screen mode, Quake/vr/vr_flatplay.cpp).</summary>
    Flat,
    /// <summary>In the headset, writing qconsole.log for a bug report (<c>-condebug</c>).</summary>
    Log,
    /// <summary>In the headset, in the game's diagnostics mode (<c>-diagnostics</c>): a debug GL context, the OpenXR debug
    /// messages, the console, the crash report and the runtimes' logs in quakevr\diagnostics\&lt;date&gt;_&lt;time&gt;
    /// (Quake/vr/vr_diagnostics.cpp). Start menu only.</summary>
    Diagnostics,
    /// <summary>The bug report (<c>-bugreport</c>): the last run's logs (quakevr\logs), the crash report if any, the
    /// config and the runtimes' logs zipped into quakevr\bugreports\&lt;date&gt;_&lt;time&gt;.zip, the folder opened; the
    /// game is not started (Quake/vr/vr_runlogs.cpp). Start menu only.</summary>
    BugReport,
}

/// <summary>
/// The command line of every launch (docs/vr-port/INSTALLER.md, sections 1 and 7):
/// <c>ironwail.exe -basedir "&lt;Quake&gt;" -basedir "&lt;QVR&gt;" -game quakevr</c>, started in the Quake VR folder. The
/// first base dir must hold id1\pak0.pak; the last one is where the game writes (config, saves, relit maps).
/// </summary>
public static class LaunchCommand
{
    public const string Exe = "ironwail.exe";

    /// <summary>A path for the command line: no trailing backslash (it would escape the closing quote) and quoted.</summary>
    public static string Quote(string path) => "\"" + PathUtil.TrimEnd(path) + "\"";

    public static string Arguments(string quakeDir, string qvrDir, LaunchVariant variant, string? extra = null)
    {
        var args = $"-basedir {Quote(quakeDir)} -basedir {Quote(qvrDir)} -game quakevr";
        args += variant switch
        {
            LaunchVariant.Flat => " -flatscreenmode",
            LaunchVariant.Log => " -vrmode -condebug",
            LaunchVariant.Diagnostics => " -vrmode -diagnostics",
            LaunchVariant.BugReport => " -bugreport",
            _ => " -vrmode",
        };
        return string.IsNullOrWhiteSpace(extra) ? args : args + " " + extra.Trim();
    }

    /// <summary>The arguments of a shortcut made before <c>-vrmode</c> (the game would ask at each start), with it; null
    /// when they are not exactly what Setup wrote then (the player's own change stays, and so does a newer one).</summary>
    public static string? Upgraded(string arguments, string quakeDir, string qvrDir)
    {
        foreach (var variant in new[] { LaunchVariant.Vr, LaunchVariant.Log, LaunchVariant.Diagnostics })
        {
            var now = Arguments(quakeDir, qvrDir, variant);
            if (string.Equals(arguments, now.Replace(" -vrmode", "", StringComparison.Ordinal), StringComparison.OrdinalIgnoreCase))
            {
                return now;
            }
        }
        return null;
    }
}
