using System.Diagnostics;
using System.Globalization;
using QuakeVR.Installer.Core.Detection;
using QuakeVR.Installer.Core.Shortcuts;

namespace QuakeVR.Installer.Core.Packaging;

/// <summary>A step of the preparation run: the bar's fraction and the status line when they change (null: as they
/// were), and a line for the log.</summary>
public sealed record PreparationProgress(double? Fraction, string? Status, string? Log = null, LogLevel Level = LogLevel.Info);

/// <summary>What the preparation run did (<see cref="GamePreparation"/>).</summary>
public sealed class PreparationResult
{
    /// <summary>The game started and said so.</summary>
    public bool Started { get; set; }
    /// <summary>It got to its end ("done").</summary>
    public bool Finished { get; set; }
    /// <summary>Cancelled (Skip): the game stopped, with its light processes.</summary>
    public bool Cancelled { get; set; }
    public int MapsOk { get; set; }
    public int MapsFailed { get; set; }
    /// <summary>Installed campaigns whose own models were prepared on their start map (Dimension of the Machine, Dawn
    /// of the Machine), passed over with none of their own (Dimension of the Past), or not prepared (their models'
    /// normal maps are made at their first visit instead).</summary>
    public int CampaignsOk { get; set; }
    public int CampaignsNone { get; set; }
    public int CampaignsFailed { get; set; }
    public bool RelightAsked { get; set; }
    /// <summary>The relight's batch ended with no map failed or cancelled: the game's first start relights nothing.</summary>
    public bool RelightDone { get; set; }
    public int Relit { get; set; }
    public int RelightSkipped { get; set; }
    public int RelightFailed { get; set; }
    /// <summary>The game's own last word on the relight (Graphics > Relighting's status line).</summary>
    public string? RelightStatus { get; set; }
    /// <summary>The common maps' collision asked for (<c>-preparehulls</c>): Quake's and the mission packs' maps loaded
    /// once, their hull trees and brushes written to the game's disk cache (and listed for the Quest copy).</summary>
    public bool HullsAsked { get; set; }
    public int HullMapsOk { get; set; }
    public int HullMapsFailed { get; set; }
    public int HullFiles { get; set; }
    public double HullMegabytes { get; set; }
    /// <summary>The hub's portal pictures asked for (<c>-preparepictures</c>): each installed campaign's first map
    /// loaded once, its picture made unless one of what the map shows now is there.</summary>
    public bool PicturesAsked { get; set; }
    /// <summary>Nothing but those (after a mod added once the preparation was done).</summary>
    public bool PicturesOnly { get; set; }
    public int PicturesMade { get; set; }
    public int PicturesKept { get; set; }
    public int PicturesFailed { get; set; }
    /// <summary>Why it stopped early (null: it did not).</summary>
    public string? Error { get; set; }
    public TimeSpan Elapsed { get; set; }
}

/// <summary>
/// The work a first start would otherwise do in the headset, done by the installer with the game hidden (the engine's
/// <c>-prepare</c> run, Quake/vr/vr_prepare.cpp): Quake VR's first maps loaded once (their compiled hulls, ambient
/// occlusion and normal maps written to the game's disk caches: vrstart's first load 12 s to under 1 s), on the hub the
/// weapons monsters drop and every model of the game's folders (their collision shapes and skins' normal maps), then the
/// same for each installed campaign with models of its own, on its start map (Dimension of the Machine, Dawn of the
/// Machine; the engine passes over the others), then, when the relight is pending, Quake's and the official packs' maps
/// relit with the bundled ericw-tools, exactly as the game's first start would (the same command,
/// <c>vr_relight_batch official</c>, so the game finds them current and relights nothing; not the Map Library's nor Arcane
/// Dimensions' maps, 1-2 minutes each: the author's decision, 2026-11-17, the game's Graphics > Relighting does those), and last
/// the pictures the hub's portal shows of each installed campaign's first map, as it is relit. A relight that
/// finished removes the first-start marker (<see cref="FirstStartRelight"/>); one that did not (skipped, failed, no
/// light.exe) leaves it, and the game relights at its first start as before. Never fatal: the install is done already.
/// </summary>
public static class GamePreparation
{
    /// <summary>The progress file, kept as the last run's log: <c>&lt;QVR&gt;\quakevr\cache\setup_prepare.txt</c>.</summary>
    public static string ProgressPath(string installDir) => Path.Combine(installDir, "quakevr", "cache", "setup_prepare.txt");

