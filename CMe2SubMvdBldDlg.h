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
#define ME1_MVDIFF_ALPHA_SHIFT_BIT              4                  //MVD BLD
class CMe2SubMvdBldDlg : public CDialog
{
private:
	void SetDlgItem();
public:
	enum { IDD = IDD_DIALOG_MEMC_ME2_MVD_BLD };
	CRect m_rectMvdBldCurve,  m_rectFullCurve;
	CDC m_MemDC;
	CBitmap m_MemBitmap, *m_pOldBit;
protected:
	DPOINT m_dptMax, m_dptMin;
	DPOINT m_dptXy1, m_dptXy2, m_dptXy3, m_dptXy4, m_dptXy5;
	BOOL m_bMouseDown;
	BOOL m_bMouseMoved;
	UINT8 g_nSelectPointType;

public:
	CMe2SubMvdBldDlg(CWnd* pParent = NULL);   // standard constructor
	void UpDataUI();
	BOOL PreTranslateMessage(MSG* pMsg);
protected:
	// Generated message map functions
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	void DrawCurve();
	void DrawMemDC();
	BOOL CalculateSlope();
	DECLARE_MESSAGE_MAP()
};