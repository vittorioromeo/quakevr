using System.ComponentModel;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace QuakeVR.Installer.Core.Reliefs;

/// <summary>Private mode of Setup and qvr-setup. Only pixels cross the pipes. The installer remains
/// the sole owner of files, even if a driver hangs or crashes during a prediction.</summary>
public static class ReliefWorker
{
    internal const string Switch = "--qvr-relief-worker";

    public static bool TryRun(string[] args)
    {
        if (args is not [Switch, "DirectML" or "CPU"])
        {
            return false;
        }
        using var input = new BinaryReader(Console.OpenStandardInput());
        using var output = new BinaryWriter(Console.OpenStandardOutput());
        try
        {
            void Send(string status)
            {
                output.Write(status);
                output.Flush();
            }
            using var models = new ReliefMaker.Models(args[1] == "DirectML", Send);
            Send("ready");
            while (true)
            {
                var width = input.ReadInt32();
                if (width <= 0)
                {
                    break;
                }
                var height = input.ReadInt32();
                var rgb = new byte[checked(width * height * 3)];
                input.BaseStream.ReadExactly(rgb);
                try
                {
                    var normal = models.Predict(true, rgb, width, height);
                    var depth = models.Predict(false, rgb, width, height);
                    Send("ok");
                    output.Write(MemoryMarshal.AsBytes(normal.AsSpan()));
                    output.Write(MemoryMarshal.AsBytes(depth.AsSpan()));
                    output.Flush();
                }
                catch (InvalidDataException e)
                {
                    // A bad prediction only skips this texture. The sessions are still usable.
                    Send("invalid");
                    Send(e.Message);
                }
            }
        }
        catch (IOException) { } // Parent closed its pipe.
        catch (Exception e)
        {
            try
            {
                output.Write($"{e.GetType().Name}: {e.Message.Split('\n')[0].Trim()}");
                output.Flush();
            }
            catch (IOException) { }
        }
        return true;
    }
}

internal sealed class ReliefWorkerException(string message, Exception? cause = null) : Exception(message, cause);

internal sealed class ReliefSession(Action<string, bool> report, CancellationToken ct,
    TimeSpan? loadTimeout = null) : IDisposable
{
    private Process? worker;
    public string Device { get; private set; } = "CPU";
    private readonly TimeSpan timeout = loadTimeout ?? TimeSpan.FromSeconds(60);

    public void Start(bool forceCpu)
    {
        Device = forceCpu ? "CPU" : "DirectML";
        try
        {
            Load();
        }
        catch (ReliefWorkerException e) when (!forceCpu)
        {
            RetryCpu(e);
        }
    }

    private void RetryCpu(ReliefWorkerException error)
    {
        Stop();
        ct.ThrowIfCancellationRequested();
        report($"DirectML failed ({error.Message}). Retrying on CPU.", true);
        Device = "CPU";
        Load();
    }

    private void Load()
    {
        ct.ThrowIfCancellationRequested();
        var clock = Stopwatch.StartNew();
        var info = new ProcessStartInfo(Environment.ProcessPath ?? throw new ReliefWorkerException("Cannot locate Setup"))
        {
            UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardInput = true, RedirectStandardOutput = true
        };
        // Also support 'dotnet qvr-setup.dll'. A published single-file app launches itself directly.
        if (Path.GetFileNameWithoutExtension(info.FileName).Equals("dotnet", StringComparison.OrdinalIgnoreCase))
        {
            info.ArgumentList.Add(Environment.GetCommandLineArgs()[0]);
        }
        info.ArgumentList.Add(ReliefWorker.Switch);
        info.ArgumentList.Add(Device);
        report($"Starting {Device} worker ({timeout.TotalSeconds:0.#} s initialization limit)", false);
        try
        {
            worker = Process.Start(info) ?? throw new ReliefWorkerException("Cannot start relief worker");
        }
        catch (Win32Exception e)
        {
            throw new ReliefWorkerException(e.Message, e);
        }
        Exchange(worker, timeout, (reader, _) =>
        {
            while (true)
            {
                var status = reader.ReadString();
                if (status == "ready")
                {
                    return true;
                }
                if (status is not ("normal" or "height"))
                {
                    throw new ReliefWorkerException(status);
                }
                report($"Loading {Device} {status} model ({clock.Elapsed.TotalSeconds:0.0} s elapsed)", false);
            }
        });
        report($"{Device} models ready in {clock.Elapsed.TotalSeconds:0.0} s", false);
    }

    public (float[], float[]) Predict(byte[] rgb, int width, int height)
    {
        (float[], float[]) Run() => Exchange(worker!, TimeSpan.FromMinutes(5), (reader, writer) =>
        {
            writer.Write(width);
            writer.Write(height);
            writer.Write(rgb);
            writer.Flush();
            var status = reader.ReadString();
            if (status == "invalid")
            {
                throw new InvalidDataException(reader.ReadString());
            }
            if (status != "ok")
            {
                throw new ReliefWorkerException(status);
            }
            float[] Read()
            {
                var result = new float[rgb.Length];
                reader.BaseStream.ReadExactly(MemoryMarshal.AsBytes(result.AsSpan()));
                return result;
            }
            return (Read(), Read());
        });
        try
        {
            return Run();
        }
        catch (ReliefWorkerException e) when (Device == "DirectML")
        {
            RetryCpu(e);
            return Run();
        }
    }

    // Redirected anonymous pipes use blocking reads on Windows. Bound the whole exchange including
    // writes. Killing the child closes the other ends, releasing even a blocked ReadExactly.
    private T Exchange<T>(Process child, TimeSpan limit, Func<BinaryReader, BinaryWriter, T> operation)
    {
        ct.ThrowIfCancellationRequested();
        var input = child.StandardOutput.BaseStream;
        var output = child.StandardInput.BaseStream;
        var task = Task.Run(() =>
        {
            using var reader = new BinaryReader(input, System.Text.Encoding.UTF8, leaveOpen: true);
            using var writer = new BinaryWriter(output, System.Text.Encoding.UTF8, leaveOpen: true);
            return operation(reader, writer);
        });
        try
        {
            return task.WaitAsync(limit, ct).GetAwaiter().GetResult();
        }
        catch (IOException ex)
        {
            throw new ReliefWorkerException($"{Device} worker disconnected: {ex.Message}", ex);
        }
        catch (OperationCanceledException) when (ct.IsCancellationRequested)
        {
            Stop();
            throw;
        }
        catch (TimeoutException ex)
        {
            Stop();
            throw new ReliefWorkerException($"{Device} timed out after {limit.TotalSeconds:0.#} s", ex);
        }
    }

    private void Stop()
    {
        if (worker is not { } child)
        {
            return;
        }
        worker = null;
        using (child)
        {
            try
            {
                if (!child.HasExited)
                {
                    child.Kill();
                    child.WaitForExit(2000);
                }
            }
            catch (InvalidOperationException) { } // Exited concurrently.
            catch (Win32Exception e)
            {
                if (!child.HasExited)
                {
                    report($"Could not stop {Device} worker: {e.Message}", true);
                }
            }
            finally
            {
                child.StandardOutput.Dispose();
                child.StandardInput.Dispose();
            }
        }
    }

    public void Dispose()
    {
        if (worker is { } child && !ct.IsCancellationRequested)
        {
            // An idle worker exits on EOF, disposing both sessions. Never wait indefinitely for a driver.
            try
            {
                child.StandardInput.Close();
                child.WaitForExit(500);
            }
            catch (IOException) { }
        }
        Stop();
    }
}
