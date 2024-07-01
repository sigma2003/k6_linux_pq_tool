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
#if !defined(AFX_RANGECTRL_H__INCLUDED_)
#define AFX_RANGECTRL_H__INCLUDED_

#pragma once
#include "afxcmn.h"
#include "AIPQDlg.h"
#include "RangeDlg.h"

// CRangeCtrl dialog

class CRangeCtrl : public CDialog
{
	DECLARE_DYNAMIC(CRangeCtrl)
public:
	CRangeCtrl(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRangeCtrl();
	void CreateSubWindow();
	void LoadColorMatrixMapLib();
// Dialog Data
	enum { IDD = IDD_DIALOG_RANGECTRL };
	CAIPQDlg m_dlgAIPQ;
	CRangeDlg m_dlgRange;
	INT m_RangeCtrl_TabSel;
	HMODULE pCmMap;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	void ChangeTabSel(int nIndex);
	DECLARE_MESSAGE_MAP()
public:
	CTabCtrl m_RangeCtrl;
	afx_msg void OnSelchangeTabAIPQ(NMHDR *pNMHDR, LRESULT *pResult);
};


#endif