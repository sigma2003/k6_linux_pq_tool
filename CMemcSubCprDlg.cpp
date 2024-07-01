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
// Cpr.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubCprDlg.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
int m_nMEMCCSCSpinID[3][4] = {{IDC_SPIN_CPR_CSC_C11, IDC_SPIN_CPR_CSC_C12, IDC_SPIN_CPR_CSC_C13,IDC_SPIN_CPR_CSC_C14},
{IDC_SPIN_CPR_CSC_C21, IDC_SPIN_CPR_CSC_C22, IDC_SPIN_CPR_CSC_C23,IDC_SPIN_CPR_CSC_C24},
{IDC_SPIN_CPR_CSC_C31, IDC_SPIN_CPR_CSC_C32, IDC_SPIN_CPR_CSC_C33,IDC_SPIN_CPR_CSC_C34}};

int m_nMEMCCSCEditID[3][4] = {{IDC_EDIT_CPR_CSC_C11, IDC_EDIT_CPR_CSC_C12, IDC_EDIT_CPR_CSC_C13,IDC_EDIT_CPR_CSC_C14},
{IDC_EDIT_CPR_CSC_C21, IDC_EDIT_CPR_CSC_C22, IDC_EDIT_CPR_CSC_C23,IDC_EDIT_CPR_CSC_C24},
{IDC_EDIT_CPR_CSC_C31, IDC_EDIT_CPR_CSC_C32, IDC_EDIT_CPR_CSC_C33,IDC_EDIT_CPR_CSC_C34}};

int m_nMEMCICSCSpinID[3][4] = {{IDC_SPIN_CPR_ICSC_C11, IDC_SPIN_CPR_ICSC_C12, IDC_SPIN_CPR_ICSC_C13,IDC_SPIN_CPR_ICSC_C14},
{IDC_SPIN_CPR_ICSC_C21, IDC_SPIN_CPR_ICSC_C22, IDC_SPIN_CPR_CSC_C23,IDC_SPIN_CPR_ICSC_C24},
{IDC_SPIN_CPR_ICSC_C31, IDC_SPIN_CPR_ICSC_C32, IDC_SPIN_CPR_ICSC_C33,IDC_SPIN_CPR_ICSC_C34}};

int m_nMEMCICSCEditID[3][4] = {{IDC_EDIT_CPR_ICSC_C11, IDC_EDIT_CPR_ICSC_C12, IDC_EDIT_CPR_ICSC_C13,IDC_EDIT_CPR_ICSC_C14},
{IDC_EDIT_CPR_ICSC_C21, IDC_EDIT_CPR_ICSC_C22, IDC_EDIT_CPR_ICSC_C23,IDC_EDIT_CPR_ICSC_C24},
{IDC_EDIT_CPR_ICSC_C31, IDC_EDIT_CPR_ICSC_C32, IDC_EDIT_CPR_ICSC_C33,IDC_EDIT_CPR_ICSC_C34}};

CMemcSubCprDlg *g_Cpr;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CPR dialog

CMemcSubCprDlg::CMemcSubCprDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMemcSubCprDlg::IDD, pParent)
{

	g_Cpr = (CMemcSubCprDlg *)this;
	m_nCurTrancVar = 0;
	InitialCprData();
}

CMemcSubCprDlg::~CMemcSubCprDlg()
{	

}

