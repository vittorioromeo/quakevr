using System.Collections.ObjectModel;
using System.Diagnostics;
using System.IO;
using System.Net.Http;
using System.Windows;
using System.Windows.Input;
using QuakeVR.Installer.Audio;
using QuakeVR.Installer.Core;
using QuakeVR.Installer.Core.Detection;
using QuakeVR.Installer.Core.Packaging;
using QuakeVR.Installer.Core.Platform;
using QuakeVR.Installer.Core.Prerequisites;
using QuakeVR.Installer.Core.Reliefs;
using QuakeVR.Installer.Core.Shortcuts;

namespace QuakeVR.Installer.ViewModels;

public enum Page
{
    Welcome,
    /// <summary>The author's statement on AI usage: two YES/NO answers, all YES to go on.</summary>
    Statement,
    Detect,
    Options,
    Install,
    /// <summary>After installing: the most common settings, before the first start (SettingsPageViewModel).</summary>
    Settings,
    Done,
    /// <summary>After Play: a word from the author, and Ko-fi.</summary>
    Support,
}

/// <summary>Whether the online release can be downloaded (only asked when no local package is used).</summary>
public enum FeedState
{
    Unknown,
    Checking,
    Available,
    Unavailable,
}

/// <summary>Command-line choices (also what the screenshot harness and manual tests use).</summary>
public sealed class StartupOptions
{
    public string? Package { get; set; }
    /// <summary>The package found beside the installer (when no --package was given): in <see cref="Package"/> already
    /// when it is this installer's version or newer; an older or unreadable one only when offline and the player agrees.</summary>
    public BesidePackage? Beside { get; set; }
    public string? Textures { get; set; }
    /// <summary>--apk: the Quest APK (else QuakeVR.apk beside Setup, else the release list's quest component).</summary>
    public string? Apk { get; set; }
    /// <summary>--adb: adb.exe for the Quest target (else found or fetched: AdbLocator).</summary>
    public string? Adb { get; set; }
    public string? Target { get; set; }
    /// <summary>Shortcuts go into &lt;dir&gt;\Desktop and &lt;dir&gt;\Programs instead of the real ones (tests).</summary>
    public string? ShortcutsDir { get; set; }
    public List<string> Feeds { get; } = [];
    public string? Screenshots { get; set; }
    /// <summary>Where downloads go (default %LOCALAPPDATA%\QuakeVR-Installer\downloads; tests use a scratch folder).</summary>
    public string? Downloads { get; set; }
    /// <summary>Never ask the network: the online release counts as unavailable (tests, screenshots).</summary>
    public bool Offline { get; set; }
    /// <summary>The generated look even when Quake is found (screenshots of the fallback).</summary>
    public bool NoQuakeLook { get; set; }
    /// <summary>Animations off, as with Windows' "Animation effects" off.</summary>
    public bool ReduceMotion { get; set; }
    /// <summary>No sound at all (screenshots).</summary>
    public bool Silent { get; set; }
    /// <summary>The harness also writes a strip of flame frames and a sheet of Quake's textures.</summary>
    public bool Extras { get; set; }
    /// <summary>Never install the VC++ runtime (it is only detected).</summary>
    public bool NoPrerequisites { get; set; }
    /// <summary>No preparation run after the install (GamePreparation): the game does that work at its first start.</summary>
    public bool NoPrepare { get; set; }
    /// <summary>Say what the VC++ runtime's install would do; download and run nothing (tests; the harness always).</summary>
    public bool VcRedistDryRun { get; set; }
    /// <summary>Remove the install in --target (Apps &amp; Features' Uninstall): the Remove dialogs, or none with --quiet.</summary>
    public bool Uninstall { get; set; }
    public bool Quiet { get; set; }
    /// <summary>This is the copy an uninstall started from %TEMP% (so the install's own copy can be removed).</summary>
    public bool FromTemp { get; set; }
    /// <summary>The Apps &amp; Features entry goes into this made-up registry root (a JSON file) instead of HKCU (tests).</summary>
    public string? RegistryFile { get; set; }
    /// <summary>--sandbox &lt;dir&gt;: a test install kept in that folder (<see cref="Core.Packaging.Sandbox"/>): the
    /// install, shortcuts, downloads and the installer's settings go there, no Apps &amp; Features entry, the VC++ runtime
    /// only checked.</summary>
    public Sandbox? Sandbox { get; set; }

    /// <summary>The arguments an uninstall passes on to its copy in %TEMP%.</summary>
    public List<string> UninstallArguments(string target)
    {
        var args = new List<string> { "--uninstall", "--target", target, "--from-temp" };
        if (Quiet)
        {
            args.Add("--quiet");
        }
        if (RegistryFile is { } f)
        {
            args.AddRange(["--registry-file", f]);
        }
        return args;
    }

    public static StartupOptions Parse(string[] args)
    {
        var o = new StartupOptions();
        for (var i = 0; i < args.Length; ++i)
        {
            string? Next() => i + 1 < args.Length ? args[++i] : null;
            switch (args[i].ToLowerInvariant())
            {
                case "--package": o.Package = Next(); break;
                case "--textures": o.Textures = Next(); break;
                case "--apk": o.Apk = Next(); break;
                case "--adb": o.Adb = Next(); break;
                case "--target": o.Target = Next(); break;
                case "--shortcuts-dir": o.ShortcutsDir = Next(); break;
                case "--feed": if (Next() is { } f) { o.Feeds.Add(f); } break;
                case "--screenshots": o.Screenshots = Next(); break;
                case "--downloads": o.Downloads = Next(); break;
                case "--offline": o.Offline = true; break;
                case "--no-quake-look": o.NoQuakeLook = true; break;
                case "--reduce-motion": o.ReduceMotion = true; break;
                case "--silent": o.Silent = true; break;
                case "--extras": o.Extras = true; break;
                case "--no-prerequisites": o.NoPrerequisites = true; break;
                case "--no-prepare": o.NoPrepare = true; break;
                case "--vcredist-dry-run": o.VcRedistDryRun = true; break;
                case "--uninstall": o.Uninstall = true; break;
                case "--quiet": o.Quiet = true; break;
                case "--from-temp": o.FromTemp = true; break;
                case "--registry-file": o.RegistryFile = Next(); break;
                case "--sandbox": if (Next() is { } sb) { o.Sandbox = new Sandbox(sb); } break;
            }
        }
        // QVR_SETUP_FEED, like --feed (a local test release's server); --feed wins.
        if (o.Feeds.Count == 0)
        {
            o.Feeds.AddRange(InstallerSettings.FeedsFromEnvironment());
        }
        if (o.Sandbox is { } sandbox)
        {
            o.Target ??= sandbox.Target;
            o.ShortcutsDir ??= sandbox.ShortcutsDir;
            o.Downloads ??= sandbox.Downloads;
            o.VcRedistDryRun = true;
        }
        o.Package = o.Package is { } pk ? PathUtil.TryNormalize(pk) ?? pk : null;
        o.Textures = o.Textures is { } tx ? PathUtil.TryNormalize(tx) ?? tx : null;
        o.ShortcutsDir = o.ShortcutsDir is { } sc ? PathUtil.TryNormalize(sc) ?? sc : null;
        o.Target = o.Target is { } tg ? PathUtil.TryNormalize(tg) ?? tg : null;
        o.RegistryFile = o.RegistryFile is { } rg ? PathUtil.TryNormalize(rg) ?? rg : null; // (passed on to a copy in %TEMP%, which runs elsewhere)
        // A package beside the installer (an offline download: QuakeVR.zip, the unzipped QuakeVR folder, or another
        // QuakeVR*.zip with a manifest inside): installed from there without any network when it is this installer's
        // version (or newer). An older one (an old download left in the same folder) is not: the release is downloaded,
        // or, offline, the player is asked (BesidePackage; the 2026-11-27 report).
        var here = AppContext.BaseDirectory;
        if (o.Package is null)
        {
            o.Beside = LocalPackages.FindBeside(here, InstallerBuild.Version);
            // (The screenshot harness renders whatever is there: it never downloads.)
            o.Package = o.Beside is { } beside && (beside.UsedAtOnce || o.Screenshots is not null) ? beside.Path : null;
        }
        o.Textures ??= Directory.EnumerateFiles(here, "quakevr-hq-textures-*.zip").FirstOrDefault();
        return o;
    }

}

/// <summary>The whole wizard's state. Pages bind to it; the work is done by QuakeVR.Installer.Core.</summary>
public sealed partial class MainViewModel : ObservableObject
{
    readonly ISystemProbe _probe;
    readonly StartupOptions _options;
    readonly InstallerSettings _settings;
    Page _page;
    bool _detecting;
    bool _detected;
    DetectionReport? _report;
    QuakeChoice? _selectedQuake;
    string _installDir;
    string? _installDirError;
    bool _hdTextures = true;
    bool _arcaneDimensions; // (experimental: off by default)
    ModCopy? _adFound;
    ModOutcome? _adOutcome;
    bool _dwell = Dwell.OnByDefault; // (on: Dwell's maps play, Dwell.OnByDefault)
    ModCopy? _dwellFound;
    ModOutcome? _dwellOutcome;
    bool _quoth = Quoth.OnByDefault; // (on when Arcane Dimensions is chosen: QuothCanTick)
    ModCopy? _quothFound;
    ModOutcome? _quothOutcome;
    bool _dlss = NvidiaDlss.OnByDefault; // (off: NVIDIA's file, NVIDIA's licence; ticking accepts it)
    DlssOutcome? _dlssOutcome;
    bool _reliefs = true; // (on wherever Dwell or Quoth will be there: ReliefsPossible)
    string? _reliefsNote;
    CheckStatus _reliefsStatus;
    List<ReliefTarget> _reliefTargets = [];
    bool _reliefsOnlyRun;
    bool _relight = true;
    bool _prepareHulls = true;
    bool _desktopShortcut = true;
    bool _desktopFlatShortcut = true;
    bool _startMenuShortcuts = true;
    bool _flatShortcut = true;
    bool _logShortcut = true;
    double _progress;
    string _statusText = "";
    bool _installing;
    string? _installError;
    CancellationTokenSource? _cts;
    InstallRecord? _record;
    InstallRecord? _existing;
    InstallDetection _found = new();
    bool _reinstall;
    bool _showReinstall;
    bool _resetSettings;
    bool _removeSaves;
    bool _removePersonal;
    InstallMode _runMode;
    ReleaseFeed? _feed;
    long? _coreSize;
    Task _details = Task.CompletedTask;
    int _detailsVersion;

    public MainViewModel(ISystemProbe probe, StartupOptions options)
    {
        _probe = probe;
        _options = options;
        _settings = InstallerSettings.Load(Path.Combine(AppContext.BaseDirectory, "installer-settings.json"));
        if (options.Feeds.Count > 0)
        {
            _settings.FeedUrls = options.Feeds;
        }
        DefaultInstallDir = Path.Combine(probe.GetFolder(KnownFolder.LocalAppData) ?? @"C:\QuakeVR", "Programs", "QuakeVR");
        // An existing install: the folder given, this Setup's own install (its copy in <QVR>\setup), the Apps & Features
        // entry, the default folder (InstallDetection; Browse picks another).
        _found = InstallDetection.Find(RegistryFor(options), options.Target, Environment.ProcessPath, DefaultInstallDir);
        _installDir = (options.Target is { } t ? PathUtil.TryNormalize(t) : null) ?? _found.Picked?.Dir ?? DefaultInstallDir;
        Steps = [new(1, "Welcome"), new(2, AiStatement.Title), new(3, "Your PC"), new(4, "Options"), new(5, "Install"), new(6, "Settings"), new(7, "Play"), new(8, "Thanks")];

        NextCommand = new RelayCommand(Next, CanNext);
        BackCommand = new RelayCommand(Back, () => ShowBack);
        CancelCommand = new RelayCommand(() => _cts?.Cancel(), () => Installing);
        RescanCommand = new RelayCommand(() => _ = _detection = DetectAsync(), () => !Detecting);
        BrowseQuakeCommand = new RelayCommand(BrowseQuake);
        SelectQuakeCommand = new RelayCommand(p => SelectedQuake = p as QuakeChoice ?? SelectedQuake);
        BrowseInstallDirCommand = new RelayCommand(BrowseInstallDir);
        BrowsePackageCommand = new RelayCommand(() => BrowsePackage());
        BrowseTexturesCommand = new RelayCommand(BrowseTextures);
        LaunchVrCommand = new RelayCommand(() => Launch(LaunchVariant.Vr), () => Record is not null);
        LaunchFlatCommand = new RelayCommand(() => Launch(LaunchVariant.Flat), () => Record is not null);
        OpenFolderCommand = new RelayCommand(() => OpenUrl(InstallDir));
        CopySteamOptionsCommand = new RelayCommand(() => Clipboard.SetText(SteamLaunchOptions));
        UninstallCommand = new RelayCommand(() => _ = UninstallAsync(), () => _existing is not null && !Installing);
        ToggleReinstallCommand = new RelayCommand(() => ShowReinstall = !ShowReinstall);
        ReinstallCommand = new RelayCommand(() =>
        {
            Reinstall = true;
            GoTo(Page.Statement);
        }, () => _existing is not null && !Installing);
        BrowseExistingCommand = new RelayCommand(BrowseExisting, () => !Installing);
        ReliefsOnlyCommand = new RelayCommand(() => _ = ReliefsOnlyAsync(), () => ReliefsOnlyTarget is not null && !Installing);
        OpenUrlCommand = new RelayCommand(p => OpenUrl(p as string ?? ""));
        OpenAdHomeCommand = new RelayCommand(() => OpenUrl(_adFound is { Usable: true } f && File.Exists(Path.Combine(f.Folder, ArcaneDimensions.ReadmeFile))
            ? Path.Combine(f.Folder, ArcaneDimensions.ReadmeFile) : ArcaneDimensions.HomeUrl));
        OpenDwellHomeCommand = new RelayCommand(() => OpenUrl(_dwellFound is { Usable: true } f && File.Exists(Path.Combine(f.Folder, Dwell.ReadmeFile))
            ? Path.Combine(f.Folder, Dwell.ReadmeFile) : Dwell.HomeUrl));
        OpenQuothHomeCommand = new RelayCommand(() => OpenUrl(_quothFound is { Usable: true } f && File.Exists(Path.Combine(f.Folder, Quoth.ReadmeFile))
            ? Path.Combine(f.Folder, Quoth.ReadmeFile) : Quoth.HomeUrl));
        OpenDlssLicenseCommand = new RelayCommand(() => OpenUrl(NvidiaDlss.LicenseUrl));
        OpenKofiCommand = new RelayCommand(() => OpenUrl(KofiUrl));
        OpenDiscordCommand = new RelayCommand(() => OpenUrl(DiscordUrl));
        ShowCreditsCommand = new RelayCommand(() => new Views.CreditsWindow(Application.Current.MainWindow).ShowDialog());
        RetryFeedCommand = new RelayCommand(() => _ = CheckFeedAsync(), () => !HasLocalPackage && _feedState != FeedState.Checking);
        PickPackageAndInstallCommand = new RelayCommand(() =>
        {
            if (BrowsePackage() && ReviewInstall(NextText, true))
            {
                _ = InstallAsync();
            }
        }, () => !Installing);
        LoadExisting();
        RefreshPackageInfo();
        GoTo(Page.Welcome);
        if (options.Screenshots is null && options.Package is null)
        {
            _ = CheckFeedAsync();
        }
    }

