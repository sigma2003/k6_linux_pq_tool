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
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CCprDecDlg.h : header file
//
#pragma warning(disable : 4786) 
#include "pugixml.hpp"
#include "pugiconfig.hpp"
//#include "CCprDlg.h"
#include "ParamDefine.h"
using namespace pugi;
using namespace std;

/////////////////////////////////////////////////////////////////////////////
// Encode dialog

class CCprDecDlg : public CDialog
{
	// Construction
public:
	CCprDecDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCprDecDlg();
	CPR_PARAM* m_pCprDec;
	UINT8 m_nCurTrancVar;	
	INT m_DecMode;
	// Dialog Data
	//{{AFX_DATA(CCprDecDlg)
	enum { IDD = IDD_DIALOG_CPR_DEC};

	BOOL	m_bCpr_Sync;
	void UpdataUI();
	void SetDlgItem();
	//}}AFX_DATA

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCprEncDlg)

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	// Generated message map functions
	//{{AFX_MSG(CCprDecDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg void OnDeltaposSpinICSC(NMHDR *pNMHDR, LRESULT *pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
