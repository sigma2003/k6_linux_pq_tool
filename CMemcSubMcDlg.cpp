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
// CMemcSubMe10Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMcDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFrmConnect *g_CFrmConnect;
CMemcSubMcDlg *g_pMemcMc;
/////////////////////////////////////////////////////////////////////////////
// CMemcSubMe10Dlg dialog

CMemcSubMcDlg::CMemcSubMcDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcSubMcDlg::IDD, pParent)
{
	g_pMemcMc = (CMemcSubMcDlg *)this;

	//{{AFX_DATA_INIT(CMemcSubMe10Dlg)
	memset(&m_MemcMcParam, 0, sizeof(m_MemcMcParam));
	m_MemcMcParam.cursor_x0 = 411;
	m_MemcMcParam.cursor_y0 = 173;
	m_MemcMcParam.cursor_color_y0 = 255;
	m_MemcMcParam.cursor_color_u0 = 255;
	m_MemcMcParam.cursor_color_v0 = 255;
	m_MemcMcParam.cursor_x1 = 0;
	m_MemcMcParam.cursor_y1 = 0;
	m_MemcMcParam.cursor_color_y1 = 0;
	m_MemcMcParam.cursor_color_u1 = 0;
	m_MemcMcParam.cursor_color_v1 = 0;
	m_MemcMcParam.cursor_en = 0;
	m_MemcMcParam.cursor_show = 0;
	m_MemcMcParam.show_sel = 0;
	m_MemcMcParam.show_mv_mode = 0;
	m_MemcMcParam.show_occl_mode = 0;
	m_MemcMcParam.show_intp_mode = 0;
	m_MemcMcParam.show_pt_mode = 6;
	m_MemcMcParam.show_lbmc = 0;
	m_MemcMcParam.show_scene_chg = 1;
	m_MemcMcParam.show_gain = 3;

	pt_mode1 = (m_MemcMcParam.show_pt_mode >> 3) & 0x01;
	pt_mode2 = (m_MemcMcParam.show_pt_mode) & 0x07;
	show_cursor0 = (m_MemcMcParam.cursor_show) & 0x01;
	show_cursor1 = (m_MemcMcParam.cursor_show >> 1) & 0x01;
	cursor0_en = (m_MemcMcParam.cursor_en) & 0x01;
	cursor1_en = (m_MemcMcParam.cursor_en >> 1) & 0x01;
	//}}AFX_DATA_INIT
}

CMemcSubMcDlg::~CMemcSubMcDlg()
{

}

void CMemcSubMcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMemcSubMcDlg)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMemcSubMcDlg, CDialog)
	//{{AFX_MSG_MAP(CMemcSubMcDlg)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_MC_SETVALUE, OnBtnSetValue)
	ON_BN_CLICKED(IDC_BUTTON_MC_GETVALUE, OnBtnGetValue) 
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMemcSubMcDlg message handlers

