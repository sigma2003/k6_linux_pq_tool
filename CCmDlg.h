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
// CCmDlg.h : header file

#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

/////////////////////////////////////////////////////////////////////////////
// COLORMATRIX dialog

class CCmDlg : public CDialog
{
	// Construction
public:
	CCmDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCmDlg();
	cm_common m_cmData;
	Converter_Matrix m_converterMatrix;
	cm_table m_curColorMatrix;
	UINT8 m_nCurCmSelection;
	UINT8 m_nDataFormat;
	UINT8 m_nCurColorConverter;

	UINT8 m_nRed;
	UINT8 m_nGreen;
	UINT8 m_nBlue;

	INT m_nY;
	INT m_nU;
	INT m_nV;
	
	// Dialog Data
	//{{AFX_DATA(ColorMatrix)
	enum { IDD = IDD_DIALOG_COLORMATRIX };

	BOOL	m_bColorMatrix_Sync;
	//}}AFX_DATA

	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(ColorMatrix)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

	void InitialCmData();
	void InitialColorMatrix();
	void InitialConverterMatrix();
	void SetCmSelectionItem();
	void SetCurCmItem();
	void SetConverterMatrix();
	void IsShowYcbcr_to_rgbExtItem(BOOL visible);
	void RadioRange(UINT nID);
	void GetMatrix(cm_reg* pColorMatrix);
	void SetMatrix(cm_reg* pColorMatrix,BOOL isDefault);
	void ReadXml(cm_common* pColorMatrix);
	void WriteXml(cm_common* pColorMatrix);
	void Rgb2Yuv();
	void Yuv2Rgb();
protected:	
	int m_nCurScale;
	BOOL m_bSync; 
	COLORREF m_color;
	CRect RectColor;

	// Generated message map functions
	//{{AFX_MSG(CColorMatrixrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCmLoadParam();
	afx_msg void OnBtnCmSaveParam();
	afx_msg void OnBtnCmRgb2Yuv();
	afx_msg void OnBtnCmYuv2Rgb();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnCmCopy();
	afx_msg void OnCmPaste();
	afx_msg void OnDeltaposSpin(NMHDR* pNMHDR, LRESULT* pResult);
	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

