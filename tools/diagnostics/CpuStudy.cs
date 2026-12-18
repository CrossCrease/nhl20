// SPDX-License-Identifier: GPL-2.0-or-later
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Globalization;
using System.IO;
using System.Net;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.RegularExpressions;
using System.Web.Script.Serialization;
using System.Windows.Forms;

namespace CrossCrease.Diagnostics
{
    internal static class CpuStudy
    {
        const string Endpoint = "https://crosscrease.com/dashboard/api/public/diagnostics";
        const string Kind = "avx-reciprocal-v1";
        const string Title = "CrossCrease NHL 20 | CPU diagnostics";
        const string Notice = "Help investigate repeated Online Versus faceoffs on AMD Zen 3 PCs.\n\n" +
            "After the game closes, CrossCrease can run a short CPU test and send your CPU model, " +
            "CPU signature, runtime version, reciprocal math tables and mismatch count to CrossCrease. " +
            "No account, files, saves or gameplay are included. Profiles are private to the development team " +
            "and expire after 30 days.";
        static readonly string Folder = Path.Combine(Environment.GetFolderPath(
            Environment.SpecialFolder.LocalApplicationData), "CrossCrease", "games", "nhl20", "diagnostics");
        static readonly string Preference = Path.Combine(Folder, Kind + ".txt");

        [DllImport("user32.dll")]
        static extern bool SetProcessDpiAwarenessContext(IntPtr context);

        static void SetDpi()
        {
            try { SetProcessDpiAwarenessContext(new IntPtr(-4)); } catch (EntryPointNotFoundException) {}
            Application.EnableVisualStyles();
        }

        internal static int Settings()
        {
            try
            {
                SetDpi();
                string mode = Read(Preference);
                using (var form = new Form { Text = Title, StartPosition = FormStartPosition.CenterScreen,
                    Font = System.Drawing.SystemFonts.MessageBoxFont, FormBorderStyle = FormBorderStyle.FixedDialog,
                    MaximizeBox = false, MinimizeBox = false, AutoSize = true, AutoSizeMode = AutoSizeMode.GrowAndShrink })
                {
                    int unit = form.Font.Height;
                    var stack = new FlowLayoutPanel { AutoSize = true, FlowDirection = FlowDirection.TopDown,
                        WrapContents = false, Padding = new Padding(unit) };
                    stack.Controls.Add(new Label { Text = Notice, AutoSize = true,
                        MaximumSize = new System.Drawing.Size(unit * 26, 0), Margin = new Padding(3,3,3,unit) });
                    var ask = new RadioButton { AutoSize = true, Text = "Ask before each new request",
                        Checked = mode != "always" && mode != "never" };
                    var always = new RadioButton { AutoSize = true, Text = "Send automatically once per new CPU request",
                        Checked = mode == "always" };
                    var off = new RadioButton { AutoSize = true, Text = "Turn off CPU requests and sharing",
                        Checked = mode == "never" };
                    var buttons = new FlowLayoutPanel { AutoSize = true, Margin = new Padding(0,unit,0,0) };
                    var save = new Button { AutoSize = true, Text = "Save", DialogResult = DialogResult.OK };
                    var cancel = new Button { AutoSize = true, Text = "Cancel", DialogResult = DialogResult.Cancel };
                    buttons.Controls.AddRange(new Control[] {save, cancel});
                    stack.Controls.AddRange(new Control[] {ask, always, off, buttons});
                    form.Controls.Add(stack);
                    form.CancelButton = cancel;
                    if (form.ShowDialog() == DialogResult.OK)
                    {
                        Directory.CreateDirectory(Folder);
                        File.WriteAllText(Preference, always.Checked ? "always" : off.Checked ? "never" : "ask");
                    }
                }
                return 0;
            }
            catch (Exception)
            {
                MessageBox.Show("Could not save your CPU sharing preference.", Title);
                return 1;
            }
        }
        static string Read(string path) { return File.Exists(path) ? File.ReadAllText(path) : ""; }

        static string Run(string operation)
        {
            string helper = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "crosscrease-cpu.exe");
            var start = new ProcessStartInfo(helper, operation) {
                UseShellExecute = false, CreateNoWindow = true, RedirectStandardOutput = true
            };
            using (var child = Process.Start(start))
            {
                var output = child.StandardOutput.ReadToEndAsync();
                if (!child.WaitForExit(operation == "probe" ? 3000 : 90000))
                {
                    child.Kill();
                    throw new TimeoutException();
                }
                if (child.ExitCode != 0) throw new InvalidDataException();
                return output.Result.Trim();
            }
        }

