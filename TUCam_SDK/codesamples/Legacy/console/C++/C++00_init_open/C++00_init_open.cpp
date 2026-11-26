// C++00_init_open.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include "../manager/CameraManager.h"
#include <conio.h> 

void testInitOpen();

int _tmain(int argc, _TCHAR* argv[])
{
	testInitOpen();
	return 0;
}

void testInitOpen()
{
	CameraManager *cameraManager = CameraManager::GetInstance();

	if (TUCAMRET_SUCCESS == cameraManager->InitApi())
	{
		if (TUCAMRET_SUCCESS == cameraManager->OpenCamera(0))
		{
			printf("Open the camera success\r\n");
			cameraManager->CloseCamera();
		}
		else
		{
			printf("Open the camera failure\r\n");
		}

		cameraManager->UninitApi();
	}

	printf("Press any key to exit...\r\n");
	_getch();
}