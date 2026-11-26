import os
import datetime
import ctypes
from ctypes import pointer, addressof, c_void_p, memmove, sizeof
import threading
from TUCam import *


class TucamController:
    def __init__(self):
        self.Path = './'
        self.TUCAMINIT = TUCAM_INIT(0, self.Path.encode('utf-8'))
        self.TUCAMOPEN = TUCAM_OPEN(0, 0)
        self.m_frame = TUCAM_FRAME()
        self.m_fs = TUCAM_FILE_SAVE()
        self.is_capturing = False
        self.trigger_mode = 0
        self.log_path = r'E:\data\tucam_debug.log'

        # --- 自定义内存池与线程控制属性 ---
        self.max_frames = 50
        self.bufferList = []
        self.bufferSize = 0
        self.captured_count = 0
        self.capture_thread = None
        self.stop_event = threading.Event()

    def _log(self, msg):
        line = f"[{datetime.datetime.now().strftime('%H:%M:%S.%f')[:-3]}] {msg}\n"
        with open(self.log_path, 'a', encoding='utf-8') as f:
            f.write(line)

    def CreateBuffers(self, num, size):
        """
        核心修复机制：在内存中开辟指定数量和大小的缓冲区
        """
        buffers = []
        info = TUCAM_IMG_HEADER()
        for i in range(num):
            buffer = ctypes.create_string_buffer(size)
            address = addressof(buffer)
            pointerData = c_void_p(address)
            # 复制帧头信息
            memmove(pointer(info), pointer(self.m_frame), sizeof(info))
            # 重新定位数据和直方图指针到我们自己开辟的内存
            info.pImgData = ctypes.cast(address + self.m_frame.usHeader, c_void_p)
            info.pImgHist = ctypes.cast(address + self.m_frame.usHeader + self.m_frame.uiImgSize, c_void_p)
            memmove(pointerData, pointer(info), sizeof(info))
            buffers.append(buffer)
        return buffers

    def connect_camera(self, idx=0):
        """0. 初始化与连接相机"""
        open(self.log_path, 'w').close()

        ret = TUCAM_Api_Init(pointer(self.TUCAMINIT), 5000)
        self._log(f"TUCAM_Api_Init 返回值: {ret}, 发现 {self.TUCAMINIT.uiCamCount} 台相机。")

        if idx >= self.TUCAMINIT.uiCamCount:
            self._log(f"[Error] 相机索引 {idx} 超出范围。")
            return False

        self.TUCAMOPEN = TUCAM_OPEN(idx, 0)
        ret = TUCAM_Dev_Open(pointer(self.TUCAMOPEN))

        if self.TUCAMOPEN.hIdxTUCam == 0:
            self._log('[Error] 打开相机失败！')
            return False

        # --- 1. 配置硬件触发参数 ---
        m_tgr = TUCAM_TRIGGER_ATTR()
        TUCAM_Cap_GetTrigger(self.TUCAMOPEN.hIdxTUCam, pointer(m_tgr))

        m_capmode = TUCAM_CAPTURE_MODES
        self.trigger_mode = m_capmode.TUCCM_TRIGGER_STANDARD.value
        m_tgr.nTgrMode = self.trigger_mode
        m_tgr.nEdgeMode = 1  # 1=上升沿触发
        m_tgr.nBufFrames = 1
        TUCAM_Cap_SetTrigger(self.TUCAMOPEN.hIdxTUCam, m_tgr)
        self._log("[Config] 硬件触发已配置: Standard Mode, Rising Edge.")

        # --- 2. 获取帧头尺寸信息并开辟 Python 内存池 ---
        m_frformat = TUFRM_FORMATS
        self.m_frame.pBuffer = 0
        self.m_frame.ucFormatGet = m_frformat.TUFRM_FMT_USUAl.value
        self.m_frame.uiRsdSize = 1  # 此时只为获取基础参数

        TUCAM_Buf_Alloc(self.TUCAMOPEN.hIdxTUCam, pointer(self.m_frame))

        self.bufferSize = self.m_frame.usHeader + self.m_frame.uiImgSize + self.m_frame.uiHstSize
        self.bufferList = self.CreateBuffers(self.max_frames, self.bufferSize)
        self._log(f"[Buffer] 成功开辟 {self.max_frames} 帧内存池。每帧体积: {self.bufferSize} bytes.")

        self.is_capturing = False
        return True

    def capture_loop(self):
        """
        后台守护线程：在不阻塞前端的情况下，循环挂载内存并等待 TTL 触发
        """
        self.captured_count = 0
        for i in range(self.max_frames):
            if self.stop_event.is_set():
                break

            # 将我们自己申请的物理内存块挂载给相机 SDK
            TUCAM_Buf_Attach(self.TUCAMOPEN.hIdxTUCam, c_void_p(addressof(self.bufferList[i])), self.bufferSize)

            # 阻塞等待该帧的硬件触发信号，带有极短的超时以允许检测 stop_event
            while not self.stop_event.is_set():
                try:
                    # 100ms 超时。如果在此时限内拿到上升沿，进入 except 外的逻辑；拿不到则抛异常并 continue 继续监听
                    TUCAM_Buf_WaitForFrame(self.TUCAMOPEN.hIdxTUCam, pointer(self.m_frame), 100)
                    self.captured_count += 1
                    self._log(f"  [{self.captured_count}/{self.max_frames}] TTL 触发命中！已缓存至内存池。")
                    break  # 成功拿到一帧，跳出 while 继续 for 循环挂载下一帧内存
                except:
                    # 没等到触发，继续监听
                    continue

        self._log(f"[Thread] 采集监听结束，内存中现共存有 {self.captured_count} 帧。")

    def start_sequence(self):
        """[模拟 Ch1] 启动时序待命"""
        if self.is_capturing:
            self._log("[Warning] 引擎已在运行。")
            return True

        if self.TUCAMOPEN.hIdxTUCam == 0:
            return False

        # 启动相机捕获引擎
        ret = TUCAM_Cap_Start(self.TUCAMOPEN.hIdxTUCam, self.trigger_mode)
        self.is_capturing = True

        # 清除停止事件标志，并启动后台窃听线程
        self.stop_event.clear()
        self.capture_thread = threading.Thread(target=self.capture_loop)
        self.capture_thread.start()

        self._log("引擎已启动，后台监听线程已就位，等待 MOT 实验时序 TTL...")
        return True

    def end_sequence_and_save(self, save_dir=r'E:\data', base_name="MOT_Data"):
        """[模拟 Ch2] 时序结束与收割"""
        if not self.is_capturing:
            self._log("[Error] 引擎未启动。")
            return 0

        # 1. 向后台线程发送停止信号并等待其安全退出
        self.stop_event.set()
        if self.capture_thread is not None:
            self.capture_thread.join()

        # 2. 安全清理相机引擎挂载
        TUCAM_Buf_Detach(self.TUCAMOPEN.hIdxTUCam)
        TUCAM_Buf_AbortWait(self.TUCAMOPEN.hIdxTUCam)
        TUCAM_Cap_Stop(self.TUCAMOPEN.hIdxTUCam)
        self.is_capturing = False

        # 3. 将内存池中的图片提取并存盘
        os.makedirs(save_dir, exist_ok=True)
        m_format = TUIMG_FORMATS
        self.m_fs.nSaveFmt = m_format.TUFMT_TIF.value

        # 【准备工作】动态获取 SDK 定义的 pBuffer 类型，防止 Python 报类型转换错误
        pBuffer_type = c_void_p
        if hasattr(TUCAM_FRAME, '_fields_'):
            for field in TUCAM_FRAME._fields_:
                if field[0] == 'pBuffer':
                    pBuffer_type = field[1]
                    break

        saved_frames = 0
        for i in range(self.captured_count):
            address = addressof(self.bufferList[i])
            pointerData = c_void_p(address)

            # --- 第一步：创建一个用于保存的 TUCAM_FRAME 空壳 ---
            save_frame = TUCAM_FRAME()

            # 将缓冲区开头的头信息拷贝进结构体
            memmove(pointer(save_frame), pointerData, sizeof(save_frame))

            # --- 第二步：【核心修复】修正被污染的 pBuffer 指针 ---
            save_frame.pBuffer = ctypes.cast(pointerData, pBuffer_type)

            # --- 第三步：传入修复好的结构体进行存盘 ---
            # 这里的 +1 为了让后缀从 001 开始，完美适配你 MATLAB UI 里的读取逻辑
            img_path = os.path.join(save_dir, f"{base_name}_{i + 1:03d}.tif")
            self.m_fs.pFrame = pointer(save_frame)
            self.m_fs.pstrSavePath = img_path.encode('utf-8')

            try:
                TUCAM_File_SaveImage(self.TUCAMOPEN.hIdxTUCam, self.m_fs)
                saved_frames += 1
                self._log(f"第 {saved_frames} 帧落盘成功, 路径: {img_path}")
            except Exception as e:
                self._log(f"[Error] 保存图像索引 {i} 失败: {e}")

        self._log(f"共落盘 {saved_frames} 张图像。")
        return saved_frames

    def disconnect_camera(self):
        """关闭并释放资源"""
        if self.is_capturing:
            self.stop_event.set()
            if self.capture_thread is not None:
                self.capture_thread.join()
            TUCAM_Buf_Detach(self.TUCAMOPEN.hIdxTUCam)
            TUCAM_Buf_AbortWait(self.TUCAMOPEN.hIdxTUCam)
            TUCAM_Cap_Stop(self.TUCAMOPEN.hIdxTUCam)
            self.is_capturing = False

        if self.TUCAMOPEN.hIdxTUCam != 0:
            TUCAM_Buf_Release(self.TUCAMOPEN.hIdxTUCam)
            TUCAM_Dev_Close(self.TUCAMOPEN.hIdxTUCam)
            self.TUCAMOPEN.hIdxTUCam = 0

        TUCAM_Api_Uninit()
        self._log('相机已断开，SDK资源已释放。')