    /// <summary>The hulls' step's list, written by the game beside the progress file (vr_prepare.cpp writeHullList): a
    /// line per file, its path under the game's disk cache (<c>hulls/&lt;build&gt;/&lt;key&gt;...</c>), a tab, its whole
    /// path. The Quest copy sends them (<see cref="Quest.QuestFiles"/>).</summary>
    public static string HullListPath(string installDir) => Path.Combine(installDir, "quakevr", "cache", "setup_hulls.txt");

    /// <summary>A run that writes nothing for this long is stopped (a cold vrstart on a slow PC: about a minute; the
    /// relight writes a line every half second).</summary>
    public static readonly TimeSpan Stall = TimeSpan.FromMinutes(15);

    /// <summary>The share of the bar the maps take (the relight the rest, but the hulls' share).</summary>
    const double MapsPart = 0.15;

    /// <summary>The share of the bar the common maps' collision takes, at its end (about a minute: 65 maps in 67 s on
    /// the author's PC, ~0.9 s each).</summary>
    const double HullsPart = 0.25;

    /// <summary>The share of the bar the hub's portal pictures take, at its very end (1-3 s a campaign).</summary>
    const double PicturesPart = 0.08;

    /// <summary>Within the maps' share: Quake VR's first maps up to this, then the hub's guns and models, then the
    /// installed campaigns from <see cref="CampaignsFrom"/> to the end.</summary>
    const double FirstMapsTo = 0.6;
    const double ModelsFrom = 0.65;
    const double CampaignsFrom = 0.7;

    /// <summary>The game's command line: the shortcut's, then the preparation run's switches (as the motion review starts
    /// its copies: the mock headset, so no VR runtime is opened; no config written; no player's autoexec; no sound).</summary>
    /// <param name="picturesOnly">The hub's portal pictures alone: nothing else of the run.</param>
    public static ProcessStartInfo StartInfo(string installDir, string quakeDir, bool relight, bool hulls = true, bool picturesOnly = false)
    {
        var extra = $"-prepare {LaunchCommand.Quote(ProgressPath(installDir))}{(relight ? " -preparerelight" : "")}{(hulls ? " -preparehulls" : "")} -preparepictures {(picturesOnly ? "only " : "")}" +
                    "-noconfigwrite -noautoexec -nosound -nomapindex -noaddons -window -width 640 -height 360 +vr_backend mock";
        var info = new ProcessStartInfo(Path.Combine(installDir, LaunchCommand.Exe), LaunchCommand.Arguments(quakeDir, installDir, LaunchVariant.Vr, extra))
        {
            WorkingDirectory = installDir,
            UseShellExecute = false,
            CreateNoWindow = true,
        };
        info.Environment["QVR_TEST_HIDDEN"] = "1";     // no window
        info.Environment["QVR_TEST_BACKGROUND"] = "1"; // no network (update check, map index), quits without asking
        info.Environment["QVR_NO_ERROR_DIALOG"] = "1"; // an error goes to qvr_error.txt, never a dialog no one sees
        return info;
    }

