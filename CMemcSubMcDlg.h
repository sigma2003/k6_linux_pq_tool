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
// CMemcSubMe10Dlg.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define cursor0_posi 0x581006c0
#define cursor0_color 0x581006c4
#define cursor1_posi 0x581006c8
#define cursor1_color 0x581006cc
#define mc_false_color 0x581006dc
#define internal_debug 0x581006e0

typedef struct _memc_mc_param
{
	INT32 cursor_x0;
	INT32 cursor_y0;
	INT32 cursor_color_y0;
	INT32 cursor_color_u0;
	INT32 cursor_color_v0;
	INT32 cursor_x1;
	INT32 cursor_y1;
	INT32 cursor_color_y1;
	INT32 cursor_color_u1;
	INT32 cursor_color_v1;
	BYTE cursor_en;
	BYTE cursor_show;
	BYTE show_sel;
	BOOL show_mv_mode;
	BOOL show_occl_mode;
	BYTE show_intp_mode;
	BYTE show_pt_mode;
	BYTE show_lbmc;
	BOOL show_scene_chg;
	BYTE show_gain;
}memc_mc_param;

/////////////////////////////////////////////////////////////////////////////
// MEMC MC dialog

class CMemcSubMcDlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
public:
	CMemcSubMcDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMemcSubMcDlg();

	memc_mc_param m_MemcMcParam;
	BYTE pt_mode1, pt_mode2;
	BOOL show_cursor0, show_cursor1, cursor0_en, cursor1_en;
	void UpDataUI();
	// Dialog Data
	//{{AFX_DATA(CMemcSubMcDlg)
	enum { IDD = IDD_DIALOG_MEMC_MC};
	//}}AFX_DATA


	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMemcSubMcDlg)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

protected:

	// Generated message map functions
	//{{AFX_MSG(CMemcSubMcDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBtnSetValue();
	afx_msg void OnBtnGetValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

