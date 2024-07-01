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
// CCprDlg.h : header file
//
//#pragma warning(disable : 4786) 
#include "CCprEncDlg.h"
#include "CCprDecDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
#include "ParamDefine.h"
using namespace pugi;
using namespace std;

//typedef struct _CPR_PARAM
//{
//	INT32 gen_mode_10bit;
//	INT32 pixel_format;
//	INT32 is_lossless;
//	INT32 align_en;
//	INT32 csc_en;
//	INT32 icsc_en;
//	INT32 csc_format;
//	INT32 trans_en;
//	INT32 mirror_en;
//	INT32 flip_en;
//	INT32 core_num;
//	INT32 hop_interval;
//	INT32 anchor_en;
//	INT32 k_ini;
//	INT32 bp_penalty;
//	INT32 lf_pred_mode;
//	INT32 lf_pmap_shift;
//	INT32 lf_lastline_en;
//	INT32 lf_dict_en;
//	INT32 lf_pkt_budget_bits;
//	INT32 lf_init_budget_bits;
//	INT32 lf_var_thr0;
//	INT32 lf_var_thr1;
//	INT32 lf_credit[8];
//	INT32 lf_curve_qbpp[8];
//	INT32 lf_curve_trunc_var[3][8];
//	INT32 hf_pred_mode;
//	INT32 hf_pmap_shift;
//	INT32 hf_lastline_en;
//	INT32 hf_dict_en;
//	INT32 hf_pkt_budget_bits;
//	INT32 hf_init_budget_bits;
//	INT32 hf_var_thr0;
//	INT32 hf_var_thr1;
//	INT32 hf_credit[8];
//	INT32 hf_curve_qbpp[8];
//	INT32 hf_curve_trunc_var[3][8];
//	INT32 csc_coef[3][4];
//	INT32 icsc_coef[3][4];
//}CPR_PARAM, *LPCPR_PARAM;
//
//typedef struct _CPR_COMMON
//{
//	CPR_PARAM m_cprParam[3];
//}CPR_COMMON, *LPCPR_COMMON;


/////////////////////////////////////////////////////////////////////////////
// CPR dialog

class CCprDlg : public CDialog
{
	// Construction
public:
	CCprDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCprDlg();
	void CreateSubWindow();
	CPR_COMMON m_cprCommon;
	CTabCtrl	m_CPR;
	// Dialog Data
	//{{AFX_DATA(CPR)
	enum { IDD = IDD_DIALOG_CPR};

	//BOOL	m_bCpr_Sync;
	//}}AFX_DATA
	CCprDecDlg m_dlgDec;
	CCprEncDlg m_dlgEnc;
	int m_nCurMode;
	BOOL align_en;

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPR)

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void InitialCprData();
	
protected:	
	void ChangeTabSel(int nIndex);

	// Generated message map functions
	//{{AFX_MSG(CCprDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabCpr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBtnCprLoadParam();
	afx_msg void OnBtnCprSaveParam();
	afx_msg void OnBTNReadXml();
	afx_msg void OnBTNWriteXml();
	afx_msg void OnCprSetvalue();
	afx_msg void OnCprGetvalue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};