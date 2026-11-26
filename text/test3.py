import os
import ctypes
from ctypes import *
from TUCam import *
from enum import Enum


class Tucam:
    def __init__(self):
        self.Path = './'
        self.TUCAMINIT = TUCAM_INIT(0, self.Path.encode('utf-8'))
        self.TUCAMOPEN = TUCAM_OPEN(0, 0)

        TUCAM_Api_Init(pointer(self.TUCAMINIT), 5000)
        print(f"[Init] Found {self.TUCAMINIT.uiCamCount} camera(s) connected.")

    def OpenCamera(self, Idx):
        """打开指定索引的相机"""
        if Idx >= self.TUCAMINIT.uiCamCount:
            print(f"[Error] Camera index {Idx} out of range.")
            return False

        self.TUCAMOPEN = TUCAM_OPEN(Idx, 0)
        TUCAM_Dev_Open(pointer(self.TUCAMOPEN))

        if self.TUCAMOPEN.hIdxTUCam == 0:
            print('[Error] Failed to open the camera!')
            return False

        print('[Success] Camera opened successfully.')
        return True

    def _ConfigureHardwareTrigger(self):
        """
        专门负责配置硬件触发参数
        """
        m_tgr = TUCAM_TRIGGER_ATTR()
        m_capmode = TUCAM_CAPTURE_MODES

        TUCAM_Cap_GetTrigger(self.TUCAMOPEN.hIdxTUCam, pointer(m_tgr))

        # 设置标准硬件触发模式，上升沿(1)触发
        m_tgr.nTgrMode = m_capmode.TUCCM_TRIGGER_STANDARD.value
        m_tgr.nEdgeMode = 1
        m_tgr.nBufFrames = 1

        TUCAM_Cap_SetTrigger(self.TUCAMOPEN.hIdxTUCam, m_tgr)
        print("[Config] Hardware Trigger configured: Standard Mode, Rising Edge.")

        return m_tgr.nTgrMode

    def CreateBuffers(self, num, size):
        """
        在内存中开辟指定数量和大小的缓冲区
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
            info.pImgData = ctypes.cast(address + self.m_frame.usHeader, ctypes.c_void_p)
            info.pImgHist = ctypes.cast(address + self.m_frame.usHeader + self.m_frame.uiImgSize, ctypes.c_void_p)
            memmove(pointerData, pointer(info), sizeof(info))
            buffers.append(buffer)
        return buffers

    def HardwareTriggerAndPrint(self, max_frames=50, timeout_ms=10000):
        """
        核心业务方法：在内存中缓冲多帧，超时后统一打印内存中的图片信息并存到 E 盘
        """
        if self.TUCAMOPEN.hIdxTUCam == 0:
            print("[Error] Camera is not opened.")
            return

        # 1. 初始化触发配置
        trigger_mode = self._ConfigureHardwareTrigger()

        # 2. 准备基础帧参数并分配内部指针
        self.m_frame = TUCAM_FRAME()
        m_frformat = TUFRM_FORMATS
        self.m_frame.pBuffer = 0
        self.m_frame.ucFormatGet = m_frformat.TUFRM_FMT_USUAl.value
        self.m_frame.uiRsdSize = 1

        TUCAM_Buf_Alloc(self.TUCAMOPEN.hIdxTUCam, pointer(self.m_frame))

        # 3. 创建自定义内存缓冲区
        bufferSize = self.m_frame.usHeader + self.m_frame.uiImgSize + self.m_frame.uiHstSize
        bufferList = self.CreateBuffers(max_frames, bufferSize)
        print(f"[Buffer] Allocated memory for {max_frames} frames. Buffer size per frame: {bufferSize} bytes.")

        # 4. 启动采集
        TUCAM_Cap_Start(self.TUCAMOPEN.hIdxTUCam, trigger_mode)
        print(f"\n[Capture] Ready. Waiting for triggers... (Timeout set to {timeout_ms / 1000}s)")

        captured_count = 0

        try:
            for i in range(max_frames):
                # 将申请的内存块挂载给相机使用
                TUCAM_Buf_Attach(self.TUCAMOPEN.hIdxTUCam, c_void_p(addressof(bufferList[i])), bufferSize)

                try:
                    # 阻塞等待硬件触发信号
                    TUCAM_Buf_WaitForFrame(self.TUCAMOPEN.hIdxTUCam, pointer(self.m_frame), timeout_ms)
                    captured_count += 1
                    print(f"  [{captured_count}/{max_frames}] Trigger Received! Buffered in memory.")
                except Exception as e:
                    # 捕获到超时异常 (例如10秒内无信号)，退出采集循环
                    print(f"\n[Timeout] No trigger received for {timeout_ms / 1000} seconds. Stopping capture.")
                    break

            # 5. 采集结束（或超时）后，统一展示内存中已拍下的图片信息并存盘
            if captured_count > 0:
                print(f"\n[Info] Displaying and saving {captured_count} captured frames...")

                # 设置保存路径和参数
                save_dir = r"E:\data"
                if not os.path.exists(save_dir):
                    os.makedirs(save_dir)

                m_fs = TUCAM_FILE_SAVE()
                m_format = TUIMG_FORMATS
                m_fs.nSaveFmt = m_format.TUFMT_TIF.value  # 格式设定为TIF

                # 【准备工作】动态获取 SDK 定义的 pBuffer 类型，防止 Python 报类型转换错误
                pBuffer_type = c_void_p
                if hasattr(TUCAM_FRAME, '_fields_'):
                    for field in TUCAM_FRAME._fields_:
                        if field[0] == 'pBuffer':
                            pBuffer_type = field[1]
                            break

                for i in range(captured_count):
                    # 获取真实的内存首地址
                    address = addressof(bufferList[i])
                    pointerData = c_void_p(address)

                    # --- 第一步：创建一个用于保存的 TUCAM_FRAME 空壳 ---
                    save_frame = TUCAM_FRAME()

                    # 将缓冲区开头的头信息拷贝进结构体
                    # (注意：这一步会把 save_frame.pBuffer 意外覆盖成乱码)
                    memmove(pointer(save_frame), pointerData, sizeof(save_frame))

                    # --- 第二步：【核心修复】修正被污染的 pBuffer 指针 ---
                    # 强制让结构体内部的 pBuffer 重新指向我们自己开辟的真实物理内存
                    save_frame.pBuffer = ctypes.cast(pointerData, pBuffer_type)

                    # 打印信息
                    print('  Frame info: address-0x%#x, index-%d, width-%d, height-%d, imageSize-%d' %
                          (address, i, save_frame.usWidth, save_frame.usHeight, save_frame.uiImgSize))

                    # --- 第三步：传入修复好的结构体进行存盘 ---
                    img_name = os.path.join(save_dir, f"Image_{i}")
                    m_fs.pFrame = pointer(save_frame)
                    m_fs.pstrSavePath = img_name.encode('utf-8')

                    try:
                        # 执行存盘
                        TUCAM_File_SaveImage(self.TUCAMOPEN.hIdxTUCam, m_fs)
                        print(f"  [Save Success] Image saved to {img_name}.tif")
                    except Exception as e:
                        print(f"  [Error] Failed to save image index {i}. 错误信息: {e}")

            else:
                print("\n[Info] No frames were captured.")

        finally:
            # 6. 安全清理与释放内部挂载
            print("\n[Cleanup] Stopping capture and releasing buffers...")
            TUCAM_Buf_Detach(self.TUCAMOPEN.hIdxTUCam)
            TUCAM_Buf_AbortWait(self.TUCAMOPEN.hIdxTUCam)
            TUCAM_Cap_Stop(self.TUCAMOPEN.hIdxTUCam)
            TUCAM_Buf_Release(self.TUCAMOPEN.hIdxTUCam)

    def CloseCamera(self):
        """关闭相机"""
        if self.TUCAMOPEN.hIdxTUCam != 0:
            TUCAM_Dev_Close(self.TUCAMOPEN.hIdxTUCam)
            self.TUCAMOPEN.hIdxTUCam = 0
            print('[Cleanup] Camera closed.')

    def UnInitApi(self):
        """反初始化并释放 SDK"""
        TUCAM_Api_Uninit()
        print('[Cleanup] SDK API uninitialized.')


if __name__ == '__main__':
    demo = Tucam()

    if demo.OpenCamera(0):
        # max_frames 设为 50，timeout_ms 设为 10000(10秒)
        demo.HardwareTriggerAndPrint(max_frames=50, timeout_ms=10000)

        demo.CloseCamera()

    demo.UnInitApi()