#!/usr/bin/env python
# coding: utf-8
'''
Created on 2024-08-19
@author:fdy
'''

import ctypes
from ctypes import *
from TUCam import *
from enum import Enum
import time

class Tucam():
    def __init__(self):
        self.Path = './'
        self.TUCAMINIT = TUCAM_INIT(0, self.Path.encode('utf-8'))
        TUCAM_Api_Init(pointer(self.TUCAMINIT), 1000)
        self.count = self.TUCAMINIT.uiCamCount
        self.TUCAMOPEN = TUCAM_OPEN(0, 0)

        if self.TUCAMINIT.uiCamCount == 0:
            print('No Camera found!')
            return
        print('Connected %d camera' %self.TUCAMINIT.uiCamCount)

    def OpenCamera(self, Idx):

        if  Idx >= self.TUCAMINIT.uiCamCount:
            return

        self.TUCAMOPEN = TUCAM_OPEN(Idx, 0)

        TUCAM_Dev_Open(pointer(self.TUCAMOPEN))

        if 0 == self.TUCAMOPEN.hIdxTUCam:
            print('Open the camera failure')
            return
        else:
            print('Open the camera success')

    def AllocCaptureBuffers(self):
        self.m_frame = TUCAM_FRAME()
        m_frformat= TUFRM_FORMATS

        self.m_frame.pBuffer     = 0
        self.m_frame.ucFormatGet = m_frformat.TUFRM_FMT_USUAl.value
        self.m_frame.uiRsdSize   = 1

        # Allocate frame memory assuming
        TUCAM_Buf_Alloc(self.TUCAMOPEN.hIdxTUCam, pointer(self.m_frame))

    def CreateBuffers(self, num, size):
        buffers = []
        info = TUCAM_IMG_HEADER()
        for i in range(num):
            buffer = ctypes.create_string_buffer(size)
            address = addressof(buffer)
            pointerData = c_void_p(address)
            memmove(pointer(info), pointer(self.m_frame), sizeof(info))
            info.pImgData = ctypes.cast(address + self.m_frame.usHeader, ctypes.c_void_p)
            info.pImgHist = ctypes.cast(address + self.m_frame.usHeader + self.m_frame.uiImgSize, ctypes.c_void_p)
            memmove(pointerData, pointer(info), sizeof(info))
            buffers.append(buffer)
        return buffers

    def StopCapture(self):
        TUCAM_Buf_AbortWait(self.TUCAMOPEN.hIdxTUCam)
        TUCAM_Cap_Stop(self.TUCAMOPEN.hIdxTUCam)
        TUCAM_Buf_Release(self.TUCAMOPEN.hIdxTUCam)

    def CloseCamera(self):
        # 7.ch:关闭相机 | en:Close the camera
        TUCAM_Dev_Close(self.TUCAMOPEN.hIdxTUCam)
        print('Close the camera success')

if __name__ == '__main__':
    # 1.ch:初始化sdk api | en:Init the sdk api
    demo = Tucam()
    # 2.ch:打开第一个相机 | en:Open the first camera
    demo.OpenCamera(0)

    if 0 != demo.TUCAMOPEN.hIdxTUCam:
        frameNumbers = 10
        # 3.ch:分配内存 | en:Allocate capture buffers
        demo.AllocCaptureBuffers()
        bufferSize = demo.m_frame.usHeader + demo.m_frame.uiImgSize + demo.m_frame.uiHstSize
        bufferList = demo.CreateBuffers(frameNumbers, bufferSize)

        # 4.ch:开始采集 | en:Start caputre
        TUCAM_Cap_Start(demo.TUCAMOPEN.hIdxTUCam, TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE.value)

        # 5.ch:循环采集10张图 | en:Loop acquiring 10 images
        for i in range(frameNumbers):
            TUCAM_Buf_Attach(demo.TUCAMOPEN.hIdxTUCam, c_void_p(addressof(bufferList[i])), bufferSize)
            # Wait here for the frames
            TUCAM_Buf_WaitForFrame(demo.TUCAMOPEN.hIdxTUCam, pointer(demo.m_frame), 1000)

        # 6.ch:展示10张图片信息 | en:Display 10 image info
        for i in range(frameNumbers):
            info = TUCAM_FRAME()
            pointerData = c_void_p(addressof(bufferList[i]))
            memmove(pointer(info), pointerData, sizeof(info))
            print('Frame info: address-0x%#x, index-%d, width-%d, height-%d, imageSize-%d' %(pointerData.value, i, info.usWidth, info.usHeight, info.uiImgSize))

        # restore internal buffer
        # before called TUCAM_Buf_Release
        TUCAM_Buf_Detach(demo.TUCAMOPEN.hIdxTUCam)

        # 7.ch:停止采集 | en:Stop capture
        demo.StopCapture()

        # 8.ch:关闭相机 | en:Close the camera
        demo.CloseCamera()

    TUCAM_Api_Uninit()