    public const string KofiUrl = "https://ko-fi.com/vittorioromeovee";
    public const string DiscordUrl = "https://discord.me/quakevr";
    public const string ProductName = "Quake VR: UNLEASHED";
    public SoundSettings Sound => UiSounds.Settings;

    // ---- Pages and navigation ------------------------------------------------------------------------------------

    public ObservableCollection<StepItem> Steps { get; }
    public string InstallerVersion => $"Installer {InstallerBuild.Version}";

    /// <summary>A test run says so on every page: another feed than the release hosts' (--feed, QVR_SETUP_FEED,
    /// installer-settings.json), a sandbox. Null for a real install.</summary>
    public string? TestBanner =>
        string.Join("   ·   ", new[]
        {
            _settings.HasDefaultFeeds ? null : $"TEST FEED: {string.Join(", ", _settings.FeedUrls)}",
            _options.Sandbox is { } sb ? $"SANDBOX: {sb.Root}" : null,
        }.OfType<string>()) is { Length: > 0 } text ? text : null;
    public bool ShowTestBanner => TestBanner is not null;
    public string DefaultInstallDir { get; }

    public Page Page
    {
        get => _page;
        private set
        {
            if (Set(ref _page, value))
            {
                Raise(nameof(IsWelcome), nameof(IsStatement), nameof(IsDetect), nameof(IsOptions), nameof(IsInstall), nameof(IsSettings), nameof(IsDone), nameof(IsSupport), nameof(NextText), nameof(ShowBack), nameof(FooterHint));
            }
        }
    }

    public bool IsWelcome => Page == Page.Welcome;
    public bool IsStatement => Page == Page.Statement;
    public bool IsDetect => Page == Page.Detect;
    public bool IsOptions => Page == Page.Options;
    public bool IsInstall => Page == Page.Install;
    public bool IsSettings => Page == Page.Settings;
    public bool IsDone => Page == Page.Done;
    public bool IsSupport => Page == Page.Support;
    public bool ShowBack => Page is Page.Statement or Page.Detect or Page.Options or Page.Support || (Page == Page.Install && !Installing);
    public bool ShowNext => !(Page == Page.Install);

    public string NextText => Page switch
    {
        Page.Welcome => _existing is null ? "Get started" : ReinstallChosen ? "Reinstall…" : !QuickUpdate ? "Update…" :
                        OfferedMode == InstallMode.Repair ? "Repair" : "Update",
        Page.Statement => "Continue",
        Page.Options => Reinstall ? "Reinstall" : _existing is null ? "Install" : "Update",
        Page.Done => "Next",
        Page.Support => "Finish",
        _ => "Next",
    };

    public string FooterHint => Page switch
    {
        Page.Welcome => _existing is null ? "Nothing is changed until you press Install." :
                        ReinstallChosen ? "Review your choices before installing. Unchecked categories stay in place." :
                        $"Nothing is changed until you press {(OfferedMode == InstallMode.Repair ? "Repair" : "Update")}. Your settings, saves and maps are kept.",
        Page.Statement => "Nothing to answer: press Continue to go on.",
        Page.Detect => "Your Quake files are only read, never changed.",
        Page.Options => "Free and open source. No telemetry: nothing is sent about you.",
        Page.Support => "Quake VR: UNLEASHED is free, and it stays free.",
        Page.Settings => "Set once, at the next start: what you change in the game later is kept.",
        _ => "",
    };

    public ICommand NextCommand { get; }
    public ICommand BackCommand { get; }
    public ICommand CancelCommand { get; }
    public ICommand RescanCommand { get; }
    public ICommand BrowseQuakeCommand { get; }
    public ICommand SelectQuakeCommand { get; }
    public ICommand BrowseInstallDirCommand { get; }
    public ICommand BrowsePackageCommand { get; }
    public ICommand BrowseTexturesCommand { get; }
    public ICommand LaunchVrCommand { get; }
    public ICommand LaunchFlatCommand { get; }
    public ICommand OpenFolderCommand { get; }
    public ICommand CopySteamOptionsCommand { get; }
    public ICommand UninstallCommand { get; }
    public ICommand OpenUrlCommand { get; }
    public ICommand OpenAdHomeCommand { get; }
    public ICommand OpenDwellHomeCommand { get; }
    public ICommand OpenQuothHomeCommand { get; }
    public ICommand OpenDlssLicenseCommand { get; }
    public ICommand OpenKofiCommand { get; }
    public ICommand OpenDiscordCommand { get; }
    public ICommand ShowCreditsCommand { get; }
    public ICommand RetryFeedCommand { get; }
    public ICommand PickPackageAndInstallCommand { get; }
    public ICommand ToggleReinstallCommand { get; }
    public ICommand ReinstallCommand { get; }
    public ICommand BrowseExistingCommand { get; }
    public ICommand ReliefsOnlyCommand { get; }

    public void GoTo(Page page)
    {
        if (page == Page.Welcome)
        {
            ShowReinstall = false;
            Reinstall = false; // back on the Update screen: its own button updates
            if (_reliefsOnlyRun)
            {
                _reliefsOnlyRun = false; // (a failed "Make reliefs only": the next run is whatever is pressed now)
                Raise(nameof(InstallTitle), nameof(DoneTitle), nameof(DoneSubtitle));
            }
        }
        Page = page;
        for (var i = 0; i < Steps.Count; ++i)
        {
            Steps[i].State = i < (int)page ? StepState.Done : i == (int)page ? StepState.Current : StepState.Upcoming;
        }
        Raise(nameof(ShowNext));
        // The buttons' enabled state follows the new page at once (the Detect page's Continue starts disabled).
        CommandManager.InvalidateRequerySuggested();
    }

    bool CanNext() => Page switch
    {
        // The Update screen: Update/Repair needs the package (local, or the release list read).
        Page.Welcome => (TargetPc || TargetQuest) && (_existing is null || ReinstallChosen || !QuickUpdate || PackageReady),
        Page.Statement => true,
        Page.Detect => !Detecting && SelectedQuake is { Playable: true },
        Page.Options => InstallDirError is null && SelectedQuake is not null && PackageReady,
        Page.Install => false,
        _ => true,
    };

    void Next()
    {
        switch (Page)
        {
            case Page.Welcome:
                if (ReinstallChosen)
                {
                    ReinstallCommand.Execute(null); // files to reset or remove ticked: the footer's button installs again
                }
                else if (_existing is not null && QuickUpdate)
                {
                    if (ReviewInstall(NextText, false)) _ = UpdateAsync(); // the Update screen's one button: straight to the update (or repair)
                }
                else
                {
                    GoTo(Page.Statement);
                }
                break;
            case Page.Statement:
                GoTo(Page.Detect);
                _ = EnsureDetectedAsync();
                break;
            case Page.Detect:
                GoTo(Page.Options);
                ValidateInstallDir();
                break;
            case Page.Options:
                if (ReviewInstall(NextText, true)) _ = InstallAsync();
                break;
            case Page.Settings:
                SaveSettings();
                GoTo(Page.Done);
                break;
            case Page.Done:
                GoTo(Page.Support);
                break;
            case Page.Support:
                Application.Current.Shutdown();
                break;
        }
    }

    // ---- Settings: the most common settings after installing (docs/vr-port/INSTALLER.md, "Settings page") ------------

    SettingsPageViewModel? _settingsPage;

    public SettingsPageViewModel? SettingsPage
    {
        get => _settingsPage;
        private set => Set(ref _settingsPage, value);
    }

    /// <summary>The settings page when the installed game has its manifest (quakevr\settings_page.json), else Done.</summary>
    void GoToSettingsOrDone()
    {
        try
        {
            SettingsPage = Core.Settings.SettingsSession.Open(InstallDir) is { } session ? new SettingsPageViewModel(session) : null;
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException or InvalidDataException or System.Text.Json.JsonException
                                      or KeyNotFoundException or InvalidOperationException)
        {
            AddLog(LogLevel.Warning, $"The settings page was skipped: {e.Message}");
            SettingsPage = null;
        }
        GoTo(SettingsPage is null ? Page.Done : Page.Settings);
    }

    /// <summary>The page's changes to quakevr\installer_settings.cfg (the game runs it once at its next start).</summary>
    void SaveSettings()
    {
        if (SettingsPage is null)
        {
            return;
        }
        try
        {
            var count = SettingsPage.ChangedCount;
            AddLog(LogLevel.Info, SettingsPage.Save() is { } path
                ? $"{count} setting{(count == 1 ? "" : "s")} saved for the next start ({path})."
                : "No setting changed on the settings page: nothing written.");
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException)
        {
            AddLog(LogLevel.Error, $"The settings could not be saved: {e.Message}");
        }
    }

    /// <summary>The harness: the settings page for a made-up install.</summary>
    internal void SimulateSettings(Core.Settings.SettingsSession session)
    {
        Installing = false;
        SettingsPage = new SettingsPageViewModel(session);
        GoTo(Page.Settings);
    }

    void Back()
    {
        if (Page > Page.Welcome)
        {
            // (An update from the Update screen goes back there.)
            GoTo(Page == Page.Install ? (_runMode == InstallMode.Install && !_reliefsOnlyRun ? Page.Options : Page.Welcome) : Page == Page.Support ? Page.Done : Page - 1);
        }
    }

    // ---- Statement: the author's statement on AI usage ------------------------------------------------------------
    // The answers are only in memory for this run of Setup: never saved, never sent.

    public string StatementTitle => AiStatement.Title;
    public string StatementSubtitle => AiStatement.Subtitle;
    public IReadOnlyList<string> StatementParagraphs => AiStatement.Paragraphs;
    public string StatementPledgeBefore => AiStatement.SplitEmphasis(AiStatement.Pledge).Before;
    public string StatementPledgeEmphasis => AiStatement.SplitEmphasis(AiStatement.Pledge).Emphasis;
    public string StatementPledgeAfter => AiStatement.SplitEmphasis(AiStatement.Pledge).After;
    public string StatementPledgePlain => AiStatement.Plain(AiStatement.Pledge);

    /// <summary>Whether the forward button is enabled now (tests and the screenshot harness).</summary>
    public bool CanGoNext => NextCommand.CanExecute(null);

    // ---- Welcome: an existing install ----------------------------------------------------------------------------

    // The Update screen: "Quake VR: UNLEASHED 0.9.0 is installed", Update to the newer package (or Repair with the same
    // or an older one) with the one primary button, Reinstall (two choices, a backup first), Remove.

    public bool CanRepair => OfferedMode == InstallMode.Repair && QuickUpdate && PackageReady;
    public bool CanUpdate => OfferedMode == InstallMode.Update && QuickUpdate && PackageReady;
    public ICommand MaintainCommand => new RelayCommand(() =>
    {
        ShowReinstall = false;
        Next();
    }, () => !Installing);
    public bool HasExisting => _existing is not null;
    /// <summary>The package's version: the local package's, else the release list's (null until it is known).</summary>
    string? TargetVersion => HasLocalPackage ? _packageVersion : FeedAvailable ? _feed?.Version : null;
    /// <summary>Update (a newer package, or another build) or Repair (the same or an older one); null while the package's
    /// version is not known.</summary>
    public InstallMode? OfferedMode => _existing is { } e && TargetVersion is { } v ? MaintenancePlanner.ModeFor(e.Version, v) : null;
    /// <summary>The install's Quake folder is still there: Update goes straight to the install (no wizard pages).</summary>
    public bool QuickUpdate => _existing is { } e && File.Exists(Path.Combine(e.QuakeDir, "id1", "pak0.pak"));

    public string ExistingTitle => _existing is { } e ? $"{ProductName} {ReleaseVersion.Parse(e.Version).Short} is installed" : "";

    public string ExistingText
    {
        get
        {
            if (_existing is not { } e)
            {
                return "";
            }
            var to = ReleaseVersion.Parse(TargetVersion).Short;
            return OfferedMode switch
            {
                InstallMode.Update when ReleaseVersion.Compare(e.Version, TargetVersion) == VersionOrder.Other =>
                    $"Another build of {to} is available ({TargetVersion}): Update replaces only the program files that differ.",
                InstallMode.Update => $"Update to {to}: only the program files that changed are replaced.",
                InstallMode.Repair when ReleaseVersion.Compare(e.Version, TargetVersion) == VersionOrder.Older =>
                    $"The package ({to}) is older than the install: Repair checks the files and restores what it can, without going back a version.",
                InstallMode.Repair => $"This is the latest version ({to}). Repair checks every program file and restores any that are missing or damaged.",
                _ when FeedUnavailable => "The latest version couldn't be found online right now. Try again later, or pick a package (QuakeVR.zip) to update from.",
                _ => "Looking for the latest version…",
            };
        }
    }

    public string ExistingDetail => _existing is not { } e ? "" :
        $"In {InstallDir}. Update and Repair keep your settings, saves and downloaded maps." +
        (QuickUpdate ? "" : $" Its Quake folder ({e.QuakeDir}) is no longer there: Update asks where Quake is.");

    /// <summary>The update could not find a release online: offer a local package and Try again.</summary>
    public bool ExistingNeedsPackage => HasExisting && FeedUnavailable;

    /// <summary>Other installs found (and entries that point nowhere), for the Update screen.</summary>
    public string? OtherInstallsText
    {
        get
        {
            var lines = _found.Found.Where(f => !PathUtil.SamePath(f.Dir, InstallDir)).Select(f => $"Also installed: {ReleaseVersion.Parse(f.Record.Version).Short} in {f.Dir}.")
                .Concat(_found.Notes).ToList();
            return lines.Count > 0 ? string.Join("\n", lines) : null;
        }
    }