BOOL CMemcSubMcDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_SHOW_GAIN))->SetScrollRange(0, 31, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_X0))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_Y0))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_X1))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_Y1))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_Y0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_U0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_V0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_Y1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_U1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_V1))->SetScrollRange(0, 255, TRUE);
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMemcSubMcDlg::SetDlgItem()
{
	((CComboBox *)GetDlgItem(IDC_COMBO_MC_SHOW_SEL))->SetCurSel((m_MemcMcParam.show_sel == 0xf ? 10 : m_MemcMcParam.show_sel));
	((CComboBox *)GetDlgItem(IDC_COMBO_MC_SHOW_LBMC))->SetCurSel(m_MemcMcParam.show_lbmc);
	((CComboBox *)GetDlgItem(IDC_COMBO_MC_SHOW_INTP_MODE))->SetCurSel(m_MemcMcParam.show_intp_mode);

	((CButton *)GetDlgItem(IDC_CHECK_MC_SHOW_MV_MODE))->SetCheck(m_MemcMcParam.show_mv_mode);
	((CButton *)GetDlgItem(IDC_CHECK_MC_SHOW_OCCL_MODE))->SetCheck(m_MemcMcParam.show_occl_mode);
	((CButton *)GetDlgItem(IDC_CHECK_MC_SHOW_SCENE_CHG))->SetCheck(m_MemcMcParam.show_scene_chg);

	((CComboBox *)GetDlgItem(IDC_COMBO_MC_SHOW_PT_MODE1))->SetCurSel(pt_mode1);
	((CComboBox *)GetDlgItem(IDC_COMBO_MC_SHOW_PT_MODE2))->SetCurSel(pt_mode2);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_SHOW_GAIN))->SetScrollPos(m_MemcMcParam.show_gain);
	SetDlgItemInt(IDC_EDIT_MC_SHOW_GAIN, m_MemcMcParam.show_gain);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_X0))->SetScrollPos(m_MemcMcParam.cursor_x0);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_X0, m_MemcMcParam.cursor_x0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_X1))->SetScrollPos(m_MemcMcParam.cursor_x1);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_X1, m_MemcMcParam.cursor_x1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_Y0))->SetScrollPos(m_MemcMcParam.cursor_y0);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_Y0, m_MemcMcParam.cursor_y0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_Y1))->SetScrollPos(m_MemcMcParam.cursor_y1);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_Y1, m_MemcMcParam.cursor_y1);

	((CButton *)GetDlgItem(IDC_CHECK_MC_SHOW_CURSOR0))->SetCheck(show_cursor0);
	((CButton *)GetDlgItem(IDC_CHECK_MC_SHOW_CURSOR1))->SetCheck(show_cursor1);

	((CButton *)GetDlgItem(IDC_CHECK_MC_CURSOR0_EN))->SetCheck(cursor0_en);
	((CButton *)GetDlgItem(IDC_CHECK_MC_CURSOR1_EN))->SetCheck(cursor1_en);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_Y0))->SetScrollPos(m_MemcMcParam.cursor_color_y0);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_COLOR_Y0, m_MemcMcParam.cursor_color_y0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_U0))->SetScrollPos(m_MemcMcParam.cursor_color_u0);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_COLOR_U0, m_MemcMcParam.cursor_color_u0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_V0))->SetScrollPos(m_MemcMcParam.cursor_color_v0);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_COLOR_V0, m_MemcMcParam.cursor_color_v0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_Y1))->SetScrollPos(m_MemcMcParam.cursor_color_y1);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_COLOR_Y1, m_MemcMcParam.cursor_color_y1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_U1))->SetScrollPos(m_MemcMcParam.cursor_color_u1);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_COLOR_U1, m_MemcMcParam.cursor_color_u1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_V1))->SetScrollPos(m_MemcMcParam.cursor_color_v1);
	SetDlgItemInt(IDC_EDIT_MC_CURSOR_COLOR_V1, m_MemcMcParam.cursor_color_v1);
}

void CMemcSubMcDlg::UpDataUI()
{
	SetDlgItem();
}