    /// <summary>Applies one progress line to the result; returns what to show (fraction, status, a log line), or null.</summary>
    public static PreparationProgress? Apply(PreparationResult r, string line)
    {
        var words = line.Split(' ', StringSplitOptions.RemoveEmptyEntries);
        if (words.Length == 0)
        {
            return null;
        }
        static int Int(string s) => int.TryParse(s, NumberStyles.Integer, CultureInfo.InvariantCulture, out var v) ? v : 0;
        static string Map(string m) => m switch
        {
            "vrcalibration" => "the calibration room",
            "vrtutorial" => "the tutorial",
            "vrstart" => "the hub",
            _ => m,
        };
        static string Campaign(string folder) => folder.ToLowerInvariant() switch
        {
            "id1" => "Quake",
            "arena" => "Arena Mode", // (the hub's choice that is no campaign: its picture)
            Dwell.Folder => Dwell.Spec.Title,
            Quoth.Folder => Quoth.Spec.Title,
            var f => ExpansionDetector.Campaigns.FirstOrDefault(c => c.Folder == f)?.Title ?? folder,
        };
        switch (words[0])
        {
            case "start":
                r.Started = true;
                if (r.PicturesOnly)
                {
                    return new PreparationProgress(0, "Preparing the hub's pictures", "Making the pictures the hub's portal shows of the campaigns just added.");
                }
                return new PreparationProgress(0, "Preparing the game", $"Preparing the game ({string.Join(' ', words.Skip(1))}): its first maps and every model loaded once" +
                                                                   (r.RelightAsked ? ", then Quake's and the official mission packs' maps relit" : "") +
                                                                   (r.HullsAsked ? ", then their collision made" : "") + ", so the first start doesn't wait for them.");
            case "step" when words.Length >= 5 && words[1] == "maps":
            {
                var i = Int(words[2]);
                var n = Math.Max(1, Int(words[3]));
                return new PreparationProgress(MapsShare(r) * FirstMapsTo * (i - 1) / n, $"Preparing the game: loading {Map(words[4])} ({i} of {n})");
            }
            case "step" when words.Length >= 2 && words[1] == "guns":
                return new PreparationProgress(MapsShare(r) * FirstMapsTo, "Preparing the game: the monsters' weapons");
            case "result" when words.Length >= 6 && words[1] == "guns":
            {
                int F(string w) => Int(w.Split('=', 2) is [_, var v] ? v : "");
                return new PreparationProgress(null, null, $"Prepared the shapes of the weapons monsters drop ({F(words[3])} made, {F(words[2])} made before; {words[5]} s).");
            }
            case "step" when words.Length >= 2 && words[1] == "models":
                return new PreparationProgress(MapsShare(r) * ModelsFrom, "Preparing the game: the models' normal maps");
            case "result" when words.Length >= 5 && words[1] == "models":
                return new PreparationProgress(null, null, $"Prepared the normal maps of {Int(words[2])} models and {Int(words[3])} monster limbs ({words[4]} s).");
            case "step" when words.Length >= 5 && words[1] == "campaigns":
            {
                var i = Int(words[2]);
                var n = Math.Max(1, Int(words[3]));
                return new PreparationProgress(MapsShare(r) * (CampaignsFrom + (1 - CampaignsFrom) * (i - 1) / n),
                    $"Preparing the game: {Campaign(words[4])} ({i} of {n})");
            }
            case "campaign" when words.Length >= 4:
            {
                var title = Campaign(words[1]);
                switch (words[2])
                {
                    case "ok":
                    {
                        ++r.CampaignsOk;
                        var fields = words.Skip(4).Select(w => w.Split('=', 2)).Where(p => p.Length == 2).ToDictionary(p => p[0], p => Int(p[1]));
                        int F(string k) => fields.TryGetValue(k, out var v) ? v : 0;
                        return new PreparationProgress(null, null, $"Prepared {title}: the normal maps of its {F("models")} models and {F("limbs")} monster limbs ({words[3]} s).");
                    }
                    case "none":
                        ++r.CampaignsNone;
                        return new PreparationProgress(null, null, $"{title} has no models of its own: nothing more to prepare.");
                    default:
                        ++r.CampaignsFailed;
                        return new PreparationProgress(null, null, $"{title} could not be prepared: the game makes its models' normal maps at their first visit.", LogLevel.Warning);
                }
            }
            case "map" when words.Length >= 4:
            {
                var ok = words[2] == "ok";
                if (ok)
                {
                    ++r.MapsOk;
                }
                else
                {
                    ++r.MapsFailed;
                }
                return new PreparationProgress(null, null, ok ? $"Prepared {Map(words[1])} ({words[3]} s)." : $"{Map(words[1])} did not load in time: the game prepares it at its first visit.",
                    ok ? LogLevel.Info : LogLevel.Warning);
            }
            case "step" when words.Length >= 2 && words[1] == "relight":
                return new PreparationProgress(MapsShare(r), "Relighting the maps", "Relighting Quake's and the official mission packs' maps with ericw-tools (the game's own relight, as at its first start; the Map Library's and Arcane Dimensions' maps: the game's Graphics > Relighting).");
            case "relight" when words.Length >= 2:
            {
                var percent = Math.Clamp(Int(words[1]), 0, 100);
                var text = string.Join(' ', words.Skip(2));
                return new PreparationProgress(MapsShare(r) + (RelightEnd(r) - MapsShare(r)) * percent / 100.0, text.Length > 0 ? text : "Relighting the maps");
            }
            case "result" when words.Length >= 2 && words[1] == "relight":
            {
                var bar = line.IndexOf(" | ", StringComparison.Ordinal);
                r.RelightStatus = bar >= 0 ? line[(bar + 3)..].Trim() : null;
                var fields = (bar >= 0 ? line[..bar] : line).Split(' ', StringSplitOptions.RemoveEmptyEntries)
                    .Select(w => w.Split('=', 2)).Where(p => p.Length == 2).ToDictionary(p => p[0], p => Int(p[1]));
                int F(string k) => fields.TryGetValue(k, out var v) ? v : 0;
                r.Relit = F("relit");
                r.RelightSkipped = F("skipped");
                r.RelightFailed = F("failed");
                r.RelightDone = F("ended") == 1 && F("failed") == 0 && F("cancelled") == 0;
                return new PreparationProgress(RelightEnd(r), "Relighting the maps", r.RelightDone
                    ? $"Relit {r.Relit} map(s){(r.RelightSkipped > 0 ? $", {r.RelightSkipped} relit before and kept" : "")}: the game's first start relights nothing."
                    : $"The relight did not finish ({r.RelightStatus ?? "no result"}): the game relights at its first start instead.",
                    r.RelightDone ? LogLevel.Success : LogLevel.Warning);
            }
            case "step" when words.Length >= 5 && words[1] == "hulls":
            {
                var i = Int(words[2]);
                var n = Math.Max(1, Int(words[3]));
                return new PreparationProgress(RelightEnd(r) + HullsShare(r) * (i - 1) / n, $"Preparing collision for {words[4]} ({i} of {n})");
            }
            case "hulls" when words.Length >= 4:
                if (words[2] == "ok")
                {
                    ++r.HullMapsOk;
                    return null; // (a line a map: the status line says it)
                }
                ++r.HullMapsFailed;
                return new PreparationProgress(null, null, $"{words[1]}'s collision could not be prepared: the game makes it at its first visit.", LogLevel.Warning);
            case "result" when words.Length >= 2 && words[1] == "hulls":
            {
                var fields = words.Skip(2).Select(w => w.Split('=', 2)).Where(p => p.Length == 2)
                    .ToDictionary(p => p[0], p => p[1]);
                int F(string k) => fields.TryGetValue(k, out var v) ? Int(v) : 0;
                r.HullFiles = F("files");
                r.HullMegabytes = fields.TryGetValue("mb", out var mb) && double.TryParse(mb, NumberStyles.Float, CultureInfo.InvariantCulture, out var m) ? m : 0;
                var seconds = words[^1].Contains('=') ? "?" : words[^1];
                return new PreparationProgress(HullsEnd(r), null, $"Prepared the collision of {F("ok")} of Quake's and the mission packs' maps ({r.HullFiles} files, " +
                                                        $"{r.HullMegabytes.ToString("0", CultureInfo.InvariantCulture)} MB; {seconds} s): their first visits load faster" +
                                                        (F("failed") > 0 ? $"; {F("failed")} not prepared (made at their first visit)." : "."));
            }
            case "step" when words.Length >= 5 && words[1] == "pictures":
            {
                var i = Int(words[2]);
                var n = Math.Max(1, Int(words[3]));
                return new PreparationProgress(HullsEnd(r) + PicturesShare(r) * (i - 1) / n, $"Preparing the hub's picture of {Campaign(words[4])} ({i} of {n})");
            }
            case "picture" when words.Length >= 4:
                switch (words[2])
                {
                    case "made":
                        ++r.PicturesMade;
                        return null; // (the status line says it; the result counts them)
                    case "kept":
                        ++r.PicturesKept;
                        return null;
                    default:
                        ++r.PicturesFailed;
                        return new PreparationProgress(null, null, $"The hub's picture of {Campaign(words[1])} could not be made: the game makes it at your first visit.", LogLevel.Warning);
                }
            case "result" when words.Length >= 6 && words[1] == "pictures":
                return new PreparationProgress(1, null, $"The pictures the hub's portal shows of the campaigns: {r.PicturesMade} made" +
                                                        (r.PicturesKept > 0 ? $", {r.PicturesKept} made before and kept" : "") +
                                                        (r.PicturesFailed > 0 ? $", {r.PicturesFailed} not made" : "") + $" ({words[^1]} s).");
            case "done":
                r.Finished = true;
                return new PreparationProgress(1, null);
            default:
                return null;
        }

        // The bar: the maps, then the relight (when asked), the hulls (when asked), the hub's pictures at the end.
        static double PicturesShare(PreparationResult r) => r.PicturesOnly ? 1.0 : r.PicturesAsked ? PicturesPart : 0.0;
        static double HullsShare(PreparationResult r) => r.HullsAsked ? HullsPart : 0.0;
        static double HullsEnd(PreparationResult r) => 1.0 - PicturesShare(r);
        static double RelightEnd(PreparationResult r) => HullsEnd(r) - HullsShare(r);
        static double MapsShare(PreparationResult r) => r.RelightAsked ? MapsPart : RelightEnd(r);
    }

