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
// CMemcSubMe11Dlg.h : header file
//
#include "CMe11SubRmvUnconfDlg.h"
#include "CMe11SubGmvUnconfDlg.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

typedef struct _ME1_CDD_SEL_PARAM
{
	BOOL vbuf_ip_cand_en[10];
	BOOL vbuf_ip_updata_en[4];
 	INT8 vbuf_ip_1st_cand_offsetx[10];
 	INT8 vbuf_ip_1st_cand_offsety[10];
 	INT8 vbuf_ip_1st_updata_offsetx[4];
 	INT8 vbuf_ip_1st_updata_offsety[4];
	UINT8 me1_ip_cddpnt_st[10];
	UINT8 me1_ip_cddpnt_rand[4];
	UINT8 vbuf_ip_1st_lfsr_mask_x[4]; 
	UINT8 vbuf_ip_1st_lfsr_mask_y[4];	

	BOOL vbuf_pi_cand_en[10];
	BOOL vbuf_pi_updata_en[4];
	INT8 vbuf_pi_1st_cand_offsetx[10];
	INT8 vbuf_pi_1st_cand_offsety[10];
	INT8 vbuf_pi_1st_updata_offsetx[4];
	INT8 vbuf_pi_1st_updata_offsety[4];
	UINT8 me1_pi_cddpnt_st[10];
	UINT8 me1_pi_cddpnt_rand[4];
	UINT8 vbuf_pi_1st_lfsr_mask_x[4];
	UINT8 vbuf_pi_1st_lfsr_mask_y[4];

}ME1_CDD_SEL_PARAM;

/////////////////////////////////////////////////////////////////////////////
//ME1 CDD SEL dialog

class CMemcSubMe1CddSelDlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
public:
	CMemcSubMe1CddSelDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMemcSubMe1CddSelDlg();
	void UpDataUI();

	ME1_CDD_SEL_PARAM m_Me1CddSelParam;
	UINT8 m_IPCandEn, m_PICandEn, m_IPUpdataEn, m_PIUpdataEn;
	UINT8 m_IPCandEnCheckedNum, m_PICandEnCheckedNum, m_IPUpdataEnCheckedNum, m_PIUpdataEnCheckedNum;

	// Dialog Data
	//{{AFX_DATA(CMemcSubMe1CddSelDlg)
	enum { IDD = IDD_DIALOG_MEMC_ME1_CDD_SEL};
	//}}AFX_DATA

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMemcSubMe1CddSelDlg)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	BOOL m_bCheckState;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

protected:

	// Generated message map functions
	//{{AFX_MSG(CMemcSubMe1CddSelDlg)
	virtual BOOL OnInitDialog();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

