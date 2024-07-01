/*
 * SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
#if !defined(AFX_DEBUGDLG_H__E4BE320D_09C1_4A38_98A1_11103DF889AA__INCLUDED_)
#define AFX_DEBUGDLG_H__E4BE320D_09C1_4A38_98A1_11103DF889AA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DebugDlg.h : header file
//

//#include "TermDlg.h"
#include "SlrCoeffDlg.h"
#include "DebugMiscDlg.h"
#include "DebugDlgPage1.h"
#include "DebugDlgPage2.h"


/////////////////////////////////////////////////////////////////////////////
// CDebugDlg dialog

enum PAGE_DEBUG_TAB_SEL
{
	DEBUG_TAB_DEBUG_INFO = 0,
	DEBUG_TAB_SLR_COEFF,
	//DEBUG_TAB_TERM,
	DEBUG_TAB_MISC
};

enum PAGE_DEBUG_TAB_ALL
{
	DEBUG_TAB_DEBUG_PAGE1 = 0,
	DEBUG_TAB_DEBUG_PAGE2
};


class CDebugDlg : public CDialog
{
// Construction
public:
	CDebugDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDebugDlg)
	enum { IDD = IDD_DIALOG_DEBUG };
	CTabCtrl	m_ctrlTabDebug;
	CTabCtrl	m_ctrlTabDebugAll;
	CEdit	m_ctrlEditInfo;
	CString	m_strEditInfo;
	BOOL 	m_bSync;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDebugDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	//CTermDlg m_dlgTerm;
	CSlrCoeffDlg m_dlgSlrCoeff;
	//CDebugMiscDlg m_dlgDebugMisc;
	CDebugDlgPage1 m_dlgDebugPage1;
	CDebugDlgPage2 m_dlgDebugPage2;
	
	BOOL m_bDoInit;
	BOOL m_bInited;
	int m_nTabSel;
	int m_nTabSelAll;
	
	void GetInfoFunc();
	void GetDebugFunc();
	void TabSwitch(int nIndex);
	void TabSwitchAll(int nIndex);
	
	// Generated message map functions
	//{{AFX_MSG(CDebugDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGetInfo();
	afx_msg void OnGetDebug();
	afx_msg void OnInitValue();
	afx_msg void OnSelchangeTabDebug(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeTabDebugAll(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEBUGDLG_H__E4BE320D_09C1_4A38_98A1_11103DF889AA__INCLUDED_)
