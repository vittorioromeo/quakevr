using System;
using QuakeVR.Installer.Core.Reliefs;

namespace QuakeVR.Installer;

internal static class Program
{
    [STAThread]
    public static void Main(string[] args)
    {
        // The pipe worker needs neither a WPF Application nor its resources.
        if (!ReliefWorker.TryRun(args))
        {
            App.Main();
        }
    }
}