    public bool HasOtherInstalls => OtherInstallsText is not null;

    /// <summary>"Reinstall" is open on the Update screen.</summary>
    public bool ShowReinstall { get => _showReinstall; private set { if (Set(ref _showReinstall, value)) { ClearChoices(); RaiseReinstallChoice(); } } }
    /// <summary>The wizard runs as "Reinstall" (the Update screen's secondary choice).</summary>
    public bool Reinstall
    {
        get => _reinstall;
        private set
        {
            if (Set(ref _reinstall, value))
            {
                Raise(nameof(NextText), nameof(InstallTitle));
            }
        }
    }

    public bool ResetSettings { get => _resetSettings; set { if (Set(ref _resetSettings, value)) { RaiseReinstallChoice(); } } }
    public bool RemoveSaves { get => _removeSaves; set { if (Set(ref _removeSaves, value)) { RaiseReinstallChoice(); } } }
    public bool RemovePersonal { get => _removePersonal; set { if (Set(ref _removePersonal, value)) { RaiseReinstallChoice(); } } }

    public bool ReinstallChosen => HasExisting && ShowReinstall;

    void RaiseReinstallChoice()
    {
        Raise(nameof(ReinstallChosen), nameof(NextText), nameof(FooterHint));
        CommandManager.InvalidateRequerySuggested();
    }

    public string BackupText => $"Whatever is reset or removed is moved first into a dated backup folder, {Path.Combine(InstallDir, UserData.BackupsFolder)}: " +
                                "nothing of yours is deleted. Relit maps and caches always stay.";

    void LoadExisting()
    {
        try
        {
            _existing = InstallRecord.Load(InstallDir);
        }
        catch (Exception e) when (e is IOException or InvalidDataException or System.Text.Json.JsonException)
        {
            _existing = null;
        }
        if (HasExisting) _previousInstall = InstallDir;
        _totals.Clear();
        _counts.Clear();
        if (HasExisting)
        {
            try
            {
                var files = UserData.Find(InstallDir, _existing);
                foreach (var k in Categories)
                {
                    var group = files.Where(f => f.Kind == k).ToList();
                    _counts[k] = group.Count;
                    _totals[k] = CountText(group.Count, group.Sum(f => new FileInfo(PathUtil.SafeCombine(InstallDir, f.Path)).Length));
                }
            }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException) { _totals.Clear(); _counts.Clear(); }
        }
        RaiseExisting();
    }

    void RaiseExisting()
    {
        Raise(nameof(CanUpdate), nameof(CanRepair), nameof(CanRecover), nameof(HasBackups), nameof(ReinstallMapsText), nameof(HasExisting), nameof(ShowAddAd), nameof(ShowAddDlss), nameof(ExistingTitle), nameof(ExistingText), nameof(ExistingDetail), nameof(OfferedMode), nameof(QuickUpdate),
            nameof(ExistingNeedsPackage), nameof(OtherInstallsText), nameof(HasOtherInstalls), nameof(ReinstallSettingsText), nameof(ReinstallSavesText),
            nameof(ReinstallPersonalText), nameof(ReinstallChosen), nameof(BackupText), nameof(NextText), nameof(FooterHint), nameof(InstallTitle));
        FindReliefTargets();
        RaiseQuoth();
        CommandManager.InvalidateRequerySuggested();
    }

    /// <summary>Use another install (one moved by hand, or a second one): a folder with install.json.</summary>
    void BrowseExisting()
    {
        var dialog = new Microsoft.Win32.OpenFolderDialog { Title = $"Where is {ProductName} installed?" };
        if (dialog.ShowDialog() != true)
        {
            return;
        }
        if (!File.Exists(Path.Combine(dialog.FolderName, InstallRecord.FileName)) && !Directory.Exists(Path.Combine(dialog.FolderName, UserData.BackupsFolder)))
        {
            MessageBox.Show($"No {ProductName} install was found in {dialog.FolderName} (no {InstallRecord.FileName} or backups folder).", ProductName,
                MessageBoxButton.OK, MessageBoxImage.Information);
            return;
        }
        InstallDir = PathUtil.TryNormalize(dialog.FolderName) ?? dialog.FolderName;
    }

    /// <summary>The Install page's title: what the run does.</summary>
    public string InstallTitle => _reliefsOnlyRun ? "Making the missing reliefs" : _runMode switch
    {
        InstallMode.Update => $"Updating {ProductName}{RunVersionText}",
        InstallMode.Repair => $"Repairing {ProductName}{RunVersionText}",
        _ => Reinstall ? $"Installing {ProductName}{RunVersionText} again" : $"Installing {ProductName}{RunVersionText}",
    };

    /// <summary>The version this run installs, in the Install page's title (so a package of another version than the
    /// installer's can't hide in the details: the 2026-11-27 report). Empty until it is known.</summary>
    string? _runVersion;
    string RunVersionText => string.IsNullOrWhiteSpace(_runVersion) ? "" : $" {ReleaseVersion.Parse(_runVersion).Short}";

    void SetRunVersion(string? version)
    {
        _runVersion = version;
        Raise(nameof(InstallTitle));
    }

    /// <summary>The details' line about a package beside the installer that is not this installer's version: used
    /// (newer, or older as the player chose offline) or not (the release downloaded instead).</summary>
    void LogBeside()
    {
        if (_options.Beside is not { } b)
        {
            return;
        }
        var action = _options.Package is null ? BesideAction.Download
            : string.Equals(_options.Package, b.Path, StringComparison.OrdinalIgnoreCase) ? BesideAction.Use : BesideAction.Skip;
        if (b.Note(action, _feed?.Version) is { } note)
        {
            AddLog(b.Order == BesideOrder.Newer ? LogLevel.Info : LogLevel.Warning, note);
        }
    }

    bool _besideAsked;

    /// <summary>No release online and the only package is an older (or unreadable) one beside the installer: asks once
    /// whether to install it anyway, naming both versions (BesidePackage.AskText).</summary>
    void AskBesideWhenOffline()
    {
        if (_besideAsked || HasLocalPackage || _feedState != FeedState.Unavailable || _options.Beside is not { } b || b.Decide(online: false) != BesideAction.Ask)
        {
            return;
        }
        _besideAsked = true;
        Application.Current?.Dispatcher.BeginInvoke(() =>
        {
            if (HasLocalPackage || _feedState != FeedState.Unavailable)
            {
                return;
            }
            var agreed = MessageBox.Show(Application.Current.MainWindow, b.AskText, ProductName, MessageBoxButton.YesNo, MessageBoxImage.Warning) == MessageBoxResult.Yes;
            if (b.Decide(online: false, agreed) == BesideAction.Use)
            {
                UsePackage(b.Path);
            }
        }, System.Windows.Threading.DispatcherPriority.ApplicationIdle);
    }

    /// <summary>The Update screen's Update (or Repair): the package (local, or downloaded and checked), then only the
    /// program files that differ; the HD textures only when the pack changed (a repair: or a texture is damaged); the
    /// relight only when its inputs changed; the shortcuts as chosen at install. The statement was answered at install.</summary>
    async Task UpdateAsync()
    {
        if (_existing is not { } existing)
        {
            return;
        }
        var quake = existing.QuakeDir;
        var dir = InstallDir;
        var expected = OfferedMode ?? InstallMode.Update;
        _runMode = expected;
        SetRunVersion(TargetVersion);
        GoTo(Page.Install);
        Log.Clear();
        LogBeside();
        InstallError = null;
        Progress = 0;
        Installing = true;
        _cts = new CancellationTokenSource();
        var ct = _cts.Token;
        using var http = Downloader.CreateClient();
        try
        {
            UiSounds.Play(Sfx.InstallStart);
            var hdTarget = _settings.Component(_feed, Components.HdTextures);
            StatusText = "Checking the installed files";
            var (hdAction, hdText) = await Task.Run(() => MaintenancePlanner.HdTextures(dir, existing, hdTarget?.File, verify: expected == InstallMode.Repair), ct);
            AddLog(LogLevel.Info, hdText);
            var getHd = hdAction is HdTexturesAction.Replace or HdTexturesAction.Restore && hdTarget is not null;
            var needDownload = _options.Package is null || (getHd && _options.Textures is null);
            var installStart = needDownload ? 50.0 : 0.0;
            var package = _options.Package
                          ?? await DownloadAsync(http, ProductName, f => f.Package, 0, getHd ? 15 : 50, ct)
                          ?? throw new InstallException("No Quake VR package to install: the release list names none.");
            var manifest = InspectPackage(package).Manifest ?? throw new InstallException($"{package} is not a {ProductName} package.");
            var mode = MaintenancePlanner.ModeFor(existing.Version, manifest.Version);
            _runMode = mode;
            SetRunVersion(manifest.Version);
            string? textures = null;
            if (getHd)
            {
                if (_options.Textures is { } local)
                {
                    textures = local;
                }
                else if (_options.Offline)
                {
                    AddLog(LogLevel.Warning, "HD textures: kept as they are (nothing is downloaded in offline mode).");
                }
                else
                {
                    try
                    {
                        textures = await DownloadFileAsync(http, "HD textures", hdTarget!.BuiltIn ? "HD textures" : $"HD textures {_feed?.Version}", hdTarget.File, 15, 50, ct);
                    }
                    catch (Exception e) when (e is InstallException or HttpRequestException)
                    {
                        AddLog(LogLevel.Warning, $"HD textures kept as they are: {e.Message.TrimEnd('.')}.");
                    }
                }
            }
            var owned = ExpansionDetector.Detect([quake, dir], [])
                .Where(e => e.Folder is "hipnotic" or "rogue" && e.State == ExpansionState.Ready).Select(e => e.Folder).ToList();
            var plan = new InstallPlan
            {
                Mode = mode,
                PackagePath = package,
                TargetDir = dir,
                QuakeDir = quake,
                QuakeStore = existing.QuakeStore,
                RelightOnFirstRun = existing.Choices.RelightOnFirstRun,
                HdTexturesZip = textures,
                HdTexturesSha256 = textures is not null && textures != _options.Textures ? hdTarget!.File.Sha256 : null,
                OwnedPacks = owned,
                SetupFiles = TargetPc ? OwnSetupFiles() : [], // (Quest only: the staging folder needs no Setup)
                Registry = TargetPc ? RegistryFor(_options) : null,
                Shortcuts = new ShortcutOptions
                {
                    Desktop = existing.Choices.DesktopShortcut,
                    StartMenu = existing.Choices.StartMenuShortcuts,
                    Flat = existing.Choices.FlatShortcut,
                    DesktopFlat = existing.Choices.DesktopFlatShortcut,
                    Log = existing.Choices.LogShortcut,
                    DesktopDir = _options.ShortcutsDir is { } sd ? Path.Combine(sd, "Desktop") : _probe.GetFolder(KnownFolder.Desktop),
                    StartMenuDir = _options.ShortcutsDir is { } sm ? Path.Combine(sm, "Programs") : _probe.GetFolder(KnownFolder.StartMenuPrograms),
                },
            };
            var progress = new Progress<InstallProgress>(p =>
            {
                Progress = installStart + (100 - installStart) * p.Fraction;
                StatusText = p.Status;
                if (p.Log is not null)
                {
                    AddLog(p.Level, p.Log);
                }
            });
            await InstallWithDataAsync(plan, progress, ct);
            if (TargetPc)
            {
                await EnsureVcRuntimeAsync(http, ct);
            }
            if (TargetPc)
            {
                await PrepareGameAsync(ct);
            }
            await AddArcaneDimensionsAsync(http, ct);
            await AddDwellAsync(http, ct);
            await AddQuothAsync(http, ct);
            await AddDlssAsync(http, ct);
            await MakeReliefsAsync(ct);
            await PrepareModPicturesAsync();
            LoadExisting();
            BuildDoneNotes();
            _questPending = TargetQuest; // the Quest after this run (QuestRunAsync), else on as before
            if (!TargetQuest)
            {
                GoToSettingsOrDone();
                UiSounds.Play(Sfx.InstallDone);
            }
        }
        catch (OperationCanceledException)
        {
            InstallError = "Cancelled. Nothing was changed.";
            AddLog(LogLevel.Warning, InstallError);
        }
        catch (Exception e) when (e is InstallException or IOException or UnauthorizedAccessException or InvalidDataException or HttpRequestException)
        {
            InstallError = e.Message;
            AddLog(LogLevel.Error, e.Message);
            UiSounds.Play(Sfx.Error);
        }
        finally
        {
            Installing = false;
            Raise(nameof(ShowNext));
            CommandManager.InvalidateRequerySuggested();
        }
        if (_questPending)
        {
            _questPending = false;
            await QuestRunAsync();
        }
    }

    /// <summary>The Apps &amp; Features entry's registry: a made-up root (--registry-file), the real HKCU for a real install,
    /// none for test installs (--shortcuts-dir) and the screenshot harness.</summary>
    public static IRegistryWriter? RegistryFor(StartupOptions o) =>
        o.RegistryFile is { } f ? new JsonFileRegistry(f) : o.Screenshots is null && o.ShortcutsDir is null && o.Sandbox is null ? new WindowsRegistryWriter() : null;

    /// <summary>This Setup's own files, for its copy in the install (SetupCopy).</summary>
    // IL3000 (the single-file publish's analyser): an empty Location is exactly the test here, "am I a single file?".
#pragma warning disable IL3000
    public static IReadOnlyList<(string Source, string Relative)> OwnSetupFiles() =>
        Environment.ProcessPath is { } exe ? SetupCopy.FilesOf(exe, string.IsNullOrEmpty(typeof(MainViewModel).Assembly.Location)) : [];
