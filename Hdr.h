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
#if !defined(AFX_HDR_H__A3D97381_753B_46DA_A6B6_7A7A47941A8F__INCLUDED_)
#define AFX_HDR_H__A3D97381_753B_46DA_A6B6_7A7A47941A8F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Hdr.h : header file
//
#include "ParamDefine.h"
#include "CHdrSubDegamma.h"
#include "CHdrSubRegamma.h"
#include "CHdrSubTonemapping.h"
#include "CHdrSubConfig.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
#include "CHDRGamutMappingDlg.h"
using namespace pugi;

/////////////////////////////////////////////////////////////////////////////
// HDR dialog

class CHdrDlg : public CDialog
{
	// Construction
public:
	CHdrDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHdrDlg();
	void CreateSubWindow();
	void UpdataUI();
	
	// Dialog Data
	//{{AFX_DATA(HDR)
	enum { IDD = IDD_DIALOG_HDR };
	BOOL	m_Hdr_Sync;
	CTabCtrl	m_HDR;
	//}}AFX_DATA
	CHdrDegammaDlg m_dlgDegamma;
	CHdrRegammaDlg m_dlgRegamma;
	CHdrToneMappingDlg m_dlgTonemapping;
	CHdrConfigDlg m_dlgConfig;
	CHDRGamutMappingDlg m_dlgGamutMapping;
	INT m_HDR_TabSel;
	CRect m_rectHdr;
	HDR_PARAM m_HdrParam;
	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(HDR)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

protected:
	void ChangeTabSel(int nIndex);

	// Generated message map functions
	//{{AFX_MSG(CHdrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabHdr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBTNHDRExportValue();
	afx_msg void OnBTNHDRImportValue();
	afx_msg BOOL OnBTNHDRSetValue();
	afx_msg BOOL OnBTNHDRGetValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HDR_H__A3D97381_753B_46DA_A6B6_7A7A47941A8F__INCLUDED_)
