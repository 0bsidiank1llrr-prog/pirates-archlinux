// cl.exe / link.exe stand-in for the matching build (pirates.vcxproj builds it into build\vc71shim).
//
// The current MSBuild hands every tool its arguments in a UTF-16 response file. cl 13.10 and link 7.10 read response
// files as ANSI only: cl sees one source file named "\xFF\xFE/" and link fails on it. This program sits first on the
// build's PATH under both names, rewrites each @file argument as ANSI, and runs the real tool: the next one of its own
// name further down PATH. Standard handles and the exit code pass through.
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Text;
using System.Text.RegularExpressions;

static class Vc71Shim
{
    static int Main()
    {
        string self = Process.GetCurrentProcess().MainModule.FileName;
        string name = Path.GetFileName(self);
        string own = Path.GetDirectoryName(self).TrimEnd('\\');

        string real = null;
        foreach (string d in (Environment.GetEnvironmentVariable("PATH") ?? "").Split(';'))
        {
            if (d.Trim().Length == 0)
                continue;
            string full;
            try { full = Path.GetFullPath(d.Trim().Trim('"')).TrimEnd('\\'); }
            catch (Exception) { continue; }
            if (string.Equals(full, own, StringComparison.OrdinalIgnoreCase))
                continue;
            string candidate = Path.Combine(full, name);
            if (File.Exists(candidate)) { real = candidate; break; }
        }
        if (real == null)
        {
            Console.Error.WriteLine("vc71shim: no other " + name + " on PATH");
            return 2;
        }

        // The raw command line without argv[0], so the tool's own quoting survives untouched.
        string cmd = Environment.CommandLine;
        int i = 0;
        if (cmd.Length > 0 && cmd[0] == '"')
        {
            i = cmd.IndexOf('"', 1);
            i = i < 0 ? cmd.Length : i + 1;
        }
        else
        {
            while (i < cmd.Length && !char.IsWhiteSpace(cmd[i]))
                i++;
        }
        string tail = cmd.Substring(i);

        var temps = new List<string>();
        tail = Regex.Replace(tail, "(?<=^|\\s)@(?:\"([^\"]+)\"|(\\S+))", m =>
        {
            string path = m.Groups[1].Success ? m.Groups[1].Value : m.Groups[2].Value;
            byte[] raw;
            try { raw = File.ReadAllBytes(path); }
            catch (Exception) { return m.Value; }
            string text;
            if (raw.Length >= 2 && raw[0] == 0xFF && raw[1] == 0xFE)
                text = Encoding.Unicode.GetString(raw, 2, raw.Length - 2);
            else if (raw.Length >= 3 && raw[0] == 0xEF && raw[1] == 0xBB && raw[2] == 0xBF)
                text = Encoding.UTF8.GetString(raw, 3, raw.Length - 3);
            else
                return m.Value;
            string ansi = Path.GetTempFileName();
            File.WriteAllBytes(ansi, Encoding.Default.GetBytes(text));
            temps.Add(ansi);
            return "@\"" + ansi + "\"";
        });

        var psi = new ProcessStartInfo(real, tail) { UseShellExecute = false };
        int code;
        using (Process p = Process.Start(psi))
        {
            p.WaitForExit();
            code = p.ExitCode;
        }
        foreach (string t in temps)
        {
            try { File.Delete(t); } catch (Exception) { }
        }
        return code;
    }
}
