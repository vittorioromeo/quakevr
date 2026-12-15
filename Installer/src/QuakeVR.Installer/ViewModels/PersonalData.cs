using System.IO;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using QuakeVR.Installer.Core;
using QuakeVR.Installer.Core.Packaging;

namespace QuakeVR.Installer.ViewModels;

public sealed partial class MainViewModel
{
    static readonly UserDataKind[] Categories = [UserDataKind.Settings, UserDataKind.Saves, UserDataKind.Maps, UserDataKind.Personal];
    static string Label(UserDataKind k) => k switch
    {
        UserDataKind.Settings => "Settings and calibration",
        UserDataKind.Saves => "Saved games",
        UserDataKind.Maps => "Downloaded maps",
        _ => "Screenshots, recordings, notes, manual mods and other personal files"
    };

    readonly Dictionary<UserDataKind,int> _counts = [];
    readonly Dictionary<UserDataKind, string> _totals = [];
    string Total(UserDataKind k) => _totals.GetValueOrDefault(k, "count unavailable");
    static string CountText(int count, long bytes) => $"{count} file{(count == 1 ? "" : "s")} • {PathUtil.FormatSize(bytes)}";
    bool _removeMaps;
    public bool RemoveMaps { get => _removeMaps; set => Set(ref _removeMaps, value); }
    public string ReinstallMapsText => $"Move downloaded maps to backup ({Total(UserDataKind.Maps)})";
    public string ReinstallSettingsText => $"Reset settings and calibration ({Total(UserDataKind.Settings)})";
    public string ReinstallSavesText => $"Move saved games to backup ({Total(UserDataKind.Saves)})";
    public string ReinstallPersonalText => $"Move {Label(UserDataKind.Personal).ToLowerInvariant()} to backup ({Total(UserDataKind.Personal)})";
    string BackupRoot => Path.Combine(InstallDir, UserData.BackupsFolder);
    public bool HasBackups => Directory.Exists(BackupRoot);
    public bool CanRecover => HasExisting || HasBackups;
    public string DataResult { get; private set; } = "";
    public ICommand RestoreCommand => new RelayCommand(() => _ = RestoreAsync(), () => !Installing);
    public ICommand OpenBackupCommand => new RelayCommand(() => OpenUrl(BackupRoot));
    ReinstallOptions Choices => Reinstall && HasExisting ? new() { ResetSettings = ResetSettings, RemoveSaves = RemoveSaves,
        RemoveMaps = RemoveMaps, RemovePersonal = RemovePersonal } : new();

    void ClearChoices() => ResetSettings = RemoveSaves = RemoveMaps = RemovePersonal = false;
    string? _previousInstall;
    string? _import;
    HashSet<UserDataKind> _importKinds = [];
    string _summary = "";

