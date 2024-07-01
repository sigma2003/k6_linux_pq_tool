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
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LocalDimming.h : header file

#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
#pragma warning(disable : 4786) 

typedef struct  
{
	//subversion version;
	//UINT32 nMajorVersion;
	INT32 local_dimming[67];
} localdimming;

/////////////////////////////////////////////////////////////////////////////
// LOCALDIMMING dialog

class LocalDimmingDlg : public CDialog
{
	// Construction
public:
	LocalDimmingDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~LocalDimmingDlg();

	// Dialog Data
	//{{AFX_DATA(LOCALDIMMING)
	enum { IDD = IDD_DIALOG_LOCALDIMMING};
	BOOL	m_LocalDimming_Sync;
	LOCALDIMMING_Common m_LoacalDimmingCommn;
	//}}AFX_DATA

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(LOCALDIMMING)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void InitialLocalDimmingData();
	void SetDlgItem();
	void InitDocLDXml();
protected:
	void ChangeTabSel(int nIndex);
	void SetValue(); 
	void GetValue();
	// Generated message map functions
	//{{AFX_MSG(CHdrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetValue();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBtnLocalDimmingLoadParam();
	afx_msg void OnBtnLocalDimmingSaveParam();
	afx_msg void OnBtnSetValue();
	afx_msg void OnBtnGetValue();
	afx_msg void OnBTNReadXml();
	afx_msg void OnBTNWriteXml();
	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
