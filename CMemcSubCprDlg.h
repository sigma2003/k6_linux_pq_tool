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
// CMemcSubCprDlg.h : header file
//
#pragma warning(disable : 4786) 
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <fstream>
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
using namespace std;

typedef struct _MEMC_CPR_PARAMM
{
	BOOL align_en;
	BOOL anchor_en;
	INT32 k_ini;
	INT32 bp_penalty;

	INT32 lf_pred_mode;
	INT32 lf_pmap_shift;
	BOOL lf_lastline_en;
	BOOL lf_dict_en;
	INT32 lf_var_thr0;
	INT32 lf_var_thr1;
	INT32 lf_credit[8];
	INT32 lf_curve_qbpp[8];
	INT32 lf_curve_trunc_var[3][8];
	INT32 hf_pred_mode;
	INT32 hf_pmap_shift;
	BOOL hf_dict_en;
	INT32 hf_var_thr0;
	INT32 hf_var_thr1;
	INT32 hf_credit[8];
	INT32 hf_curve_qbpp[8];
	INT32 hf_curve_trunc_var[3][8];
	INT32 csc_coef[3][4];
	INT32 icsc_coef[3][4];
} MEMC_CPR_PARAMM, *LPMEMC_CPR_PARAMM;

/////////////////////////////////////////////////////////////////////////////
// AISR dialog

class CMemcSubCprDlg : public CDialog
{
	// Construction
public:
	CMemcSubCprDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMemcSubCprDlg();
	void UpdataUI();
	MEMC_CPR_PARAMM m_MemcCprParam;
	UINT8 m_nCurTrancVar;	
	// Dialog Data
	//{{AFX_DATA(CPR)
	enum { IDD = IDD_DIALOG_MEMC_CPR};

	BOOL	m_bCpr_Sync;
	//}}AFX_DATA
	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPR)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void UpDataUI();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void InitialCprData();
	
protected:	

	BOOL m_bSync;
	void SetDlgItem();

	// Generated message map functions
	//{{AFX_MSG(CMemcSubCprDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCprLoadParam();
	afx_msg void OnBtnCprSaveParam();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDeltaposSpinCSC(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpinICSC(NMHDR *pNMHDR, LRESULT *pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
