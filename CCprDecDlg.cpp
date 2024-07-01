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
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CCprDecDlg.h"
#include <string>
#include "CCprDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
int m_nICSCSpinID[3][4] = {{IDC_SPIN_CPR_DEC_ICSC_C11, IDC_SPIN_CPR_DEC_ICSC_C12, IDC_SPIN_CPR_DEC_ICSC_C13,IDC_SPIN_CPR_DEC_ICSC_C14},
{IDC_SPIN_CPR_DEC_ICSC_C21, IDC_SPIN_CPR_DEC_ICSC_C22, IDC_SPIN_CPR_DEC_ICSC_C23,IDC_SPIN_CPR_DEC_ICSC_C24},
{IDC_SPIN_CPR_DEC_ICSC_C31, IDC_SPIN_CPR_DEC_ICSC_C32, IDC_SPIN_CPR_DEC_ICSC_C33,IDC_SPIN_CPR_DEC_ICSC_C34}};

int m_nICSCEditID[3][4] = {{IDC_EDIT_CPR_DEC_ICSC_C11, IDC_EDIT_CPR_DEC_ICSC_C12, IDC_EDIT_CPR_DEC_ICSC_C13,IDC_EDIT_CPR_DEC_ICSC_C14},
{IDC_EDIT_CPR_DEC_ICSC_C21, IDC_EDIT_CPR_DEC_ICSC_C22, IDC_EDIT_CPR_DEC_ICSC_C23,IDC_EDIT_CPR_DEC_ICSC_C24},
{IDC_EDIT_CPR_DEC_ICSC_C31, IDC_EDIT_CPR_DEC_ICSC_C32, IDC_EDIT_CPR_DEC_ICSC_C33,IDC_EDIT_CPR_DEC_ICSC_C34}};

CCprDecDlg *g_pCprDec;
extern CFrmConnect *g_CFrmConnect;
extern CCprDlg *g_pCpr;
/////////////////////////////////////////////////////////////////////////////
// CPR dialog

CCprDecDlg::CCprDecDlg(CWnd* pParent /*=NULL*/)
: CDialog(CCprDecDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCprDecDlg)
	//m_bCpr_Sync = FALSE;
	//}}AFX_DATA_INIT

	g_pCprDec = (CCprDecDlg *)this;
	m_nCurTrancVar = 0;
	m_DecMode = 0;
}

CCprDecDlg::~CCprDecDlg()
{	

}

void CCprDecDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCprDecDlg)
	//DDX_Check(pDX, IDC_CHECK_CPR_SYNC, m_bCpr_Sync);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCprDecDlg, CDialog)
	//{{AFX_MSG_MAP(CPR)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C11, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C12, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C13, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C14, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C21, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C22, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C23, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C24, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C31, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C32, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C33, &CCprDecDlg::OnDeltaposSpinICSC)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CPR_DEC_ICSC_C34, &CCprDecDlg::OnDeltaposSpinICSC)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPR message handlers


