/*
 * SPDX-FileCopyrightText: 2022 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2022 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
// ColorAdjustTool.h : main header file for the COLORADJUSTTOOL application
//

#if !defined(AFX_COLORADJUSTTOOL_H__BC984DF5_1DC2_4E40_9B3C_47105AE7ABAC__INCLUDED_)
#define AFX_COLORADJUSTTOOL_H__BC984DF5_1DC2_4E40_9B3C_47105AE7ABAC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CColorAdjustToolApp:
// See ColorAdjustTool.cpp for the implementation of this class
//

class CColorAdjustToolApp : public CWinApp
{
public:
	CColorAdjustToolApp();
	void InitialDialog();
	ULONG_PTR m_pGdiToken;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorAdjustToolApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation

public:
	//{{AFX_MSG(CColorAdjustToolApp)
	afx_msg void OnAppAbout();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLORADJUSTTOOL_H__BC984DF5_1DC2_4E40_9B3C_47105AE7ABAC__INCLUDED_)
