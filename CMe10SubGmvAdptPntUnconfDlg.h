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
#if !defined(AFX_CME10SUBGMVADPTPNTUNCONFDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_)
#define AFX_CME10SUBGMVADPTPNTUNCONFDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CMe10SubGmvAdptPntUnconfDlg.h : header file

/////////////////////////////////////////////////////////////////////////////
// CMe10SubGmvAdptPntUnconfDlg dialog

class CMe10SubGmvAdptPntUnconfDlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
public:
	CMe10SubGmvAdptPntUnconfDlg(CWnd* pParent = NULL);   // standard constructor

	// Dialog Data
	//{{AFX_DATA(CMe10SubMvdPsadGainDlg)
	enum { IDD = IDD_DIALOG_MEMC_ME1_0_GMV_ADPT_PNT_UNCONF };
	CRect m_rectGmvAdptPntUnconfCurve,  m_rectFullCurve;
	CDC m_MemDC;
	CBitmap m_MemBitmap, *m_pOldBit;
	void UpDataUI();
	//}}AFX_DATA
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMe10SubGmvAdptPntUnconfDlg)
protected:

	DPOINT m_dptMax, m_dptMin;
	DPOINT m_dptXy1, m_dptXy2;
	BOOL m_bMouseDown;
	BOOL m_bMouseMoved;
	UINT8 g_nSelectPointType;
	void DrawCurve();
	void DrawMemDC();
	BOOL CalculateSlope();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

	// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMe10SubGmvAdptPntUnconfDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CME10SUBGMVADPTPNTUNCONFDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_)
