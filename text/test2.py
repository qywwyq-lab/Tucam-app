import os
from ctypes import pointer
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
        私有方法：专门负责配置硬件触发参数
        返回配置好的触发模式，供 Capture_Start 使用
        """
        m_tgr = TUCAM_TRIGGER_ATTR()
        m_capmode = TUCAM_CAPTURE_MODES

        # 1. 获取当前触发属性
        TUCAM_Cap_GetTrigger(self.TUCAMOPEN.hIdxTUCam, pointer(m_tgr))

        # 2. 设置标准硬件触发模式，上升沿(1)触发
        m_tgr.nTgrMode = m_capmode.TUCCM_TRIGGER_STANDARD.value
        m_tgr.nEdgeMode = 1
        m_tgr.nBufFrames = 1

        # 3. 将设置写入相机
        TUCAM_Cap_SetTrigger(self.TUCAMOPEN.hIdxTUCam, m_tgr)
        print("[Config] Hardware Trigger configured: Standard Mode, Rising Edge.")

        return m_tgr.nTgrMode

    def HardwareTriggerAndSave(self, save_dir=r'E:\data', num_frames=50, timeout_ms=5000):
        """
        核心业务方法：等待硬件触发信号并保存图片
        :param save_dir: 图片保存路径
        :param num_frames: 期望接收触发信号的次数（拍几张）
        :param timeout_ms: 单次等待触发的超时时间（毫秒）
        """
        if self.TUCAMOPEN.hIdxTUCam == 0:
            print("[Error] Camera is not opened.")
            return

        # 确保目录存在
        os.makedirs(save_dir, exist_ok=True)

        # 1. 初始化触发配置
        trigger_mode = self._ConfigureHardwareTrigger()

        # 2. 准备帧缓冲区参数
        m_frame = TUCAM_FRAME()
        m_frformat = TUFRM_FORMATS
        m_frame.pBuffer = 0
        m_frame.ucFormatGet = m_frformat.TUFRM_FMT_USUAl.value
        m_frame.uiRsdSize = 1

        # 3. 准备文件保存参数 (TIFF格式)
        m_fs = TUCAM_FILE_SAVE()
        m_format = TUIMG_FORMATS
        m_fs.nSaveFmt = m_format.TUFMT_TIF.value

        # 4. 分配内存并启动采集
        TUCAM_Buf_Alloc(self.TUCAMOPEN.hIdxTUCam, pointer(m_frame))
        TUCAM_Cap_Start(self.TUCAMOPEN.hIdxTUCam, trigger_mode)

        print(f"\n[Capture] Ready. Waiting for external trigger signals... (Target: {num_frames} frames)")

        # 使用 try-finally 确保不管因为什么原因中断，底层资源都能被正确释放
        try:
            for i in range(num_frames):
                try:
                    # 阻塞等待硬件触发信号到来
                    TUCAM_Buf_WaitForFrame(self.TUCAMOPEN.hIdxTUCam, pointer(m_frame), timeout_ms)

                    # 触发成功，打印图像参数
                    print(f"  [{i+1}/{num_frames}] Trigger Received! "
                          f"W:{m_frame.usWidth}, H:{m_frame.usHeight}, Size:{m_frame.uiImgSize} bytes")

                    # 构建保存路径并执行保存
                    img_name = f'Image_Triggered_{i}'
                    img_path = os.path.join(save_dir, img_name)

                    m_fs.pFrame = pointer(m_frame)
                    m_fs.pstrSavePath = img_path.encode('utf-8')

                    TUCAM_File_SaveImage(self.TUCAMOPEN.hIdxTUCam, m_fs)
                    print(f"  -> Saved successfully to: {img_path}.tif")

                except Exception as e:
                    # 单次超时或失败，不应中断整个业务，继续等待下一次信号
                    print(f"  [{i+1}/{num_frames}] [Warning] Wait or save failed (Timeout?). Detail: {e}")
                    continue
        finally:
            # 5. 安全清理与释放 (极其关键)
            print("[Cleanup] Stopping capture and releasing buffers...")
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

    # 尝试打开第一个相机
    if demo.OpenCamera(0):
        # 执行带有参数配置的核心逻辑
        # timeout_ms 设为 5000 (5秒)，防止触发信号久久不来导致程序假死过快报错
        demo.HardwareTriggerAndSave(save_dir=r'E:\data', num_frames=10, timeout_ms=20000)

        # 完成后关闭相机
        demo.CloseCamera()

    # 彻底释放 SDK 资源
    demo.UnInitApi()
