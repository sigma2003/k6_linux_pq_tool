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
#if !defined(AFX_SCURVEDLG_H__B21FFB83_01B3_4539_924C_67BB2A957869__INCLUDED_)
#define AFX_SCURVEDLG_H__B21FFB83_01B3_4539_924C_67BB2A957869__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SCurveDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSCurveDlg dialog

class CSCurveDlg : public CDialog
{
// Construction
public:
	CSCurveDlg(CWnd* pParent = NULL);   // standard constructor
	void DrawSCurve(int nLoadType);
	BOOL m_bMouseDown;
	CProgressCtrl* m_pProgress;
	CStatic* m_pStaticPercent;

// Dialog Data
	//{{AFX_DATA(CSCurveDlg)
	enum { IDD = IDD_DIALOG_SCURVE };
	CStatic	m_ctrlStaticPercent;
	CProgressCtrl	m_ctrlProgress;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSCurveDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void DrawMemDCS();
	static unsigned _stdcall ReNewFunc(LPVOID arg);

	CDC m_MemDC;
	CBitmap m_MemBitmap, *m_pOldBit;
	CRect m_rectSCurve, m_rectSCurveFull;
	// Generated message map functions
	//{{AFX_MSG(CSCurveDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRadioSelectCurveType();
	afx_msg void OnRenewGamma();
	afx_msg void OnSaveGamma();
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SCURVEDLG_H__B21FFB83_01B3_4539_924C_67BB2A957869__INCLUDED_)
