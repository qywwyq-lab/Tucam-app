using System;
using System.Drawing;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;

namespace NativeMicReverb
{
    internal static class Program
    {
        [STAThread]
        private static void Main()
        {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new MainForm());
        }
    }

    internal sealed class MainForm : Form
    {
        private readonly Button startButton;
        private readonly Button stopButton;
        private readonly Label statusLabel;
        private readonly Label peakLabel;
        private readonly Label latencyLabel;
        private readonly ReverbSettings settings;
        private readonly System.Windows.Forms.Timer timer;
        private Button[] presetButtons;
        private WasapiReverbMonitor monitor;
        private string activePresetName = "Vocal Room";
        private bool applyingPreset;

        private TrackBar inputGain;
        private TrackBar outputGain;
        private TrackBar dry;
        private TrackBar wet;
        private TrackBar decay;
        private TrackBar preDelay;
        private TrackBar damping;
        private TrackBar width;
        private TrackBar bufferMs;

        private static readonly ReverbPreset[] Presets = new ReverbPreset[]
        {
            new ReverbPreset("Vocal Room", 1.00f, 0.90f, 0.74f, 0.34f, 2.2f, 22, 0.50f, 0.72f, 10),
            new ReverbPreset("Small Room", 1.00f, 0.92f, 0.82f, 0.24f, 1.1f, 10, 0.38f, 0.45f, 8),
            new ReverbPreset("Studio Plate", 1.00f, 0.86f, 0.68f, 0.42f, 2.9f, 36, 0.32f, 0.82f, 10),
            new ReverbPreset("Warm Hall", 1.00f, 0.78f, 0.62f, 0.48f, 4.4f, 54, 0.62f, 0.90f, 12),
            new ReverbPreset("Cathedral", 0.95f, 0.72f, 0.50f, 0.58f, 6.8f, 84, 0.74f, 1.00f, 14),
            new ReverbPreset("Dry Check", 1.00f, 0.90f, 1.00f, 0.00f, 0.8f, 0, 0.25f, 0.20f, 8)
        };

        public MainForm()
        {
            Text = "Native Mic Reverb Monitor";
            MinimumSize = new Size(760, 520);
            Size = new Size(860, 620);
            BackColor = Color.FromArgb(22, 28, 27);
            ForeColor = Color.FromArgb(236, 244, 240);
            Font = new Font("Microsoft YaHei UI", 9F, FontStyle.Regular);

            settings = new ReverbSettings();

            TableLayoutPanel root = new TableLayoutPanel();
            root.Dock = DockStyle.Fill;
            root.Padding = new Padding(18);
            root.RowCount = 5;
            root.ColumnCount = 1;
            root.RowStyles.Add(new RowStyle(SizeType.Absolute, 82));
            root.RowStyles.Add(new RowStyle(SizeType.Absolute, 54));
            root.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
            root.RowStyles.Add(new RowStyle(SizeType.Absolute, 54));
            root.RowStyles.Add(new RowStyle(SizeType.Absolute, 32));
            Controls.Add(root);

            Label title = new Label();
            title.Text = "原生低延迟麦克风混响监听器";
            title.Dock = DockStyle.Top;
            title.Height = 34;
            title.Font = new Font(Font.FontFamily, 18F, FontStyle.Bold);
            title.ForeColor = Color.FromArgb(126, 214, 178);

            Label subtitle = new Label();
            subtitle.Text = "默认麦克风输入 -> WASAPI 低延迟处理 -> 默认播放设备输出。请使用有线耳机，先把音量调低。";
            subtitle.Dock = DockStyle.Top;
            subtitle.Height = 28;
            subtitle.ForeColor = Color.FromArgb(157, 176, 170);

            Panel header = new Panel();
            header.Dock = DockStyle.Fill;
            header.Controls.Add(subtitle);
            header.Controls.Add(title);
            root.Controls.Add(header, 0, 0);

            FlowLayoutPanel presetPanel = new FlowLayoutPanel();
            presetPanel.Dock = DockStyle.Fill;
            presetPanel.FlowDirection = FlowDirection.LeftToRight;
            presetPanel.WrapContents = true;
            presetPanel.Padding = new Padding(0, 8, 0, 4);
            root.Controls.Add(presetPanel, 0, 1);

            presetButtons = new Button[Presets.Length];
            for (int i = 0; i < Presets.Length; i++)
            {
                ReverbPreset preset = Presets[i];
                Button button = MakePresetButton(preset.Name);
                button.Click += delegate { ApplyPreset(preset); };
                presetButtons[i] = button;
                presetPanel.Controls.Add(button);
            }

            TableLayoutPanel grid = new TableLayoutPanel();
            grid.Dock = DockStyle.Fill;
            grid.ColumnCount = 2;
            grid.RowCount = 1;
            grid.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 50));
            grid.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 50));
            root.Controls.Add(grid, 0, 2);

            Panel left = MakePanel();
            Panel right = MakePanel();
            grid.Controls.Add(left, 0, 0);
            grid.Controls.Add(right, 1, 0);

            inputGain = AddSlider(left, "输入增益", 0, 200, 100, delegate(int v) { settings.InputGain = v / 100f; }, "x100");
            outputGain = AddSlider(left, "输出增益", 0, 200, 85, delegate(int v) { settings.OutputGain = v / 100f; }, "x100");
            dry = AddSlider(left, "原声比例", 0, 100, 72, delegate(int v) { settings.Dry = v / 100f; }, "%");
            wet = AddSlider(left, "混响比例", 0, 100, 35, delegate(int v) { settings.Wet = v / 100f; }, "%");
            bufferMs = AddSlider(left, "内部缓冲", 2, 60, 10, delegate(int v) { settings.BufferMs = v; }, "ms");

            decay = AddSlider(right, "混响长度", 2, 80, 22, delegate(int v) { settings.DecaySeconds = v / 10f; }, "x0.1s");
            preDelay = AddSlider(right, "预延迟", 0, 120, 18, delegate(int v) { settings.PreDelayMs = v; }, "ms");
            damping = AddSlider(right, "尾音阻尼", 0, 100, 55, delegate(int v) { settings.Damping = v / 100f; }, "%");
            width = AddSlider(right, "空间宽度", 0, 100, 75, delegate(int v) { settings.Width = v / 100f; }, "%");
            ApplyPreset(Presets[0]);

            FlowLayoutPanel transport = new FlowLayoutPanel();
            transport.Dock = DockStyle.Fill;
            transport.FlowDirection = FlowDirection.LeftToRight;
            transport.WrapContents = false;
            transport.Padding = new Padding(0, 8, 0, 0);
            root.Controls.Add(transport, 0, 3);

            startButton = MakeButton("启动监听", Color.FromArgb(126, 214, 178), Color.FromArgb(8, 19, 16));
            stopButton = MakeButton("停止", Color.FromArgb(95, 35, 34), Color.FromArgb(255, 218, 214));
            stopButton.Enabled = false;
            startButton.Click += delegate { StartMonitor(); };
            stopButton.Click += delegate { StopMonitor(); };
            transport.Controls.Add(startButton);
            transport.Controls.Add(stopButton);

            statusLabel = new Label();
            statusLabel.Text = "未启动";
            statusLabel.AutoSize = false;
            statusLabel.Width = 300;
            statusLabel.Height = 34;
            statusLabel.TextAlign = ContentAlignment.MiddleLeft;
            statusLabel.ForeColor = Color.FromArgb(157, 176, 170);
            transport.Controls.Add(statusLabel);

            FlowLayoutPanel footer = new FlowLayoutPanel();
            footer.Dock = DockStyle.Fill;
            footer.FlowDirection = FlowDirection.LeftToRight;
            footer.WrapContents = false;
            root.Controls.Add(footer, 0, 4);

            peakLabel = MakeFooterLabel("输入电平: -inf dB", 180);
            latencyLabel = MakeFooterLabel("延迟: 等待启动", 420);
            footer.Controls.Add(peakLabel);
            footer.Controls.Add(latencyLabel);

            timer = new System.Windows.Forms.Timer();
            timer.Interval = 120;
            timer.Tick += delegate { UpdateMeter(); };
            timer.Start();

            FormClosing += delegate { StopMonitor(); };
        }

        private Panel MakePanel()
        {
            Panel panel = new Panel();
            panel.Dock = DockStyle.Fill;
            panel.Padding = new Padding(12);
            panel.BackColor = Color.FromArgb(30, 38, 37);
            panel.Margin = new Padding(0, 0, 12, 0);
            return panel;
        }

        private Button MakeButton(string text, Color back, Color fore)
        {
            Button button = new Button();
            button.Text = text;
            button.Width = 110;
            button.Height = 36;
            button.FlatStyle = FlatStyle.Flat;
            button.FlatAppearance.BorderColor = Color.FromArgb(55, 68, 65);
            button.BackColor = back;
            button.ForeColor = fore;
            button.Margin = new Padding(0, 0, 10, 0);
            return button;
        }

        private Button MakePresetButton(string text)
        {
            Button button = MakeButton(text, Color.FromArgb(30, 38, 37), Color.FromArgb(236, 244, 240));
            button.Width = 118;
            button.Height = 34;
            return button;
        }

        private Label MakeFooterLabel(string text, int width)
        {
            Label label = new Label();
            label.Text = text;
            label.Width = width;
            label.Height = 24;
            label.ForeColor = Color.FromArgb(157, 176, 170);
            label.TextAlign = ContentAlignment.MiddleLeft;
            return label;
        }

        private TrackBar AddSlider(Control parent, string title, int min, int max, int value, Action<int> onChange, string unit)
        {
            Panel row = new Panel();
            row.Dock = DockStyle.Top;
            row.Height = 64;
            row.Padding = new Padding(2, 4, 2, 4);

            Label label = new Label();
            label.Dock = DockStyle.Top;
            label.Height = 22;
            label.ForeColor = Color.FromArgb(236, 244, 240);
            label.TextAlign = ContentAlignment.MiddleLeft;

            TrackBar slider = new TrackBar();
            slider.Dock = DockStyle.Top;
            slider.Minimum = min;
            slider.Maximum = max;
            slider.TickFrequency = Math.Max(1, (max - min) / 8);
            slider.Value = value;
            slider.Height = 36;

            Action updateLabel = delegate
            {
                label.Text = title + ": " + FormatSliderValue(slider.Value, unit);
            };

            slider.ValueChanged += delegate
            {
                onChange(slider.Value);
                updateLabel();
                if (!applyingPreset) activePresetName = "Custom";
                ApplySettings();
                UpdatePresetButtons();
            };

            row.Controls.Add(slider);
            row.Controls.Add(label);
            parent.Controls.Add(row);
            row.BringToFront();
            updateLabel();
            onChange(value);
            return slider;
        }

        private void ApplyPreset(ReverbPreset preset)
        {
            applyingPreset = true;
            SetTrack(inputGain, (int)Math.Round(preset.InputGain * 100));
            SetTrack(outputGain, (int)Math.Round(preset.OutputGain * 100));
            SetTrack(dry, (int)Math.Round(preset.Dry * 100));
            SetTrack(wet, (int)Math.Round(preset.Wet * 100));
            SetTrack(decay, (int)Math.Round(preset.DecaySeconds * 10));
            SetTrack(preDelay, (int)Math.Round(preset.PreDelayMs));
            SetTrack(damping, (int)Math.Round(preset.Damping * 100));
            SetTrack(width, (int)Math.Round(preset.Width * 100));
            SetTrack(bufferMs, (int)Math.Round(preset.BufferMs));
            applyingPreset = false;
            activePresetName = preset.Name;
            ApplySettings();
            UpdatePresetButtons();
        }

        private static void SetTrack(TrackBar slider, int value)
        {
            if (slider == null) return;
            if (value < slider.Minimum) value = slider.Minimum;
            if (value > slider.Maximum) value = slider.Maximum;
            slider.Value = value;
        }

        private void UpdatePresetButtons()
        {
            if (presetButtons == null) return;
            for (int i = 0; i < presetButtons.Length; i++)
            {
                bool active = Presets[i].Name == activePresetName;
                presetButtons[i].BackColor = active ? Color.FromArgb(126, 214, 178) : Color.FromArgb(30, 38, 37);
                presetButtons[i].ForeColor = active ? Color.FromArgb(8, 19, 16) : Color.FromArgb(236, 244, 240);
            }
        }

        private static string FormatSliderValue(int value, string unit)
        {
            if (unit == "x100") return (value / 100.0).ToString("0.00") + "x";
            if (unit == "x0.1s") return (value / 10.0).ToString("0.0") + " s";
            return value.ToString() + " " + unit;
        }

        private void StartMonitor()
        {
            try
            {
                StopMonitor();
                monitor = new WasapiReverbMonitor(settings.Clone(), SetStatusFromAudio);
                monitor.Start();
                startButton.Enabled = false;
                stopButton.Enabled = true;
                statusLabel.Text = "监听运行中";
            }
            catch (Exception ex)
            {
                StopMonitor();
                MessageBox.Show(this, ex.Message, "启动失败", MessageBoxButtons.OK, MessageBoxIcon.Error);
                statusLabel.Text = "启动失败";
            }
        }

        private void StopMonitor()
        {
            if (monitor != null)
            {
                monitor.Dispose();
                monitor = null;
            }
            if (startButton != null) startButton.Enabled = true;
            if (stopButton != null) stopButton.Enabled = false;
            if (statusLabel != null) statusLabel.Text = "未启动";
        }

        private void ApplySettings()
        {
            if (monitor != null) monitor.UpdateSettings(settings.Clone());
        }

        private void UpdateMeter()
        {
            if (monitor == null)
            {
                peakLabel.Text = "输入电平: -inf dB";
                latencyLabel.Text = "延迟: 等待启动";
                return;
            }

            float db = monitor.PeakDb;
            peakLabel.Text = "输入电平: " + (db < -90 ? "-inf" : db.ToString("0.0")) + " dB";
            latencyLabel.Text = "延迟: WASAPI " + monitor.DeviceLatencyMs.ToString("0.0") +
                " ms, 内部缓冲 " + settings.BufferMs.ToString("0") + " ms";
        }

        private void SetStatusFromAudio(string text)
        {
            if (IsDisposed) return;
            try
            {
                BeginInvoke((MethodInvoker)delegate
                {
                    if (statusLabel != null) statusLabel.Text = text;
                });
            }
            catch
            {
            }
        }
    }

    internal sealed class ReverbSettings
    {
        public float InputGain = 1.0f;
        public float OutputGain = 0.85f;
        public float Dry = 0.72f;
        public float Wet = 0.35f;
        public float DecaySeconds = 2.2f;
        public float PreDelayMs = 18.0f;
        public float Damping = 0.55f;
        public float Width = 0.75f;
        public float BufferMs = 10.0f;

        public ReverbSettings Clone()
        {
            return (ReverbSettings)MemberwiseClone();
        }
    }

    internal sealed class ReverbPreset
    {
        public readonly string Name;
        public readonly float InputGain;
        public readonly float OutputGain;
        public readonly float Dry;
        public readonly float Wet;
        public readonly float DecaySeconds;
        public readonly float PreDelayMs;
        public readonly float Damping;
        public readonly float Width;
        public readonly float BufferMs;

        public ReverbPreset(string name, float inputGain, float outputGain, float dry, float wet, float decaySeconds, float preDelayMs, float damping, float width, float bufferMs)
        {
            Name = name;
            InputGain = inputGain;
            OutputGain = outputGain;
            Dry = dry;
            Wet = wet;
            DecaySeconds = decaySeconds;
            PreDelayMs = preDelayMs;
            Damping = damping;
            Width = width;
            BufferMs = bufferMs;
        }
    }

    internal sealed class WasapiReverbMonitor : IDisposable
    {
        private readonly Action<string> status;
        private readonly object settingsLock = new object();
        private ReverbSettings settings;

        private IMMDevice captureDevice;
        private IMMDevice renderDevice;
        private IAudioClient captureClient;
        private IAudioClient renderClient;
        private IAudioCaptureClient capture;
        private IAudioRenderClient render;
        private WaveFormat captureFormat;
        private WaveFormat renderFormat;
        private AutoResetEvent captureEvent;
        private AutoResetEvent renderEvent;
        private Thread captureThread;
        private Thread renderThread;
        private volatile bool running;
        private SampleRing ring;
        private ReverbEngine reverb;
        private uint renderBufferFrames;
        private double sampleRatio;
        private float resampleA;
        private float resampleB;
        private double resampleFrac;
        private bool resamplerReady;
        private volatile float peakDb = -100.0f;
        private volatile float deviceLatencyMs;

        public WasapiReverbMonitor(ReverbSettings initialSettings, Action<string> statusCallback)
        {
            settings = initialSettings;
            status = statusCallback;
        }

        public float PeakDb
        {
            get { return peakDb; }
        }

        public float DeviceLatencyMs
        {
            get { return deviceLatencyMs; }
        }

        public void UpdateSettings(ReverbSettings next)
        {
            lock (settingsLock)
            {
                settings = next;
            }
        }

        public void Start()
        {
            Guid audioClientGuid = typeof(IAudioClient).GUID;
            Guid captureGuid = typeof(IAudioCaptureClient).GUID;
            Guid renderGuid = typeof(IAudioRenderClient).GUID;
            Guid sessionGuid = Guid.Empty;

            IMMDeviceEnumerator enumerator = (IMMDeviceEnumerator)new MMDeviceEnumerator();
            ThrowIfFailed(enumerator.GetDefaultAudioEndpoint(EDataFlow.eCapture, ERole.eMultimedia, out captureDevice), "无法取得默认麦克风");
            ThrowIfFailed(enumerator.GetDefaultAudioEndpoint(EDataFlow.eRender, ERole.eMultimedia, out renderDevice), "无法取得默认播放设备");

            object captureClientObj;
            object renderClientObj;
            ThrowIfFailed(captureDevice.Activate(ref audioClientGuid, ClsCtx.ALL, IntPtr.Zero, out captureClientObj), "无法打开麦克风音频客户端");
            ThrowIfFailed(renderDevice.Activate(ref audioClientGuid, ClsCtx.ALL, IntPtr.Zero, out renderClientObj), "无法打开播放音频客户端");
            captureClient = (IAudioClient)captureClientObj;
            renderClient = (IAudioClient)renderClientObj;

            IntPtr captureFormatPtr;
            IntPtr renderFormatPtr;
            ThrowIfFailed(captureClient.GetMixFormat(out captureFormatPtr), "无法读取麦克风格式");
            ThrowIfFailed(renderClient.GetMixFormat(out renderFormatPtr), "无法读取播放格式");
            captureFormat = WaveFormat.FromPointer(captureFormatPtr);
            renderFormat = WaveFormat.FromPointer(renderFormatPtr);

            if (!captureFormat.CanConvertToFloat)
                throw new InvalidOperationException("麦克风格式暂不支持: " + captureFormat.Description);
            if (!renderFormat.CanWriteFromFloat)
                throw new InvalidOperationException("播放格式暂不支持: " + renderFormat.Description);

            long requestedBuffer = Math.Max(3, (int)settings.BufferMs) * 10000L;
            AudioClientStreamFlags flags = AudioClientStreamFlags.EventCallback | AudioClientStreamFlags.NoPersist;
            int hrCapture = captureClient.Initialize(AudioClientShareMode.Shared, flags, requestedBuffer, 0, captureFormatPtr, ref sessionGuid);
            if (hrCapture != 0)
            {
                hrCapture = captureClient.Initialize(AudioClientShareMode.Shared, flags, 300000, 0, captureFormatPtr, ref sessionGuid);
            }
            ThrowIfFailed(hrCapture, "初始化麦克风 WASAPI 失败");

            int hrRender = renderClient.Initialize(AudioClientShareMode.Shared, flags, requestedBuffer, 0, renderFormatPtr, ref sessionGuid);
            if (hrRender != 0)
            {
                hrRender = renderClient.Initialize(AudioClientShareMode.Shared, flags, 300000, 0, renderFormatPtr, ref sessionGuid);
            }
            ThrowIfFailed(hrRender, "初始化播放 WASAPI 失败");

            Marshal.FreeCoTaskMem(captureFormatPtr);
            Marshal.FreeCoTaskMem(renderFormatPtr);

            captureEvent = new AutoResetEvent(false);
            renderEvent = new AutoResetEvent(false);
            ThrowIfFailed(captureClient.SetEventHandle(captureEvent.SafeWaitHandle.DangerousGetHandle()), "设置麦克风事件失败");
            ThrowIfFailed(renderClient.SetEventHandle(renderEvent.SafeWaitHandle.DangerousGetHandle()), "设置播放事件失败");

            object captureService;
            object renderService;
            ThrowIfFailed(captureClient.GetService(ref captureGuid, out captureService), "无法取得麦克风缓冲接口");
            ThrowIfFailed(renderClient.GetService(ref renderGuid, out renderService), "无法取得播放缓冲接口");
            capture = (IAudioCaptureClient)captureService;
            render = (IAudioRenderClient)renderService;

            ThrowIfFailed(renderClient.GetBufferSize(out renderBufferFrames), "无法取得播放缓冲大小");
            long captureLatency;
            long renderLatency;
            captureClient.GetStreamLatency(out captureLatency);
            renderClient.GetStreamLatency(out renderLatency);
            deviceLatencyMs = (float)((captureLatency + renderLatency) / 10000.0);

            ring = new SampleRing(Math.Max(captureFormat.SampleRate * 2, 48000));
            reverb = new ReverbEngine(renderFormat.SampleRate);
            sampleRatio = (double)captureFormat.SampleRate / (double)renderFormat.SampleRate;

            PrimeRenderBuffer();

            running = true;
            captureThread = new Thread(CaptureLoop);
            renderThread = new Thread(RenderLoop);
            captureThread.IsBackground = true;
            renderThread.IsBackground = true;
            captureThread.Priority = ThreadPriority.Highest;
            renderThread.Priority = ThreadPriority.Highest;

            ThrowIfFailed(captureClient.Start(), "启动麦克风失败");
            ThrowIfFailed(renderClient.Start(), "启动播放失败");
            captureThread.Start();
            renderThread.Start();

            status("监听运行中");
        }

        public void Dispose()
        {
            running = false;
            if (captureEvent != null) captureEvent.Set();
            if (renderEvent != null) renderEvent.Set();

            try { if (captureClient != null) captureClient.Stop(); } catch { }
            try { if (renderClient != null) renderClient.Stop(); } catch { }

            if (captureThread != null && captureThread.IsAlive) captureThread.Join(500);
            if (renderThread != null && renderThread.IsAlive) renderThread.Join(500);

            if (captureEvent != null) captureEvent.Dispose();
            if (renderEvent != null) renderEvent.Dispose();

            ReleaseCom(capture);
            ReleaseCom(render);
            ReleaseCom(captureClient);
            ReleaseCom(renderClient);
            ReleaseCom(captureDevice);
            ReleaseCom(renderDevice);
        }

        private void PrimeRenderBuffer()
        {
            IntPtr data;
            ThrowIfFailed(render.GetBuffer(renderBufferFrames, out data), "无法预填播放缓冲");
            ZeroBuffer(data, (int)renderBufferFrames, renderFormat);
            ThrowIfFailed(render.ReleaseBuffer(renderBufferFrames, AudioClientBufferFlags.Silent), "无法提交预填播放缓冲");
        }

        private void CaptureLoop()
        {
            IntPtr mmcss = IntPtr.Zero;
            try
            {
                mmcss = NativeMethods.EnableProAudioThread();
                while (running)
                {
                    captureEvent.WaitOne(50);
                    if (!running) break;
                    DrainCapturePackets();
                }
            }
            catch (Exception ex)
            {
                status("麦克风线程停止: " + ex.Message);
                running = false;
            }
            finally
            {
                NativeMethods.DisableProAudioThread(mmcss);
            }
        }

        private void RenderLoop()
        {
            IntPtr mmcss = IntPtr.Zero;
            try
            {
                mmcss = NativeMethods.EnableProAudioThread();
                while (running)
                {
                    renderEvent.WaitOne(50);
                    if (!running) break;
                    FillRenderBuffer();
                }
            }
            catch (Exception ex)
            {
                status("播放线程停止: " + ex.Message);
                running = false;
            }
            finally
            {
                NativeMethods.DisableProAudioThread(mmcss);
            }
        }

        private void DrainCapturePackets()
        {
            uint packetFrames;
            ThrowIfFailed(capture.GetNextPacketSize(out packetFrames), "读取麦克风包大小失败");
            while (packetFrames > 0)
            {
                IntPtr data;
                uint frames;
                AudioClientBufferFlags flags;
                ulong devicePosition;
                ulong qpcPosition;
                ThrowIfFailed(capture.GetBuffer(out data, out frames, out flags, out devicePosition, out qpcPosition), "读取麦克风缓冲失败");
                PushCaptureFrames(data, (int)frames, (flags & AudioClientBufferFlags.Silent) != 0);
                ThrowIfFailed(capture.ReleaseBuffer(frames), "释放麦克风缓冲失败");
                ThrowIfFailed(capture.GetNextPacketSize(out packetFrames), "读取麦克风包大小失败");
            }
        }

        private void FillRenderBuffer()
        {
            uint padding;
            ThrowIfFailed(renderClient.GetCurrentPadding(out padding), "读取播放 padding 失败");
            uint available = renderBufferFrames - padding;
            if (available == 0) return;

            IntPtr data;
            ThrowIfFailed(render.GetBuffer(available, out data), "取得播放缓冲失败");
            WriteRenderFrames(data, (int)available);
            ThrowIfFailed(render.ReleaseBuffer(available, AudioClientBufferFlags.None), "提交播放缓冲失败");
        }

        private unsafe void PushCaptureFrames(IntPtr data, int frames, bool silent)
        {
            if (silent || data == IntPtr.Zero)
            {
                ring.PushZeros(frames);
                peakDb = -100.0f;
                return;
            }

            byte* basePtr = (byte*)data.ToPointer();
            float peak = 0;
            for (int frame = 0; frame < frames; frame++)
            {
                float value = captureFormat.ReadMonoSample(basePtr + frame * captureFormat.BlockAlign);
                float abs = Math.Abs(value);
                if (abs > peak) peak = abs;
                ring.Push(value);
            }
            peakDb = peak <= 0.00001f ? -100.0f : 20.0f * (float)Math.Log10(peak);
        }

        private unsafe void WriteRenderFrames(IntPtr data, int frames)
        {
            ReverbSettings localSettings;
            lock (settingsLock)
            {
                localSettings = settings.Clone();
            }

            int targetCaptureSamples = Math.Max(2, (int)(captureFormat.SampleRate * Math.Max(1, localSettings.BufferMs) / 1000.0));
            int maxCaptureSamples = targetCaptureSamples + captureFormat.SampleRate / 20;
            int count = ring.Count;
            if (count > maxCaptureSamples)
            {
                ring.Drop(count - targetCaptureSamples);
                resamplerReady = false;
            }

            reverb.SetSettings(localSettings);

            byte* basePtr = (byte*)data.ToPointer();
            for (int frame = 0; frame < frames; frame++)
            {
                float input = ReadResampledInput(targetCaptureSamples) * localSettings.InputGain;
                float left;
                float right;
                reverb.Process(input, out left, out right);
                left = Clamp(left * localSettings.OutputGain);
                right = Clamp(right * localSettings.OutputGain);

                byte* framePtr = basePtr + frame * renderFormat.BlockAlign;
                renderFormat.WriteFrame(framePtr, left, right);
            }
        }

        private float ReadResampledInput(int targetSamples)
        {
            if (!resamplerReady)
            {
                if (ring.Count < targetSamples) return 0.0f;
                resampleA = ring.Pop();
                resampleB = ring.Pop();
                resampleFrac = 0.0;
                resamplerReady = true;
            }

            float output = resampleA + (float)((resampleB - resampleA) * resampleFrac);
            resampleFrac += sampleRatio;
            while (resampleFrac >= 1.0)
            {
                resampleA = resampleB;
                if (!ring.TryPop(out resampleB))
                {
                    resamplerReady = false;
                    resampleB = 0.0f;
                    break;
                }
                resampleFrac -= 1.0;
            }
            return output;
        }

        private static void ThrowIfFailed(int hr, string message)
        {
            if (hr != 0)
            {
                Marshal.ThrowExceptionForHR(hr);
            }
        }

        private static void ReleaseCom(object obj)
        {
            if (obj != null && Marshal.IsComObject(obj))
            {
                try { Marshal.ReleaseComObject(obj); } catch { }
            }
        }

        private unsafe static void ZeroBuffer(IntPtr data, int frames, WaveFormat format)
        {
            byte* ptr = (byte*)data.ToPointer();
            int bytes = frames * format.BlockAlign;
            for (int i = 0; i < bytes; i++) ptr[i] = 0;
        }

        private static float Clamp(float value)
        {
            if (value > 1.0f) return 1.0f;
            if (value < -1.0f) return -1.0f;
            return value;
        }
    }

    internal sealed class SampleRing
    {
        private readonly float[] buffer;
        private readonly object gate = new object();
        private int read;
        private int write;
        private int count;

        public SampleRing(int capacity)
        {
            buffer = new float[Math.Max(1024, capacity)];
        }

        public int Count
        {
            get
            {
                lock (gate) return count;
            }
        }

        public void Push(float value)
        {
            lock (gate)
            {
                buffer[write] = value;
                write = (write + 1) % buffer.Length;
                if (count == buffer.Length)
                {
                    read = (read + 1) % buffer.Length;
                }
                else
                {
                    count++;
                }
            }
        }

        public void PushZeros(int frames)
        {
            for (int i = 0; i < frames; i++) Push(0.0f);
        }

        public float Pop()
        {
            float value;
            if (TryPop(out value)) return value;
            return 0.0f;
        }

        public bool TryPop(out float value)
        {
            lock (gate)
            {
                if (count == 0)
                {
                    value = 0.0f;
                    return false;
                }
                value = buffer[read];
                read = (read + 1) % buffer.Length;
                count--;
                return true;
            }
        }

        public void Drop(int samples)
        {
            lock (gate)
            {
                int amount = Math.Min(samples, count);
                read = (read + amount) % buffer.Length;
                count -= amount;
            }
        }
    }

    internal sealed class ReverbEngine
    {
        private readonly CombFilter[] combL;
        private readonly CombFilter[] combR;
        private readonly AllpassFilter[] allpassL;
        private readonly AllpassFilter[] allpassR;
        private readonly float[] preDelay;
        private int preDelayIndex;
        private int preDelaySamples;
        private float dry;
        private float wet;
        private float width;
        private float gain = 0.018f;

        public ReverbEngine(int sampleRate)
        {
            int[] combTuningL = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
            int[] allpassTuningL = { 556, 441, 341, 225 };
            int stereoSpread = ScaleDelay(23, sampleRate);

            combL = new CombFilter[combTuningL.Length];
            combR = new CombFilter[combTuningL.Length];
            for (int i = 0; i < combTuningL.Length; i++)
            {
                int delay = ScaleDelay(combTuningL[i], sampleRate);
                combL[i] = new CombFilter(delay);
                combR[i] = new CombFilter(delay + stereoSpread);
            }

            allpassL = new AllpassFilter[allpassTuningL.Length];
            allpassR = new AllpassFilter[allpassTuningL.Length];
            for (int i = 0; i < allpassTuningL.Length; i++)
            {
                int delay = ScaleDelay(allpassTuningL[i], sampleRate);
                allpassL[i] = new AllpassFilter(delay, 0.5f);
                allpassR[i] = new AllpassFilter(delay + stereoSpread, 0.5f);
            }

            preDelay = new float[Math.Max(1, sampleRate / 4)];
        }

        public void SetSettings(ReverbSettings settings)
        {
            dry = settings.Dry;
            wet = settings.Wet;
            width = settings.Width;
            preDelaySamples = Math.Min(preDelay.Length - 1, Math.Max(0, (int)(settings.PreDelayMs * preDelay.Length / 250.0f)));

            float roomSize = 0.72f + Math.Min(1.0f, Math.Max(0.0f, settings.DecaySeconds / 8.0f)) * 0.24f;
            float damp = Math.Min(0.92f, Math.Max(0.05f, settings.Damping));
            for (int i = 0; i < combL.Length; i++)
            {
                combL[i].Feedback = roomSize;
                combR[i].Feedback = roomSize;
                combL[i].Damping = damp;
                combR[i].Damping = damp;
            }
        }

        public void Process(float input, out float left, out float right)
        {
            float delayed = ReadPreDelay(input);
            float reverbInput = delayed * gain;
            float outL = 0.0f;
            float outR = 0.0f;

            for (int i = 0; i < combL.Length; i++)
            {
                outL += combL[i].Process(reverbInput);
                outR += combR[i].Process(reverbInput);
            }

            for (int i = 0; i < allpassL.Length; i++)
            {
                outL = allpassL[i].Process(outL);
                outR = allpassR[i].Process(outR);
            }

            float wet1 = wet * (width * 0.5f + 0.5f);
            float wet2 = wet * ((1.0f - width) * 0.5f);
            left = input * dry + outL * wet1 + outR * wet2;
            right = input * dry + outR * wet1 + outL * wet2;
        }

        private float ReadPreDelay(float input)
        {
            int readIndex = preDelayIndex - preDelaySamples;
            if (readIndex < 0) readIndex += preDelay.Length;
            float output = preDelay[readIndex];
            preDelay[preDelayIndex] = input;
            preDelayIndex++;
            if (preDelayIndex >= preDelay.Length) preDelayIndex = 0;
            return output;
        }

        private static int ScaleDelay(int delayAt44100, int sampleRate)
        {
            return Math.Max(1, (int)Math.Round(delayAt44100 * sampleRate / 44100.0));
        }
    }

    internal sealed class CombFilter
    {
        private readonly float[] buffer;
        private int index;
        private float filterStore;
        public float Feedback;
        public float Damping;

        public CombFilter(int size)
        {
            buffer = new float[Math.Max(1, size)];
        }

        public float Process(float input)
        {
            float output = buffer[index];
            filterStore = output * (1.0f - Damping) + filterStore * Damping;
            buffer[index] = input + filterStore * Feedback;
            index++;
            if (index >= buffer.Length) index = 0;
            return output;
        }
    }

    internal sealed class AllpassFilter
    {
        private readonly float[] buffer;
        private readonly float feedback;
        private int index;

        public AllpassFilter(int size, float feedbackValue)
        {
            buffer = new float[Math.Max(1, size)];
            feedback = feedbackValue;
        }

        public float Process(float input)
        {
            float buffered = buffer[index];
            float output = -input + buffered;
            buffer[index] = input + buffered * feedback;
            index++;
            if (index >= buffer.Length) index = 0;
            return output;
        }
    }

    internal sealed class WaveFormat
    {
        private static readonly Guid PcmSubFormat = new Guid("00000001-0000-0010-8000-00aa00389b71");
        private static readonly Guid FloatSubFormat = new Guid("00000003-0000-0010-8000-00aa00389b71");

        public int FormatTag;
        public int Channels;
        public int SampleRate;
        public int AvgBytesPerSecond;
        public int BlockAlign;
        public int BitsPerSample;
        public Guid SubFormat;

        public bool IsFloat
        {
            get { return FormatTag == 3 || (FormatTag == 0xFFFE && SubFormat == FloatSubFormat); }
        }

        public bool IsPcm
        {
            get { return FormatTag == 1 || (FormatTag == 0xFFFE && SubFormat == PcmSubFormat); }
        }

        public bool CanConvertToFloat
        {
            get { return IsFloat || IsPcm; }
        }

        public bool CanWriteFromFloat
        {
            get { return IsFloat || IsPcm; }
        }

        public int BytesPerSample
        {
            get { return Math.Max(1, BitsPerSample / 8); }
        }

        public string Description
        {
            get
            {
                return Channels + "ch " + SampleRate + "Hz " + BitsPerSample + "bit " + (IsFloat ? "float" : "pcm");
            }
        }

        public static WaveFormat FromPointer(IntPtr ptr)
        {
            WaveFormat format = new WaveFormat();
            format.FormatTag = Marshal.ReadInt16(ptr, 0) & 0xffff;
            format.Channels = Marshal.ReadInt16(ptr, 2) & 0xffff;
            format.SampleRate = Marshal.ReadInt32(ptr, 4);
            format.AvgBytesPerSecond = Marshal.ReadInt32(ptr, 8);
            format.BlockAlign = Marshal.ReadInt16(ptr, 12) & 0xffff;
            format.BitsPerSample = Marshal.ReadInt16(ptr, 14) & 0xffff;
            if (format.FormatTag == 0xFFFE)
            {
                byte[] guidBytes = new byte[16];
                Marshal.Copy(IntPtr.Add(ptr, 24), guidBytes, 0, 16);
                format.SubFormat = new Guid(guidBytes);
            }
            return format;
        }

        public unsafe float ReadMonoSample(byte* frame)
        {
            float sum = 0.0f;
            int bytes = BytesPerSample;
            for (int ch = 0; ch < Channels; ch++)
            {
                byte* sample = frame + ch * bytes;
                sum += ReadSample(sample);
            }
            return sum / Math.Max(1, Channels);
        }

        public unsafe void WriteFrame(byte* frame, float left, float right)
        {
            int bytes = BytesPerSample;
            for (int ch = 0; ch < Channels; ch++)
            {
                float sample = Channels == 1 ? (left + right) * 0.5f : (ch == 0 ? left : right);
                WriteSample(frame + ch * bytes, sample);
            }
        }

        private unsafe float ReadSample(byte* sample)
        {
            if (IsFloat && BytesPerSample == 4)
            {
                return *((float*)sample);
            }
            if (IsPcm && BytesPerSample == 2)
            {
                return *((short*)sample) / 32768.0f;
            }
            if (IsPcm && BytesPerSample == 3)
            {
                int value = sample[0] | (sample[1] << 8) | (sample[2] << 16);
                if ((value & 0x800000) != 0) value |= unchecked((int)0xff000000);
                return value / 8388608.0f;
            }
            if (IsPcm && BytesPerSample == 4)
            {
                return *((int*)sample) / 2147483648.0f;
            }
            return 0.0f;
        }

        private unsafe void WriteSample(byte* sample, float value)
        {
            if (value > 1.0f) value = 1.0f;
            if (value < -1.0f) value = -1.0f;

            if (IsFloat && BytesPerSample == 4)
            {
                *((float*)sample) = value;
                return;
            }
            if (IsPcm && BytesPerSample == 2)
            {
                *((short*)sample) = (short)(value * 32767.0f);
                return;
            }
            if (IsPcm && BytesPerSample == 3)
            {
                int scaled = (int)(value * 8388607.0f);
                sample[0] = (byte)(scaled & 0xff);
                sample[1] = (byte)((scaled >> 8) & 0xff);
                sample[2] = (byte)((scaled >> 16) & 0xff);
                return;
            }
            if (IsPcm && BytesPerSample == 4)
            {
                *((int*)sample) = (int)(value * 2147483647.0f);
            }
        }
    }

    internal static class NativeMethods
    {
        [DllImport("avrt.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        private static extern IntPtr AvSetMmThreadCharacteristics(string taskName, out int taskIndex);

        [DllImport("avrt.dll", SetLastError = true)]
        private static extern bool AvRevertMmThreadCharacteristics(IntPtr handle);

        public static IntPtr EnableProAudioThread()
        {
            int taskIndex;
            IntPtr handle = AvSetMmThreadCharacteristics("Pro Audio", out taskIndex);
            if (handle == IntPtr.Zero) handle = AvSetMmThreadCharacteristics("Audio", out taskIndex);
            return handle;
        }

        public static void DisableProAudioThread(IntPtr handle)
        {
            if (handle != IntPtr.Zero) AvRevertMmThreadCharacteristics(handle);
        }
    }

    internal enum EDataFlow
    {
        eRender = 0,
        eCapture = 1,
        eAll = 2
    }

    internal enum ERole
    {
        eConsole = 0,
        eMultimedia = 1,
        eCommunications = 2
    }

    [Flags]
    internal enum ClsCtx
    {
        INPROC_SERVER = 0x1,
        INPROC_HANDLER = 0x2,
        LOCAL_SERVER = 0x4,
        REMOTE_SERVER = 0x10,
        ALL = INPROC_SERVER | INPROC_HANDLER | LOCAL_SERVER | REMOTE_SERVER
    }

    internal enum AudioClientShareMode
    {
        Shared = 0,
        Exclusive = 1
    }

    [Flags]
    internal enum AudioClientStreamFlags
    {
        None = 0,
        CrossProcess = 0x00010000,
        Loopback = 0x00020000,
        EventCallback = 0x00040000,
        NoPersist = 0x00080000
    }

    [Flags]
    internal enum AudioClientBufferFlags
    {
        None = 0,
        DataDiscontinuity = 0x1,
        Silent = 0x2,
        TimestampError = 0x4
    }

    [ComImport]
    [Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")]
    internal class MMDeviceEnumerator
    {
    }

    [ComImport]
    [Guid("A95664D2-9614-4F35-A746-DE8DB63617E6")]
    [InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    internal interface IMMDeviceEnumerator
    {
        [PreserveSig]
        int EnumAudioEndpoints(EDataFlow dataFlow, int dwStateMask, out IntPtr ppDevices);

        [PreserveSig]
        int GetDefaultAudioEndpoint(EDataFlow dataFlow, ERole role, out IMMDevice ppDevice);
    }

    [ComImport]
    [Guid("D666063F-1587-4E43-81F1-B948E807363F")]
    [InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    internal interface IMMDevice
    {
        [PreserveSig]
        int Activate(ref Guid iid, ClsCtx dwClsCtx, IntPtr pActivationParams, [MarshalAs(UnmanagedType.IUnknown)] out object ppInterface);
    }

    [ComImport]
    [Guid("1CB9AD4C-DBFA-4C32-B178-C2F568A703B2")]
    [InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    internal interface IAudioClient
    {
        [PreserveSig]
        int Initialize(AudioClientShareMode shareMode, AudioClientStreamFlags streamFlags, long hnsBufferDuration, long hnsPeriodicity, IntPtr pFormat, ref Guid audioSessionGuid);

        [PreserveSig]
        int GetBufferSize(out uint pNumBufferFrames);

        [PreserveSig]
        int GetStreamLatency(out long phnsLatency);

        [PreserveSig]
        int GetCurrentPadding(out uint pNumPaddingFrames);

        [PreserveSig]
        int IsFormatSupported(AudioClientShareMode shareMode, IntPtr pFormat, out IntPtr ppClosestMatch);

        [PreserveSig]
        int GetMixFormat(out IntPtr ppDeviceFormat);

        [PreserveSig]
        int GetDevicePeriod(out long phnsDefaultDevicePeriod, out long phnsMinimumDevicePeriod);

        [PreserveSig]
        int Start();

        [PreserveSig]
        int Stop();

        [PreserveSig]
        int Reset();

        [PreserveSig]
        int SetEventHandle(IntPtr eventHandle);

        [PreserveSig]
        int GetService(ref Guid riid, [MarshalAs(UnmanagedType.IUnknown)] out object ppv);
    }

    [ComImport]
    [Guid("C8ADBD64-E71E-48A0-A4DE-185C395CD317")]
    [InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    internal interface IAudioCaptureClient
    {
        [PreserveSig]
        int GetBuffer(out IntPtr ppData, out uint pNumFramesToRead, out AudioClientBufferFlags pdwFlags, out ulong pu64DevicePosition, out ulong pu64QPCPosition);

        [PreserveSig]
        int ReleaseBuffer(uint numFramesRead);

        [PreserveSig]
        int GetNextPacketSize(out uint pNumFramesInNextPacket);
    }

    [ComImport]
    [Guid("F294ACFC-3146-4483-A7BF-ADDCA7C260E2")]
    [InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    internal interface IAudioRenderClient
    {
        [PreserveSig]
        int GetBuffer(uint numFramesRequested, out IntPtr ppData);

        [PreserveSig]
        int ReleaseBuffer(uint numFramesWritten, AudioClientBufferFlags dwFlags);
    }
}
