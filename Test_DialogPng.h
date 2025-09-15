
// Test_DialogPng.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CTest_DialogPngApp:
// See Test_DialogPng.cpp for the implementation of this class
//

class CTest_DialogPngApp : public CWinApp
{
public:
	CTest_DialogPngApp();

	ULONG_PTR	m_gdiplusToken;

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
	virtual int ExitInstance();
};

extern CTest_DialogPngApp theApp;