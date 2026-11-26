// C++25_set_exposure.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include <conio.h> 
#include "../manager/CameraManager.h"

int _tmain(int argc, _TCHAR* argv[])
{
	CameraManager *cameraManager = CameraManager::GetInstance();

	if (TUCAMRET_SUCCESS == cameraManager->InitApi())
	{
		if (TUCAMRET_SUCCESS == cameraManager->OpenCamera(0))
		{
			printf("Open the camera success\r\n");

			printf("Set Auto Exposure\n");
			cameraManager->SetAutoExposure();
			Sleep(2000);
			cameraManager->ShowAverageGray();

			cameraManager->SetExposure(10);
			cameraManager->ShowAverageGray();
			cameraManager->SetExposure(20);
			cameraManager->ShowAverageGray();
			cameraManager->SetExposure(30);
			cameraManager->ShowAverageGray();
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
	return 0;
}

