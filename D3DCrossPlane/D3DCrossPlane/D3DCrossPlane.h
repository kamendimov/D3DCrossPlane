
// D3DCrossPlane.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CD3DCrossPlaneApp:
// See D3DCrossPlane.cpp for the implementation of this class
//

class CD3DCrossPlaneApp : public CWinApp
{
public:
	CD3DCrossPlaneApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CD3DCrossPlaneApp theApp;