    // A single decision sheet for reviewing, importing and restoring. Cancel is the safe keyboard default.
    static bool Review(string title, string detail, FrameworkElement content, string action)
    {
        var dialog = new Window { Title = title, Owner = Application.Current.MainWindow, Width = 610,
            SizeToContent = SizeToContent.Height, MaxHeight = SystemParameters.WorkArea.Height, WindowStartupLocation = WindowStartupLocation.CenterOwner,
            Background = (Brush)Application.Current.FindResource("Bg"), Foreground = Brushes.White };
        var body = new StackPanel { Margin = new Thickness(22) };
        body.Children.Add(new TextBlock { Text = title, FontSize = 21, Foreground = Brushes.Wheat });
        body.Children.Add(new TextBlock { Text = detail, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0,10,0,14) });
        body.Children.Add(new ScrollViewer { Content = content, MaxHeight = 340, VerticalScrollBarVisibility = ScrollBarVisibility.Auto });
        var buttons = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right };
        var accept = new Button { Style = (Style)Application.Current.FindResource("GhostButton"), Content = action, Padding = new Thickness(16,8,16,8), Margin = new Thickness(0,14,10,0) };
        var cancel = new Button { Style = (Style)Application.Current.FindResource("GhostButton"), Content = "Cancel", IsDefault = true, IsCancel = true, Padding = new Thickness(16,8,16,8), Margin = new Thickness(0,14,0,0) };
        accept.Click += (_, _) => dialog.DialogResult = true;
        buttons.Children.Add(accept);
        buttons.Children.Add(cancel);
        body.Children.Add(buttons);
        dialog.Content = new ScrollViewer { Content = body, VerticalScrollBarVisibility = ScrollBarVisibility.Auto };
        dialog.Loaded += (_, _) => cancel.Focus();
        return dialog.ShowDialog() == true;
    }

    static void AddChoice(Panel panel, UserDataKind kind, string info, HashSet<UserDataKind> selected)
    {
        var box = new CheckBox { Content = new TextBlock { Text = $"{Label(kind)} ({info})", TextWrapping = TextWrapping.Wrap },
            Margin = new Thickness(0,6,0,6) };
        box.Checked += (_, _) => selected.Add(kind);
        box.Unchecked += (_, _) => selected.Remove(kind);
        panel.Children.Add(box);
    }

    bool ReviewInstall(string action, bool wizard)
    {
        _import = null;
        _importKinds.Clear();
        var choices = Choices;
        if (Categories.Any(k => choices.Includes(k) && !_counts.ContainsKey(k)))
        {
            MessageBox.Show("Setup could not count your files. Check folder permissions or leave all reset options unchecked.");
            return false;
        }
        var panel = new StackPanel();
        var rows = new List<string>();
        foreach (var k in Categories)
        {
            var move = choices.Includes(k);
            var text = $"{(move ? "Move to backup" : "Keep")}  •  {Label(k)}" + (HasExisting ? $" ({Total(k)})" : "");
            rows.Add(text);
            panel.Children.Add(new TextBlock { Text = text, Foreground = move ? Brushes.Orange : Brushes.LightGreen,
                TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0,4,0,4) });
        }
        var previous = _found.Found.Select(p => p.Dir).Append(_previousInstall)
            .OfType<string>().Where(p => !PathUtil.SamePath(p, InstallDir)).Distinct(StringComparer.OrdinalIgnoreCase).ToArray();
        ComboBox? from = null;
        if (wizard && TargetPc && previous.Length > 0)
        {
            panel.Children.Add(new TextBlock { Text = "Optional import from another installation", Margin = new Thickness(0,12,0,5) });
            from = new ComboBox { ItemsSource = previous, SelectedIndex = 0 };
            panel.Children.Add(from);
            foreach (var kind in Categories.Take(3)) AddChoice(panel, kind, "copy, keep originals", _importKinds);
            panel.Children.Add(new TextBlock { Text = "Matching destination files are backed up before replacement.", TextWrapping = TextWrapping.Wrap });
        }
        var detail = InstallDir + (Categories.Any(choices.Includes) ? $"\nSelected files will move into a dated folder under {BackupRoot}." : "");
        if (!Review("Review your installation", detail, panel, action)) return false;
        if (choices.RemoveSaves && MessageBox.Show(Application.Current.MainWindow,
            $"Move your saved games ({Total(UserDataKind.Saves)}) out of the game?\n\nThey will disappear from Load Game until you restore them. A verified copy will be in a dated folder under\n{BackupRoot}",
            "Move saved games to backup?", MessageBoxButton.OKCancel, MessageBoxImage.Warning, MessageBoxResult.Cancel) != MessageBoxResult.OK)
            return false;
        if (_importKinds.Count > 0) _import = from?.SelectedItem as string;
        _summary = string.Join("\n", rows.Select(r => r.Replace("Keep  •", "Kept  •").Replace("Move to backup  •", "Selected for backup  •")));
        return true;
    }

    async Task InstallWithDataAsync(InstallPlan plan, IProgress<InstallProgress> progress, CancellationToken ct)
    {
        var engine = new InstallEngine();
        Record = await engine.InstallAsync(plan, progress, ct);
        var report = _summary;
        if (_import is { } source)
        {
            var prior = await Task.Run(() => Recovery.Transfer(plan.TargetDir, source, null, _importKinds, ct), ct);
            if (prior != null) report += $"\nPrevious files saved in {prior.Dir}";
            report += $"\nImported from {source} • {string.Join(", ", _importKinds.Select(Label))}";
        }
        DataResult = report + (engine.LastBackup is { } b ? $"\nBackup saved in {b.Dir}" : "");
        Raise(nameof(HasBackups), nameof(DataResult), nameof(CanRecover));
    }

    async Task RestoreAsync()
    {
        try
        {
            if (!HasBackups) { MessageBox.Show("No backups in " + BackupRoot); return; }
            var list = new List<Backup>();
            int invalid = 0;
            foreach (var dir in Directory.EnumerateDirectories(BackupRoot))
            {
                try
                {
                    var b = Backup.Load(dir);
                    if (Recovery.PlayerFiles(b).Any()) list.Add(b);
                }
                catch (Exception e) when (e is IOException or InvalidDataException or System.Text.Json.JsonException or UnauthorizedAccessException)
                {
                    invalid++;
                }
            }
            list.Sort((a,b) => b.CreatedAt.CompareTo(a.CreatedAt));
            var note = invalid > 0 ? $"\n{invalid} unreadable backups. Check {BackupRoot}." : "";
            if (list.Count == 0) { MessageBox.Show("No personal data backups found." + note); return; }
            var selected = new HashSet<UserDataKind>();
            var box = new StackPanel();
            var items = new StackPanel();
            var picker = new ComboBox { ItemsSource = list.Select(b => $"{b.CreatedAt:g} • {b.InstalledVersion ?? "unknown version"} • {b.Reason}").ToList() };
            picker.SelectionChanged += (_, _) =>
            {
                selected.Clear();
                items.Children.Clear();
                if (picker.SelectedIndex < 0) return;
                foreach (var group in Recovery.PlayerFiles(list[picker.SelectedIndex]).GroupBy(f => UserData.Classify(f.Path)))
                    AddChoice(items, group.Key, CountText(group.Count(), group.Sum(f => f.Size)), selected);
            };
            box.Children.Add(picker);
            box.Children.Add(items);
            picker.SelectedIndex = 0;
            if (!Review("Restore a backup", $"Close the game first. Matching files in {InstallDir} will be backed up before replacement. Other files stay in place." + note,
                box, "Restore selected")) return;
            if (selected.Count == 0) { MessageBox.Show("No categories selected. Nothing changed."); return; }
            var backup = list[picker.SelectedIndex];
            var target = InstallDir;
            // The owner stays disabled while copying, so a second install cannot start against this destination.
            var owner = Application.Current.MainWindow;
            owner.IsEnabled = false;
            Backup? prior;
            try
            {
                prior = await Task.Run(() => Recovery.Transfer(target, backup.Dir, backup, selected, CancellationToken.None));
            }
            finally { owner.IsEnabled = true; }
            DataResult = "Restored and verified " + string.Join(", ", selected.Select(Label)) +
                         (prior != null ? $"\nPrevious files saved in {prior.Dir}" : "");
            LoadExisting();
            Raise(nameof(DataResult));
            MessageBox.Show(DataResult);
        }
        catch (Exception e) { MessageBox.Show($"Restore stopped. Your backup is still in {BackupRoot}.\n{e.Message}"); }

    }
}
