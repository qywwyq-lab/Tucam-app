oldTimers = timerfindall;
if ~isempty(oldTimers)
    stop(oldTimers);
    delete(oldTimers);
end
% 清除工作区所有的变量（释放硬件对象）
clear all; 
clc;
disp('环境清理完毕，准备连接硬件...');

% 2. 硬件连接与初始化
a = arduino('COM6', 'Uno');
configurePin(a, 'D3', 'DigitalInput'); % Set 引脚
configurePin(a, 'D2', 'DigitalInput'); % Reset 引脚

% 3. 在工作区初始化变量
assignin('base', 'sequence', 0);

% 4. 打包数据（需要记录两个引脚的上一次状态）
timerData.ard = a;
timerData.pinSet = 'D3';
timerData.pinReset = 'D2';
timerData.prevSetState = 0; 
timerData.prevResetState = 0;

% 5. 创建定时器 (20ms 周期)
dualTimer = timer(...
    'Name', 'DualPulseTimer', ...
    'ExecutionMode', 'fixedSpacing', ...
    'Period', 0.02, ...                  
    'TimerFcn', @dualPulseCallback, ...
    'UserData', timerData);

% 6. 启动
disp('>>> 双路监听已启动');
disp('>>> D3 (Set) -> sequence=1 | D2 (Reset) -> sequence=0');
start(dualTimer);

function dualPulseCallback(obj, ~)
    data = obj.UserData;
    try
        % 同时读取两个引脚
        currSet = readDigitalPin(data.ard, data.pinSet);
        currReset = readDigitalPin(data.ard, data.pinReset);
        
        % 检测 D3 (Set) 的上升沿
        if currSet == 1 && data.prevSetState == 0
            assignin('base', 'sequence', 1);
            fprintf('[%s] D3 触发：sequence = 1\n', datestr(now, 'HH:MM:SS.FFF'));
        end
        
        % 检测 D2 (Reset) 的上升沿
        if currReset == 1 && data.prevResetState == 0
            assignin('base', 'sequence', 0);
            fprintf('[%s] D2 触发：sequence = 0\n', datestr(now, 'HH:MM:SS.FFF'));
        end
        
        % 更新历史状态
        data.prevSetState = currSet;
        data.prevResetState = currReset;
        obj.UserData = data;
        
    catch
        stop(obj);
        delete(obj);
        disp('通信中断，定时器已停止。');
    end
end