BOOL CMemcSubMcDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CMemcSubMcDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_MC_SHOW_GAIN:
		m_MemcMcParam.show_gain = iPos;
		LIMIT_RANGE(m_MemcMcParam.show_gain, 0, 31);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_X0:
		m_MemcMcParam.cursor_x0 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_x0, 0, 4095);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_X1:
		m_MemcMcParam.cursor_x1 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_x1, 0, 4095);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_Y0:
		m_MemcMcParam.cursor_y0 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_y0, 0, 4095);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_Y1:
		m_MemcMcParam.cursor_y1 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_y1, 0, 4095);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_COLOR_Y0:
		m_MemcMcParam.cursor_color_y0 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_color_y0, 0, 255);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_COLOR_U0:
		m_MemcMcParam.cursor_color_u0 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_color_u0, 0, 255);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_COLOR_V0:
		m_MemcMcParam.cursor_color_v0 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_color_v0, 0, 255);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_COLOR_Y1:
		m_MemcMcParam.cursor_color_y1 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_color_y1, 0, 255);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_COLOR_U1:
		m_MemcMcParam.cursor_color_u1 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_color_u1, 0, 255);
		break;
	case IDC_SCROLLBAR_MC_CURSOR_COLOR_V1:
		m_MemcMcParam.cursor_color_v1 = iPos;
		LIMIT_RANGE(m_MemcMcParam.cursor_color_v1, 0, 255);
		break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CMemcSubMcDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_MC_SHOW_LBMC)
		{
			m_MemcMcParam.show_lbmc = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_MC_SHOW_SEL)
		{
			m_MemcMcParam.show_sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if(m_MemcMcParam.show_sel == 10)  m_MemcMcParam.show_sel = 0xf;
		}
		else if (nCtrlID == IDC_COMBO_MC_SHOW_INTP_MODE)
		{
			m_MemcMcParam.show_intp_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_MC_SHOW_PT_MODE1 || nCtrlID == IDC_COMBO_MC_SHOW_PT_MODE2)
		{
			pt_mode1 = ((CComboBox*)GetDlgItem(IDC_COMBO_MC_SHOW_PT_MODE1))->GetCurSel();
			pt_mode2 = ((CComboBox*)GetDlgItem(IDC_COMBO_MC_SHOW_PT_MODE2))->GetCurSel();
			m_MemcMcParam.show_pt_mode = (pt_mode1<<3) + pt_mode2;
		}
		break;	

	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_MC_SHOW_SEL)
		{
			AutoSetComboWidth((CComboBox*)GetDlgItem(IDC_COMBO_MC_SHOW_SEL), this);
		}
		else if(nCtrlID == IDC_COMBO_MC_SHOW_PT_MODE2)
		{
			AutoSetComboWidth((CComboBox*)GetDlgItem(IDC_COMBO_MC_SHOW_PT_MODE2), this);
		}
		break;

	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_MC_SHOW_MV_MODE)
		{
			m_MemcMcParam.show_mv_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_MC_SHOW_OCCL_MODE)
		{
			m_MemcMcParam.show_occl_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_MC_SHOW_SCENE_CHG)
		{
			m_MemcMcParam.show_scene_chg = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if(nCtrlID == IDC_CHECK_MC_SHOW_CURSOR0 || nCtrlID == IDC_CHECK_MC_SHOW_CURSOR1)
		{
			show_cursor0 = ((CButton*)GetDlgItem(IDC_CHECK_MC_SHOW_CURSOR0))->GetCheck();
			show_cursor1 = ((CButton*)GetDlgItem(IDC_CHECK_MC_SHOW_CURSOR1))->GetCheck();
			m_MemcMcParam.cursor_show = show_cursor0 + (show_cursor1 << 1);
		}
		else if(nCtrlID == IDC_CHECK_MC_CURSOR0_EN || nCtrlID == IDC_CHECK_MC_CURSOR1_EN)
		{
			cursor0_en = ((CButton*)GetDlgItem(IDC_CHECK_MC_CURSOR0_EN))->GetCheck();
			cursor1_en = ((CButton*)GetDlgItem(IDC_CHECK_MC_CURSOR1_EN))->GetCheck();
			m_MemcMcParam.cursor_en = cursor0_en + (cursor1_en << 1);
		}
		break;
	case EN_CHANGE:
		if(nCtrlID == IDC_EDIT_MC_SHOW_GAIN)
		{
			m_MemcMcParam.show_gain = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_SHOW_GAIN))->SetScrollPos(m_MemcMcParam.show_gain);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_X0)
		{
			m_MemcMcParam.cursor_x0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_X0))->SetScrollPos(m_MemcMcParam.cursor_x0);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_X1)
		{
			m_MemcMcParam.cursor_x1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_X1))->SetScrollPos(m_MemcMcParam.cursor_x1);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_Y0)
		{
			m_MemcMcParam.cursor_y0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_Y0))->SetScrollPos(m_MemcMcParam.cursor_y0);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_Y1)
		{
			m_MemcMcParam.cursor_y1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_Y1))->SetScrollPos(m_MemcMcParam.cursor_y1);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_COLOR_Y0)
		{
			m_MemcMcParam.cursor_color_y0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_Y0))->SetScrollPos(m_MemcMcParam.cursor_color_y0);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_COLOR_U0)
		{
			m_MemcMcParam.cursor_color_u0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_U0))->SetScrollPos(m_MemcMcParam.cursor_color_u0);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_COLOR_V0)
		{
			m_MemcMcParam.cursor_color_v0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_V0))->SetScrollPos(m_MemcMcParam.cursor_color_v0);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_COLOR_Y1)
		{
			m_MemcMcParam.cursor_color_y1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_Y1))->SetScrollPos(m_MemcMcParam.cursor_color_y1);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_COLOR_U1)
		{
			m_MemcMcParam.cursor_color_u1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_U1))->SetScrollPos(m_MemcMcParam.cursor_color_u1);
		}
		else if (nCtrlID == IDC_EDIT_MC_CURSOR_COLOR_V1)
		{
			m_MemcMcParam.cursor_color_v1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MC_CURSOR_COLOR_V1))->SetScrollPos(m_MemcMcParam.cursor_color_v1);
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CMemcSubMcDlg::OnBtnSetValue()
{
	DWORD u32_Temp;
	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor0_posi);
	u32_Temp = (u32_Temp & 0xf800f800) + m_MemcMcParam.cursor_x0 + (m_MemcMcParam.cursor_y0 << 16) ;
	g_CFrmConnect->WriteRegByAddr(cursor0_posi, u32_Temp);
	
	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor0_color);
	u32_Temp = (u32_Temp & 0xff000000) + m_MemcMcParam.cursor_color_y0 + (m_MemcMcParam.cursor_color_u0 << 8) + (m_MemcMcParam.cursor_color_v0 << 16);
	g_CFrmConnect->WriteRegByAddr(cursor0_color, u32_Temp);

	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor1_posi);
	u32_Temp = (u32_Temp & 0xf800f800) + m_MemcMcParam.cursor_x1 + (m_MemcMcParam.cursor_y1 << 16) ;
	g_CFrmConnect->WriteRegByAddr(cursor1_posi, u32_Temp);

	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor1_color);
	u32_Temp = (u32_Temp & 0xf0000000) + m_MemcMcParam.cursor_color_y1 + (m_MemcMcParam.cursor_color_u1 << 8) + (m_MemcMcParam.cursor_color_u1 << 16) + (m_MemcMcParam.cursor_en << 24)  + (m_MemcMcParam.cursor_show << 26);
	g_CFrmConnect->WriteRegByAddr(cursor1_color, u32_Temp);

	u32_Temp = g_CFrmConnect->ReadRegByAddr(mc_false_color);
	u32_Temp = (u32_Temp & 0x00000000) + m_MemcMcParam.show_sel + (m_MemcMcParam.show_mv_mode << 4) + (m_MemcMcParam.show_occl_mode << 5)  + (m_MemcMcParam.show_intp_mode << 6)
		+ (m_MemcMcParam.show_pt_mode << 8) + (m_MemcMcParam.show_lbmc << 12) + (m_MemcMcParam.show_scene_chg << 28);
	g_CFrmConnect->WriteRegByAddr(mc_false_color, u32_Temp);

	u32_Temp = g_CFrmConnect->ReadRegByAddr(internal_debug);
	u32_Temp = (u32_Temp & 0xffffe0ff) +  (m_MemcMcParam.show_gain << 8) ;
	g_CFrmConnect->WriteRegByAddr(internal_debug, u32_Temp);
}

