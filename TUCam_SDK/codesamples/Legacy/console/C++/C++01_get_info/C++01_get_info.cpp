// C++01_get_info.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include "CameraManager.h"
#include <conio.h> 

void testGetInfo(CameraManager *cameraManager);

int _tmain(int argc, _TCHAR* argv[])
{
	CameraManager *cameraManager = CameraManager::GetInstance();

	if (TUCAMRET_SUCCESS == cameraManager->InitApi())
	{
		if (TUCAMRET_SUCCESS == cameraManager->OpenCamera(0))
		{
			printf("Open the camera success\r\n");
			printf("\r\n");
			testGetInfo(cameraManager);
			printf("\r\n");
			cameraManager->CloseCamera();
		}
		else
		{
			printf("Open the camera failure\r\n");
		}

		cameraManager->UnInitApi();
	}

	printf("Press any key to exit...\r\n");
	_getch();
	return 0;
}

void testGetInfo(CameraManager *cameraManager)
{
	printf("Camera  Name    : %s\r\n", cameraManager->GetCameraName());
	printf("Camera  VID     : 0x%04X\r\n", cameraManager->GetVID());
	printf("Camera  PID     : 0x%04X\r\n", cameraManager->GetPID());
	printf("Camera  Channels: %d\r\n", cameraManager->GetCameraChannels());
	printf("USB     Type    : 3.0\r\n", cameraManager->GetUSBType());
	printf("Version Firmware: %s\r\n", cameraManager->GetFirmwareVersion());
	printf("Version API     : %s\r\n", cameraManager->GetAPIVersion());
}