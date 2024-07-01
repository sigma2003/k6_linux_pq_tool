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
#if !defined(AFX_GAMMASELDLG_H__C8E4AB74_B078_4C18_808C_74E1ABBFB1D8__INCLUDED_)
#define AFX_GAMMASELDLG_H__C8E4AB74_B078_4C18_808C_74E1ABBFB1D8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaSelDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGammaSelDlg dialog

class CGammaSelDlg : public CDialog
{
// Construction
public:
	CGammaSelDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGammaSelDlg)
	enum { IDD = IDD_DIALOG_GAMMA_SEL };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaSelDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGammaSelDlg)
	afx_msg void OnBtnGamma1();
	afx_msg void OnBtnGamma2();
	afx_msg void OnBtnGamma3();
	afx_msg void OnBtnGamma4();
	afx_msg void OnBtnGamma5();
	afx_msg void OnBtnGamma6();
	afx_msg void OnBtnGamma7();
	afx_msg void OnBtnGamma8();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMASELDLG_H__C8E4AB74_B078_4C18_808C_74E1ABBFB1D8__INCLUDED_)