void CMemcSubCprDlg::InitialCprData()
{

	m_MemcCprParam.align_en = 0;
	m_MemcCprParam.anchor_en = 1;
	m_MemcCprParam.k_ini = 1;
	m_MemcCprParam.bp_penalty = 0;
	m_MemcCprParam.lf_pred_mode = 3;
	m_MemcCprParam.lf_pmap_shift = 0;
	m_MemcCprParam.lf_lastline_en = 1;
	m_MemcCprParam.lf_dict_en = 1;
	m_MemcCprParam.lf_var_thr0 = 16;
	m_MemcCprParam.lf_var_thr1 = 32;
	m_MemcCprParam.lf_credit[0] = 240;
	m_MemcCprParam.lf_credit[1] = 244;
	m_MemcCprParam.lf_credit[2] = 248;
	m_MemcCprParam.lf_credit[3] = 252;
	m_MemcCprParam.lf_credit[4] = 0;
	m_MemcCprParam.lf_credit[5] = 4;
	m_MemcCprParam.lf_credit[6] = 8;
	m_MemcCprParam.lf_credit[7] = 12;
	m_MemcCprParam.lf_curve_qbpp[0] = 1911;
	m_MemcCprParam.lf_curve_qbpp[1] = 1911;
	m_MemcCprParam.lf_curve_qbpp[2] = 1639;
	m_MemcCprParam.lf_curve_qbpp[3] = 1638;
	m_MemcCprParam.lf_curve_qbpp[4] = 1366;
	m_MemcCprParam.lf_curve_qbpp[5] = 1365;
	m_MemcCprParam.lf_curve_qbpp[6] = 1093;
	m_MemcCprParam.lf_curve_qbpp[7] = 1092;
	m_MemcCprParam.lf_curve_trunc_var[0][0] = 273;
	m_MemcCprParam.lf_curve_trunc_var[0][1] = 546;
	m_MemcCprParam.lf_curve_trunc_var[0][2] = 546;
	m_MemcCprParam.lf_curve_trunc_var[0][3] = 546;
	m_MemcCprParam.lf_curve_trunc_var[0][4] = 818;
	m_MemcCprParam.lf_curve_trunc_var[0][5] = 819;
	m_MemcCprParam.lf_curve_trunc_var[0][6] = 1091;
	m_MemcCprParam.lf_curve_trunc_var[0][7] = 1092;
	m_MemcCprParam.lf_curve_trunc_var[1][0] = 546;
	m_MemcCprParam.lf_curve_trunc_var[1][1] = 818;
	m_MemcCprParam.lf_curve_trunc_var[1][2] = 818;
	m_MemcCprParam.lf_curve_trunc_var[1][3] = 819;
	m_MemcCprParam.lf_curve_trunc_var[1][4] = 819;
	m_MemcCprParam.lf_curve_trunc_var[1][5] = 819;
	m_MemcCprParam.lf_curve_trunc_var[1][6] = 1091;
	m_MemcCprParam.lf_curve_trunc_var[1][7] = 1092;
	m_MemcCprParam.lf_curve_trunc_var[2][0] = 819;
	m_MemcCprParam.lf_curve_trunc_var[2][1] = 819;
	m_MemcCprParam.lf_curve_trunc_var[2][2] = 819;
	m_MemcCprParam.lf_curve_trunc_var[2][3] = 819;
	m_MemcCprParam.lf_curve_trunc_var[2][4] = 1091;
	m_MemcCprParam.lf_curve_trunc_var[2][5] = 1092;
	m_MemcCprParam.lf_curve_trunc_var[2][6] = 1364;
	m_MemcCprParam.lf_curve_trunc_var[2][7] = 1365;
	m_MemcCprParam.hf_pmap_shift = 0;
	m_MemcCprParam.hf_var_thr0 = 0;
	m_MemcCprParam.hf_var_thr1 = 0;
	m_MemcCprParam.hf_credit[0] = 240;
	m_MemcCprParam.hf_credit[1] = 244;
	m_MemcCprParam.hf_credit[2] = 248;
	m_MemcCprParam.hf_credit[3] = 252;
	m_MemcCprParam.hf_credit[4] = 0;
	m_MemcCprParam.hf_credit[5] = 4;
	m_MemcCprParam.hf_credit[6] = 8;
	m_MemcCprParam.hf_credit[7] = 12;
	m_MemcCprParam.hf_curve_qbpp[0] = 2184;
	m_MemcCprParam.hf_curve_qbpp[1] = 1911;
	m_MemcCprParam.hf_curve_qbpp[2] = 1639;
	m_MemcCprParam.hf_curve_qbpp[3] = 1638;
	m_MemcCprParam.hf_curve_qbpp[4] = 1366;
	m_MemcCprParam.hf_curve_qbpp[5] = 1365;
	m_MemcCprParam.hf_curve_qbpp[6] = 1093;
	m_MemcCprParam.hf_curve_qbpp[7] = 1092;
	m_MemcCprParam.hf_curve_trunc_var[0][0] = 0;
	m_MemcCprParam.hf_curve_trunc_var[0][1] = 273;
	m_MemcCprParam.hf_curve_trunc_var[0][2] = 545;
	m_MemcCprParam.hf_curve_trunc_var[0][3] = 546;
	m_MemcCprParam.hf_curve_trunc_var[0][4] = 818;
	m_MemcCprParam.hf_curve_trunc_var[0][5] = 819;
	m_MemcCprParam.hf_curve_trunc_var[0][6] = 1091;
	m_MemcCprParam.hf_curve_trunc_var[0][7] = 1092;
	m_MemcCprParam.hf_curve_trunc_var[1][0] = 0;
	m_MemcCprParam.hf_curve_trunc_var[1][1] = 545;
	m_MemcCprParam.hf_curve_trunc_var[1][2] = 818;
	m_MemcCprParam.hf_curve_trunc_var[1][3] = 819;
	m_MemcCprParam.hf_curve_trunc_var[1][4] = 819;
	m_MemcCprParam.hf_curve_trunc_var[1][5] = 819;
	m_MemcCprParam.hf_curve_trunc_var[1][6] = 1091;
	m_MemcCprParam.hf_curve_trunc_var[1][7] = 1092;
	m_MemcCprParam.hf_curve_trunc_var[2][0] = 0;
	m_MemcCprParam.hf_curve_trunc_var[2][1] = 818;
	m_MemcCprParam.hf_curve_trunc_var[2][2] = 819;
	m_MemcCprParam.hf_curve_trunc_var[2][3] = 819;
	m_MemcCprParam.hf_curve_trunc_var[2][4] = 1091;
	m_MemcCprParam.hf_curve_trunc_var[2][5] = 1092;
	m_MemcCprParam.hf_curve_trunc_var[2][6] = 1364;
	m_MemcCprParam.hf_curve_trunc_var[2][7] = 1365;

	m_MemcCprParam.csc_coef[0][0] = 0;
	m_MemcCprParam.csc_coef[0][1] = 0;
	m_MemcCprParam.csc_coef[0][2] = 0;
	m_MemcCprParam.csc_coef[0][3] = 0;
	m_MemcCprParam.csc_coef[1][0] = 0;
	m_MemcCprParam.csc_coef[1][1] = 0;
	m_MemcCprParam.csc_coef[1][2] = 0;
	m_MemcCprParam.csc_coef[1][3] = 0;
	m_MemcCprParam.csc_coef[2][0] = 0;
	m_MemcCprParam.csc_coef[2][1] = 0;
	m_MemcCprParam.csc_coef[2][2] = 0;
	m_MemcCprParam.csc_coef[2][3] = 0;

	m_MemcCprParam.icsc_coef[0][0] = 0;
	m_MemcCprParam.icsc_coef[0][1] = 0;
	m_MemcCprParam.icsc_coef[0][2] = 0;
	m_MemcCprParam.icsc_coef[0][3] = 0;
	m_MemcCprParam.icsc_coef[1][0] = 0;
	m_MemcCprParam.icsc_coef[1][1] = 0;
	m_MemcCprParam.icsc_coef[1][2] = 0;
	m_MemcCprParam.icsc_coef[1][3] = 0;
	m_MemcCprParam.icsc_coef[2][0] = 0;
	m_MemcCprParam.icsc_coef[2][1] = 0;
	m_MemcCprParam.icsc_coef[2][2] = 0;
	m_MemcCprParam.icsc_coef[2][3] = 0;
}
void CMemcSubCprDlg::UpDataUI(){
	SetDlgItem();
}

void CMemcSubCprDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//DDX_Control(pDX, IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP, m_qbppY0);

	

}

BEGIN_MESSAGE_MAP(CMemcSubCprDlg, CDialog)
	//{{AFX_MSG_MAP(CPR)
	//ON_WM_PAINT()
	//ON_BN_CLICKED(IDC_BTN_CPR_EXPORT, OnBtnCprSaveParam)
	//ON_BN_CLICKED(IDC_BTN_CPR_IMPORT, OnBtnCprLoadParam)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C11, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C12, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C13, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C14, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C21, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C22, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C23, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C24, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C31, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C32, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C33, &CMemcSubCprDlg::OnDeltaposSpinCSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_CSC_C34, &CMemcSubCprDlg::OnDeltaposSpinCSC)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C11, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C12, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C13, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C14, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C21, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C22, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C23, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C24, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C31, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C32, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C33, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_ICSC_C34, &CMemcSubCprDlg::OnDeltaposSpinICSC)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPR message handlers


BOOL CMemcSubCprDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LOWFREQUENCE_CURVE_TRANC))->AddString(_T("LOW FREQUENCE CURVE TRANC VAR0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LOWFREQUENCE_CURVE_TRANC))->AddString(_T("LOW FREQUENCE CURVE TRANC VAR1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LOWFREQUENCE_CURVE_TRANC))->AddString(_T("LOW FREQUENCE CURVE TRANC VAR2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LOWFREQUENCE_CURVE_TRANC))->SetCurSel(m_nCurTrancVar);


	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_K_INITIAL_VALUE))->SetScrollRange(0, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_BP_PENALTY))->SetScrollRange(0, 255, TRUE);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PRED_MODE))->AddString(_T("Hor mode"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PRED_MODE))->AddString(_T("Map mode"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PRED_MODE))->AddString(_T("Bp mode"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PRED_MODE))->AddString(_T("Map/Bp SelfAdjust"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PRED_MODE))->SetCurSel(m_MemcCprParam.lf_pred_mode);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PMAP_SHIFT))->AddString(_T("Adjacent Position"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PMAP_SHIFT))->AddString(_T("Interval Position"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PMAP_SHIFT))->SetCurSel(m_MemcCprParam.lf_pmap_shift);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_LF_VAR_THR0))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_LF_VAR_THR1))->SetScrollRange(0, 1023, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT0))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT1))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT2))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT3))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT4))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT5))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT6))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT7))->SetScrollRange(-128, 127, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMemcSubCprDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case EN_CHANGE:	
		switch(nCtrlID)
		{
		case IDC_EDIT_CPR_CSC_C11:
			m_MemcCprParam.csc_coef[0][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C12:
			m_MemcCprParam.csc_coef[0][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C13:
			m_MemcCprParam.csc_coef[0][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C14:
			m_MemcCprParam.csc_coef[0][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C21:
			m_MemcCprParam.csc_coef[1][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C22:
			m_MemcCprParam.csc_coef[1][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C23:
			m_MemcCprParam.csc_coef[1][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C24:
			m_MemcCprParam.csc_coef[1][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C31:
			m_MemcCprParam.csc_coef[2][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C32:
			m_MemcCprParam.csc_coef[2][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C33:
			m_MemcCprParam.csc_coef[2][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_CSC_C34:
			m_MemcCprParam.csc_coef[2][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C11:
			m_MemcCprParam.icsc_coef[0][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C12:
			m_MemcCprParam.icsc_coef[0][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C13:
			m_MemcCprParam.icsc_coef[0][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C14:
			m_MemcCprParam.icsc_coef[1][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C21:
			m_MemcCprParam.icsc_coef[1][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C22:
			m_MemcCprParam.icsc_coef[1][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C23:
			m_MemcCprParam.icsc_coef[1][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C24:
			m_MemcCprParam.icsc_coef[1][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C31:
			m_MemcCprParam.icsc_coef[2][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C32:
			m_MemcCprParam.icsc_coef[2][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C33:
			m_MemcCprParam.icsc_coef[2][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_ICSC_C34:
			m_MemcCprParam.icsc_coef[2][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_K_INITIAL_VALUE:
			m_MemcCprParam.k_ini = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_K_INITIAL_VALUE))->SetScrollPos(m_MemcCprParam.k_ini);
			break;
		case IDC_EDIT_CPR_BP_PENALTY:
			m_MemcCprParam.bp_penalty = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_BP_PENALTY))->SetScrollPos(m_MemcCprParam.bp_penalty);
			break;
		case IDC_EDIT_CPR_LF_VAR_THR0:
			m_MemcCprParam.lf_var_thr0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_LF_VAR_THR0))->SetScrollPos(m_MemcCprParam.lf_var_thr0);
			break;
		case IDC_EDIT_CPR_LF_VAR_THR1:
			m_MemcCprParam.lf_var_thr1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_LF_VAR_THR1))->SetScrollPos(m_MemcCprParam.lf_var_thr1);
			break;
		case IDC_EDIT_CPR_CREDIT0:
			m_MemcCprParam.lf_credit[0] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT0))->SetScrollPos(m_MemcCprParam.lf_credit[0]);
			break;
		case IDC_EDIT_CPR_CREDIT1:
			m_MemcCprParam.lf_credit[1] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT1))->SetScrollPos(m_MemcCprParam.lf_credit[1]);
			break;
		case IDC_EDIT_CPR_CREDIT2:
			m_MemcCprParam.lf_credit[2] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT2))->SetScrollPos(m_MemcCprParam.lf_credit[2]);
			break;
		case IDC_EDIT_CPR_CREDIT3:
			m_MemcCprParam.lf_credit[3] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT3))->SetScrollPos(m_MemcCprParam.lf_credit[3]);
			break;
		case IDC_EDIT_CPR_CREDIT4:
			m_MemcCprParam.lf_credit[4] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT4))->SetScrollPos(m_MemcCprParam.lf_credit[4]);
			break;
		case IDC_EDIT_CPR_CREDIT5:
			m_MemcCprParam.lf_credit[5] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT5))->SetScrollPos(m_MemcCprParam.lf_credit[5]);
			break;
		case IDC_EDIT_CPR_CREDIT6:
			m_MemcCprParam.lf_credit[6] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT6))->SetScrollPos(m_MemcCprParam.lf_credit[6]);
			break;
		case IDC_EDIT_CPR_CREDIT7:
			m_MemcCprParam.lf_credit[7] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT7))->SetScrollPos(m_MemcCprParam.lf_credit[7]);
			break;
		//case IDC_EDIT_CPR_YUV0_CURVE_QBPP:
		//	//CString str_qbpp(_T(""));
		//	TCHAR str_qbpp[32];
		//	GetDlgItemText(nCtrlID,str_qbpp,32);
		//	char hex_qbpp[20] = "0x";
		//	strcat(hex_qbpp,str_qbpp);
		//	m_MemcCprParam.lf_curve_qbpp[0] = strtol(hex_qbpp,NULL,16);
		//	LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[0], 0, 0xaaa);
		//	char szText[32];
		//	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[0]);
		//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[0] & 0x000F));
		//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[0] & 0x00F0)/16));
		//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[0] & 0x0F00)/256));
		//	break;
		}
		break;
	case CBN_SELCHANGE:
		if(nCtrlID == IDC_COMBO_CPR_LF_PRED_MODE)
		{
			m_MemcCprParam.lf_pred_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_LF_PMAP_SHIFT)
		{
			m_MemcCprParam.lf_pmap_shift = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_LOWFREQUENCE_CURVE_TRANC)
		{
			m_nCurTrancVar = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItem();
		}
		break;	
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_CPR_ALIGN_ENABLE)
		{
			m_MemcCprParam.align_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_ALIGN_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_ANCHOR_ENABLE)
		{
			m_MemcCprParam.anchor_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_ANCHOR_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_LF_LASTLINE_ENABLE)
		{
			m_MemcCprParam.lf_lastline_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_LF_LASTLINE_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_LF_DICT_ENABLE)
		{
			m_MemcCprParam.lf_dict_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_LF_DICT_ENABLE))->GetCheck();
		}
		break;
		
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CMemcSubCprDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	
	switch(nSBCode)
	{
	case SB_LINERIGHT:
		iPos+=1;
		break;
	case SB_LINELEFT:
		iPos-=1;
		break;
	case SB_THUMBTRACK:
		
		iPos=nPos;
		break;
	default:
		break;
	}
	if(nSBCode!=SB_ENDSCROLL)
	{
		pScrollBar->SetScrollPos(iPos);	
	}
	
	switch(iID)
	{
	case IDC_SCROLLBAR_CPR_CREDIT0:
		m_MemcCprParam.lf_credit[0] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[0], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_CREDIT1:
		m_MemcCprParam.lf_credit[1] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[1], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_CREDIT2:
		m_MemcCprParam.lf_credit[2] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[2], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_CREDIT3:
		m_MemcCprParam.lf_credit[3] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[3], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_CREDIT4:
		m_MemcCprParam.lf_credit[4] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[4], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_CREDIT5:
		m_MemcCprParam.lf_credit[5] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[5], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_CREDIT6:
		m_MemcCprParam.lf_credit[6] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[6], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_CREDIT7:
		m_MemcCprParam.lf_credit[7] = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_credit[7], -128, 127);
		break;
		
	case IDC_SCROLLBAR_CPR_K_INITIAL_VALUE:
		m_MemcCprParam.k_ini = iPos;
		LIMIT_RANGE(m_MemcCprParam.k_ini, 0, 10);
		break;
		
	case IDC_SCROLLBAR_CPR_BP_PENALTY:
		m_MemcCprParam.bp_penalty = iPos;
		LIMIT_RANGE(m_MemcCprParam.bp_penalty, 0, 255);
		break;
		
	case IDC_SCROLLBAR_CPR_LF_VAR_THR0:
		m_MemcCprParam.lf_var_thr0 = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_var_thr0, 0, 1023);
		break;
		
	case IDC_SCROLLBAR_CPR_LF_VAR_THR1:
		m_MemcCprParam.lf_var_thr1 = iPos;
		LIMIT_RANGE(m_MemcCprParam.lf_var_thr1, 0, 1023);
		break;

	INT Y, U, V;
	case IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_U0_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_V0_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y1_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[1], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U1_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[1], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V1_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y2_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[2], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U2_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[2], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V2_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y3_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[3], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U3_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[3], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V3_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[3], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_Y4_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[4], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U4_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[4], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V4_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y5_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[5], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U5_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[5], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V5_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y6_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[6], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U6_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[6], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V6_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[6], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y7_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[7], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U7_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_QBPP))->GetScrollPos();
		m_MemcCprParam.lf_curve_qbpp[7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[7], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V7_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_qbpp[7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_qbpp[7], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y0_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U0_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V0_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y1_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U1_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V1_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y2_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U2_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V2_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y3_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U3_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V3_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y4_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U4_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V4_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y5_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U5_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V5_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_Y6_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U6_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V6_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6], 0, 0xaaa);
		break;


	case IDC_SCROLLBAR_CPR_Y7_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_U7_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_TRUNC_VAR))->GetScrollPos();
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7], 0, 0xaaa);
		break;
		
	case IDC_SCROLLBAR_CPR_V7_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7], 0, 0xaaa);
		break;

	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CMemcSubCprDlg::OnDeltaposSpinCSC(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	char szText[32];
	INT Step;
	Step = 1;
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			if (m_nMEMCCSCSpinID[i][j] == pNMHDR->idFrom)
			{
				m_MemcCprParam.csc_coef[i][j] -= pNMUpDown->iDelta*Step;
				sprintf_s(szText, "%d", m_MemcCprParam.csc_coef[i][j]);
				SetDlgItemText(m_nMEMCCSCEditID[i][j], szText);
			}

		}
	}

	*pResult = 0;
}

