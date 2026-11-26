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
    # ch:获取相机名称 | en:Get camera name
    node = TUCAM_ELEMENT()
    node.pName = c_char_p(b"DeviceModelName")
    m_xmldevice = TUXML_DEVICE
    buf = create_string_buffer(128)
    memset(buf, 0, 128)
    node.pTransfer = cast(buf, c_char_p)
    ret = TUCAM_GenICam_GetElementValue(TUCAMOPEN.hIdxTUCam, pointer(node), m_xmldevice.TU_CAMERA_XML.value)
    if TUCAMRET.TUCAMRET_SUCCESS != ret:
        sys.exit()
    print('The Camera Name is:%#s' % node.pTransfer)

    # ch:获取相机SN码 | en:Get camera SN
    node.pName = c_char_p(b"DeviceSerialNumber")
    node.pTransfer = cast(buf, c_char_p)
    ret = TUCAM_GenICam_GetElementValue(TUCAMOPEN.hIdxTUCam, pointer(node), m_xmldevice.TU_CAMERA_XML.value)
    if TUCAMRET.TUCAMRET_SUCCESS != ret:
        sys.exit()
    print('The SN is:%#s' % node.pTransfer)

    # ch:获取相机固件码 | en:Get firmware version
    node.pName = c_char_p(b"DeviceVersion")
    node.pTransfer = cast(buf, c_char_p)
    ret = TUCAM_GenICam_GetElementValue(TUCAMOPEN.hIdxTUCam, pointer(node), m_xmldevice.TU_CAMERA_XML.value)
    if TUCAMRET.TUCAMRET_SUCCESS != ret:
        sys.exit()
    print('The firmware version is:%#s' % node.pTransfer)

    # ch: 设置参数 | en:Set the parameters
    # ch: 设置参数 | en:Set the parameters
    # ch: 设置ROI | en:Set the ROI
    nodeOffsetX = TUCAM_ELEMENT()
    nodeOffsetX.pName = c_char_p(b"OffsetX")
    nodeOffsetX.uValue.Int64.nVal = 0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeOffsetX), m_xmldevice.TU_CAMERA_XML.value)

    nodeOffsetY = TUCAM_ELEMENT()
    nodeOffsetY.pName = c_char_p(b"OffsetY")
    nodeOffsetY.uValue.Int64.nVal = 0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeOffsetY), m_xmldevice.TU_CAMERA_XML.value)

    nodeWidth = TUCAM_ELEMENT()
    nodeWidth.pName = c_char_p(b"Width")
    nodeWidth.uValue.Int64.nVal = 96
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeWidth), m_xmldevice.TU_CAMERA_XML.value)

    nodeHeight = TUCAM_ELEMENT()
    nodeHeight.pName = c_char_p(b"Height")
    nodeHeight.uValue.Int64.nVal = 100
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeHeight), m_xmldevice.TU_CAMERA_XML.value)

    # ch: 设置曝光时间 | en:Set the exposure time(milliseconds)
    nodeExposureTime = TUCAM_ELEMENT()
    nodeExposureTime.pName = c_char_p(b"ExposureTime")
    nodeExposureTime.uValue.Int64.nVal = 1000
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeExposureTime), m_xmldevice.TU_CAMERA_XML.value)

    # ch: 设置帧率 | en:Set the frame rate (If supported)
    nodeFrameRate = TUCAM_ELEMENT()
    nodeFrameRate.pName = c_char_p(b"AcquisitionFrameRate")
    nodeFrameRate.uValue.Double.nVal = 10.0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeFrameRate), m_xmldevice.TU_CAMERA_XML.value)

    # ch:设置相机内触发模式 | en:Set internal trigger mode
    nodeTriggerMode = TUCAM_ELEMENT()
    nodeTriggerMode.pName = c_char_p(b"TriggerMode")
    nodeTriggerMode.uValue.Int64.nVal = 0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeTriggerMode), m_xmldevice.TU_CAMERA_XML.value)

    nodeTriggerMultipleImages = TUCAM_ELEMENT()
    nodeTriggerMultipleImages.pName = c_char_p(b"TriggerMultipleImages")
    nodeTriggerMultipleImages.uValue.Int64.nVal = 1
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeTriggerMultipleImages), m_xmldevice.TU_CAMERA_XML.value)

    nodeTriggerInputDelay = TUCAM_ELEMENT()
    nodeTriggerInputDelay.pName = c_char_p(b"TriggerInputDelay")
    nodeTriggerInputDelay.uValue.Int64.nVal = 0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeTriggerInputDelay), m_xmldevice.TU_CAMERA_XML.value)

    nodeTriggerInputEdge = TUCAM_ELEMENT()
    nodeTriggerInputEdge.pName = c_char_p(b"TriggerInputEdge")
    nodeTriggerInputEdge.uValue.Int64.nVal = 0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeTriggerInputEdge), m_xmldevice.TU_CAMERA_XML.value)

    nodeTriggerExposureType = TUCAM_ELEMENT()
    nodeTriggerExposureType.pName = c_char_p(b"TriggerExposureType")
    nodeTriggerExposureType.uValue.Int64.nVal = 0
    TUCAM_GenICam_SetElementValue(TUCAMOPEN.hIdxTUCam, pointer(nodeTriggerExposureType), m_xmldevice.TU_CAMERA_XML.value)

    m_tgr = TUCAM_TRIGGER_ATTR()
    m_frame = TUCAM_FRAME()
    m_format = TUIMG_FORMATS
    m_frformat = TUFRM_FORMATS
    m_capmode = TUCAM_CAPTURE_MODES

    # ch:设置帧缓存数量 | en:Set the frames of the underlying data buffer
    #TUCAM_Cap_GetTrigger(TUCAMOPEN.hIdxTUCam, pointer(m_tgr))
    m_tgr.nBufFrames = 4
    TUCAM_Cap_SetTrigger(TUCAMOPEN.hIdxTUCam, m_tgr)

    # 7. Grab image - Shared frame memory allocation
    # Allocate frame memory once for both methods
    m_frame = TUCAM_FRAME()
    m_frformat = TUFRM_FORMATS
    m_capmode = TUCAM_CAPTURE_MODES

    m_frame.pBuffer = 0
    m_frame.ucFormatGet = m_frformat.TUFRM_FMT_USUAl.value
    m_frame.uiRsdSize = 1

    # ch: 分配帧内存 | en:Allocate frame memory assuming
    TUCAM_Buf_Alloc(TUCAMOPEN.hIdxTUCam, pointer(m_frame))

    # 7.1 Grab image - Method 1: Using TUCAM_Buf_WaitForFrame (Active call)
    # This method uses active call, can use threads, contains post-processing of some images
    print('\n=== Method 1: TUCAM_Buf_WaitForFrame (Active call) ===')
    
    # 7.1.1 Start acquire the images
    TUCAM_Cap_Start(TUCAMOPEN.hIdxTUCam, m_capmode.TUCCM_SEQUENCE.value)

    # 7.1.2 Loop acquiring 10images using WaitForFrame
    for i in range(10):
         # Wait here for the frames after image processing to be read out
         # You can change the parameter time value, avoid timeout exit caused by long exposure time
         Result = TUCAM_Buf_WaitForFrame(TUCAMOPEN.hIdxTUCam, pointer(m_frame), 1000)
         if TUCAMRET.TUCAMRET_SUCCESS == Result:
            print('Frame %d info in WaitForFrame: imageSize-%d, width-%d, height-%d' %(i+1, m_frame.uiImgSize, m_frame.usWidth, m_frame.usHeight))
         else:
            print('Called WaitForFrame failure: %X' %Result)

    # 7.1.3 Stop acquire the images
    TUCAM_Buf_AbortWait(TUCAMOPEN.hIdxTUCam)
    TUCAM_Cap_Stop(TUCAMOPEN.hIdxTUCam)

    # 7.2 Grab image - Method 2: Using Callback function (Passive call)
    # This method uses passive call, the data is closer to the underlying Raw data, 
    # generally used for high-speed data acquisition (Currently only supports monochrome cameras)
    print('\n=== Method 2: Callback function (Passive call) ===')
    
    # 7.2.1 Register the callback function that will be called by tucam when new raw frame arrives
    m_callback = CallBack(TUCAMOPEN)
    CALL_BACK_FUN = BUFFER_CALLBACK(m_callback.OnCallbackNewFrame)
    CALL_BACK_USER = CONTEXT_CALLBACK(m_callback.__class__)
    TUCAM_Buf_DataCallBack(TUCAMOPEN.hIdxTUCam, CALL_BACK_FUN, CALL_BACK_USER)

    # 7.2.2 Start acquire the images
    TUCAM_Cap_Start(TUCAMOPEN.hIdxTUCam, m_capmode.TUCCM_SEQUENCE.value)

    # 7.2.3 Wait for callback images to be acquired
    # In callback mode, we just need to wait enough time for the callback function to be called
    # The callback function will be automatically triggered when new frames arrive
    time.sleep(1) # Wait 1000ms for frames to be acquired via callback

    # 7.2.4 Stop acquire the images
    TUCAM_Cap_Stop(TUCAMOPEN.hIdxTUCam)

    # 7.3 Release the shared frame memory
    TUCAM_Buf_Release(TUCAMOPEN.hIdxTUCam)

    # 7.ch:关闭相机 | en:Close the camera
    TUCAM_Dev_Close(TUCAMOPEN.hIdxTUCam)
    print('Close the camera success')

    TUCAM_Api_Uninit()