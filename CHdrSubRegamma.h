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
#include "Global.h"
#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
#include "color_gamut_conv_dll.h"
#include "color_gamut_conv_dll_data.h"
using namespace pugi;


/////////////////////////////////////////////////////////////////////////////
// HDR dialog

#define W_CURVE 3
#define SEL_TOLERANCE	5

#define REGAMMA_LUT_STEP_LEN_0 9;
#define REGAMMA_LUT_STEP_LEN_1 14;
#define REGAMMA_LUT_STEP_LEN_2 14;
#define REGAMMA_LUT_STEP_LEN_3 15;

class CHdrRegammaDlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
public:
	CHdrRegammaDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHdrRegammaDlg();
	HDR_REGAMMA_DATA m_hdrRgData;
	HDR_REGAMMA_REG m_hdrRgReg;
	void UpDataUI();
	// Dialog Data
	//{{AFX_DATA(HDR)
	enum { IDD = IDD_DIALOG_HDR_REGAMMA };
	//}}AFX_DATA
	CRect m_rectLutCurve;
	CDC m_MemDCGammaLut, m_MemDCGrid;
	CBitmap m_MemBitmapGammaLut, *m_pOldBitGammaLut, m_MemBitmapGrid, *m_pOldBitGrid;
	CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* m_pConfigInfos;
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(HDR)
	public:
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
	int indexList[HDR_REGAMMA_LEVEL];
	CFoldPointList m_DropPtListGamma[3];
	BOOL m_bPointEnableGamma[3][HDR_REGAMMA_LEVEL]; 
	
	int m_nCurveSelect;
	int m_nPointSelect;
	POSITION m_posPointGamma;
	double m_dYStartGamma;

	BOOL m_bDropPointFlag;
	BOOL m_bMouseMoved;
	int m_nHdrMode;
	//INT m_nREGAMMA_DIST_SCALE;

	void InitialPoint();
	void DrawGammaLutCurve();
	void DrawMemDC();

	void CalcCurve(int HdrMode);
	void CheckPoint(BOOL bAddPoint);
	void AddPoint(int nIndex);
	BOOL GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance);
	void GetDropPtPos();
	void CalcCursorPoint(CPoint &point);
	void GenRegammaLut();
	void SetValue();
	void GetValue();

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
public:
	afx_msg void OnHotKey(UINT nHotKeyId, UINT nKey1, UINT nKey2);
	afx_msg void OnBnClickedButtonTvRegCurve();
	void SetConfigList(CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* pConfigList);
	CButton m_btnTVCurve;
	CONFIG_DATA_T* m_pConfig;
	GAMUT_CONV_PARA* m_pGamut_conv_para;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