BOOL CCprDecDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LOWFREQUENCE_CURVE_TRANC))->AddString(_T("LOW FREQUENCE CURVE TRANC VAR0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LOWFREQUENCE_CURVE_TRANC))->AddString(_T("LOW FREQUENCE CURVE TRANC VAR1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LOWFREQUENCE_CURVE_TRANC))->AddString(_T("LOW FREQUENCE CURVE TRANC VAR2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LOWFREQUENCE_CURVE_TRANC))->SetCurSel(m_nCurTrancVar);

	//((CButton*)GetDlgItem(IDC_CHECK_CPR_SYNC))->SetCheck(m_bCpr_Sync);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_PIXEL_FORMAT))->AddString(_T("YUV444"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_PIXEL_FORMAT))->AddString(_T("YUV422"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_PIXEL_FORMAT))->AddString(_T("YUV420"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_PIXEL_FORMAT))->AddString(_T("RGB"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_PIXEL_FORMAT))->SetCurSel(m_pCprDec->dec_pixel_format);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_CORE_NUM))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_CORE_NUM))->AddString(_T("4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_CORE_NUM))->AddString(_T("8"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_CORE_NUM))->SetCurSel(int(1.0*log(float(m_pCprDec->core_num))/log(2.0)) - 1);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_IS_LOSSLESS))->AddString(_T("lossy"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_IS_LOSSLESS))->AddString(_T("lossless"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_IS_LOSSLESS))->SetCurSel(m_pCprDec->is_lossless);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_K_INITIAL_VALUE))->SetScrollRange(0, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_BP_PENALTY))->SetScrollRange(0, 255, TRUE);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PRED_MODE))->AddString(_T("Hor mode"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PRED_MODE))->AddString(_T("Map mode"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PRED_MODE))->AddString(_T("Bp mode"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PRED_MODE))->AddString(_T("Map/Bp SelfAdjust"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PRED_MODE))->SetCurSel(m_pCprDec->lf_pred_mode);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PMAP_SHIFT))->AddString(_T("Adjacent Position"));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PMAP_SHIFT))->AddString(_T("Interval Position"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PMAP_SHIFT))->SetCurSel(m_pCprDec->lf_pmap_shift);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_PACKET_BUDGET_BITS))->SetScrollRange(0, 240, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_INIT_BUDGET_BITS))->SetScrollRange(0, 1023, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR0))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR1))->SetScrollRange(0, 1023, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT0))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT1))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT2))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT3))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT4))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT5))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT6))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT7))->SetScrollRange(-128, 127, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_QBPP))->SetScrollRange(1, 10, TRUE);


	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_TRUNC_VAR))->SetScrollRange(1, 9, TRUE);

    ((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_MODE))->SetCurSel(m_DecMode);

	UpdataUI();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CCprDecDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		if(nCtrlID == IDC_COMBO_CPR_DEC_PIXEL_FORMAT)
		{
			m_pCprDec->pixel_format = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_IS_LOSSLESS)
		{
			m_pCprDec->is_lossless = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_LF_PRED_MODE)
		{
			m_pCprDec->lf_pred_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_LF_PMAP_SHIFT)
		{
			m_pCprDec->lf_pmap_shift = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_LOWFREQUENCE_CURVE_TRANC)
		{
			m_nCurTrancVar = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItem();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_HOP_INTERVAL)
		{
			int sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			m_pCprDec->hop_interval = int(((sel == 0)? 0 : pow(2.0, sel -1)));
			if(m_pCprDec->hop_interval != 0)
			{
				m_pCprDec->lf_lastline_en = 0;
				((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_LF_LASTLINE_ENABLE))->SetCheck(m_pCprDec->lf_lastline_en);
			}
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_GENMODE10BIT)
		{
			m_pCprDec->gen_mode_10bit = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_MODE)
		{
			m_DecMode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			UpdataUI();
		}
		else if(nCtrlID == IDC_COMBO_CPR_DEC_CORE_NUM)
		{
			int mi = (((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel() + 1);
			m_pCprDec->core_num = pow((float)2,mi);
		}
		break;	
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_CPR_DEC_FLIP_ENABLE)
		{
			m_pCprDec->flip_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_FLIP_ENABLE))->GetCheck();
			if(m_pCprDec->flip_en == 1)
			{
				m_pCprDec->lf_lastline_en = 0;
				((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_LF_LASTLINE_ENABLE))->SetCheck(m_pCprDec->lf_lastline_en);
			}
		}
		else if (nCtrlID == IDC_CHECK_CPR_DEC_ANCHOR_ENABLE)
		{
			m_pCprDec->anchor_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_ANCHOR_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_DEC_LF_LASTLINE_ENABLE)
		{
			m_pCprDec->lf_lastline_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_LF_LASTLINE_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_DEC_LF_DICT_ENABLE)
		{
			m_pCprDec->lf_dict_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_LF_DICT_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_DEC_MIRROR_ENABLE)
		{
			m_pCprDec->mirror_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_MIRROR_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_DEC_TRANS_ENABLE)
		{
			m_pCprDec->trans_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_TRANS_ENABLE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_CPR_DEC_iCSC_ENABLE)
		{
			m_pCprDec->icsc_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_iCSC_ENABLE))->GetCheck();
		}
		break;
	case EN_CHANGE:	
		switch(nCtrlID)
		{
		case IDC_EDIT_CPR_DEC_ICSC_C11:
			m_pCprDec->icsc_coef[0][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C12:
			m_pCprDec->icsc_coef[0][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C13:
			m_pCprDec->icsc_coef[0][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C14:
			m_pCprDec->icsc_coef[0][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C21:
			m_pCprDec->icsc_coef[1][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C22:
			m_pCprDec->icsc_coef[1][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C23:
			m_pCprDec->icsc_coef[1][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C24:
			m_pCprDec->icsc_coef[1][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C31:
			m_pCprDec->icsc_coef[2][0] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C32:
			m_pCprDec->icsc_coef[2][1] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C33:
			m_pCprDec->icsc_coef[2][2] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_ICSC_C34:
			m_pCprDec->icsc_coef[2][3] = GetDlgItemInt(nCtrlID);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT0:
			m_pCprDec->lf_credit[0] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT0))->SetScrollPos(m_pCprDec->lf_credit[0]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT1:
			m_pCprDec->lf_credit[1] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT1))->SetScrollPos(m_pCprDec->lf_credit[1]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT2:
			m_pCprDec->lf_credit[2] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT2))->SetScrollPos(m_pCprDec->lf_credit[2]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT3:
			m_pCprDec->lf_credit[3] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT3))->SetScrollPos(m_pCprDec->lf_credit[3]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT4:
			m_pCprDec->lf_credit[4] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT4))->SetScrollPos(m_pCprDec->lf_credit[4]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT5:
			m_pCprDec->lf_credit[5] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT5))->SetScrollPos(m_pCprDec->lf_credit[5]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT6:
			m_pCprDec->lf_credit[6] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT6))->SetScrollPos(m_pCprDec->lf_credit[6]);
			break;
		case IDC_EDIT_CPR_DEC_CREDIT7:
			m_pCprDec->lf_credit[7] = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT7))->SetScrollPos(m_pCprDec->lf_credit[7]);
			break;
		case IDC_EDIT_CPR_DEC_K_INITIAL_VALUE:
			m_pCprDec->k_ini = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_K_INITIAL_VALUE))->SetScrollPos(m_pCprDec->k_ini);
			break;
		case IDC_EDIT_CPR_DEC_BP_PENALTY:
			m_pCprDec->bp_penalty = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_BP_PENALTY))->SetScrollPos(m_pCprDec->bp_penalty);
			break;
		case IDC_EDIT_CPR_DEC_LF_PACKET_BUDGET_BITS:
			m_pCprDec->lf_pkt_budget_bits = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_PACKET_BUDGET_BITS))->SetScrollPos(m_pCprDec->lf_pkt_budget_bits);
			break;
		case IDC_EDIT_CPR_DEC_LF_INIT_BUDGET_BITS:
			m_pCprDec->lf_init_budget_bits = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_INIT_BUDGET_BITS))->SetScrollPos(m_pCprDec->lf_init_budget_bits);
			break;
		case IDC_EDIT_CPR_DEC_LF_VAR_THR0:
			m_pCprDec->lf_var_thr0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR0))->SetScrollPos(m_pCprDec->lf_var_thr0);
			break;
		case IDC_EDIT_CPR_DEC_LF_VAR_THR1:
			m_pCprDec->lf_var_thr1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR1))->SetScrollPos(m_pCprDec->lf_var_thr1);
			break;
		//case IDC_EDIT_CPR_DEC_YUV0_CURVE_QBPP:
		//	m_pCprDec->lf_curve_qbpp[0] = GetDlgItemInt(nCtrlID);
		//	int y = m_pCprDec->lf_curve_qbpp[0] & 0x00F;
		//	int u = (m_pCprDec->lf_curve_qbpp[0] & 0x0F0) /16;
		//	int v = (m_pCprDec->lf_curve_qbpp[0] & 0xF00) / 256;
		//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[0] & 0x00F));
		//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[0] & 0x0F0)/16));
		//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[0] & 0xF00)/256));
		//	break;
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CCprDecDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

void CCprDecDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_CPR_DEC_CREDIT0:
		m_pCprDec->lf_credit[0] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[0], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT1:
		m_pCprDec->lf_credit[1] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[1], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT2:
		m_pCprDec->lf_credit[2] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[2], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT3:
		m_pCprDec->lf_credit[3] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[3], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT4:
		m_pCprDec->lf_credit[4] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[4], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT5:
		m_pCprDec->lf_credit[5] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[5], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT6:
		m_pCprDec->lf_credit[6] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[6], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_CREDIT7:
		m_pCprDec->lf_credit[7] = iPos;
		LIMIT_RANGE(m_pCprDec->lf_credit[7], -128, 127);
		break;

	case IDC_SCROLLBAR_CPR_DEC_K_INITIAL_VALUE:
		m_pCprDec->k_ini = iPos;
		LIMIT_RANGE(m_pCprDec->k_ini, 0, 10);
		break;

	case IDC_SCROLLBAR_CPR_DEC_BP_PENALTY:
		m_pCprDec->bp_penalty = iPos;
		LIMIT_RANGE(m_pCprDec->bp_penalty, 0, 255);
		break;

	case IDC_SCROLLBAR_CPR_DEC_LF_PACKET_BUDGET_BITS:
		m_pCprDec->lf_pkt_budget_bits = iPos;
		LIMIT_RANGE(m_pCprDec->lf_pkt_budget_bits, 0, 1023);
		break;

	case IDC_SCROLLBAR_CPR_DEC_LF_INIT_BUDGET_BITS:
		m_pCprDec->lf_init_budget_bits = iPos;
		LIMIT_RANGE(m_pCprDec->lf_init_budget_bits, 0, 1023);
		break;

	case IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR0:
		m_pCprDec->lf_var_thr0 = iPos;
		LIMIT_RANGE(m_pCprDec->lf_var_thr0, 0, 1023);
		break;

	case IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR1:
		m_pCprDec->lf_var_thr1 = iPos;
		LIMIT_RANGE(m_pCprDec->lf_var_thr1, 0, 1023);
		break;

		INT Y, U, V;
	case IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U0_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V0_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U1_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V1_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U2_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V2_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U3_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V3_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U4_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V4_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U5_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V5_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[6], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U6_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[6], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V6_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[6], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_QBPP:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_QBPP))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[7], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U7_CURVE_QBPP:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_QBPP))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_QBPP))->GetScrollPos();
		m_pCprDec->lf_curve_qbpp[7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[7], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V7_CURVE_QBPP:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_QBPP))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_QBPP))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_qbpp[7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_qbpp[7], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U0_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V0_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U1_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V1_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U2_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V2_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U3_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V3_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U4_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V4_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U5_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V5_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U6_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V6_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6], 0, 0xaaa);
		break;


	case IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_TRUNC_VAR:
		Y = iPos;
		U = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_TRUNC_VAR))->GetScrollPos();
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_U7_CURVE_TRUNC_VAR:
		Y = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  iPos;
		V = ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_TRUNC_VAR))->GetScrollPos();
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7], 0, 0xaaa);
		break;

	case IDC_SCROLLBAR_CPR_DEC_V7_CURVE_TRUNC_VAR:
		Y =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_TRUNC_VAR))->GetScrollPos();
		U =  ((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_TRUNC_VAR))->GetScrollPos();
		V =  iPos;
		m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7] = V*16*16+U*16+Y;
		LIMIT_RANGE(m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7], 0, 0xaaa);
		break;

	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CCprDecDlg::UpdataUI()
{
	((CStatic *)GetDlgItem(IDC_STATIC_CPR_DEC_MODE))->ShowWindow((g_pCpr->m_nCurMode == 2) ? SW_SHOW : SW_HIDE);
	((CButton *)GetDlgItem(IDC_COMBO_CPR_DEC_MODE))->ShowWindow((g_pCpr->m_nCurMode == 2) ? SW_SHOW : SW_HIDE);
	m_pCprDec = &(g_pCpr->m_cprCommon.m_cprParam[g_pCpr->m_nCurMode]);
	SetDlgItem();
}