void CMemcSubMcDlg::OnBtnGetValue()
{
	DWORD u32_Temp;
	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor0_posi);
	m_MemcMcParam.cursor_x0 = (u32_Temp & 0x000007ff);
	m_MemcMcParam.cursor_y0 = (u32_Temp & 0x07ff0000) >> 16;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor0_color);
	m_MemcMcParam.cursor_color_y0 = (u32_Temp & 0x000000ff);
	m_MemcMcParam.cursor_color_u0 = (u32_Temp & 0x0000ff00) >> 8;
	m_MemcMcParam.cursor_color_v0 = (u32_Temp & 0x00ff0000) >> 16;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor1_posi);
	m_MemcMcParam.cursor_x1 = (u32_Temp & 0x000007ff);
	m_MemcMcParam.cursor_y1 = (u32_Temp & 0x07ff0000) >> 16;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(cursor1_color);
	m_MemcMcParam.cursor_color_y1 = (u32_Temp & 0x000000ff);
	m_MemcMcParam.cursor_color_u1 = (u32_Temp & 0x0000ff00) >> 8;
	m_MemcMcParam.cursor_color_v1 = (u32_Temp & 0x00ff0000) >> 16;
	m_MemcMcParam.cursor_en = (u32_Temp & 0x03000000) >> 24;
	m_MemcMcParam.cursor_show = (u32_Temp & 0x0c000000) >> 26;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(mc_false_color);
	m_MemcMcParam.show_sel = (u32_Temp & 0x0000000f);
	m_MemcMcParam.show_mv_mode = (u32_Temp & 0x00000010) >> 4;
	m_MemcMcParam.show_occl_mode = (u32_Temp & 0x00000020) >> 5;
	m_MemcMcParam.show_intp_mode = (u32_Temp & 0x000000c0) >> 6;
	m_MemcMcParam.show_pt_mode = (u32_Temp & 0x0c000f00) >> 8;
	m_MemcMcParam.show_lbmc = (u32_Temp & 0x0c007000) >> 12;
	m_MemcMcParam.show_scene_chg = (u32_Temp & 0x10000000) >> 28;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(internal_debug);
	m_MemcMcParam.show_gain = (u32_Temp & 0x00001f00) >> 8;
}