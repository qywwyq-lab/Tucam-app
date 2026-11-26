// C++21_genicam_para_set.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include <conio.h> 
#include "../manager/CameraManager.h"

void SetParameter();

int _tmain(int argc, _TCHAR* argv[])
{
	SetParameter();
	printf("Press any key to exit...\r\n");
	_getch();
	return 0;
}

void SetParameter()
{
	CameraManager *cameraManager = CameraManager::GetInstance();

	if (TUCAMRET_SUCCESS == cameraManager->InitApi())
	{
		if (TUCAMRET_SUCCESS == cameraManager->OpenCamera(0))
		{
			printf("Open the camera success\r\n");
			cameraManager->SetParameter();
			cameraManager->CloseCamera();
		}
		else
		{
			printf("Open the camera failure\r\n");
		}

		cameraManager->UninitApi();
	}
}