void CMemcSubCprDlg::OnDeltaposSpinICSC(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	char szText[32];
	INT Step;
	Step = 1;
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			if (m_nMEMCICSCSpinID[i][j] == pNMHDR->idFrom)
			{
				m_MemcCprParam.icsc_coef[i][j] -= pNMUpDown->iDelta*Step;
				sprintf_s(szText, "%d", m_MemcCprParam.icsc_coef[i][j]);
				SetDlgItemText(m_nMEMCICSCEditID[i][j], szText);
			}

		}
	}

	*pResult = 0;
}

BOOL CMemcSubCprDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE || pMsg->wParam==VK_RETURN) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

void CMemcSubCprDlg::SetDlgItem()
{

	((CButton*)GetDlgItem(IDC_CHECK_CPR_ALIGN_ENABLE))->SetCheck(m_MemcCprParam.align_en);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_ANCHOR_ENABLE))->SetCheck(m_MemcCprParam.anchor_en);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_K_INITIAL_VALUE))->SetScrollPos(m_MemcCprParam.k_ini);
	SetDlgItemInt(IDC_EDIT_CPR_K_INITIAL_VALUE, m_MemcCprParam.k_ini);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_BP_PENALTY))->SetScrollPos(m_MemcCprParam.bp_penalty);
	SetDlgItemInt(IDC_EDIT_CPR_BP_PENALTY, m_MemcCprParam.bp_penalty);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PRED_MODE))->SetCurSel(m_MemcCprParam.lf_pred_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_LF_PMAP_SHIFT))->SetCurSel(m_MemcCprParam.lf_pmap_shift);\
	((CButton*)GetDlgItem(IDC_CHECK_CPR_LF_LASTLINE_ENABLE))->SetCheck(m_MemcCprParam.lf_lastline_en);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_LF_DICT_ENABLE))->SetCheck(m_MemcCprParam.lf_dict_en);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_LF_VAR_THR0))->SetScrollPos(m_MemcCprParam.lf_var_thr0);
	SetDlgItemInt(IDC_EDIT_CPR_LF_VAR_THR0, m_MemcCprParam.lf_var_thr0);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_LF_VAR_THR1))->SetScrollPos(m_MemcCprParam.lf_var_thr1);
	SetDlgItemInt(IDC_EDIT_CPR_LF_VAR_THR1, m_MemcCprParam.lf_var_thr1);
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT0))->SetScrollPos(m_MemcCprParam.lf_credit[0]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT0, m_MemcCprParam.lf_credit[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT1))->SetScrollPos(m_MemcCprParam.lf_credit[1]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT1, m_MemcCprParam.lf_credit[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT2))->SetScrollPos(m_MemcCprParam.lf_credit[2]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT2, m_MemcCprParam.lf_credit[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT3))->SetScrollPos(m_MemcCprParam.lf_credit[3]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT3, m_MemcCprParam.lf_credit[3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT4))->SetScrollPos(m_MemcCprParam.lf_credit[4]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT4, m_MemcCprParam.lf_credit[4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT5))->SetScrollPos(m_MemcCprParam.lf_credit[5]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT5, m_MemcCprParam.lf_credit[5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT6))->SetScrollPos(m_MemcCprParam.lf_credit[6]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT6, m_MemcCprParam.lf_credit[6]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_CREDIT7))->SetScrollPos(m_MemcCprParam.lf_credit[7]);
	SetDlgItemInt(IDC_EDIT_CPR_CREDIT7, m_MemcCprParam.lf_credit[7]);


	char szText[32];
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[0] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[0] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[0] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV0_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[1] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[1] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[1] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV1_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[2] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[2] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[2] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV2_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[3] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[3] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[3] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV3_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[4] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[4] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[4] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV4_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[5] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[5] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[5] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV5_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[6]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[6] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[6] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[6] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV6_CURVE_QBPP, szText);

	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_qbpp[7]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_QBPP))->SetScrollPos((m_MemcCprParam.lf_curve_qbpp[7] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[7] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_QBPP))->SetScrollPos(INT((m_MemcCprParam.lf_curve_qbpp[7] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV7_CURVE_QBPP, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y0_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U0_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V0_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][0] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV0_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y1_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U1_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V1_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][1] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV1_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y2_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U2_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V2_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][2] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV2_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y3_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U3_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V3_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][3] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV3_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y4_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U4_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V4_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][4] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV4_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y5_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U5_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V5_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][5] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV5_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y6_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U6_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V6_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][6] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV6_CURVE_TRUNC_VAR, szText);
	
	sprintf(szText, "%.3x", m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_Y7_CURVE_TRUNC_VAR))->SetScrollPos((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7] & 0x000F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_U7_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7] & 0x00F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_V7_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_MemcCprParam.lf_curve_trunc_var[m_nCurTrancVar][7] & 0x0F00)/256));
	SetDlgItemText(IDC_EDIT_CPR_YUV7_CURVE_TRUNC_VAR, szText);

	
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C11, m_MemcCprParam.csc_coef[0][0]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C12, m_MemcCprParam.csc_coef[0][1]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C13, m_MemcCprParam.csc_coef[0][2]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C14, m_MemcCprParam.csc_coef[0][3]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C21, m_MemcCprParam.csc_coef[1][0]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C22, m_MemcCprParam.csc_coef[1][1]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C23, m_MemcCprParam.csc_coef[1][2]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C24, m_MemcCprParam.csc_coef[1][3]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C31, m_MemcCprParam.csc_coef[2][0]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C32, m_MemcCprParam.csc_coef[2][1]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C33, m_MemcCprParam.csc_coef[2][2]);
	SetDlgItemInt(IDC_EDIT_CPR_CSC_C34, m_MemcCprParam.csc_coef[2][0]);
	
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C11, m_MemcCprParam.icsc_coef[0][0]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C12, m_MemcCprParam.icsc_coef[0][1]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C13, m_MemcCprParam.icsc_coef[0][2]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C14, m_MemcCprParam.icsc_coef[0][3]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C21, m_MemcCprParam.icsc_coef[1][0]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C22, m_MemcCprParam.icsc_coef[1][1]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C23, m_MemcCprParam.icsc_coef[1][2]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C24, m_MemcCprParam.icsc_coef[1][3]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C31, m_MemcCprParam.icsc_coef[2][0]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C32, m_MemcCprParam.icsc_coef[2][1]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C33, m_MemcCprParam.icsc_coef[2][2]);
	SetDlgItemInt(IDC_EDIT_CPR_ICSC_C34, m_MemcCprParam.icsc_coef[2][3]);
}


