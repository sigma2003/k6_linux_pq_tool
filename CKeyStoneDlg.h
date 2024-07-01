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
// CkeyStoneDlg.h : header file
//
#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

typedef struct _CFG_KEYSTONE_T
{
	int EnVH;
	int V;
	int H;
	int x1;
	int y1;
	int x2;
	int y2;
	int x3;
	int y3;
	int x4;
	int y4;
	int is_bmp;
	int width;
	int height;
	int block3_422_even_avg;
	int block3_422;
	int boundary_black;
	int line_delay;
	int hpf_gain;
	int y_max;
	int x_max;
	int keystone_rgb_full_e;
	int keystone_ycc_709;
	int keystone_ycc_clip;
	int lpf_gain_sel;
	int no_dram_mode;
} CFG_KEYSTONE_T, *LPCFG_KEYSTONE_T;

typedef int (_cdecl *pfkeystoe_sw_top) (CFG_KEYSTONE_T*, REG_KEYSTONE_T*); 
/////////////////////////////////////////////////////////////////////////////
// KEYSTONE dialog

class CKeyStoneDlg : public CDialog
{
	// Construction
public:
	CKeyStoneDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CKeyStoneDlg();
	void UpdateUI();
	CFG_KEYSTONE_T m_keystoneInData;
	REG_KEYSTONE_T m_keystoneParam;
	KeyStoneCommon m_keystoneCommon;
	HMODULE	pKeyStone;
	// Dialog Data
	//{{AFX_DATA(KeyStone)
	enum { IDD = IDD_DIALOG_KEYSTONE };

	BOOL	m_bKeyStone_Sync;
	pfkeystoe_sw_top m_pfkeystoe_sw_top;
	//}}AFX_DATA

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(KeyStone)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void InitialData();
	VOID LoadKeyStoneLib();

protected:	
	BOOL m_bSync;
	// Generated message map functions
	//{{AFX_MSG(CKeyStoneDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnLoadParam();
	afx_msg void OnBtnSaveParam();
	afx_msg void OnBTNReadXml();
	afx_msg void OnBTNWriteXml();
	afx_msg void OnBTNCalculate();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
