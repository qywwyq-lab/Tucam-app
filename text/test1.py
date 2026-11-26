
from TUCam import *
from enum import Enum
import time
import os  # 新增：导入 os 模块用于处理文件路径和创建文件夹


class Tucam():
    def __init__(self):
        self.Path = './'
        self.TUCAMINIT = TUCAM_INIT(0, self.Path.encode('utf-8'))
        self.TUCAMOPEN = TUCAM_OPEN(0, 0)
        TUCAM_Api_Init(pointer(self.TUCAMINIT), 5000)
        print(self.TUCAMINIT.uiCamCount)
        print(self.TUCAMINIT.pstrConfigPath)
        print('Connect %d camera' % self.TUCAMINIT.uiCamCount)

    def OpenCamera(self, Idx):

        if Idx >= self.TUCAMINIT.uiCamCount:
            return

        self.TUCAMOPEN = TUCAM_OPEN(Idx, 0)

        TUCAM_Dev_Open(pointer(self.TUCAMOPEN))

        if 0 == self.TUCAMOPEN.hIdxTUCam:
            print('Open the camera failure!')
            return
        else:
            print('Open the camera success!')

    def CloseCamera(self):
        if 0 != self.TUCAMOPEN.hIdxTUCam:
            TUCAM_Dev_Close(self.TUCAMOPEN.hIdxTUCam)
        print('Close the camera success')

    def UnInitApi(self):
        TUCAM_Api_Uninit()

    def GetShutterMode(self):
        shutter_value = c_int(0)
        try:
            capa_id = TUCAM_IDCAPA.TUIDC_SHUTTER.value
        except AttributeError:
            capa_id = 0x46
        res = TUCAM_Capa_GetValue(self.TUCAMOPEN.hIdxTUCam, capa_id, pointer(shutter_value))

        res_code = res.value if hasattr(res, 'value') else res

        if res_code == 1:
            print(f"Get Shutter Mode success, current value is: {shutter_value.value}")
        else:
            print(f"Get Shutter Mode returned status code: {hex(res_code)}, value read: {shutter_value.value}")

        return shutter_value.value

    def SetExposure(self, value):
        # 关闭自动曝光
        TUCAM_Capa_SetValue(self.TUCAMOPEN.hIdxTUCam, TUCAM_IDCAPA.TUIDC_ATEXPOSURE.value, 0)

        # 设置手动曝光时间 (传入 float/double)
        TUCAM_Prop_SetValue(self.TUCAMOPEN.hIdxTUCam, TUCAM_IDPROP.TUIDP_EXPOSURETM.value, float(value), 0)
        print(f"Set exposure time to: {value} ms")

    def GetExposure(self):
        exposure_value = c_double(0.0)
        try:
            prop_id = TUIDP_EXPOSURETM = TUCAM_IDPROP.TUIDP_EXPOSURETM.value
        except AttributeError:
            prop_id = 0x01

        res = TUCAM_Prop_GetValue(self.TUCAMOPEN.hIdxTUCam, prop_id, pointer(exposure_value), 0)

        res_code = res.value if hasattr(res, 'value') else res

        if res_code == 1:
            print(f"Get Exposure Time success, current value is: {exposure_value.value} ms")
        else:
            print(f"Get Exposure Time failed, status code: {hex(res_code)}, value read: {exposure_value.value}")

        return exposure_value.value

    def SetShutterMode(self, value):
        try:
            capa_id = TUCAM_IDCAPA.TUIDC_SHUTTER.value
        except AttributeError:
            capa_id = 0x46
        res = TUCAM_Capa_SetValue(self.TUCAMOPEN.hIdxTUCam, capa_id, int(value))

        res_code = res.value if hasattr(res, 'value') else res

        if res_code == 1:
            print(f"Set Shutter Mode to {value} success!")
        else:
            print(f"Set Shutter Mode failed, status code: {hex(res_code)}")

    def GetBitDepth(self):
        # 数据位宽通常是一个整数 (例如 8, 16)
        bit_depth_value = c_int(0)

        try:
            # 尝试通过枚举获取能力 ID
            capa_id = TUCAM_IDPROP.TUIDP_HDR_KVALUE.value
        except AttributeError:
            # 如果枚举中没有定义，则使用图片中提供的十六进制硬编码 0x02
            capa_id = 0x02

        # 调用 C API 获取能力值
        res = TUCAM_Prop_GetValue(self.TUCAMOPEN.hIdxTUCam,capa_id,pointer(bit_depth_value),0)

        # 兼容处理返回值类型
        res_code = res.value if hasattr(res, 'value') else res

        # 假设 1 代表 TUCAMRET_SUCCESS (与你现有代码逻辑保持一致)
        if res_code == 1:
            print(f"Get Bit Depth success, current value is: {bit_depth_value.value} bit")
        else:
            print(f"Get Bit Depth failed, returned status code: {hex(res_code)}, value read: {bit_depth_value.value}")

        return bit_depth_value.value

if __name__ == '__main__':
    demo = Tucam()
    demo.OpenCamera(0)
    if demo.TUCAMOPEN.hIdxTUCam != 0:
        #demo.GetShutterMode()
       # demo.SetShutterMode(1)
        #demo.SetExposure(0.0001)
       # demo.GetExposure()
        demo.GetBitDepth()
        #demo.GetShutterMode()
        demo.CloseCamera()

    demo.UnInitApi()