void CCprDecDlg::SetDlgItem()
{
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_ANCHOR_ENABLE))->SetCheck(m_pCprDec->anchor_en);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_iCSC_ENABLE))->SetCheck(m_pCprDec->icsc_en);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_MIRROR_ENABLE))->SetCheck(m_pCprDec->mirror_en);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_TRANS_ENABLE))->SetCheck(m_pCprDec->trans_en);
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_GENMODE10BIT))->SetCurSel(m_pCprDec->gen_mode_10bit);

	int sel2 = int(1.0*log(float(m_pCprDec->core_num))/log(2.0));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_CORE_NUM))->SetCurSel(sel2 - 1);
	int sel = INT((m_pCprDec->hop_interval == 0 ? 0 : (log(1.0 *m_pCprDec->hop_interval)/log(2.0) + 1)));
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_HOP_INTERVAL))->SetCurSel(sel);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_PIXEL_FORMAT))->SetCurSel(m_pCprDec->pixel_format);
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_IS_LOSSLESS))->SetCurSel(m_pCprDec->is_lossless);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_FLIP_ENABLE))->SetCheck(m_pCprDec->flip_en);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_K_INITIAL_VALUE))->SetScrollPos(m_pCprDec->k_ini);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_K_INITIAL_VALUE, m_pCprDec->k_ini);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_BP_PENALTY))->SetScrollPos(m_pCprDec->bp_penalty);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_BP_PENALTY, m_pCprDec->bp_penalty);

	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PRED_MODE))->SetCurSel(m_pCprDec->lf_pred_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_DEC_LF_PMAP_SHIFT))->SetCurSel(m_pCprDec->lf_pmap_shift);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_LF_LASTLINE_ENABLE))->SetCheck(m_pCprDec->lf_lastline_en);
	((CButton*)GetDlgItem(IDC_CHECK_CPR_DEC_LF_DICT_ENABLE))->SetCheck(m_pCprDec->lf_dict_en);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_PACKET_BUDGET_BITS))->SetScrollPos(m_pCprDec->lf_pkt_budget_bits);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_LF_PACKET_BUDGET_BITS, m_pCprDec->lf_pkt_budget_bits);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_INIT_BUDGET_BITS))->SetScrollPos(m_pCprDec->lf_init_budget_bits);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_LF_INIT_BUDGET_BITS, m_pCprDec->lf_init_budget_bits);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR0))->SetScrollPos(m_pCprDec->lf_var_thr0);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_LF_VAR_THR0, m_pCprDec->lf_var_thr0);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_LF_VAR_THR1))->SetScrollPos(m_pCprDec->lf_var_thr1);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_LF_VAR_THR1, m_pCprDec->lf_var_thr1);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT0))->SetScrollPos(m_pCprDec->lf_credit[0]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT0, m_pCprDec->lf_credit[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT1))->SetScrollPos(m_pCprDec->lf_credit[1]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT1, m_pCprDec->lf_credit[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT2))->SetScrollPos(m_pCprDec->lf_credit[2]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT2, m_pCprDec->lf_credit[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT3))->SetScrollPos(m_pCprDec->lf_credit[3]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT3, m_pCprDec->lf_credit[3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT4))->SetScrollPos(m_pCprDec->lf_credit[4]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT4, m_pCprDec->lf_credit[4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT5))->SetScrollPos(m_pCprDec->lf_credit[5]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT5, m_pCprDec->lf_credit[5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT6))->SetScrollPos(m_pCprDec->lf_credit[6]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT6, m_pCprDec->lf_credit[6]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_CREDIT7))->SetScrollPos(m_pCprDec->lf_credit[7]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_CREDIT7, m_pCprDec->lf_credit[7]);


	char szText[32];
	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[0] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[0] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[0] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV0_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[1] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[1] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[1] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV1_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[2] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[2] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[2] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV2_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[3] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[3] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[3] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV3_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[4] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[4] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[4] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV4_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[5] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[5] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[5] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV5_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[6]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[6] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[6] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[6] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV6_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_qbpp[7]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_QBPP))->SetScrollPos((m_pCprDec->lf_curve_qbpp[7] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[7] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_QBPP))->SetScrollPos(INT((m_pCprDec->lf_curve_qbpp[7] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV7_CURVE_QBPP, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y0_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U0_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V0_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][0] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV0_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y1_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U1_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V1_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][1] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV1_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y2_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U2_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V2_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][2] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV2_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y3_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U3_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V3_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][3] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV3_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y4_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U4_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V4_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][4] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV4_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y5_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U5_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V5_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][5] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV5_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y6_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U6_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V6_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][6] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV6_CURVE_TRUNC_VAR, szText);

	sprintf_s(szText, "%.3x", m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_Y7_CURVE_TRUNC_VAR))->SetScrollPos((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7] & 0x00F));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_U7_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7] & 0x0F0)/16));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CPR_DEC_V7_CURVE_TRUNC_VAR))->SetScrollPos(INT((m_pCprDec->lf_curve_trunc_var[m_nCurTrancVar][7] & 0xF00)/256));
	SetDlgItemText(IDC_EDIT_CPR_DEC_YUV7_CURVE_TRUNC_VAR, szText);

	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C11, m_pCprDec->icsc_coef[0][0]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C12, m_pCprDec->icsc_coef[0][1]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C13, m_pCprDec->icsc_coef[0][2]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C14, m_pCprDec->icsc_coef[0][3]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C21, m_pCprDec->icsc_coef[1][0]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C22, m_pCprDec->icsc_coef[1][1]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C23, m_pCprDec->icsc_coef[1][2]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C24, m_pCprDec->icsc_coef[1][3]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C31, m_pCprDec->icsc_coef[2][0]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C32, m_pCprDec->icsc_coef[2][1]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C33, m_pCprDec->icsc_coef[2][2]);
	SetDlgItemInt(IDC_EDIT_CPR_DEC_ICSC_C34, m_pCprDec->icsc_coef[2][3]);
}

void CCprDecDlg::OnDeltaposSpinICSC(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	char szText[32];
	INT Step;
	Step = 1;
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			if (m_nICSCSpinID[i][j] == pNMHDR->idFrom)
			{
				m_pCprDec->icsc_coef[i][j] -= pNMUpDown->iDelta*Step;
				sprintf_s(szText, "%d", m_pCprDec->icsc_coef[i][j]);
				SetDlgItemText(m_nICSCEditID[i][j], szText);
			}

		}
	}

	*pResult = 0;
}