        static Dictionary<string, object> Exchange(object payload)
        {
            var json = new JavaScriptSerializer { MaxJsonLength = 100000 };
            var req = (HttpWebRequest)WebRequest.Create(Endpoint);
            req.AllowAutoRedirect = false;
            req.Timeout = req.ReadWriteTimeout = payload == null ? 3000 : 10000;
            req.CachePolicy = new System.Net.Cache.RequestCachePolicy(System.Net.Cache.RequestCacheLevel.NoCacheNoStore);
            if (payload != null)
            {
                byte[] body = Encoding.UTF8.GetBytes(json.Serialize(payload));
                req.Method = "POST";
                req.ContentType = "application/json";
                req.ContentLength = body.Length;
                using (var stream = req.GetRequestStream()) stream.Write(body, 0, body.Length);
            }
            using (var response = (HttpWebResponse)req.GetResponse())
            using (var reader = new StreamReader(response.GetResponseStream()))
            {
                if (response.StatusCode != HttpStatusCode.OK) throw new InvalidDataException();
                char[] buffer = new char[2048];
                int count = reader.ReadBlock(buffer, 0, buffer.Length);
                if (count == buffer.Length) throw new InvalidDataException();
                return json.Deserialize<Dictionary<string, object>>(new string(buffer, 0, count));
            }
        }

        internal static void AfterPlay()
        {
            bool requested = false;
            try
            {
                string mode = Read(Preference);
                if (mode == "never") return;
                string[] info = Run("probe").Split(' ');
                int signature = int.Parse(info[1], CultureInfo.InvariantCulture);
                if (signature < 0xa20f10 || signature > 0xa20f1f ||
                    !Regex.IsMatch(info[0], @"\A(5600X?|5700X|5[678]00X3D|5800(X|XT)?|5900(X|XT)?|5950X)\z"))
                    return;

                Directory.CreateDirectory(Folder);
                using (var guard = File.Open(Path.Combine(Folder, "check.lock"),
                                            FileMode.OpenOrCreate, FileAccess.Write, FileShare.None))
                {
                    ServicePointManager.SecurityProtocol = SecurityProtocolType.Tls12;
                    var offer = Exchange(null)["request"] as Dictionary<string, object>;
                    if (offer == null || (string)offer["game"] != "nhl20" || (string)offer["kind"] != Kind ||
                        ((string)offer["target"] != "all" && (string)offer["target"] != info[0])) return;
                    var needed = offer["needed"] as System.Collections.IList;
                    if (needed == null || !needed.Contains(info[0])) return;
                    string id = (string)offer["id"];
                    if (!Regex.IsMatch(id, @"\A[0-9a-f]{24}\z")) return;
                    string marker = Path.Combine(Folder, Kind + "-" + info[0] + ".last");
                    if (Read(marker) == id) return;
                    bool automatic = mode == "always";
                    if (!automatic) SetDpi();
                    if (!automatic && MessageBox.Show(Notice + "\n\nRun the test and share once for your Ryzen " +
                        info[0] + "?\n\nTo manage future requests, open crosscrease-nhl20.exe directly.",
                        Title, MessageBoxButtons.YesNo, MessageBoxIcon.Question, MessageBoxDefaultButton.Button2) != DialogResult.Yes)
                    {
                        File.WriteAllText(marker, id);
                        return;
                    }
                    requested = !automatic;
                    string[] lines = Run("measure").Split('\n');
                    if (lines.Length != 2 || lines[1].Length != 98304) throw new InvalidDataException();
                    byte[] table = new byte[49152];
                    for (int i = 0; i < table.Length; i += 4)
                    {
                        uint value = uint.Parse(lines[1].Substring(i * 2, 8), NumberStyles.HexNumber,
                                                CultureInfo.InvariantCulture);
                        Buffer.BlockCopy(BitConverter.GetBytes(value), 0, table, i, 4);
                    }
                    if (Read(Preference) != mode) return;
                    var result = Exchange(new {
                        request = id, game = "nhl20", kind = Kind, model = info[0], signature = signature,
                        version = Read(Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "VERSION")).Trim(),
                        mismatches = long.Parse(lines[0], CultureInfo.InvariantCulture),
                        table = Convert.ToBase64String(table)
                    });
                    if ((bool)result["accepted"]) File.WriteAllText(marker, id);
                }
            }
            catch (Exception)
            {
                if (requested) MessageBox.Show("CrossCrease could not confirm the upload. You can try again after another game.", Title);
            }
        }
    }
}
