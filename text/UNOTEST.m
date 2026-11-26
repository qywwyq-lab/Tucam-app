% 1. 清理旧环境，防止串口占用和定时器堆积
clear all;
delete(timerfindall('Name', 'ArduinoTriggerTimer')); 

% 2. 连接 Arduino
disp('正在连接 Arduino...');
a = arduino('COM6', 'Uno');

% 3. 配置引脚：D3 为输入(接 TTL)，D13 为输出(控制自带 L 灯)
configurePin(a, 'D3', 'DigitalInput');
configurePin(a, 'D13', 'DigitalOutput');

% 初始化时确保 L 灯是熄灭的
writeDigitalPin(a, 'D13', 0); 

% 4. 打包状态数据供后台定时器使用
timerData.ard = a;
timerData.pinIn = 'D3';
timerData.pinLED = 'D13';
timerData.prevState = 0; % 初始状态认为 D3 是低电平

% 5. 创建 MATLAB 定时器
myTimer = timer(...
    'Name', 'ArduinoTriggerTimer', ...
    'ExecutionMode', 'fixedSpacing', ... % 上次执行完后，固定间隔再次执行
    'Period', 0.02, ...                  % 轮询周期：20毫秒 (不能再低了，否则 USB 拥堵)
    'TimerFcn', @checkTriggerCallback, ...
    'UserData', timerData);

% 6. 启动定时器
disp('后台监听已启动。等待 D3 上升沿 (请确保 TTL 脉宽 > 50ms)...');
start(myTimer);

% =========================================================================
% 回调函数定义 (在 R2016b 及以上版本，可直接放在脚本最下方)
% =========================================================================
function checkTriggerCallback(obj, ~)
    data = obj.UserData;
    
    try
        % 读取 D3 当前电平
        currentState = readDigitalPin(data.ard, data.pinIn);
        
        % 上升沿判断：当前是 1 且上一次是 0
        if currentState == 1 && data.prevState == 0
            disp(['[' datestr(now, 'HH:MM:SS.FFF') '] 收到上升沿！触发 LED 闪烁。']);
            
            % 让自带的 L 灯亮起
            writeDigitalPin(data.ard, data.pinLED, 1);
            
            % 暂停 50 毫秒 (0.05秒) 形成肉眼可见的闪烁
            pause(0.05);
            % 注意：这里的 pause 只是暂停回调函数自己，不会阻塞你的 MATLAB 命令行界面
        
            
            % 让自带的 L 灯熄灭
            writeDigitalPin(data.ard, data.pinLED, 0);
            
            % 注意：按照你的要求，这里暂不修改任何 matlab 设定值
        end
        
        % 更新历史状态
        data.prevState = currentState;
        obj.UserData = data;
        
    catch ME
        % 捕捉异常 (比如运行中不小心拔掉了 USB 线)
        disp('通信异常，停止后台监听。');
        stop(obj);
        rethrow(ME);
    end
end