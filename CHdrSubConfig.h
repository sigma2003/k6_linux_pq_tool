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
// Hdr.h : header file
//
#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

/////////////////////////////////////////////////////////////////////////////
// HDR_Config dialog

class CHdrConfigDlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
	void SetDlgItem(int nSence);
public:
	CHdrConfigDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHdrConfigDlg();
	char g_szHdrXmlPath[MAX_PATH];
	HDR_CONFIG_PARAM m_hdrCFGData;
	HDR_CONFIG_REG m_hdrCFGReg;
	CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&> m_hdrCFGFileItemList;
	xml_document m_docHdr;
	BOOL LoadConfig(CString configFilePath);
	HDR_CONFIG_FILE_ITEM* GetConfigBySceneFromList(int scene);
	HDR_CONFIG_FILE_ITEM* m_pCurHdrConfig;
	void UpDataUI();
	// Dialog Data
	//{{AFX_DATA(HDR)
	enum { IDD = IDD_DIALOG_HDR_CONFIG };
	BYTE m_bRangeMode;
	//}}AFX_DATA

	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(HDR)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

protected:
	int m_nHdrMode;
	void SetValue();
	void GetValue();
	void SaveConfig();
	// Generated message map functions
	//{{AFX_MSG(CHdrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBTNSetValue();
	afx_msg void OnBTNGetValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonHdrConfigExport();
	afx_msg void OnBnClickedButtonHdrConfigImport();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

