classdef MOTCameraApp < handle
    
    properties (Access = private)
        UIFigure      matlab.ui.Figure
        UIAxes        matlab.ui.control.UIAxes
        BtnConnect    matlab.ui.control.Button
        BtnCh1Start   matlab.ui.control.Button
        BtnCh2Stop    matlab.ui.control.Button
        LogTextArea   matlab.ui.control.TextArea
        
        CamController
        IsConnected   logical = false;
        SaveDir       string = "E:\data";
        ExpCounter    = 1;
        PyLogPath     string = "E:\data\tucam_debug.log";
    end
    
    methods
        function app = MOTCameraApp()
            if ~exist(app.SaveDir, 'dir')
                mkdir(app.SaveDir);
            end
            
            [currDir, ~, ~] = fileparts(mfilename('fullpath'));
            if isempty(currDir)
                currDir = pwd;
            end
            if int32(py.sys.path().count(currDir)) == 0
                insert(py.sys.path, int32(0), currDir);
            end
  
            app.createUI();
            app.logMessage("系统就绪。请先连接相机建立内存池。");
        end
    end
    
    methods (Access = private)
        function createUI(app)
            app.UIFigure = uifigure('Name', 'MOT Arduino 双通道控制模拟', 'Position', [100, 100, 850, 600]);
            app.UIFigure.CloseRequestFcn = @(~,~) app.closeApp();
            
            app.UIAxes = uiaxes(app.UIFigure, 'Position', [50, 150, 500, 400]);
            title(app.UIAxes, 'Last Frame View');
            app.UIAxes.XTick = []; app.UIAxes.YTick = [];
            
            app.BtnConnect = uibutton(app.UIFigure, 'push', ...
                'Text', '0. 初始化与连接相机', ...
                'Position', [600, 500, 200, 50], ...
                'ButtonPushedFcn', @(~,~) app.toggleConnection());
            
            app.BtnCh1Start = uibutton(app.UIFigure, 'push', ...
                'Text', '[模拟 Ch1] 启动时序待命', ...
                'Position', [600, 430, 200, 50], ...
                'Enable', 'off', ...
                'ButtonPushedFcn', @(~,~) app.onChannel1Pulse());
            
            app.BtnCh2Stop = uibutton(app.UIFigure, 'push', ...
                'Text', '[模拟 Ch2] 时序结束与收割', ...
                'Position', [600, 360, 200, 50], ...
                'Enable', 'off', ...
                'ButtonPushedFcn', @(~,~) app.onChannel2Pulse());
            
            app.LogTextArea = uitextarea(app.UIFigure, ...
                'Position', [50, 20, 750, 100], ...
                'Editable', 'off');
        end
        
        function toggleConnection(app)
            if ~app.IsConnected
                try
                    app.logMessage("正在连接相机并开辟内存池...");
                    app.CamController = py.tucam_controller.TucamController();
                    success = app.CamController.connect_camera(int32(0));
                    app.flushPyLog();
                    
                    if success
                        app.IsConnected = true;
                        app.BtnConnect.Text = '断开相机系统';
                        app.BtnConnect.BackgroundColor = [1, 0.6, 0.6];
                        app.BtnCh1Start.Enable = 'on';
                        app.logMessage("相机就绪。现在你可以随时给出 Ch1 脉冲启动时序。");
                    end
                catch ME
                    app.flushPyLog();
                    app.logMessage("[Error] 连接失败: " + string(ME.message));
                end
            else
                app.logMessage("清理内存并断开相机...");
                try
                    app.CamController.disconnect_camera();
                    app.flushPyLog();
                catch
                end
                app.IsConnected = false;
                app.BtnConnect.Text = '0. 初始化与连接相机';
                app.BtnConnect.BackgroundColor = [0.94, 0.94, 0.94];
                app.BtnCh1Start.Enable = 'off';
                app.BtnCh2Stop.Enable = 'off';
                app.BtnCh1Start.Text = '[模拟 Ch1] 启动时序待命';
                app.BtnCh1Start.BackgroundColor = [0.94, 0.94, 0.94];
                app.logMessage("已断开。");
            end
        end
        
        function onChannel1Pulse(app)
            try
                success = app.CamController.start_sequence();
                app.flushPyLog();
                if success
                    app.BtnCh1Start.Enable = 'off';
                    app.BtnCh1Start.Text = '硬件监听中 (实验进行中)...';
                    app.BtnCh1Start.BackgroundColor = [0.4, 0.8, 0.4];
                    app.BtnConnect.Enable = 'off';
                    app.BtnCh2Stop.Enable = 'on';
                    app.logMessage(sprintf("--- 实验组 %d 开始 --- 引擎已武装，正被动接收时序 TTL...", app.ExpCounter));
                end
            catch ME
                app.flushPyLog();
                app.logMessage("[Error] Ch1 启动失败: " + string(ME.message));
            end
        end
        
        function onChannel2Pulse(app)
            app.BtnCh2Stop.Enable = 'off';
            app.BtnCh2Stop.Text = '正在高速存盘...';
            app.BtnCh2Stop.BackgroundColor = [1, 0.8, 0.4];
            drawnow;
            
            timestamp = datestr(now, 'yyyymmdd_HHMMSS');
            baseName = sprintf('MOT_Exp%03d_%s', app.ExpCounter, timestamp);
            
            try
                app.logMessage("接收到 Ch2 停止信号！正在从相机内存收割图片至 E 盘...");
                savedCount = app.CamController.end_sequence_and_save(py.str(app.SaveDir), py.str(baseName));
                savedCount = double(savedCount);
                app.flushPyLog();
                
                if savedCount > 0
                    app.logMessage(sprintf("收割完毕！本组实验共捕获 %d 张图像。内存已重置。", savedCount));
                    
                    lastFileName = sprintf('%s_%03d.tif', baseName, savedCount);
                    lastFullPath = fullfile(app.SaveDir, lastFileName);
                    if exist(lastFullPath, 'file')
                        imgData = imread(lastFullPath);
                        imshow(imgData, [], 'Parent', app.UIAxes);
                        title(app.UIAxes, sprintf('Exp %d - Total %d Frames', app.ExpCounter, savedCount), 'Interpreter', 'none');
                    end
                else
                    app.logMessage("[Warning] 收割了 0 张图像。此时序内没有 TTL 触发吗？");
                end
            catch ME
                app.flushPyLog();
                app.logMessage("[Error] 收割时发生异常: " + string(ME.message));
            end
            
            app.ExpCounter = app.ExpCounter + 1;
            
            app.BtnCh2Stop.Text = '[模拟 Ch2] 时序结束与收割';
            app.BtnCh2Stop.BackgroundColor = [0.94, 0.94, 0.94];
            app.BtnCh2Stop.Enable = 'off';
            app.BtnCh1Start.Text = '[模拟 Ch1] 启动时序待命';
            app.BtnCh1Start.BackgroundColor = [0.94, 0.94, 0.94];
            app.BtnCh1Start.Enable = 'on';
            app.BtnConnect.Enable = 'on';
            app.logMessage("系统已复位，等待下一次 Ch1 脉冲...");
        end
        
        function flushPyLog(app)
            % 读取 Python 日志文件并将新内容追加至 UI 日志框
            if ~exist(app.PyLogPath, 'file')
                return;
            end
            try
                logLines = readlines(app.PyLogPath);
                for i = 1:length(logLines)
                    line = strtrim(logLines(i));
                    if line ~= ""
                        app.logMessage("[PY] " + line);
                    end
                end
                % 读取后清空，避免下次重复显示
                fopen(app.PyLogPath, 'w');
                fclose('all');
            catch
            end
        end
        
        function logMessage(app, msg)
            timeStr = datestr(now, 'HH:MM:SS');
            newStr = sprintf('[%s] %s', timeStr, msg);
            app.LogTextArea.Value = [app.LogTextArea.Value; {newStr}];
            scroll(app.LogTextArea, 'bottom');
        end
        
        function closeApp(app)
            app.logMessage("系统关闭中...");
            if app.IsConnected
                try
                    app.CamController.disconnect_camera();
                    app.flushPyLog();
                catch
                end
            end
            delete(app.UIFigure);
        end
    end
end