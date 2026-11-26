// C++02_get_infoex.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include "CameraManager.h"
#include <conio.h> 

void testGetInfoEx(CameraManager *cameraManager, UINT uiIdx);

int _tmain(int argc, _TCHAR* argv[])
{
	CameraManager *cameraManager = CameraManager::GetInstance();
	if (TUCAMRET_SUCCESS == cameraManager->InitApi())
	{
		printf("\r\n");
		testGetInfoEx(cameraManager, 0);
		printf("\r\n");

		cameraManager->UnInitApi();
	}

	printf("Press any key to exit...\r\n");
	_getch();
	return 0;
}

void testGetInfoEx(CameraManager *cameraManager, UINT uiIdx)
{
	printf("Camera  Name    : %s\r\n", cameraManager->GetCameraName(uiIdx));
	printf("Camera  VID     : 0x%04X\r\n", cameraManager->GetVID(uiIdx));
	printf("Camera  PID     : 0x%04X\r\n", cameraManager->GetPID(uiIdx));
	printf("USB     Type    : 3.0\r\n", cameraManager->GetUSBType(uiIdx));
	printf("Version API     : %s\r\n", cameraManager->GetAPIVersion(uiIdx));
}