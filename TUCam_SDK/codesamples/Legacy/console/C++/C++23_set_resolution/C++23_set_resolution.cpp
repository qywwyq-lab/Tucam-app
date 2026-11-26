// C++23_set_resolution.cpp : 定义控制台应用程序的入口点。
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
			printf("\r\n");

			cameraManager->OpenStream();
			for (int i = 0; i < cameraManager->GetResolutionCount(); ++i)
			{
				cameraManager->CloseStream();
				cameraManager->SetResolution(i);
				cameraManager->ShowAverageGray();
			}
			cameraManager->CloseStream();
			printf("\r\n");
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

