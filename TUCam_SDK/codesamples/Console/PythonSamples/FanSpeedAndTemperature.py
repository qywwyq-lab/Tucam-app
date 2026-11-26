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
import threading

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

    def CloseCamera(self):
        # 7.ch:关闭相机 | en:Close the camera
        TUCAM_Dev_Close(self.TUCAMOPEN.hIdxTUCam)
        print('Close the camera success')

    def TemperatureThread(self):
        while 1 == self.abortFlag :
            time.sleep(1)
            temperature = c_double(0.0)
            lock.acquire()
            result = TUCAM_Prop_GetValue(self.TUCAMOPEN.hIdxTUCam, TUCAM_IDPROP.TUIDP_TEMPERATURE.value, pointer(temperature), 0)
            lock.release()
            if TUCAMRET.TUCAMRET_SUCCESS != result:
                print('Cannot support get sensor temperature')
                break
            else:
                print('Current sensor temperature is %.1f ℃' %float(temperature.value))

if __name__ == '__main__':
    # 1.ch:初始化sdk api | en:Init the sdk api
    demo = Tucam()
    # 2.ch:打开第一个相机 | en:Open the first camera
    demo.OpenCamera(0)

    if 0 != demo.TUCAMOPEN.hIdxTUCam:
        # 4.ch:开启读温线程显示温度 | en:Start the thread that shows current temperature
        demo.abortFlag = 1
        lock = threading.Lock()
        tempThread = threading.Thread(target=demo.TemperatureThread)
        tempThread.start()
        time.sleep(5)

        # 5.ch:获取零度参考数值 | en:Get the zero value of temperature
        infoID = TUCAM_IDINFO
        valInfo = TUCAM_VALUE_INFO(infoID.TUIDI_ZEROTEMPERATURE_VALUE.value, 0, 0, 0)
        TUCAM_Dev_GetInfo(demo.TUCAMOPEN.hIdxTUCam, pointer(valInfo))
        tempZero = valInfo.nValue

        # 6.ch:设置新温度到-10度 | en:Set new temperature setpoint -10 ℃
        propID = TUCAM_IDPROP
        tempAttr = TUCAM_PROP_ATTR()
        tempAttr.idProp = propID.TUIDP_TEMPERATURE.value
        tempAttr.nIdxChn = 0
        result = TUCAM_Prop_GetAttr(demo.TUCAMOPEN.hIdxTUCam, pointer(tempAttr))

        if TUCAMRET.TUCAMRET_SUCCESS == result:
            if 1000 == tempAttr.dbValMax:
                tempNew = tempZero - 100;
                TUCAM_Prop_SetValue(demo.TUCAMOPEN.hIdxTUCam, tempAttr.idProp, tempNew, 0)
                print('Temperature setpoint set to %.2f ℃' %((tempNew - tempZero) / 10.0))
            else:
                tempNew = tempZero - 10;
                TUCAM_Prop_SetValue(demo.TUCAMOPEN.hIdxTUCam, tempAttr.idProp, tempNew, 0)
                print('Temperature setpoint set to %d ℃' %(tempNew - tempZero))

        # 7.ch:获取风扇范围和档位列表 | en:Get the fan speed range and traverse the values
        fanText = TUCAM_VALUE_TEXT()
        fanAttr = TUCAM_CAPA_ATTR()
        fanAttr.idCapa = TUCAM_IDCAPA.TUIDC_FAN_GEAR.value
        result = TUCAM_Capa_GetAttr(demo.TUCAMOPEN.hIdxTUCam, pointer(fanAttr))

        if TUCAMRET.TUCAMRET_SUCCESS == result:
            cnt = fanAttr.nValMax - fanAttr.nValMin + 1
            szFan = (c_char * 64)()
            fanText.nID = TUCAM_IDCAPA.TUIDC_FAN_GEAR.value
            fanText.nTextSize = 64
            fanText.pText = cast(szFan, c_char_p)
            for i in range(cnt):
                # Set new fan speed
                TUCAM_Capa_SetValue(demo.TUCAMOPEN.hIdxTUCam, TUCAM_IDCAPA.TUIDC_FAN_GEAR.value, i)
                fanText.dbValue = i
                TUCAM_Capa_GetValueText(demo.TUCAMOPEN.hIdxTUCam, pointer(fanText))
                print('Fan speed set to: %s' %fanText.pText);
                time.sleep(5)

            # Set default fan speed
            TUCAM_Capa_SetValue(demo.TUCAMOPEN.hIdxTUCam, TUCAM_IDCAPA.TUIDC_FAN_GEAR.value, fanAttr.nValDft)

            fanText.dbValue = fanAttr.nValDft
            TUCAM_Capa_GetValueText(demo.TUCAMOPEN.hIdxTUCam, pointer(fanText))
            print('Fan speed set to default: %s' %fanText.pText);

        # 8.ch:退出度温线程 | en:Quit the temperature thread
        demo.abortFlag = 0
        tempThread.join()

        # 9.ch:关闭相机 | en:Close the camera
        demo.CloseCamera()

    # 10.ch:反初始化sdk api | en:Uninit the sdk api
    TUCAM_Api_Uninit()