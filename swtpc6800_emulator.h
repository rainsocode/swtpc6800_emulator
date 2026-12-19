
// swtpc6800_emulator.h: PROJECT_NAME 應用程式的主要標頭檔
//

#pragma once

#ifndef __AFXWIN_H__
	#error "對 PCH 在包含此檔案前先包含 'pch.h'"
#endif

#include "resource.h"		// 主要符號


// Cswtpc6800emulatorApp:
// 查看 swtpc6800_emulator.cpp 以了解此類別的實作
//

class Cswtpc6800emulatorApp : public CWinApp
{
public:
	Cswtpc6800emulatorApp();

// 覆寫
public:
	virtual BOOL InitInstance();

// 程式碼實作

	DECLARE_MESSAGE_MAP()
};

extern Cswtpc6800emulatorApp theApp;
