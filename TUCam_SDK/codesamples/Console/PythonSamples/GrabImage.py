#!/usr/bin/env python
# coding: utf-8
'''
Created on 2025-06-24
@author:fdy
'''

import ctypes
from ctypes import *
from TUCam import *
from enum import Enum
import time
import sys

# the call back fuction
class CallBack():
    def __init__(self, TUCAMOPEN_PARA):
        self.TUCAMOPEN = TUCAMOPEN_PARA
        self.s_frameCounter = c_int32
        self.s_frameCounter = 0
    def OnCallbackNewFrame(self):
        frame = TUCAM_RAWIMG_HEADER()
        self.s_frameCounter += 1;
        print('Frame %d has been arrived' %self.s_frameCounter)
        try:
            # ch:回调获取数据流 | en:Callback get stream
            Result = TUCAM_Buf_GetData(self.TUCAMOPEN.hIdxTUCam, pointer(frame))
            print('Frame info: index-%d, imageSize-%d, width-%d, height-%d' %(frame.uiIndex,frame.uiImgSize,frame.usWidth,frame.usHeight))

        except Exception:
            print('except')

if __name__ == '__main__':
    # 1.ch:初始化sdk api | en:Init the sdk api
    #Path = './'
    #TUCAMINIT = TUCAM_INIT(0, Path.encode('utf-8'))
    TUCAMINIT = TUCAM_INIT(0, 0)
    TUCAM_Api_Init(pointer(TUCAMINIT), 1000)
    count = TUCAMINIT.uiCamCount
    TUCAMOPEN = TUCAM_OPEN(0, 0)

    if TUCAMINIT.uiCamCount == 0:
        print('No Camera found!')
        sys.exit()
    print('Connected %d camera' % TUCAMINIT.uiCamCount)

    # 2.ch:打开第一个相机 | en:Open the first camera
    TUCAMOPEN = TUCAM_OPEN(0, 0)
    ret = TUCAM_Dev_Open(pointer(TUCAMOPEN))

    if 0 == TUCAMOPEN.hIdxTUCam:
        print('Open the camera failure')
        sys.exit()
    else:
        print('Open the camera success')

    if TUCAMRET.TUCAMRET_SUCCESS != ret:
        print('Open the first camera failure')
        sys.exit()

    # ch: 读取相机信息 | en:Read the camera informations
    # Camera name: ch:获取相机名称 | en:Get camera name
    m_infoid = TUCAM_IDINFO
    TUCAMVALUEINFO = TUCAM_VALUE_INFO(m_infoid.TUIDI_CAMERA_MODEL.value, 0, 0, 0)
    TUCAM_Dev_GetInfo(TUCAMOPEN.hIdxTUCam, pointer(TUCAMVALUEINFO))
    print('Camera Name:%#s' % TUCAMVALUEINFO.pText)

    # SN ch:获取相机序列号 | en:Get camera serial number
    TUCAM_Reg_Read = TUSDKdll.TUCAM_Reg_Read
    cSN = (c_char * 64)()
    pSN = cast(cSN, c_char_p)
    TUCAMREGRW = TUCAM_REG_RW(1, pSN, 64)
    TUCAM_Reg_Read(TUCAMOPEN.hIdxTUCam, TUCAMREGRW)
    # print(bytes(bytearray(cSN)))
    print(string_at(pSN))

    # FW ch:获取相机固件号 | en:Get camera firmware number
    TUCAMVALUEINFO = TUCAM_VALUE_INFO(m_infoid.TUIDI_VERSION_FRMW.value, 0, 0, 0)
    TUCAM_Dev_GetInfo(TUCAMOPEN.hIdxTUCam, pointer(TUCAMVALUEINFO))
    if 0 == TUCAMVALUEINFO.nValue:
        print('Version Firmware:%#s' % TUCAMVALUEINFO.pText)
    else:
        print('Version Firmware:%#X' % TUCAMVALUEINFO.nValue)

    # ch: 设置参数 | en:Set the parameters
    # ch: 设置分辨率 | en:Set the resoltuion
    TUCAM_Capa_SetValue(TUCAMOPEN.hIdxTUCam, TUCAM_IDCAPA.TUIDC_RESOLUTION.value, 0)
    # ch: 设置增益模式 | en:Set the gain mode (If supported)
    TUCAM_Capa_SetValue(TUCAMOPEN.hIdxTUCam, TUCAM_IDCAPA.TUIDC_IMGMODESELECT.value, 0)
    # ch: 设置增益 | en:Set the global gain
    TUCAM_Prop_SetValue(TUCAMOPEN.hIdxTUCam, TUCAM_IDPROP.TUIDP_GLOBALGAIN.value, 0, 0)
    # ch: 设置曝光参数 | en:Set the exposure time(milliseconds),must take off the auto exposure
    TUCAM_Capa_SetValue(TUCAMOPEN.hIdxTUCam, TUCAM_IDCAPA.TUIDC_ATEXPOSURE.value, 0)
    TUCAM_Prop_SetValue(TUCAMOPEN.hIdxTUCam, TUCAM_IDPROP.TUIDP_EXPOSURETM.value, 100.0, 0)

    m_tgr = TUCAM_TRIGGER_ATTR()
    m_frame = TUCAM_FRAME()
    m_format = TUIMG_FORMATS
    m_frformat = TUFRM_FORMATS
    m_capmode = TUCAM_CAPTURE_MODES

    # ch:设置相机内触发模式 | en:Set internal trigger mode
    TUCAM_Cap_GetTrigger(TUCAMOPEN.hIdxTUCam, pointer(m_tgr))
    m_tgr.nTgrMode = m_capmode.TUCCM_SEQUENCE.value
    m_tgr.nFrames  = 1
    m_tgr.nDelayTm = 0
    m_tgr.nExpMode   = TUCAM_TRIGGER_EXP.TUCTE_EXPTM.value
    m_tgr.nEdgeMode  = TUCAM_TRIGGER_EDGE.TUCTD_RISING.value
    m_tgr.nBufFrames = 4
    TUCAM_Cap_SetTrigger(TUCAMOPEN.hIdxTUCam, m_tgr)

    # 6. Grab image - Shared frame memory allocation
    # Allocate frame memory once for both methods
    m_frame = TUCAM_FRAME()
    m_frformat = TUFRM_FORMATS
    m_capmode = TUCAM_CAPTURE_MODES

    m_frame.pBuffer = 0
    m_frame.ucFormatGet = m_frformat.TUFRM_FMT_USUAl.value
    m_frame.uiRsdSize = 1

    # ch: 分配帧内存 | en:Allocate frame memory assuming
    TUCAM_Buf_Alloc(TUCAMOPEN.hIdxTUCam, pointer(m_frame))

    # 6.1 Grab image - Method 1: Using TUCAM_Buf_WaitForFrame (Active call)
    # This method uses active call, can use threads, contains post-processing of some images
    print('\n=== Method 1: TUCAM_Buf_WaitForFrame (Active call) ===')
    
    # 6.1.1 Start acquire the images
    TUCAM_Cap_Start(TUCAMOPEN.hIdxTUCam, m_capmode.TUCCM_SEQUENCE.value)

    # 6.1.2 Loop acquiring 10 images using WaitForFrame
    for i in range(10):
         # Wait here for the frames after image processing to be read out
         # You can change the parameter time value, avoid timeout exit caused by long exposure time
         Result = TUCAM_Buf_WaitForFrame(TUCAMOPEN.hIdxTUCam, pointer(m_frame), 1000)
         if TUCAMRET.TUCAMRET_SUCCESS == Result:
            print('Frame %d info in WaitForFrame: imageSize-%d, width-%d, height-%d' %(i+1, m_frame.uiImgSize, m_frame.usWidth, m_frame.usHeight))
         else:
            print('Called WaitForFrame failure: %X' %Result)

    # 6.1.3 Stop acquire the images
    TUCAM_Buf_AbortWait(TUCAMOPEN.hIdxTUCam)
    TUCAM_Cap_Stop(TUCAMOPEN.hIdxTUCam)

    # 6.2 Grab image - Method 2: Using Callback function (Passive call)
    # This method uses passive call, the data is closer to the underlying Raw data, 
    # generally used for high-speed data acquisition (Currently only supports monochrome cameras)
    print('\n=== Method 2: Callback function (Passive call) ===')
    
    # 6.2.1 Register the callback function that will be called by tucam when new raw frame arrives
    m_callback = CallBack(TUCAMOPEN)
    CALL_BACK_FUN = BUFFER_CALLBACK(m_callback.OnCallbackNewFrame)
    CALL_BACK_USER = CONTEXT_CALLBACK(m_callback.__class__)
    TUCAM_Buf_DataCallBack(TUCAMOPEN.hIdxTUCam, CALL_BACK_FUN, CALL_BACK_USER)

    # 6.2.2 Start acquire the images
    TUCAM_Cap_Start(TUCAMOPEN.hIdxTUCam, m_capmode.TUCCM_SEQUENCE.value)

    # 6.2.3 Wait for callback images to be acquired
    # In callback mode, we just need to wait enough time for the callback function to be called
    # The callback function will be automatically triggered when new frames arrive
    time.sleep(1) # Wait 1000ms for frames to be acquired via callback

    # 6.2.4 Stop acquire the images
    TUCAM_Cap_Stop(TUCAMOPEN.hIdxTUCam)

    # 6.3 Release the shared frame memory
    TUCAM_Buf_Release(TUCAMOPEN.hIdxTUCam)

    # 7.ch:关闭相机 | en:Close the camera
    TUCAM_Dev_Close(TUCAMOPEN.hIdxTUCam)
    print('Close the camera success')

    TUCAM_Api_Uninit()