#pragma warning restore IL3000

    /// <summary>Started as Apps &amp; Features' Uninstall (--uninstall): the Remove dialogs at once; the window closes
    /// when the install is gone (cancelled: it stays, for an update).</summary>
    public async Task RemoveFromCommandLineAsync()
    {
        await UninstallAsync();
        if (_existing is null)
        {
            Application.Current.Shutdown();
        }
    }

    async Task UninstallAsync()
    {
        if (_existing is null)
        {
            return;
        }
        // This Setup is the install's own copy: the uninstall restarts from a copy in %TEMP%, so this one can be removed.
        if (!_options.FromTemp && Environment.ProcessPath is { } self && PathUtil.IsInside(self, InstallDir))
        {
            SetupRelaunch.Start(_options.UninstallArguments(InstallDir));
            Application.Current.Shutdown();
            return;
        }
        if (MessageBox.Show($"Remove Quake VR: UNLEASHED from {InstallDir}?\n\nYour settings, saves, screenshots and relit maps are kept, and your Quake folder is not touched.",
                "Remove Quake VR: UNLEASHED", MessageBoxButton.OKCancel, MessageBoxImage.Question) != MessageBoxResult.OK)
        {
            return;
        }
        var textures = _existing.Files.Any(f => f.Component == Components.HdTextures) &&
                       MessageBox.Show("Also remove the HD textures (about 0.6 GB)?", "Remove Quake VR: UNLEASHED", MessageBoxButton.YesNo, MessageBoxImage.Question) == MessageBoxResult.Yes;
        try
        {
            var dir = InstallDir;
            var registry = RegistryFor(_options);
            var result = await Task.Run(() => Uninstaller.Uninstall(dir, new UninstallOptions { RemoveHdTextures = textures, Registry = registry }));
            var left = result.PlayerFilesLeft.Count > 0 ? $"\n\n{result.PlayerFilesLeft.Count} of your own files are still in {dir} (settings, saves...): delete the folder yourself if you no longer want them." : "";
            MessageBox.Show($"Quake VR: UNLEASHED was removed: {result.FilesRemoved} files and {result.ShortcutsRemoved} shortcuts.{left}", "Remove Quake VR: UNLEASHED",
                MessageBoxButton.OK, MessageBoxImage.Information);
        }
        catch (Exception e) when (e is InstallException or IOException or UnauthorizedAccessException or InvalidDataException)
        {
            MessageBox.Show(e.Message, "Remove Quake VR: UNLEASHED", MessageBoxButton.OK, MessageBoxImage.Error);
        }
        LoadExisting();
    }

    // ---- Detect -------------------------------------------------------------------------------------------------

    public bool Detecting
    {
        get => _detecting;
        private set => Set(ref _detecting, value);
    }

    public ObservableCollection<QuakeChoice> Quakes { get; } = [];
    public ObservableCollection<CheckItem> QuakeChecks { get; } = [];
    public ObservableCollection<ExpansionRow> Expansions { get; } = [];
    public ObservableCollection<CheckItem> SystemChecks { get; } = [];
    public bool NoQuake => _detected && Quakes.Count == 0;
    public bool HasQuake => SelectedQuake is not null;

    public QuakeChoice? SelectedQuake
    {
        get => _selectedQuake;
        set
        {
            if (_selectedQuake is not null)
            {
                _selectedQuake.IsSelected = false;
            }
            if (Set(ref _selectedQuake, value))
            {
                if (value is not null)
                {
                    value.IsSelected = true;
                    QuakeChosen?.Invoke(value.Install);
                }
                Raise(nameof(HasQuake));
                _details = RefreshQuakeDetailsAsync();
                ValidateInstallDir();
            }
        }
    }

    Task? _detection;

    /// <summary>A Quake was picked (by the detection or by hand): the skin reads its textures and sounds.</summary>
    public event Action<QuakeInstall>? QuakeChosen;

    /// <summary>The detection, started once (at start, quietly) and shared by whoever needs it.</summary>
    public Task EnsureDetectedAsync() => _detected ? Task.CompletedTask : _detection is { IsCompleted: false } d ? d : _detection = DetectAsync();

    public async Task DetectAsync()
    {
        Detecting = true;
        Quakes.Clear();
        QuakeChecks.Clear();
        Expansions.Clear();
        SystemChecks.Clear();
        try
        {
            var probe = _probe;
            _report = await Task.Run(() => DetectionReport.Run(probe));
            foreach (var q in _report.Quakes)
            {
                Quakes.Add(new QuakeChoice(q));
            }
            BuildSystemChecks(_report);
            var preferred = _report.DefaultQuake;
            if (_existing is not null)
            {
                preferred = _report.Quakes.FirstOrDefault(q => q.BaseDir is { } b && PathUtil.SamePath(b, _existing.QuakeDir)) ?? preferred;
            }
            SelectedQuake = Quakes.FirstOrDefault(q => q.Install == preferred);
            await _details;
        }
        finally
        {
            _detected = true;
            Detecting = false;
            FindReliefTargets();
            Raise(nameof(NoQuake));
            CommandManager.InvalidateRequerySuggested();
        }
    }

    void BrowseQuake()
    {
        var dialog = new Microsoft.Win32.OpenFolderDialog { Title = "Pick your Quake folder (the one with id1)" };
        if (dialog.ShowDialog() != true)
        {
            return;
        }
        var q = QuakeDetector.DescribeManual(dialog.FolderName);
        if (!q.Playable)
        {
            MessageBox.Show($"No full Quake in {q.InstallDir}: {q.Summary}.\n\nPick the folder that contains id1 (with PAK0.PAK and PAK1.PAK), or a 2021 rerelease folder.",
                ProductName, MessageBoxButton.OK, MessageBoxImage.Warning);
            return;
        }
        var choice = new QuakeChoice(q);
        Quakes.Add(choice);
        SelectedQuake = choice;
        Raise(nameof(NoQuake));
    }

    /// <summary>The selected Quake's music, notes and expansions. A newer call (another Quake picked meanwhile) wins.</summary>
    async Task RefreshQuakeDetailsAsync()
    {
        var version = ++_detailsVersion;
        QuakeChecks.Clear();
        Expansions.Clear();
        if (_report is null || SelectedQuake is not { } choice)
        {
            return;
        }
        var q = choice.Install;
        QuakeChecks.Add(q.MusicDir is not null
            ? new CheckItem(CheckStatus.Ok, "Music", $"Read in place from {q.MusicDir}")
            : new CheckItem(CheckStatus.Info, "Music", "No soundtrack found: the game plays without music.",
                "The 2021 rerelease's soundtrack is used when it is installed (it is free with the original on Steam and GOG)."));
        if (q.Original.Playable && !q.Original.KnownVersion)
        {
            QuakeChecks.Add(new CheckItem(CheckStatus.Info, "Game data", q.Original.Detail));
        }
        if (q.ExistingQuakeVr is not null)
        {
            QuakeChecks.Add(new CheckItem(CheckStatus.Info, "Older Quake VR", $"A Quake VR zip install is in {q.ExistingQuakeVr}.",
                "It keeps working; this install is separate and leaves it (and its saves) alone."));
        }
        var report = _report;
        var dir = InstallDir;
        var list = await Task.Run(() => report.Expansions(q, dir));
        if (version != _detailsVersion)
        {
            return;
        }
        foreach (var e in list)
        {
            Expansions.Add(new ExpansionRow(e));
        }
        Raise(nameof(TexturesText));
        // Arcane Dimensions already there: a copy of 1.80 patch 1 in the owned roots is used where it is.
        var found = q.BaseDir is { } qb ? await Task.Run(() => ArcaneDimensions.FindExisting(ArcaneDimensions.SearchRoots(report.StoreRoots, qb))) : null;
        if (version != _detailsVersion)
        {
            return;
        }
        AdFound = found;
        var dwell = q.BaseDir is { } dq ? await Task.Run(() => Dwell.FindExisting(Dwell.SearchRoots(report.StoreRoots, dq))) : null;
        if (version != _detailsVersion)
        {
            return;
        }
        DwellFound = dwell;
        var quoth = q.BaseDir is { } qq ? await Task.Run(() => Quoth.FindExisting(Quoth.SearchRoots(report.StoreRoots, qq))) : null;
        if (version != _detailsVersion)
        {
            return;
        }
        QuothFound = quoth;
    }

    void BuildSystemChecks(DetectionReport r)
    {
        var vr = r.Vr;
        SystemChecks.Add(vr.Active switch
        {
            null => new CheckItem(CheckStatus.Warning, "OpenXR runtime", "No OpenXR runtime is active.",
                "Install and start SteamVR, Virtual Desktop or Meta Quest Link: Quake VR works with any OpenXR runtime. Flat-screen play works without one."),
            { ManifestExists: false } a => new CheckItem(CheckStatus.Warning, "OpenXR runtime", $"The active runtime ({a.Name}) points to a missing file.",
                "Reinstall or restart your VR software so it registers itself again."),
            var a => new CheckItem(CheckStatus.Ok, "OpenXR runtime", $"{a.Name} is active."),
        });
        if (vr.VirtualDesktopInstalled)
        {
            SystemChecks.Add(vr.SuggestVdxr
                ? new CheckItem(CheckStatus.Info, "Virtual Desktop", "Installed. Quake VR plays best through its own OpenXR runtime (VDXR), as the author plays it.",
                    "The game picks VDXR by itself while the Streamer is running (or SteamVR, when that's the OpenXR runtime chosen in the Streamer; VR Settings > OpenXR Runtime: Auto). Keep the Streamer's \"Emulate Index controllers\" off.")
                : new CheckItem(CheckStatus.Ok, "Virtual Desktop", "Installed, and its runtime (VDXR) is active: the developer's setup.",
                    "Keep the Streamer's \"Emulate Index controllers\" off."));
        }
        else
        {
            SystemChecks.Add(new CheckItem(CheckStatus.Absent, "Virtual Desktop", "Not installed (optional)."));
        }
        SystemChecks.Add(vr.SteamVrInstalled
            ? new CheckItem(CheckStatus.Ok, "SteamVR", "Installed.")
            : new CheckItem(CheckStatus.Absent, "SteamVR", "Not installed (optional)."));
        SystemChecks.Add(r.VcRuntime.Ok
            ? new CheckItem(CheckStatus.Ok, "Visual C++ runtime", $"{r.VcRuntime.Installed} installed.")
            : new CheckItem(CheckStatus.Warning, "Visual C++ runtime", r.VcRuntime.Describe(),
                "Setup installs Microsoft's Visual C++ Redistributable (x64) with Quake VR: Windows asks for permission once.")
            {
                ActionText = "Get it from Microsoft",
                Action = new RelayCommand(() => OpenUrl(VcRuntimeInfo.DownloadUrl)),
            });
    }

    // ---- Options ------------------------------------------------------------------------------------------------

    public string InstallDir
    {
        get => _installDir;
        set
        {
            if (Set(ref _installDir, value))
            {
                ClearChoices();
                ValidateInstallDir();
                LoadExisting();
            }
        }
    }

    public string? InstallDirError
    {
        get => _installDirError;
        private set
        {
            if (Set(ref _installDirError, value))
            {
                Raise(nameof(HasInstallDirError));
            }
        }
    }

    public bool HasInstallDirError => InstallDirError is not null;

    public string DiskText
    {
        get
        {
            var need = (_coreSize ?? 200L << 20) + (HdTextures ? 650L << 20 : 0) + (Relight ? 220L << 20 : 0) + (PrepareHulls ? 150L << 20 : 0) +
                       (InstallAd ? ArcaneDimensions.InstalledSize + (320L << 20) : 0) +
                       (InstallDwell ? Dwell.InstalledSize + (385L << 20) : 0) +
                       (InstallQuoth ? Quoth.InstalledSize + (53L << 20) : 0) +
                       (InstallDlss ? 2 * NvidiaDlss.Size : 0);
            try
            {
                var root = Path.GetPathRoot(Path.GetFullPath(InstallDir));
                var drive = root is null ? null : new DriveInfo(root);
                return drive is { IsReady: true }
                    ? $"Needs about {PathUtil.FormatSize(need)}; {PathUtil.FormatSize(drive.AvailableFreeSpace)} free on {drive.Name.TrimEnd('\\')}."
                    : $"Needs about {PathUtil.FormatSize(need)}.";
            }
            catch (Exception e) when (e is ArgumentException or IOException or NotSupportedException)
            {
                return $"Needs about {PathUtil.FormatSize(need)}.";
            }
        }
    }

    internal void ValidateInstallDir()
    {
        var quake = SelectedQuake?.Install.BaseDir;
        InstallDirError = quake is null ? null : InstallEngine.ValidateTarget(InstallDir, quake, _probe);
        Raise(nameof(DiskText));
    }

    void BrowseInstallDir()
    {
        var dialog = new Microsoft.Win32.OpenFolderDialog { Title = "Where should Quake VR go?" };
        if (dialog.ShowDialog() == true)
        {
            var picked = dialog.FolderName;
            // An empty folder is used as is; otherwise a QuakeVR folder inside it.
            InstallDir = Directory.Exists(picked) && Directory.EnumerateFileSystemEntries(picked).Any() &&
                         !File.Exists(Path.Combine(picked, InstallRecord.FileName)) ? Path.Combine(picked, "QuakeVR") : picked;
        }
    }

    public bool HdTextures { get => _hdTextures; set { if (Set(ref _hdTextures, value)) { Raise(nameof(DiskText)); } } }
    public bool Relight { get => _relight; set { if (Set(ref _relight, value)) { Raise(nameof(DiskText)); } } }
    /// <summary>Ticked (the default): the preparation run also makes the collision of Quake's and the mission packs'
    /// maps (GamePreparation, -preparehulls: about a minute, ~150 MB in the game's cache), so their first visits load
    /// faster, on the PC and on the Quest (the Quest step copies them).</summary>
    public bool PrepareHulls { get => _prepareHulls; set { if (Set(ref _prepareHulls, value)) { Raise(nameof(DiskText)); } } }

    // ---- Arcane Dimensions (experimental, off by default: ARCANE_DIMENSIONS.md section 10) ----

    /// <summary>Ticked: AD's zip is downloaded after the install and unpacked into the install's ad folder (a copy found
    /// in the owned roots that is 1.80 patch 1 is used instead: the box is then off and disabled).</summary>
    public bool InstallAd { get => _arcaneDimensions && !AdFoundUsable; set { if (Set(ref _arcaneDimensions, value)) { Raise(nameof(DiskText)); RaiseQuoth(); } } }

    /// <summary>The copy of AD the game would use from the owned Quake roots (null: none).</summary>
    public ModCopy? AdFound
    {
        get => _adFound;
        private set
        {
            if (Set(ref _adFound, value))
            {
                Raise(nameof(AdFoundUsable));
                Raise(nameof(AdCanTick));
                Raise(nameof(InstallAd));
                Raise(nameof(AdFoundText));
                Raise(nameof(AdText));
                Raise(nameof(AdSizeText));
                Raise(nameof(DiskText));
                Raise(nameof(ShowAddAd));
                RaiseQuoth();
            }
        }
    }

    public bool AdFoundUsable => _adFound is { Usable: true };
    public bool AdCanTick => !AdFoundUsable;
    public string AdFoundText => _adFound is { } f ? ArcaneDimensions.Describe(f) : "";
    public bool HasAdFoundText => _adFound is not null;

    public string AdSizeText =>
        AdFoundUsable ? "already installed" :
        _settings.Component(_feed, Components.ArcaneDimensions) is { } c
            ? $"{PathUtil.FormatSize(c.File.Size)} download, about {PathUtil.FormatSize(ArcaneDimensions.InstalledSize)} on disk"
            : "download unavailable";

    /// <summary>The row's text: a copy found in the owned roots (what happens with it), else what the box does.</summary>
    public string AdText => _adFound is { } f ? ArcaneDimensions.Describe(f) :
        "Experimental, may have bugs: the 1.80 patch 1 release, downloaded from its authors' hosts and installed as released. " +
        "Its campaign is in Official Campaigns; its monsters and items also appear in custom maps.";

    /// <summary>The Update screen's box: an install without AD in its folder, and no copy of 1.80 patch 1 found.</summary>
    // ---- Dwell (recommended, on by default: Dwell.OnByDefault; DWELL.md section 7) ----

    /// <summary>Ticked: Dwell's zip is downloaded after the install and unpacked into the install's dwell folder (a v2.2
    /// copy found in the owned roots is used instead: the box is then off and disabled).</summary>
    public bool InstallDwell { get => _dwell && !DwellFoundUsable; set { if (Set(ref _dwell, value)) { Raise(nameof(DiskText), nameof(ReliefsPossible), nameof(MakeReliefs)); } } }

    /// <summary>The copy of Dwell the game would use from the owned Quake roots (null: none).</summary>
    public ModCopy? DwellFound
    {
        get => _dwellFound;
        private set
        {
            if (Set(ref _dwellFound, value))
            {
                Raise(nameof(DwellFoundUsable));
                Raise(nameof(DwellCanTick));
                Raise(nameof(InstallDwell));
                Raise(nameof(DwellFoundText));
                Raise(nameof(DwellText));
                Raise(nameof(DwellSizeText));
                Raise(nameof(DiskText));
                Raise(nameof(ShowAddDwell));
                Raise(nameof(ReliefsPossible), nameof(MakeReliefs));
            }
        }
    }

    public bool DwellFoundUsable => _dwellFound is { Usable: true };
    public bool DwellCanTick => !DwellFoundUsable;
    public string DwellFoundText => _dwellFound is { } f ? Dwell.Describe(f) : "";

    /// <summary>The size first: the download and what it takes on disk.</summary>
    public string DwellSizeText =>
        DwellFoundUsable ? "already installed" :
        _settings.Component(_feed, Components.Dwell) is { } c
            ? $"{PathUtil.FormatSize(c.File.Size)} download, about {PathUtil.FormatSize(Dwell.InstalledSize)} on disk"
            : "download unavailable";

    public string DwellText => _dwellFound is { } f ? Dwell.Describe(f) :
        "Two episodes and 24 maps, the soundtrack included, downloaded from its authors' host and installed as released.";

    /// <summary>The Update screen's box: an install without Dwell in its folder, and no v2.2 copy found.</summary>
    public bool ShowAddDwell => _existing is { } e && !e.Files.Any(f => f.Component == Components.Dwell) && !DwellFoundUsable;

    public bool ShowAddAd => _existing is { } e && !e.Files.Any(f => f.Component == Components.ArcaneDimensions) && !AdFoundUsable;

    // ---- Quoth (experimental, needs Arcane Dimensions: Quoth.OnByDefault while AD is chosen; QUOTH.md) ----

    /// <summary>Arcane Dimensions where the game will find it: ticked, already in the install, or a usable copy found.</summary>
    public bool AdChosen => InstallAd || AdFoundUsable || (_existing is { } e && e.Files.Any(f => f.Component == Components.ArcaneDimensions));

    /// <summary>Ticked: Quoth's zip is downloaded after Arcane Dimensions and unpacked into the install's quoth folder.
    /// Off and greyed without AD (<see cref="Quoth.NeedsAdText"/>) or with a 2.2 copy found (used where it is).</summary>
    public bool InstallQuoth { get => _quoth && QuothCanTick; set { if (Set(ref _quoth, value)) { Raise(nameof(DiskText), nameof(ReliefsPossible), nameof(MakeReliefs)); } } }

    /// <summary>The copy of Quoth the game would use from the owned Quake roots (null: none).</summary>
    public ModCopy? QuothFound
    {
        get => _quothFound;
        private set
        {
            if (Set(ref _quothFound, value))
            {
                RaiseQuoth();
            }
        }
    }

    void RaiseQuoth() => Raise(nameof(AdChosen), nameof(QuothFoundUsable), nameof(QuothCanTick), nameof(InstallQuoth), nameof(QuothText),
        nameof(QuothSizeText), nameof(ShowAddQuoth), nameof(DiskText), nameof(ReliefsPossible), nameof(MakeReliefs));

    public bool QuothFoundUsable => _quothFound is { Usable: true };
    public bool QuothCanTick => !QuothFoundUsable && AdChosen;

    public string QuothSizeText =>
        QuothFoundUsable ? "already installed" :
        _settings.Component(_feed, Components.Quoth) is { } c
            ? $"{PathUtil.FormatSize(c.File.Size)} download, about {PathUtil.FormatSize(Quoth.InstalledSize)} on disk"
            : "download unavailable";

    /// <summary>The row's text: why it is greyed (no AD), a copy found, else what the box does.</summary>
    public string QuothText => !AdChosen && !QuothFoundUsable ? Quoth.NeedsAdText : _quothFound is { } f ? Quoth.Describe(f) :
        "Experimental: Quoth 2.2, downloaded from Quaddicted and installed as released. Its own maps are a campaign in Official Campaigns; " +
        "its monsters and items also appear in custom maps made for it. Quake VR plays them by Arcane Dimensions' rules.";

    /// <summary>The Update screen's box: an install without Quoth in its folder, no 2.2 copy found.</summary>
    public bool ShowAddQuoth => _existing is { } e && !e.Files.Any(f => f.Component == Components.Quoth) && !QuothFoundUsable;

    // ---- NVIDIA DLSS (optional, off by default: NVIDIA's nvngx_dlss.dll from NVIDIA's GitHub; Core/Packaging/NvidiaDlss.cs) ----

    /// <summary>Ticked (which accepts NVIDIA's licence terms, shown beside the box): after the install, nvngx_dlss.dll is
    /// downloaded from NVIDIA, checked (size, SHA-256, NVIDIA's signature) and put beside the exe. PC installs only.</summary>
    public bool InstallDlss { get => _dlss && TargetPc; set { if (Set(ref _dlss, value)) { Raise(nameof(DiskText)); } } }

    public string DlssSizeText => $"{PathUtil.FormatSize(NvidiaDlss.Size)} download from NVIDIA";

    public string DlssText => NvidiaDlss.LicenseText;

    /// <summary>The Update screen's box: a PC install without Setup's DLSS DLL.</summary>
    public bool ShowAddDlss => TargetPc && _existing is { } e && !e.Files.Any(f => f.Component == Components.NvidiaDlss);

    // ---- Reliefs for Dwell and Quoth (on wherever either will be there; Core/Reliefs/ReliefMaker.cs, DWELL.md 9.9) ----

    /// <summary>Dwell or Quoth will be where the game finds it: ticked, found, or already in the install.</summary>
    public bool ReliefsPossible => InstallDwell || DwellFoundUsable || InstallQuoth || (QuothFoundUsable && AdChosen) ||
                                   (_existing is { } e && e.Files.Any(f => f.Component is Components.Dwell or Components.Quoth));

    /// <summary>Ticked: after Dwell and Quoth, their textures' reliefs are made on this PC (a few minutes on a graphics
    /// card, longer on the processor), only the missing ones. Off and greyed when neither is there.</summary>
    public bool MakeReliefs { get => _reliefs && ReliefsPossible; set => Set(ref _reliefs, value); }

    public string ReliefsText =>
        "AD's surface relief (the depth in bricks, panels and rock) for Dwell's and Quoth's textures, made on this PC from your copies " +
        "by the same CC0 models: a few minutes on a graphics card. Kept in the install's reliefs folder; Setup makes only the missing ones.";
    public bool DesktopShortcut { get => _desktopShortcut; set => Set(ref _desktopShortcut, value); }
    public bool DesktopFlatShortcut { get => _desktopFlatShortcut; set => Set(ref _desktopFlatShortcut, value); }
    public bool StartMenuShortcuts { get => _startMenuShortcuts; set => Set(ref _startMenuShortcuts, value); }
    public bool FlatShortcut { get => _flatShortcut; set => Set(ref _flatShortcut, value); }
    public bool LogShortcut { get => _logShortcut; set => Set(ref _logShortcut, value); }

    public string CoreSizeText => _coreSize is { } s ? PathUtil.FormatSize(s) : "about 200 MB";

    public string TexturesText
    {
        get
        {
            var owned = Expansions.Where(e => e.Status == CheckStatus.Ok && e.Title is "Scourge of Armagon" or "Dissolution of Eternity").Select(e => e.Title).ToList();
            var forWhat = owned.Count == 0 ? "Quake" : "Quake, " + string.Join(" and ", owned);
            return $"The Quake Revitalization Project's high-resolution textures for {forWhat} (only the packs you own).";
        }
    }

    public string TexturesSizeText =>
        _options.Textures is { } t && File.Exists(t) ? PathUtil.FormatSize(new FileInfo(t).Length) :
        TexturesDownloadUnavailable ? "download unavailable" :
        _settings.Component(_feed, Components.HdTextures) is { } c ? $"{PathUtil.FormatSize(c.File.Size)} download" :
        "about 0.6 GB download";

    /// <summary>The HD textures would be downloaded, and there is nothing to download them from (offline mode, or no
    /// release list and no built-in pack): they are skipped unless the player picks the texture pack's zip. Without a
    /// release list the installer's built-in pack is downloaded (<see cref="BuiltInComponents"/>).</summary>
    public bool TexturesDownloadUnavailable => _options.Textures is null &&
        (_options.Offline || (_feedState == FeedState.Unavailable && _settings.Component(_feed, Components.HdTextures) is null));

    public string TexturesUnavailableText => _options.Offline
        ? "Nothing is downloaded in offline mode: they are skipped (run Setup again later), or"
        : "Their download isn't available right now: they are skipped (run Setup again later), or";

    // ---- Where the package comes from: a local one, or the online release ----

    string? _packageVersion;
    string? _packageError;
    string? _feedError;
    FeedState _feedState;

    public bool HasLocalPackage => _options.Package is not null;
    public bool FeedChecking => !HasLocalPackage && _feedState is FeedState.Checking or FeedState.Unknown;
    public bool FeedAvailable => !HasLocalPackage && _feedState == FeedState.Available;
    public bool FeedUnavailable => !HasLocalPackage && _feedState == FeedState.Unavailable;
    /// <summary>Something to install: a local package, or a release online.</summary>
    public bool PackageReady => HasLocalPackage || FeedAvailable;
    public string? PackageError { get => _packageError; private set { if (Set(ref _packageError, value)) { Raise(nameof(HasPackageError)); } } }
    public bool HasPackageError => PackageError is not null;
    public string? FeedErrorDetail => _feedError is null ? null : $"Details: {_feedError}";

    public string PackageSourceTitle =>
        HasLocalPackage ? $"Installing {(_packageVersion is { } lv ? ReleaseVersion.Parse(lv).Short + " " : "")}from a local package" :
        FeedAvailable ? $"Downloading {(_feed is { } f ? ReleaseVersion.Parse(f.Version).Short : "the latest release")}" :
        FeedUnavailable ? "The online download isn't available right now" :
        "Looking for the latest release online…";

    /// <summary>The local package's version against the installer's, when they differ (said where it is chosen).</summary>
    string LocalVersionNote => LocalPackages.Judge(InstallerBuild.Version, _packageVersion) is var order && order == BesideOrder.Same ? ""
        : $" · {(order == BesideOrder.Newer ? "newer than" : order == BesideOrder.Older ? "older than" : "not")} this installer's {ReleaseVersion.Parse(InstallerBuild.Version).Short}";

    /// <summary>An older package beside the installer that the download replaces.</summary>
    string BesideSkippedNote => _options.Beside is { UsedAtOnce: false } b
        ? $" {b.Name} beside the installer{(b.Order == BesideOrder.Older ? $" is {b.VersionShort}, older than this installer: it" : " has no readable version: it")} is not used."
        : "";

    public string PackageSourceText =>
        _options.Package is { } p ? $"{Path.GetFileName(p.TrimEnd('\\', '/'))}{(_packageVersion is { } v ? $" · version {v}" : "")}{LocalVersionNote}{(_coreSize is { } cs ? $" · {PathUtil.FormatSize(cs)}" : "")} · no internet needed. {p}" :
        FeedAvailable && _feed is { } feed ? $"{ProductName} {feed.Version}{(feed.Package is { } fp ? $", {PathUtil.FormatSize(fp.Size)}" : "")}, from GitHub, checked against its published SHA-256.{BesideSkippedNote}" :
        FeedUnavailable ? "No release could be found online: none may be published yet, or this PC is offline. If you have a " +
                          $"{ProductName} package (QuakeVR.zip, or its unzipped folder with manifest.json), pick it and the installer uses it without any internet." :
        "One moment…";

    /// <summary>Asks the release hosts for latest.json (in the background at start; again with Try again).</summary>
    public async Task CheckFeedAsync()
    {
        if (HasLocalPackage)
        {
            return;
        }
        SetFeedState(FeedState.Checking, null);
        if (_options.Offline)
        {
            SetFeedState(FeedState.Unavailable, "the network was not asked (offline mode)");
            return;
        }
        try
        {
            using var http = Downloader.CreateClient();
            using var cts = new CancellationTokenSource(TimeSpan.FromSeconds(25));
            _feed = await ReleaseFeed.FetchAsync(http, _settings.FeedUrls.Select(u => new Uri(u)), cts.Token);
            SetFeedState(_feed.Package is null ? FeedState.Unavailable : FeedState.Available, _feed.Package is null ? "the release list names no package" : null);
        }
        catch (Exception e) when (e is InstallException or HttpRequestException or OperationCanceledException or UriFormatException)
        {
            _feed = null;
            SetFeedState(FeedState.Unavailable, e.Message);
        }
    }

    void SetFeedState(FeedState state, string? error)
    {
        _feedState = state;
        _feedError = error;
        Raise(nameof(FeedChecking), nameof(FeedAvailable), nameof(FeedUnavailable), nameof(PackageReady), nameof(PackageSourceTitle),
            nameof(PackageSourceText), nameof(FeedErrorDetail), nameof(TexturesSizeText), nameof(TexturesDownloadUnavailable), nameof(CanPickPackageAfterError));
        RaiseExisting();
        AskBesideWhenOffline();
    }

    /// <summary>A package's manifest, or why it is not a package.</summary>
    public static (PackageManifest? Manifest, string? Error) InspectPackage(string path) => LocalPackages.Inspect(path, ProductName);

    void RefreshPackageInfo()
    {
        _coreSize = null;
        _packageVersion = null;
        if (_options.Package is { } p && InspectPackage(p).Manifest is { } m)
        {
            _coreSize = m.TotalSize;
            _packageVersion = m.Version;
        }
        Raise(nameof(CoreSizeText), nameof(PackageSourceText), nameof(PackageSourceTitle), nameof(TexturesSizeText), nameof(DiskText),
            nameof(HasLocalPackage), nameof(FeedChecking), nameof(FeedAvailable), nameof(FeedUnavailable), nameof(PackageReady),
            nameof(CanPickPackageAfterError));
        RaiseExisting();
    }

    /// <summary>Picks a package (a zip, or a folder's manifest.json). True when one was accepted.</summary>
    bool BrowsePackage()
    {
        var dialog = new Microsoft.Win32.OpenFileDialog
        {
            Title = $"Pick a {ProductName} package",
            Filter = $"{ProductName} package (*.zip; manifest.json)|*.zip;manifest.json|All files|*.*",
        };
        if (dialog.ShowDialog() != true)
        {
            return false;
        }
        var path = Path.GetFileName(dialog.FileName).Equals(PackageManifest.FileName, StringComparison.OrdinalIgnoreCase)
            ? Path.GetDirectoryName(dialog.FileName)!
            : dialog.FileName;
        return UsePackage(path);
    }

    /// <summary>Uses a local package from now on (no download); false (and PackageError) when it is not one.</summary>
    internal bool UsePackage(string path)
    {
        var (manifest, error) = InspectPackage(path);
        PackageError = error;
        if (manifest is null)
        {
            UiSounds.Play(Sfx.Error);
            return false;
        }
        _options.Package = path;
        RefreshPackageInfo();
        return true;
    }

    void BrowseTextures()
    {
        var dialog = new Microsoft.Win32.OpenFileDialog { Title = "Pick the HD texture pack", Filter = "Texture pack (*.zip)|*.zip" };
        if (dialog.ShowDialog() == true)
        {
            _options.Textures = dialog.FileName;
            Raise(nameof(TexturesSizeText));
        }
    }

    // ---- Install ------------------------------------------------------------------------------------------------

    public ObservableCollection<LogLine> Log { get; } = [];

    public double Progress
    {
        get => _progress;
        private set
        {
            if (Set(ref _progress, value))
            {
                Raise(nameof(ProgressText));
            }
        }
    }

    public string ProgressText => $"{Progress:0}%";

    public string StatusText
    {
        get => _statusText;
        private set => Set(ref _statusText, value);
    }

    public bool Installing
    {
        get => _installing;
        private set
        {
            if (Set(ref _installing, value))
            {
                Raise(nameof(ShowBack));
            }
        }
    }

    public string? InstallError
    {
        get => _installError;
        private set
        {
            if (Set(ref _installError, value))
            {
                Raise(nameof(HasInstallError), nameof(CanPickPackageAfterError));
            }
        }
    }

    public bool HasInstallError => InstallError is not null;

    /// <summary>The install stopped because the release could not be downloaded: offer a local package instead.</summary>
    public bool CanPickPackageAfterError => HasInstallError && !HasLocalPackage && _feedState == FeedState.Unavailable;

    void AddLog(LogLevel level, string text) => Log.Add(new LogLine(level, text));

    async Task InstallAsync()
    {
        if (SelectedQuake?.Install.BaseDir is not { } quake)
        {
            return;
        }
        _runMode = InstallMode.Install;
        SetRunVersion(TargetVersion);
        GoTo(Page.Install);
        Log.Clear();
        LogBeside();
        InstallError = null;
        Progress = 0;
        Installing = true;
        _cts = new CancellationTokenSource();
        var ct = _cts.Token;
        using var http = Downloader.CreateClient();
        try
        {
            UiSounds.Play(Sfx.InstallStart);
            // Over an existing install through the wizard (its Quake folder moved): an update, keeping what is unchanged;
            // "Reinstall": a full install, after the chosen files went into the backup.
            var mode = _existing is null || Reinstall ? InstallMode.Install : InstallMode.Update;
            var keepHd = false;
            if (mode == InstallMode.Update && HdTextures && _options.Textures is null)
            {
                var (hdAction, hdText) = MaintenancePlanner.HdTextures(InstallDir, _existing!, _settings.Component(_feed, Components.HdTextures)?.File, verify: false);
                keepHd = hdAction is HdTexturesAction.Keep or HdTexturesAction.KeepUnknown;
                if (keepHd)
                {
                    AddLog(LogLevel.Info, hdText);
                }
            }
            var texturesOnline = HdTextures && !keepHd && _options.Textures is null && !TexturesDownloadUnavailable;
            var needDownload = _options.Package is null || texturesOnline;
            var installStart = needDownload ? 50.0 : 0.0;
            var package = _options.Package;
            if (package is null)
            {
                package = await DownloadAsync(http, ProductName, f => f.Package, 0, HdTextures ? 15 : 50, ct)
                          ?? throw new InstallException("No Quake VR package to install: the release list names none.");
            }
            SetRunVersion(InspectPackage(package).Manifest?.Version);
            string? textures = null;
            if (HdTextures && !keepHd)
            {
                textures = _options.Textures;
                if (textures is null && !texturesOnline)
                {
                    AddLog(LogLevel.Warning, $"HD textures skipped: {(_options.Offline ? "nothing is downloaded in offline mode" : "their download isn't available right now")}. " +
                                             "Run Setup again later to add them, or pick the texture pack's zip on the Options page.");
                }
                else if (textures is null)
                {
                    try
                    {
                        textures = await DownloadTexturesAsync(http, 15, 50, ct);
                    }
                    catch (Exception e) when (e is InstallException or HttpRequestException)
                    {
                        AddLog(LogLevel.Warning, $"HD textures skipped: {e.Message.TrimEnd('.')}.");
                    }
                }
            }
            var owned = Expansions.Where(e => e.Status == CheckStatus.Ok).Select(e => e.Title switch
            {
                "Scourge of Armagon" => "hipnotic",
                "Dissolution of Eternity" => "rogue",
                _ => "",
            }).Where(s => s.Length > 0).ToList();
            // See-through water: VisPatch's data with the relight (never fatal: without it the water stays opaque).
            // (An update keeps the VisPatch data installed before: it is pinned, the same files.)
            var visPatch = Relight && !(mode == InstallMode.Update && _existing!.Choices.VisPatch) ? await GetVisPatchAsync(http, owned, ct) : [];
            var progress = new Progress<InstallProgress>(p =>
            {
                Progress = installStart + (100 - installStart) * p.Fraction;
                StatusText = p.Status;
                if (p.Log is not null)
                {
                    AddLog(p.Level, p.Log);
                }
            });
            // Reinstall: the player's chosen files go into a checked, dated backup before anything else.
            Backup? backup = null;
            if (mode == InstallMode.Install && Reinstall && _existing is not null)
            {
                var choice = Choices;
                var dir = InstallDir;
                backup = await Task.Run(() => Reinstaller.Prepare(dir, choice, DateTimeOffset.Now, progress, _counts), ct);
                if (backup is null)
                {
                    AddLog(LogLevel.Info, "Installing again: nothing of yours to reset or remove.");
                }
            }
            var plan = new InstallPlan
            {
                Mode = mode,
                Backup = backup,
                PackagePath = package,
                TargetDir = InstallDir,
                QuakeDir = quake,
                QuakeStore = SelectedQuake.Install.Store.ToString(),
                RelightOnFirstRun = Relight,
                HdTexturesZip = textures,
                VisPatchArchives = visPatch,
                OwnedPacks = owned,
                SetupFiles = TargetPc ? OwnSetupFiles() : [], // (Quest only: the staging folder needs no Setup)
                Registry = TargetPc ? RegistryFor(_options) : null,
                Shortcuts = new ShortcutOptions
                {
                    Desktop = TargetPc && DesktopShortcut,
                    StartMenu = TargetPc && StartMenuShortcuts,
                    Flat = TargetPc && FlatShortcut,
                    DesktopFlat = TargetPc && DesktopFlatShortcut,
                    Log = TargetPc && LogShortcut,
                    DesktopDir = _options.ShortcutsDir is { } sd ? Path.Combine(sd, "Desktop") : _probe.GetFolder(KnownFolder.Desktop),
                    StartMenuDir = _options.ShortcutsDir is { } sm ? Path.Combine(sm, "Programs") : _probe.GetFolder(KnownFolder.StartMenuPrograms),
                },
            };
            await InstallWithDataAsync(plan, progress, ct);
            if (TargetPc)
            {
                await EnsureVcRuntimeAsync(http, ct);
            }
            if (TargetPc)
            {
                await PrepareGameAsync(ct);
            }
            await AddArcaneDimensionsAsync(http, ct);
            await AddDwellAsync(http, ct);
            await AddQuothAsync(http, ct);
            await AddDlssAsync(http, ct);
            await MakeReliefsAsync(ct);
            await PrepareModPicturesAsync();
            LoadExisting();
            BuildDoneNotes();
            _questPending = TargetQuest; // the Quest after this run (QuestRunAsync), else on as before
            if (!TargetQuest)
            {
                GoToSettingsOrDone();
                UiSounds.Play(Sfx.InstallDone);
            }
        }
        catch (OperationCanceledException)
        {
            InstallError = "Cancelled. Nothing was changed.";
            AddLog(LogLevel.Warning, InstallError);
        }
        catch (Exception e) when (e is InstallException or IOException or UnauthorizedAccessException or InvalidDataException or HttpRequestException)
        {
            InstallError = e.Message;
            AddLog(LogLevel.Error, e.Message);
            UiSounds.Play(Sfx.Error);
        }
        finally
        {
            Installing = false;
            Raise(nameof(ShowNext));
            CommandManager.InvalidateRequerySuggested();
        }
        if (_questPending)
        {
            _questPending = false;
            await QuestRunAsync();
        }
    }

    /// <summary>Microsoft's VC++ runtime when it is missing or too old (VcRedist): a signed copy beside the installer, or
    /// a download checked by its Microsoft signature, run with one administrator prompt. Never fatal: the files are in
    /// place, and the Play page says what is left to do. The screenshot harness and --vcredist-dry-run only log it.</summary>
    async Task EnsureVcRuntimeAsync(HttpClient http, CancellationToken ct)
    {
        VcResult = null;
        if (_options.NoPrerequisites)
        {
            return;
        }
        var info = VcRuntimeDetector.Detect(_probe);
        if (info.Ok)
        {
            return;
        }
        StatusText = "Visual C++ runtime";
        AddLog(LogLevel.Info, $"Visual C++ runtime: {info.Describe()}");
        var dir = _options.Downloads ?? Path.Combine(_probe.GetFolder(KnownFolder.LocalAppData) ?? Path.GetTempPath(), "QuakeVR-Installer", "downloads");
        var progress = new Progress<InstallProgress>(p =>
        {
            StatusText = p.Status;
            if (p.Log is not null)
            {
                AddLog(p.Level, p.Log);
            }
        });
        VcResult = await VcRedist.ForWindows(http).EnsureAsync(info, new VcRedistOptions
        {
            DryRun = _options.VcRedistDryRun || _options.Screenshots is not null,
            Offline = _options.Offline,
            LocalCopies = [Path.Combine(AppContext.BaseDirectory, VcRedist.FileName)],
            DownloadDir = dir,
        }, progress, ct);
        AddLog(VcResult.RuntimeReady ? LogLevel.Success : VcResult.Outcome == VcRedistOutcome.DryRun ? LogLevel.Info : LogLevel.Warning, VcResult.Message);
    }

    /// <summary>The game's preparation after an install, an update or a repair (GamePreparation): Quake VR's first maps
    /// loaded once with the game hidden (their disk caches: the hub's first load 12 s to under 1 s), then every map relit
    /// when the relight is pending, so the first start in the headset waits for neither. Never fatal: Cancel (Skip) or a
    /// failure leaves it to the game's first start, as before (the first-start relight's marker stays). Not in the screenshot
    /// harness, with --no-prepare, or when the VC++ runtime for map preparation is missing.</summary>
    async Task PrepareGameAsync(CancellationToken ct)
    {
        PrepareResult = null;
        if (Record is not { } record || _options.Screenshots is not null || _options.NoPrepare || VcResult is { RuntimeReady: false } || ct.IsCancellationRequested)
        {
            return;
        }
        Preparing = true;
        try
        {
            Progress = 0;
            StatusText = "Preparing the game";
            var relight = record.RelightPending;
            var result = await GamePreparation.RunAsync(InstallDir, record.QuakeDir, relight, PrepareHulls, ShowPreparation(), ct);
            PrepareResult = result;
            var later = relight ? "the game does it at its first start instead, and relights the maps then." : "the game does it at its first start instead.";
            if (result.Cancelled)
            {
                AddLog(LogLevel.Warning, $"Preparing the game skipped: {later}");
            }
            else if (!result.Finished)
            {
                AddLog(LogLevel.Warning, $"Preparing the game stopped ({result.Error}): {later}");
            }
            else
            {
                AddLog(LogLevel.Success, $"The game is prepared ({result.Elapsed.TotalSeconds:0} s).");
            }
            Record = InstallRecord.Load(InstallDir) ?? record; // (RelightPending cleared by a finished relight)
        }
        finally
        {
            Preparing = false;
        }
    }

    /// <summary>The hub's portal pictures of the mods this run added (they come after the preparation, which makes the
    /// others): the game hidden once more, for the missing pictures alone. Skip or a failure leaves them to the first
    /// visits.</summary>
    async Task PrepareModPicturesAsync()
    {
        var added = _adOutcome is { Installed: true } || _dwellOutcome is { Installed: true } || _quothOutcome is { Installed: true };
        if (!added || PrepareResult is not { Finished: true } || InstallRecord.Load(InstallDir) is not { } record)
        {
            return; // (no preparation, or skipped: not this either)
        }
        Preparing = true;
        try
        {
            Progress = 0;
            // (the token as it is now: a mod's Cancel skipped that mod only)
            var result = await GamePreparation.RunAsync(InstallDir, record.QuakeDir, false, false, ShowPreparation(), (_cts ??= new CancellationTokenSource()).Token, picturesOnly: true);
            if (!result.Finished)
            {
                AddLog(LogLevel.Warning, $"The hub's pictures {(result.Cancelled ? "skipped" : $"stopped ({result.Error})")}: the game makes each at your first visit.");
            }
        }
        finally
        {
            Preparing = false;
        }
    }

    /// <summary>The preparation's progress on the Install page: the bar, the status line, the log.</summary>
    Progress<PreparationProgress> ShowPreparation() => new(p =>
    {
        if (p.Fraction is { } f)
        {
            Progress = 100 * f;
        }
        if (p.Status is { Length: > 0 } st)
        {
            StatusText = st;
        }
        if (p.Log is not null)
        {
            AddLog(p.Level, p.Log);
        }
    });

    /// <summary>What the last preparation run did (null: none ran).</summary>
    public PreparationResult? PrepareResult { get; private set; }

    /// <summary>The preparation run is going: the footer's Cancel skips it.</summary>
    public bool Preparing
    {
        get => _preparing;
        private set { if (Set(ref _preparing, value)) { Raise(nameof(CancelText), nameof(InstallSubtitle)); } }
    }
    bool _preparing;

    public string CancelText => Preparing ? "Skip" : "Cancel";

    public string InstallSubtitle => Preparing
        ? "The files are in place. Now the game is started hidden once to do its first-start work, so your first start in the headset doesn't wait for it. Skip leaves it to the game."
        : "Every file is checked against the release's SHA-256 as it is copied.";

    /// <summary>What the last install did about the VC++ runtime (null: nothing needed).</summary>
    public VcRedistResult? VcResult { get; private set; }

    async Task<string?> DownloadAsync(HttpClient http, string what, Func<ReleaseFeed, FeedFile?> pick, double from, double to, CancellationToken ct)
    {
        var feed = await GetFeedAsync(http, what, ct);
        return pick(feed) is { } file ? await DownloadFileAsync(http, what, $"{what} {feed.Version}", file, from, to, ct) : null;
    }

    /// <summary>The HD textures: the release list's hdtextures when it names them (the list wins), else the installer's
    /// built-in pack (also when the list cannot be read). The SHA-256 is checked either way.</summary>
    async Task<string?> DownloadTexturesAsync(HttpClient http, double from, double to, CancellationToken ct)
    {
        const string what = "HD textures";
        ReleaseFeed? feed = null;
        try
        {
            feed = await GetFeedAsync(http, what, ct);
        }
        catch (InstallException) when (!_options.Offline)
        {
            // No release list: the built-in pack below.
        }
        if (_settings.Component(feed, Components.HdTextures) is not { } c)
        {
            throw new InstallException("their download isn't available right now. Run Setup again later to add them");
        }
        if (c.BuiltIn)
        {
            AddLog(LogLevel.Info, $"HD textures: the installer's built-in pack ({c.File.File}), as the release list names none.");
        }
        return await DownloadFileAsync(http, what, c.BuiltIn ? what : $"{what} {feed!.Version}", c.File, from, to, ct);
    }

    /// <summary>The release list (read once): throws an InstallException that says why when it cannot be read.</summary>
    async Task<ReleaseFeed> GetFeedAsync(HttpClient http, string what, CancellationToken ct)
    {
        StatusText = "Checking for the latest release";
        if (_feed is null && _options.Offline)
        {
            throw new InstallException(what == "HD textures" ? "offline mode: nothing is downloaded" : "Offline mode: nothing is downloaded. Pick a local package.");
        }
        if (_feed is null)
        {
            try
            {
                _feed = await ReleaseFeed.FetchAsync(http, _settings.FeedUrls.Select(u => new Uri(u)), ct);
            }
            catch (InstallException e)
            {
                SetFeedState(FeedState.Unavailable, e.Message);
                AddLog(LogLevel.Info, e.Message);
                throw new InstallException(what == "HD textures"
                    ? "their download isn't available right now. Run Setup again later to add them"
                    : "The online release couldn't be reached: none may be published yet, or this PC is offline. " +
                      $"Pick a local {ProductName} package (QuakeVR.zip) to install without the internet, or try again later.");
            }
        }
        return _feed;
    }

    /// <summary>One file into the downloads folder, resumed, from its mirrors in order, checked (size, SHA-256).</summary>
    async Task<string> DownloadFileAsync(HttpClient http, string what, string label, FeedFile file, double from, double to, CancellationToken ct)
    {
        var dir = _options.Downloads ?? Path.Combine(_probe.GetFolder(KnownFolder.LocalAppData) ?? Path.GetTempPath(), "QuakeVR-Installer", "downloads");
        var dest = Path.Combine(dir, Path.GetFileName(file.File));
        AddLog(LogLevel.Info, $"Downloading {label} ({PathUtil.FormatSize(file.Size)}).");
        var progress = new Progress<DownloadProgress>(p =>
        {
            var total = p.Total ?? file.Size;
            Progress = from + (to - from) * (total > 0 ? (double)p.Received / total : 0);
            StatusText = $"Downloading {what} from {p.Source}: {PathUtil.FormatSize(p.Received)} of {PathUtil.FormatSize(total)}";
        });
        await new Downloader(http).DownloadAsync(file.Mirrors, dest, file.Size, file.Sha256, progress, ct);
        AddLog(LogLevel.Success, $"{what} downloaded and checked (SHA-256).");
        return dest;
    }

    /// <summary>VisPatch's archives for id1 and the owned packs: a copy beside the installer or in the downloads folder
    /// when it matches the pinned SHA-256, else a download from its original location (installer-settings.json's
    /// visPatchUrls). Each one that cannot be had is skipped with a note; the relight still runs.</summary>
    async Task<List<string>> GetVisPatchAsync(HttpClient http, IReadOnlyList<string> owned, CancellationToken ct)
    {
        var result = new List<string>();
        var dir = _options.Downloads ?? Path.Combine(_probe.GetFolder(KnownFolder.LocalAppData) ?? Path.GetTempPath(), "QuakeVR-Installer", "downloads");
        var missing = new List<string>();
        foreach (var archive in VisPatch.For(owned))
        {
            var beside = Path.Combine(AppContext.BaseDirectory, archive.File);
            if (VisPatch.Matches(beside, archive))
            {
                result.Add(beside);
                continue;
            }
            if (_options.Offline)
            {
                missing.Add(archive.File);
                continue;
            }
            StatusText = $"Downloading the VisPatch data ({archive.File})";
            try
            {
                var dest = Path.Combine(dir, archive.File);
                await new Downloader(http).DownloadAsync(VisPatch.Mirrors(archive, _settings.VisPatchUrls), dest, archive.Size, archive.Sha256, null, ct);
                AddLog(LogLevel.Info, $"VisPatch data: {archive.File} ({PathUtil.FormatSize(archive.Size)}) downloaded and checked (SHA-256).");
                result.Add(dest);
            }
            catch (Exception e) when (e is InstallException or HttpRequestException or IOException or UriFormatException)
            {
                AddLog(LogLevel.Info, $"{archive.File}: {e.Message}");
                missing.Add(archive.File);
            }
        }
        if (missing.Count > 0)
        {
            AddLog(LogLevel.Warning, $"See-through water skipped for {string.Join(", ", missing)}: the VisPatch data could not be downloaded. " +
                                     "The maps are still relit, their water stays opaque; run Setup again later to add it.");
        }
        return result;
    }

    /// <summary>Arcane Dimensions, last (after the game is installed and prepared): ticked, or installed before and
    /// needing a replace (another pinned zip) or a restore (a repair found a file damaged). Never fails the run: a failed
    /// or cancelled download is a note on the Done page saying how to add it later (Setup again, the Update screen).</summary>
    async Task AddArcaneDimensionsAsync(HttpClient http, CancellationToken ct) =>
        _adOutcome = await AddModAsync(ArcaneDimensions.Spec, InstallAd, http, ct);

    /// <summary>Dwell, after Arcane Dimensions, by the same step (<see cref="AddModAsync"/>).</summary>
    async Task AddDwellAsync(HttpClient http, CancellationToken ct) =>
        _dwellOutcome = await AddModAsync(Dwell.Spec, InstallDwell, http, ct);

    /// <summary>Quoth, after Arcane Dimensions, by the same step, only where AD now is (its step may have failed).</summary>
    async Task AddQuothAsync(HttpClient http, CancellationToken ct)
    {
        var adThere = AdFoundUsable || (InstallRecord.Load(InstallDir) is { } r && r.Files.Any(f => f.Component == Components.ArcaneDimensions));
        _quothOutcome = InstallQuoth && !adThere
            ? new ModOutcome(false, false, $"Quoth not installed: {Quoth.NeedsAdText}")
            : await AddModAsync(Quoth.Spec, InstallQuoth, http, ct);
    }

    /// <summary>NVIDIA DLSS, after the mods, only when ticked (ticking accepted NVIDIA's terms) on a PC install. Never fails
    /// the run: offline, unreachable or a refused file is a note on the Done page (the game then uses FSR).</summary>
    async Task AddDlssAsync(HttpClient http, CancellationToken ct)
    {
        _dlssOutcome = null;
        if (!InstallDlss)
        {
            return;
        }
        StatusText = "NVIDIA DLSS";
        var progress = new Progress<InstallProgress>(p =>
        {
            if (p.Log is not null)
            {
                AddLog(p.Level, p.Log);
            }
        });
        _dlssOutcome = await NvidiaDlss.ForWindows(http).AddAsync(InstallDir, new DlssOptions
        {
            AcceptedLicense = true,
            DryRun = _options.Screenshots is not null,
            Offline = _options.Offline,
            DownloadDir = DownloadsDir,
            FrameGeneration = NvidiaDlss.FrameGeneration, // (nvngx_dlssg.dll too: DLSS Frame Generation)
        }, progress, ct);
        AddLog(_dlssOutcome.Present ? LogLevel.Success : LogLevel.Warning, _dlssOutcome.Message);
    }

    /// <summary>The Dwell and Quoth folders the game plays: the install's own, else a usable copy found in the owned roots.</summary>
    List<string> ReliefModDirs()
    {
        var dirs = new List<string>();
        foreach (var (folder, found) in new[] { (Dwell.Folder, _dwellFound), (Quoth.Folder, _quothFound) })
        {
            var own = Path.Combine(InstallDir, folder);
            if (Directory.Exists(own))
            {
                dirs.Add(own);
            }
            else if (found is { Usable: true } f && Directory.Exists(f.Folder))
            {
                dirs.Add(f.Folder);
            }
        }
        return dirs;
    }

    /// <summary>"Make reliefs for Dwell and Quoth", last (Core/Reliefs/ReliefMaker.cs): AD's relief companions made here
    /// from the player's own copies (they may not be shipped), into the install's reliefs folder; only the missing ones.
    /// Never fails the run: Cancel skips the rest (the next Setup run makes them), a failure is a note.</summary>
    async Task MakeReliefsAsync(CancellationToken ct)
    {
        _reliefsNote = null;
        var mods = ReliefModDirs();
        if (!MakeReliefs || mods.Count == 0)
        {
            return;
        }
        var dir = InstallDir;
        var quake = InstallRecord.Load(dir)?.QuakeDir ?? SelectedQuake?.Install.BaseDir;
        var palette = ReliefMaker.FindPalette([.. mods, .. quake is null ? Array.Empty<string>() : [Path.Combine(quake, "id1")]]);
        if (palette is null)
        {
            (_reliefsStatus, _reliefsNote) = (CheckStatus.Warning, "Not made: Quake's palette (id1's gfx/palette.lmp) wasn't found.");
            AddLog(LogLevel.Warning, $"{ReliefMaker.Title}: {_reliefsNote}");
            return;
        }
        var progress = new Progress<InstallProgress>(p =>
        {
            StatusText = p.Status;
            Progress = 100.0 * p.Fraction;
            if (p.Log is not null)
            {
                AddLog(p.Level, p.Log);
            }
        });
        try
        {
            var summary = await Task.Run(() => ReliefMaker.Run(dir, mods, [Path.Combine(dir, "quakevr")], palette, forceCpu: false, progress, ct), CancellationToken.None);
            (_reliefsStatus, _reliefsNote) = (summary.Failed > 0 ? CheckStatus.Warning : CheckStatus.Ok, summary.Describe() + ".");
            AddLog(summary.Failed > 0 ? LogLevel.Warning : LogLevel.Success, $"{ReliefMaker.Title}: {summary.Describe()}.");
            if (summary.Cancelled)
            {
                _cts = new CancellationTokenSource(); // (as a mod step's Cancel: this one skipped, the run ends on Done)
            }
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException or InvalidDataException or Microsoft.ML.OnnxRuntime.OnnxRuntimeException)
        {
            (_reliefsStatus, _reliefsNote) = (CheckStatus.Warning, $"Not made: {e.Message.TrimEnd('.')}. Run Setup again to retry; the maps play without them.");
            AddLog(LogLevel.Warning, $"{ReliefMaker.Title}: {_reliefsNote}");
        }
    }

    // ---- Make reliefs only: the reliefs step alone on a folder that already plays Quake VR (Core/Reliefs/ReliefTarget.cs) ----

    /// <summary>The folders offered: this Setup's install, the other installs found, then the Quake folders the quiet
    /// detection found with a quakevr folder in them (a hand or developer install); each with Dwell or Quoth.</summary>
    void FindReliefTargets()
    {
        var folders = new List<(string?, string?)> { (InstallDir, _existing?.QuakeDir) };
        folders.AddRange(_found.Found.Select(f => ((string?)f.Dir, (string?)f.Record.QuakeDir)));
        folders.AddRange((_report?.Quakes ?? []).SelectMany(q => new (string?, string?)[] { (q.BaseDir, q.BaseDir), (q.InstallDir, q.BaseDir) }));
        try
        {
            _reliefTargets = ReliefTarget.Find(folders);
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException)
        {
            _reliefTargets = [];
        }
        Raise(nameof(ReliefsOnlyTarget), nameof(ShowReliefsOnly), nameof(ReliefsOnlyText));
        CommandManager.InvalidateRequerySuggested();
    }

    public ReliefTarget? ReliefsOnlyTarget => _reliefTargets.FirstOrDefault();
    public bool ShowReliefsOnly => ReliefsOnlyTarget is not null;

    public string ReliefsOnlyText => ReliefsOnlyTarget is { } t
        ? $"Quake VR in {t.Dir} has {t.ModsText}{(t.Existing switch { 0 => "", 1 => " and 1 relief made before", var n => $" and {n} reliefs made before" })}. Make reliefs only makes the missing ones there " +
          $"(into {ReliefMaker.Folder(t.Dir)}); nothing else is installed or changed.{(_reliefTargets.Count > 1 ? $" Also found: {string.Join(", ", _reliefTargets.Skip(1).Select(o => o.Dir))}." : "")}"
        : "";

    /// <summary>The Done page's title and subtitle: a reliefs-only run says what it did.</summary>
    public string DoneTitle => _reliefsOnlyRun ? "Reliefs for Dwell and Quoth are ready"
        : !TargetPc ? (_questResult is not null ? $"{ProductName} is on your Quest" : $"{ProductName} is not on your Quest yet")
        : $"{ProductName} is ready";
    public string DoneSubtitle => _reliefsOnlyRun
        ? "Only the reliefs folder was written. The game uses them at its next start."
        : !TargetPc ? (_questResult is not null ? "Put on your headset and start it from Library > Unknown Sources." : "Connect the headset and run Setup again.")
        : "Start your VR software, put on your headset, and press Play.";

    /// <summary>"Make reliefs only": the reliefs step on <see cref="ReliefsOnlyTarget"/>, nothing else (no statement, no
    /// package, no Quake detection needed); only the missing reliefs are made; the Done page says how many were made and
    /// how many already existed. Cancel keeps what was made (the next run makes the rest).</summary>
    public async Task ReliefsOnlyAsync()
    {
        if (ReliefsOnlyTarget is not { } target || Installing)
        {
            return;
        }
        _reliefsOnlyRun = true;
        Raise(nameof(InstallTitle), nameof(DoneTitle), nameof(DoneSubtitle));
        GoTo(Page.Install);
        Log.Clear();
        InstallError = null;
        Progress = 0;
        Installing = true;
        _cts = new CancellationTokenSource();
        var ct = _cts.Token;
        var progress = new Progress<InstallProgress>(p =>
        {
            StatusText = p.Status;
            Progress = 100.0 * p.Fraction;
            if (p.Log is not null)
            {
                AddLog(p.Level, p.Log);
            }
        });
        try
        {
            AddLog(LogLevel.Info, $"Make reliefs only: {target.Dir} ({string.Join(", ", target.ModDirs)}); {target.Existing} reliefs there already. Nothing else is installed or changed.");
            var summary = await Task.Run(() => target.Run(forceCpu: false, progress, ct), CancellationToken.None);
            (_reliefsStatus, _reliefsNote) = (summary.Failed > 0 ? CheckStatus.Warning : CheckStatus.Ok,
                $"{ReliefTarget.Outcome(summary)}, in {ReliefMaker.Folder(target.Dir)}. {summary.Describe()}.");
            AddLog(summary.Failed > 0 ? LogLevel.Warning : LogLevel.Success, $"{ReliefMaker.Title}: {_reliefsNote}");
            LastReliefs = summary;
            DoneNotes.Clear();
            DoneNotes.Add(new CheckItem(_reliefsStatus, "Reliefs for Dwell and Quoth", _reliefsNote));
            FindReliefTargets();
            GoTo(Page.Done);
            UiSounds.Play(Sfx.InstallDone);
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException or InvalidDataException or Microsoft.ML.OnnxRuntime.OnnxRuntimeException)
        {
            InstallError = $"Reliefs not made: {e.Message.TrimEnd('.')}. Nothing else was changed.";
            AddLog(LogLevel.Error, InstallError);
            UiSounds.Play(Sfx.Error);
        }
        finally
        {
            Installing = false;
            Raise(nameof(ShowNext));
            CommandManager.InvalidateRequerySuggested();
        }
    }

    /// <summary>The last reliefs-only run's summary (the screenshot harness's check).</summary>
    public ReliefSummary? LastReliefs { get; private set; }

    /// <summary>One third-party mod component's step (Arcane Dimensions, Dwell: <see cref="ModComponent"/>): null when
    /// there is nothing to do.</summary>
    async Task<ModOutcome?> AddModAsync(ModSpec spec, bool ticked, HttpClient http, CancellationToken ct)
    {
        var dir = InstallDir;
        var title = spec.Title;
        var record = InstallRecord.Load(dir);
        var c = _settings.Component(_feed, spec.Component);
        var installed = record is not null && record.Files.Any(f => f.Component == spec.Component);
        var want = ticked && record is not null && !installed;
        if (!want && installed)
        {
            var (action, text) = await Task.Run(() => ModComponent.Plan(spec, dir, record!, c?.File, verify: _runMode == InstallMode.Repair), CancellationToken.None);
            AddLog(LogLevel.Info, text);
            want = action is ModAction.Replace or ModAction.Restore && c is not null;
        }
        if (!want)
        {
            return null;
        }
        if (c is null || _options.Offline)
        {
            var failed = new ModOutcome(false, false, $"{title} not installed: {(_options.Offline ? "nothing is downloaded in offline mode" : "its download isn't available")}. " +
                                                      $"Quake VR itself is installed. To add it later, run Setup again (its Update screen) and tick {title}.");
            AddLog(LogLevel.Warning, failed.Message);
            return failed;
        }
        var downloads = _options.Downloads ?? Path.Combine(_probe.GetFolder(KnownFolder.LocalAppData) ?? Path.GetTempPath(), "QuakeVR-Installer", "downloads");
        var progress = new Progress<InstallProgress>(p =>
        {
            StatusText = p.Status;
            if (p.Log is not null)
            {
                AddLog(p.Level, p.Log);
            }
        });
        var download = new Progress<DownloadProgress>(p =>
        {
            var total = p.Total ?? c.File.Size;
            Progress = 100.0 * (total > 0 ? (double)p.Received / total : 0);
            StatusText = $"Downloading {title} from {p.Source}: {PathUtil.FormatSize(p.Received)} of {PathUtil.FormatSize(total)} (Cancel skips it; Quake VR is installed)";
        });
        var outcome = await ModComponent.AddAsync(spec, http, dir, c.File, downloads, null, progress, download, ct);
        AddLog(outcome.Installed ? LogLevel.Success : LogLevel.Warning, outcome.Message);
        if (outcome.Cancelled)
        {
            // Cancel during a mod step skips that one only: the rest is done, so the run ends on the Done page.
            _cts = new CancellationTokenSource();
        }
        return outcome;
    }

    // ---- Done ---------------------------------------------------------------------------------------------------

    public InstallRecord? Record
    {
        get => _record;
        private set => Set(ref _record, value);
    }

    public ObservableCollection<CheckItem> DoneNotes { get; } = [];

    public string SteamLaunchOptions => (SelectedQuake?.Install.BaseDir ?? Record?.QuakeDir) is { Length: > 0 } q ? LaunchCommand.Arguments(q, InstallDir, LaunchVariant.Vr) : "";
    public string SteamExePath => Path.Combine(InstallDir, LaunchCommand.Exe);

    public void BuildDoneNotes()
    {
        DoneNotes.Clear();
        DoneNotes.Add(new CheckItem(CheckStatus.Info, "First start: VR Calibration",
            "The game takes you to the calibration room once: your height and body, then the main settings on its wall buttons."));
        if (PrepareResult is { Finished: true } prepared)
        {
            DoneNotes.Add(new CheckItem(CheckStatus.Ok, "Prepared", prepared.RelightAsked && prepared.RelightDone
                ? $"The game's first maps are ready to load at once, and every map is relit with the HD textures ({prepared.Relit} relit now{(prepared.RelightSkipped > 0 ? $", {prepared.RelightSkipped} kept from before" : "")}): the first start relights nothing. Later: Graphics > Relighting."
                : "The game's first maps are ready to load at once (the hub's first load was about 10 seconds without it)."));
        }
        if (TargetPc && Record?.RelightPending == true)
        {
            // The installer relights nothing itself: the game does, once, and skips what it relit before (an update).
            var before = FirstStartRelight.RelitCopies(InstallDir);
            DoneNotes.Add(new CheckItem(CheckStatus.Info, "Relit maps", before > 0
                ? $"The {before} maps relit before are kept. At its next start (Play below, a shortcut or Steam) the game relights only the maps that are new or changed since, " +
                  "and skips the rest (the wrist gadget shows its progress). Later: Graphics > Relighting."
                : "At its first start (Play below, a shortcut or Steam) the game relights every map with the HD textures (a few minutes, about two on a fast PC; the wrist gadget shows its progress). " +
                  "Later: Graphics > Relighting."));
        }
        if (_adOutcome is { } ad)
        {
            DoneNotes.Add(ad.Installed
                ? new CheckItem(CheckStatus.Ok, "Arcane Dimensions (experimental)", ad.Message + " Play it from Official Campaigns.")
                : new CheckItem(CheckStatus.Warning, "Arcane Dimensions (experimental)", ad.Message));
        }
        else if (AdFoundUsable)
        {
            DoneNotes.Add(new CheckItem(CheckStatus.Ok, "Arcane Dimensions (experimental)", AdFoundText + " Play it from Official Campaigns."));
        }
        if (_dwellOutcome is { } dw)
        {
            DoneNotes.Add(dw.Installed
                ? new CheckItem(CheckStatus.Ok, "Dwell", dw.Message)
                : new CheckItem(CheckStatus.Warning, "Dwell", dw.Message));
        }
        else if (DwellFoundUsable)
        {
            DoneNotes.Add(new CheckItem(CheckStatus.Ok, "Dwell", DwellFoundText));
        }
        if (_quothOutcome is { } qo)
        {
            DoneNotes.Add(qo.Installed
                ? new CheckItem(CheckStatus.Ok, "Quoth (experimental)", qo.Message + " Play it from Official Campaigns.")
                : new CheckItem(CheckStatus.Warning, "Quoth (experimental)", qo.Message));
        }
        else if (QuothFoundUsable && AdChosen)
        {
            DoneNotes.Add(new CheckItem(CheckStatus.Ok, "Quoth (experimental)", Quoth.Describe(_quothFound!) + " Play it from Official Campaigns."));
        }
        if (_dlssOutcome is { Kind: not DlssOutcomeKind.DryRun } dl)
        {
            DoneNotes.Add(new CheckItem(dl.Present ? CheckStatus.Ok : CheckStatus.Warning, "NVIDIA DLSS", dl.Message));
        }
        if (_reliefsNote is { } rn)
        {
            DoneNotes.Add(new CheckItem(_reliefsStatus, "Reliefs for Dwell and Quoth", rn));
        }
        if (VcResult is { } vc && vc.Outcome != VcRedistOutcome.AlreadyInstalled)
        {
            DoneNotes.Add(vc.Outcome switch
            {
                VcRedistOutcome.Installed => new CheckItem(CheckStatus.Ok, "Visual C++ runtime", vc.Message),
                VcRedistOutcome.RebootRequired => new CheckItem(CheckStatus.Info, "Visual C++ runtime", vc.Message),
                VcRedistOutcome.DryRun => new CheckItem(CheckStatus.Info, "Visual C++ runtime", vc.Message),
                _ => new CheckItem(CheckStatus.Warning, "Visual C++ runtime", vc.Message,
                    "The map preparation tools need this runtime. Install Microsoft's Visual C++ Redistributable (x64) or run Setup again.")
                {
                    ActionText = "Get it from Microsoft",
                    Action = new RelayCommand(() => OpenUrl(VcRuntimeInfo.DownloadUrl)),
                },
            });
        }
        if (TargetPc && _report?.Vr.SuggestVdxr == true)
        {
            DoneNotes.Add(new CheckItem(CheckStatus.Info, "Virtual Desktop",
                "The game picks Virtual Desktop's runtime (VDXR), the developer's setup, by itself while the Streamer is running (or SteamVR, when that's the OpenXR runtime chosen in the Streamer; VR Settings > OpenXR Runtime: Auto)."));
        }
        Raise(nameof(SteamLaunchOptions), nameof(SteamExePath));
    }

    void Launch(LaunchVariant variant)
    {
        // (After an update from the Update screen no Quake was detected: the install's own.)
        if (Record is null || (SelectedQuake?.Install.BaseDir ?? Record.QuakeDir) is not { Length: > 0 } quake)
        {
            return;
        }
        // (The relight at the first start needs no argument: the game starts it from the installer's marker,
        // FirstStartRelight, however it is started.)
        StartGame(new ProcessStartInfo(Path.Combine(InstallDir, LaunchCommand.Exe), LaunchCommand.Arguments(quake, InstallDir, variant))
        {
            WorkingDirectory = InstallDir,
            UseShellExecute = false,
        });
        // The game has the sound now: the installer's fades out and stays muted (the speaker button shows it).
        UiSounds.MuteForGame();
    }

    /// <summary>Starts the game (the screenshot harness records the start instead).</summary>
    internal Action<ProcessStartInfo> StartGame { get; set; } = info => Process.Start(info);

    static void OpenUrl(string target)
    {
        if (target.Length > 0)
        {
            Process.Start(new ProcessStartInfo(target) { UseShellExecute = true });
        }
    }

    // ---- The screenshot harness's hooks -------------------------------------------------------------------------

    internal void SimulateInstallProgress(double percent, string status, IEnumerable<(LogLevel, string)> lines)
    {
        GoTo(Page.Install);
        Installing = true;
        Progress = percent;
        StatusText = status;
        Log.Clear();
        foreach (var (level, text) in lines)
        {
            AddLog(level, text);
        }
    }

    internal void SimulatePreparing(double percent, string status, IEnumerable<(LogLevel, string)> lines)
    {
        SimulateInstallProgress(percent, status, lines);
        Preparing = true;
    }

    internal void SimulateDone(InstallRecord record, PreparationResult? prepared = null)
    {
        Preparing = false;
        PrepareResult = prepared;
        Installing = false;
        CommandManager.InvalidateRequerySuggested();
        Record = record;
        BuildDoneNotes();
        GoTo(Page.Done);
    }

    internal Task RunInstallForHarness() => InstallAsync();

    internal void SimulateInstallError(string message)
    {
        GoTo(Page.Install);
        Installing = false;
        Log.Clear();
        AddLog(LogLevel.Info, "Could not read the release list (github.com: 404).");
        InstallError = message;
        AddLog(LogLevel.Error, message);
        Raise(nameof(ShowNext));
    }
}
