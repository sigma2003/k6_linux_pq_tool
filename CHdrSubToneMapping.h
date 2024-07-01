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
// Hdr.h : header file
//
#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog

#define W_CURVE 3
#define SEL_TOLERANCE	5

class CHdrToneMappingDlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
public:
	CHdrToneMappingDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHdrToneMappingDlg();
	HDR_TM_DATA m_hdrTMData;
	HDR_TM_LUT_DATA_T m_hdrTmLutData;
	HDR_TM_REG tmReg;
	void UpDataUI();
	// Dialog Data
	//{{AFX_DATA(HDR)
	enum { IDD = IDD_DIALOG_HDR_TONEMAPPING };
	//}}AFX_DATA
	CRect m_rectLutCurve;
	CDC m_MemDCGammaLut, m_MemDCGrid;
	CBitmap m_MemBitmapGammaLut, *m_pOldBitGammaLut, m_MemBitmapGrid, *m_pOldBitGrid;
	CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* m_pHdrCFGFileItemList;
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(HDR)
	public:
		void SetConfigList(CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* pConfigList);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam); 
	//}}AFX_VIRTUAL

protected:
	DPOINT m_dptMax, m_dptMin;
	BOOL m_bRectInitialed;
	BOOL m_bPointInitialed;
	int m_nRegionMinX, m_nRegionMaxX, m_nRegionMinY, m_nRegionMaxY;
	CPoint m_ptDropStart, m_ptDropEnd;
	BOOL m_bMouseDown;
	DPOINT m_dptCursor, m_dptDropStart;
//	int m_prgbGamma[3][HDR_TMLUT_LEVEL];
	CFoldPointList m_DropPtListGamma[3];
	BOOL m_bPointEnableGamma[HDR_SCENE][HDR_TMLUT_LEVEL]; 
	int m_nTM_DIST_SCALE;

	int m_nCurveSelect;
	int m_nPointSelect;
	POSITION m_posPointGamma;
	double m_dYStartGamma;

	BOOL m_bDropPointFlag;
	BOOL m_bMouseMoved;
	int m_nHdrMode;
	CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* m_pConfigInfos;
	void InitialPoint();
	void DrawGammaLutCurve();
	void DrawMemDC();

	void CalcCurve(int HdrMode);
	void CheckPoint(BOOL bAddPoint);
	void AddPoint(int nIndex);
	BOOL GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance);
	void GetDropPtPos();
	void CalcCursorPoint(CPoint &point);
	//void GenTMLut();
	void GenTMLutNew();
	void GetValue();
	void SetValue();
	// Generated message map functions
	//{{AFX_MSG(CHdrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnBTNSetValue();
	afx_msg void OnBTNGetValue();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

