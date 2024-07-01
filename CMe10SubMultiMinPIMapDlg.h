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
#if !defined(AFX_CME10SUBMULTIPIMAPDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_)
#define AFX_CME10SUBMULTIPIMAPDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CMe10SubMultiMinPIMapDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMe10SubMultiMinPIMapDlg dialog

class CMe10SubMultiMinPIMapDlg : public CDialog
{
	// Construction
public:
	CMe10SubMultiMinPIMapDlg(CWnd* pParent = NULL);   // standard constructor
	void UpDataUI();

	// Dialog Data
	//{{AFX_DATA(CMe10SubMultiMinPIMapDlg)
	enum { IDD = IDD_DIALOG_MEMC_ME1_0_MULTIMIN_PI_MAP };

	//}}AFX_DATA


	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMe10SubMultiMinPIMapDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	// Implementation
protected:
	void SetDlgItem();
	// Generated message map functions
	//{{AFX_MSG(CMe10SubMultiMinPIMapDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CME10SUBMULTIMINPIMAPDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_)