    /// <summary>Runs the game's preparation and waits for it (<paramref name="ct"/>: stops it, with its light
    /// processes). Then, with the relight finished, the first-start marker removed and install.json says so.</summary>
    public static Task<PreparationResult> RunAsync(string installDir, string quakeDir, bool relight, bool hulls, IProgress<PreparationProgress>? progress,
        CancellationToken ct, bool picturesOnly = false) =>
        Task.Run(() => Run(installDir, quakeDir, relight, hulls, progress, ct, picturesOnly), CancellationToken.None);

    /// <param name="hulls">The common maps' collision too (Options: "Prepare collision for Quake's maps", ticked by
    /// default): Quake's and the mission packs' single-player maps loaded once after the relight.</param>
    /// <param name="picturesOnly">Nothing but the hub's portal pictures (they are part of every run): for the mods,
    /// which are added after the preparation.</param>
    public static PreparationResult Run(string installDir, string quakeDir, bool relight, bool hulls, IProgress<PreparationProgress>? progress, CancellationToken ct,
        bool picturesOnly = false)
    {
        (relight, hulls) = (relight && !picturesOnly, hulls && !picturesOnly);
        var result = new PreparationResult { RelightAsked = relight, HullsAsked = hulls, PicturesAsked = true, PicturesOnly = picturesOnly };
        var watch = Stopwatch.StartNew();
        var path = ProgressPath(installDir);
        var exe = Path.Combine(installDir, LaunchCommand.Exe);
        if (!File.Exists(exe))
        {
            result.Error = $"{LaunchCommand.Exe} not found";
            return result;
        }
        Directory.CreateDirectory(Path.GetDirectoryName(path)!);
        File.WriteAllText(path, ""); // (a line from an earlier run is never read as this one's)
        var errorFile = Path.Combine(installDir, "qvr_error.txt");
        var errorBefore = File.Exists(errorFile) ? File.GetLastWriteTimeUtc(errorFile) : DateTime.MinValue;

        Process process;
        try
        {
            process = Process.Start(StartInfo(installDir, quakeDir, relight, hulls, picturesOnly)) ?? throw new InvalidOperationException("no process");
        }
        catch (Exception e) when (e is System.ComponentModel.Win32Exception or InvalidOperationException)
        {
            result.Error = $"the game could not start ({e.Message})";
            return result;
        }
        using (process)
        {
            long read = 0;
            var pending = "";
            var lastLine = DateTime.UtcNow;
            void ReadNew()
            {
                try
                {
                    using var fs = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.ReadWrite | FileShare.Delete);
                    if (fs.Length <= read)
                    {
                        return;
                    }
                    fs.Seek(read, SeekOrigin.Begin);
                    using var sr = new StreamReader(fs);
                    var text = pending + sr.ReadToEnd();
                    read = fs.Length;
                    var lines = text.Split('\n');
                    pending = lines[^1]; // (a line not finished yet)
                    foreach (var raw in lines[..^1])
                    {
                        lastLine = DateTime.UtcNow;
                        if (Apply(result, raw.TrimEnd('\r')) is { } p)
                        {
                            progress?.Report(p);
                        }
                    }
                }
                catch (IOException)
                {
                    // (being written: the next poll reads it)
                }
            }
            while (!process.WaitForExit(250))
            {
                ReadNew();
                if (ct.IsCancellationRequested || DateTime.UtcNow - lastLine > Stall)
                {
                    var stalled = !ct.IsCancellationRequested;
                    try
                    {
                        process.Kill(entireProcessTree: true); // (the relight's light processes too)
                        process.WaitForExit(10000);
                    }
                    catch (Exception e) when (e is InvalidOperationException or System.ComponentModel.Win32Exception)
                    {
                        // (it ended meanwhile)
                    }
                    result.Cancelled = !stalled;
                    result.Error = stalled ? $"the game wrote nothing for {Stall.TotalMinutes:0} minutes and was stopped" : "skipped";
                    break;
                }
            }
            ReadNew();
            if (result.Error is null && !result.Finished)
            {
                result.Error = $"the game stopped early (exit code {process.ExitCode})";
                if (File.Exists(errorFile) && File.GetLastWriteTimeUtc(errorFile) > errorBefore)
                {
                    result.Error += ": " + string.Join(' ', File.ReadAllLines(errorFile).Take(3)).Trim();
                }
            }
        }
        result.Elapsed = watch.Elapsed;
        Conclude(installDir, result);
        return result;
    }

    /// <summary>A relight that finished: the first-start marker removed and install.json's RelightPending cleared (the
    /// game's first start relights nothing). Otherwise both stay: the game relights at its first start, as before.</summary>
    public static void Conclude(string installDir, PreparationResult result)
    {
        if (!result.RelightAsked || !result.RelightDone || !result.Finished)
        {
            return;
        }
        FirstStartRelight.Set(installDir, false);
        if (InstallRecord.Load(installDir) is { RelightPending: true } record)
        {
            record.RelightPending = false;
            record.Save(installDir);
        }
    }
}
