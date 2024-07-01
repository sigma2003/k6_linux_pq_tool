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
// CMemcSubMe11Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe11Dlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern CColorAdjustToolApp *g_ColorAdjust;
CMemcSubMe11Dlg *g_pMemcMe11;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog

CMemcSubMe11Dlg::CMemcSubMe11Dlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcSubMe11Dlg::IDD, pParent)
{
	g_pMemcMe11 = (CMemcSubMe11Dlg *)this;
	//{{AFX_DATA_INIT(UV_Function)
	memset(&m_MemcMe11Param, 0, sizeof(m_MemcMe11Param));
	//Adpt Coring Thr
	m_MemcMe11Param.ip_adpt_cor_mode = 0 ;   //Addr:0xC0003414 [3:0] 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe11Param.pi_adpt_cor_mode = 1;   //Addr:0xC0003454 [3:0] 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe11Param.ip_adpt_cor_gain0 = 64;	//Addr:0xC0003410 [7:0]  
	m_MemcMe11Param.pi_adpt_cor_gain0 = 64;	//Addr:0xC0003450 [7:0]  
	m_MemcMe11Param.ip_adpt_cor_gain1 = 64;  //Addr:0xC0003410 [15:8]
	m_MemcMe11Param.pi_adpt_cor_gain1 = 64;	//Addr:0xC0003450 [15:8]
	m_MemcMe11Param.ip_adpt_cor_gain2 = 64;   //Addr:0xC0003410 [23:16]
	m_MemcMe11Param.pi_adpt_cor_gain2 = 64;	 //Addr:0xC0003450 [23:16]
	m_MemcMe11Param.ip_adpt_cor_limt = 16;				//Addr:0xC0003414 [13:4]
	m_MemcMe11Param.pi_adpt_cor_limt = 16;				//Addr:0xC0003454 [13:4]
	m_MemcMe11Param.vbuf_ip_dc_obme_mode = 1;							//Addr:0xC000228C [19:18]
	m_MemcMe11Param.vbuf_pi_dc_obme_mode = 1;							//Addr:0xC000228C [21:20]
	m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel = 0;					//Addr:0xC000228C [22]
	m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel = 0;					//Addr:0xC000228C [23]
	m_MemcMe11Param.vbuf_ip_ac_obme_mode = 0;							//Addr:0xC000228C [25:24]
	m_MemcMe11Param.vbuf_pi_ac_obme_mode = 0;							//Addr:0xC000228C [27:26]

	//DTL
	m_MemcMe11Param.dtl_hf_mode = 1;                              //Addr:0xC0003480 [0]  0: 3*3  1: 5*5
	m_MemcMe11Param.dtl_hf_shft = 0;								//Addr:0xC0003480 [7:4]  						
	m_MemcMe11Param.dtl_hf_cor = 8;							//Addr:0xC0003480 [15:8] 
	m_MemcMe11Param.dtl_hf_limt = 128;									//Addr:0xC0003480 [23:16] 
	m_MemcMe11Param.dtl_dr_mode = 1;								//Addr:0xC0003484 [0]  0: 4*4  1: 8*8
	m_MemcMe11Param.dtl_dr_shft = 0;								//Addr:0xC0003484 [7:4] 
	m_MemcMe11Param.dtl_dr_cor = 10;							//Addr:0xC0003484 [15:8]
	m_MemcMe11Param.dtl_dr_limt = 128;									//Addr:0xC0003484 [23:16] 

	//RMV
	m_MemcMe11Param.me1_gmv_sel = 1;						//Addr:0xC0002300 [0] 
	m_MemcMe11Param.me1_gmvd_sel = 0;						//Addr:0xC0002300 [1] 
	m_MemcMe11Param.me2_gmv_sel = 0;						//Addr:0xC0002300 [2] 
	m_MemcMe11Param.me2_gmvd_sel = 0;						//Addr:0xC0002300 [3] 
	m_MemcMe11Param.me1_rmv_hact = 240;						//Addr:0xC0002304 [8: 0] 
	m_MemcMe11Param.me1_rmv_vact = 135;						//Addr:0xC0002304 [17: 9]
	m_MemcMe11Param.me1_rmv_init_mode = 0;			//Addr:0xC0002308 [0]
	m_MemcMe11Param.me1_rmv_init_sel = 0;				//Addr:0xC0002308 [1]
    m_MemcMe11Param.me1_rmv_sad_thd = 300;				//Addr:0xC0002308 [28: 16]
	m_MemcMe11Param.me1_rmv_mvd_cor_thd = 4;				//Addr:0xC000230C [7: 0]
	m_MemcMe11Param.me1_rmv_mvd_merge_thd = 50;		//Addr:0xC000230C [19: 8]
	m_MemcMe11Param.me1_rmv_cnt_alpha = 12;						//Addr:0xC0002318	[14:10]

	m_MemcMe11Param.me1_rmv_unconf_x1 = 0;	 //Addr:0xC0002324~0xC000232C[9:0]
	m_MemcMe11Param.me1_rmv_unconf_x2 = 128;
	m_MemcMe11Param.me1_rmv_unconf_y1 = 4095;
	m_MemcMe11Param.me1_rmv_unconf_y2 = 0;
	m_MemcMe11Param.me1_rmv_unconf_slope = 512;

	//GMV
	m_MemcMe11Param.me1_gmv_init_mode = 0;					//Addr:0xC000231C [0]
	m_MemcMe11Param.me1_gmv_mvd_cor_thd = 4;			//Addr:0xC0002320 [7: 0]
	m_MemcMe11Param.me1_gmv_mvd_merge_thd = 34;	//Addr:0xC0002320 [19: 8]
	m_MemcMe11Param.me1_gmv_cnt_alpha = 12;					//Addr:0xC000232C [14: 10]

 	m_MemcMe11Param.me1_gmv_unconf_x1 = 0;   //Addr:0xC0002310~0xC0002318[9:0]
	m_MemcMe11Param.me1_gmv_unconf_x2 = 128;
	m_MemcMe11Param.me1_gmv_unconf_y1 = 4095;
	m_MemcMe11Param.me1_gmv_unconf_y2 = 0;
	m_MemcMe11Param.me1_gmv_unconf_slope = 512;
	

	//}}AFX_DATA_INIT

}

CMemcSubMe11Dlg::~CMemcSubMe11Dlg()
{

}

void CMemcSubMe11Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMemcSubMe11Dlg, CDialog)
	//{{AFX_MSG_MAP(HDR)
	ON_WM_DESTROY()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_ME1_1_RMV_UNCONF, OnRmvUnconf)
	ON_BN_CLICKED(IDC_BUTTON_ME1_1_GMV_UNCONF, OnGmvUnconf)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers

BOOL CMemcSubMe11Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_dlgRmvUnconf.Create(IDD_DIALOG_MEMC_ME1_1_RMV_UNCONF, this);
	m_dlgGmvUnconf.Create(IDD_DIALOG_MEMC_ME1_1_GMV_UNCONF, this);
	//Adpt Coring Thr
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->AddString(_T("DR-AVG"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_COR_LIMIT))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_COR_LIMIT))->SetScrollRange(0, 1023, TRUE);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("8 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("8 ¡Á 4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("8 ¡Á 12"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("8 ¡Á 16"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("4 ¡Á 4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("4 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("4 ¡Á 12"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->AddString(_T("4 ¡Á 16"));

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("8 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("8 ¡Á 4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("8 ¡Á 12"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("8 ¡Á 16"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("4 ¡Á 4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("4 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("4 ¡Á 12"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->AddString(_T("4 ¡Á 16"));

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_AC_OBME))->AddString(_T("8 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_AC_OBME))->AddString(_T("4 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_AC_OBME))->AddString(_T("4 ¡Á 4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_AC_OBME))->AddString(_T("8 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_AC_OBME))->AddString(_T("4 ¡Á 8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_AC_OBME))->AddString(_T("4 ¡Á 4"));


	//DTL
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_HF_FLT_SIZE))->AddString(_T("5 ¡Á 5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_HF_FLT_SIZE))->AddString(_T("3 ¡Á 3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_DR_FLT_SIZE))->AddString(_T("5 ¡Á 5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_DR_FLT_SIZE))->AddString(_T("3 ¡Á 3"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_HF_FLT_SHIFT))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_HF_FLT_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_HF_LIMIT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_DR_FLT_SHIFT))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_DR_FLT_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_DR_LIMIT))->SetScrollRange(0, 255, TRUE);

	//RMV
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_SAD_THR))->SetScrollRange(0, 8191, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_RMV_MVD_COR_THD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_RMV_MVD_MERGE_THD))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_RMV_CNT_ALPHA))->SetScrollRange(0, 31, TRUE);
	
	//GMV
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_GMV_MVD_COR_THD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_GMV_MVD_MERGE_THD))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_GMV_CNT_ALPHA))->SetScrollRange(0, 31, TRUE);

	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMemcSubMe11Dlg::SetDlgItem()
{
	//Adpt Coring Thr
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE))->SetCurSel(m_MemcMe11Param.ip_adpt_cor_mode);	
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE))->SetCurSel(m_MemcMe11Param.pi_adpt_cor_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN0))->SetScrollPos(m_MemcMe11Param.ip_adpt_cor_gain0);
	SetDlgItemInt(IDC_EDIT_ME1_1_IP_ADPT_CORING_GAIN0, m_MemcMe11Param.ip_adpt_cor_gain0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN1))->SetScrollPos(m_MemcMe11Param.ip_adpt_cor_gain1);
	SetDlgItemInt(IDC_EDIT_ME1_1_IP_ADPT_CORING_GAIN1, m_MemcMe11Param.ip_adpt_cor_gain1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN2))->SetScrollPos(m_MemcMe11Param.ip_adpt_cor_gain2);
	SetDlgItemInt(IDC_EDIT_ME1_1_IP_ADPT_CORING_GAIN2, m_MemcMe11Param.ip_adpt_cor_gain2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_IP_ADPT_COR_LIMIT))->SetScrollPos(m_MemcMe11Param.ip_adpt_cor_limt);
	SetDlgItemInt(IDC_EDIT_ME1_1_IP_ADPT_COR_LIMIT, m_MemcMe11Param.ip_adpt_cor_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN0))->SetScrollPos(m_MemcMe11Param.pi_adpt_cor_gain0);
	SetDlgItemInt(IDC_EDIT_ME1_1_PI_ADPT_CORING_GAIN0, m_MemcMe11Param.pi_adpt_cor_gain0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN1))->SetScrollPos(m_MemcMe11Param.pi_adpt_cor_gain1);
	SetDlgItemInt(IDC_EDIT_ME1_1_PI_ADPT_CORING_GAIN1, m_MemcMe11Param.pi_adpt_cor_gain1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN2))->SetScrollPos(m_MemcMe11Param.pi_adpt_cor_gain2);
	SetDlgItemInt(IDC_EDIT_ME1_1_PI_ADPT_CORING_GAIN2, m_MemcMe11Param.pi_adpt_cor_gain2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_PI_ADPT_COR_LIMIT))->SetScrollPos(m_MemcMe11Param.pi_adpt_cor_limt);
	SetDlgItemInt(IDC_EDIT_ME1_1_PI_ADPT_COR_LIMIT, m_MemcMe11Param.pi_adpt_cor_limt);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_DC_OBME))->SetCurSel(m_MemcMe11Param.vbuf_ip_dc_obme_mode + (m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel<<2));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_DC_OBME))->SetCurSel(m_MemcMe11Param.vbuf_pi_dc_obme_mode + (m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel<<2));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_IP_AC_OBME))->SetCurSel(m_MemcMe11Param.vbuf_ip_ac_obme_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_PI_AC_OBME))->SetCurSel(m_MemcMe11Param.vbuf_pi_ac_obme_mode);

	//Dtl
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_HF_FLT_SIZE))->SetCurSel(m_MemcMe11Param.dtl_hf_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_HF_FLT_SHIFT))->SetScrollPos(m_MemcMe11Param.dtl_hf_shft);
	SetDlgItemInt(IDC_EDIT_ME1_1_HF_FLT_SHIFT, m_MemcMe11Param.dtl_hf_shft);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_HF_FLT_CORING))->SetScrollPos(m_MemcMe11Param.dtl_hf_cor);
	SetDlgItemInt(IDC_EDIT_ME1_1_HF_FLT_CORING, m_MemcMe11Param.dtl_hf_cor);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_HF_LIMIT))->SetScrollPos(m_MemcMe11Param.dtl_hf_limt);
	SetDlgItemInt(IDC_EDIT_ME1_1_HF_LIMIT, m_MemcMe11Param.dtl_hf_limt);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_1_DR_FLT_SIZE))->SetCurSel(m_MemcMe11Param.dtl_dr_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_DR_FLT_SHIFT))->SetScrollPos(m_MemcMe11Param.dtl_dr_shft);
	SetDlgItemInt(IDC_EDIT_ME1_1_DR_FLT_SHIFT, m_MemcMe11Param.dtl_dr_shft);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_DR_FLT_CORING))->SetScrollPos(m_MemcMe11Param.dtl_dr_cor);
	SetDlgItemInt(IDC_EDIT_ME1_1_DR_FLT_CORING, m_MemcMe11Param.dtl_dr_cor);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_DR_LIMIT))->SetScrollPos(m_MemcMe11Param.dtl_dr_limt);
	SetDlgItemInt(IDC_EDIT_ME1_1_DR_LIMIT, m_MemcMe11Param.dtl_dr_limt);

	//RMV
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME1_GMV_CDD_SEL_RMV))->SetCheck(m_MemcMe11Param.me1_gmv_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME1_GMV_CDD_SEL_GMV))->SetCheck(m_MemcMe11Param.me1_gmv_sel == 1);

	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME2_GMV_CDD_SEL_RMV))->SetCheck(m_MemcMe11Param.me2_gmv_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME2_GMV_CDD_SEL_GMV))->SetCheck(m_MemcMe11Param.me2_gmv_sel == 1);

	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME1_GMVD_CDD_SEL_RMV))->SetCheck(m_MemcMe11Param.me1_gmvd_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME1_GMVD_CDD_SEL_GMV))->SetCheck(m_MemcMe11Param.me1_gmvd_sel == 1);

	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME2_GMVD_CDD_SEL_RMV))->SetCheck(m_MemcMe11Param.me2_gmvd_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_ME2_GMVD_CDD_SEL_GMV))->SetCheck(m_MemcMe11Param.me2_gmvd_sel == 1);	

	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_RMV_INIT_MODE_BLK_MV))->SetCheck(m_MemcMe11Param.me1_rmv_init_mode == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_RMV_INIT_MODE_RGMV))->SetCheck(m_MemcMe11Param.me1_rmv_init_mode == 1);	

	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_RMV_INIT_SEL_RMV))->SetCheck(m_MemcMe11Param.me1_rmv_init_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_RMV_INIT_SEL_GMV))->SetCheck(m_MemcMe11Param.me1_rmv_init_sel == 1);	

	SetDlgItemInt(IDC_EDIT_ME1_1_ME1_HACT, m_MemcMe11Param.me1_rmv_hact);
	SetDlgItemInt(IDC_EDIT_ME1_1_ME1_VACT, m_MemcMe11Param.me1_rmv_vact);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_SAD_THR))->SetScrollPos(m_MemcMe11Param.me1_rmv_sad_thd);
	SetDlgItemInt(IDC_EDIT_ME1_1_SAD_THR, m_MemcMe11Param.me1_rmv_sad_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_RMV_MVD_COR_THD))->SetScrollPos(m_MemcMe11Param.me1_rmv_mvd_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_MVD_COR_THD, m_MemcMe11Param.me1_rmv_mvd_cor_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_RMV_MVD_MERGE_THD))->SetScrollPos(m_MemcMe11Param.me1_rmv_mvd_merge_thd);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_MVD_MERGE_THD, m_MemcMe11Param.me1_rmv_mvd_merge_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_RMV_CNT_ALPHA))->SetScrollPos(m_MemcMe11Param.me1_rmv_cnt_alpha);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_CNT_ALPHA, m_MemcMe11Param.me1_rmv_cnt_alpha);

	//GMV
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_GMV_INIT_MODE_BLK_MV))->SetCheck(m_MemcMe11Param.me1_gmv_init_mode == 0);
	((CButton*)GetDlgItem(IDC_RADIO_ME1_1_GMV_INIT_MODE_RGMV))->SetCheck(m_MemcMe11Param.me1_gmv_init_mode == 1);	

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_GMV_MVD_COR_THD))->SetScrollPos(m_MemcMe11Param.me1_gmv_mvd_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME1_1_GMV_MVD_COR_THD, m_MemcMe11Param.me1_gmv_mvd_cor_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_GMV_MVD_MERGE_THD))->SetScrollPos(m_MemcMe11Param.me1_rmv_mvd_merge_thd);
	SetDlgItemInt(IDC_EDIT_ME1_1_GMV_MVD_MERGE_THD, m_MemcMe11Param.me1_gmv_mvd_merge_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_1_GMV_CNT_ALPHA))->SetScrollPos(m_MemcMe11Param.me1_gmv_cnt_alpha);
	SetDlgItemInt(IDC_EDIT_ME1_1_GMV_CNT_ALPHA, m_MemcMe11Param.me1_gmv_cnt_alpha);

}

void CMemcSubMe11Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN0:
		m_MemcMe11Param.ip_adpt_cor_gain0 = iPos;
		LIMIT_RANGE(m_MemcMe11Param.ip_adpt_cor_gain0, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN0:
		m_MemcMe11Param.pi_adpt_cor_gain0 = iPos;
		LIMIT_RANGE(m_MemcMe11Param.pi_adpt_cor_gain0, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN1:
		m_MemcMe11Param.ip_adpt_cor_gain1 = iPos;
		LIMIT_RANGE(m_MemcMe11Param.ip_adpt_cor_gain1, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN1:
		m_MemcMe11Param.pi_adpt_cor_gain1 = iPos;
		LIMIT_RANGE(m_MemcMe11Param.pi_adpt_cor_gain1, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_IP_ADPT_CORING_GAIN2:
		m_MemcMe11Param.ip_adpt_cor_gain2 = iPos;
		LIMIT_RANGE(m_MemcMe11Param.ip_adpt_cor_gain2, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_PI_ADPT_CORING_GAIN2:
		m_MemcMe11Param.pi_adpt_cor_gain2 = iPos;
		LIMIT_RANGE(m_MemcMe11Param.pi_adpt_cor_gain2, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_IP_ADPT_COR_LIMIT:
		m_MemcMe11Param.ip_adpt_cor_limt = iPos;
		LIMIT_RANGE(m_MemcMe11Param.ip_adpt_cor_limt, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_PI_ADPT_COR_LIMIT:
		m_MemcMe11Param.pi_adpt_cor_limt = iPos;
		LIMIT_RANGE(m_MemcMe11Param.pi_adpt_cor_limt, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_HF_FLT_SHIFT:
		m_MemcMe11Param.dtl_hf_shft = iPos;
		LIMIT_RANGE(m_MemcMe11Param.dtl_hf_shft, 0, 15);
		break;

	case IDC_SCROLLBAR_ME1_1_HF_FLT_CORING:
		m_MemcMe11Param.dtl_hf_cor = iPos;
		LIMIT_RANGE(m_MemcMe11Param.dtl_hf_cor, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_HF_LIMIT:
		m_MemcMe11Param.dtl_hf_limt = iPos;
		LIMIT_RANGE(m_MemcMe11Param.dtl_hf_limt, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_DR_FLT_SHIFT:
		m_MemcMe11Param.dtl_dr_shft = iPos;
		LIMIT_RANGE(m_MemcMe11Param.dtl_dr_shft, 0, 15);
		break;

	case IDC_SCROLLBAR_ME1_1_DR_FLT_CORING:
		m_MemcMe11Param.dtl_dr_cor = iPos;
		LIMIT_RANGE(m_MemcMe11Param.dtl_dr_cor, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_DR_LIMIT:
		m_MemcMe11Param.dtl_dr_limt = iPos;
		LIMIT_RANGE(m_MemcMe11Param.dtl_dr_limt, 0, 255);
		break;

	case IDC_SCROLLBAR_ME1_1_SAD_THR:
		m_MemcMe11Param.me1_rmv_sad_thd = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_rmv_sad_thd, 0, 8191);
		break;

	case IDC_SCROLLBAR_ME1_1_RMV_MVD_COR_THD:
		m_MemcMe11Param.me1_rmv_mvd_cor_thd = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_rmv_mvd_cor_thd, 0, 4095);
		break;

	case IDC_SCROLLBAR_ME1_1_RMV_MVD_MERGE_THD:
		m_MemcMe11Param.me1_rmv_mvd_merge_thd = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_rmv_mvd_merge_thd, 0, 4095);
		break;

	case IDC_SCROLLBAR_ME1_1_RMV_CNT_ALPHA:
		m_MemcMe11Param.me1_rmv_cnt_alpha = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_rmv_cnt_alpha, 0, 31);
		break;

	case IDC_SCROLLBAR_ME1_1_GMV_MVD_COR_THD:
		m_MemcMe11Param.me1_gmv_mvd_cor_thd = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_gmv_mvd_cor_thd, 0, 4095);
		break;

	case IDC_SCROLLBAR_ME1_1_GMV_MVD_MERGE_THD:
		m_MemcMe11Param.me1_gmv_mvd_merge_thd = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_gmv_mvd_merge_thd, 0, 4095);
		break;

	case IDC_SCROLLBAR_ME1_1_GMV_CNT_ALPHA:
		m_MemcMe11Param.me1_gmv_cnt_alpha = iPos;
		LIMIT_RANGE(m_MemcMe11Param.me1_gmv_cnt_alpha, 0, 31);
		break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CMemcSubMe11Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CMemcSubMe11Dlg::UpDataUI()
{
	SetDlgItem();
	m_dlgRmvUnconf.UpDataUI();
	m_dlgGmvUnconf.UpDataUI();
}

BOOL CMemcSubMe11Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case EN_CHANGE:	
		switch(nCtrlID)
		{
		case IDC_EDIT_ME1_1_ME1_HACT:
			m_MemcMe11Param.me1_rmv_hact = GetDlgItemInt(IDC_EDIT_ME1_1_ME1_HACT);
			LIMIT_RANGE(m_MemcMe11Param.me1_rmv_hact, 0, 511);
			break;	
		case IDC_EDIT_ME1_1_ME1_VACT:
			m_MemcMe11Param.me1_rmv_vact = GetDlgItemInt(IDC_EDIT_ME1_1_ME1_VACT);
			LIMIT_RANGE(m_MemcMe11Param.me1_rmv_vact, 0, 511);
			break;
		}
		break;
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_ME1_1_IP_ADPT_CORING_BASE_MODE)
		{
			m_MemcMe11Param.ip_adpt_cor_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_PI_ADPT_CORING_BASE_MODE)
		{
			m_MemcMe11Param.pi_adpt_cor_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_IP_DC_OBME)
		{
			int ipmode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel(); 
			m_MemcMe11Param.vbuf_ip_dc_obme_mode = ipmode & 0x00000003;
			m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel = ipmode >> 2;
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_PI_DC_OBME)
		{
			int pimode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel(); 
			m_MemcMe11Param.vbuf_pi_dc_obme_mode = pimode & 0x00000003;
			m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel = pimode >> 2;
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_IP_AC_OBME)
		{
			m_MemcMe11Param.vbuf_ip_ac_obme_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_PI_AC_OBME)
		{
			m_MemcMe11Param.vbuf_pi_ac_obme_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_HF_FLT_SIZE)
		{
			m_MemcMe11Param.dtl_hf_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_1_DR_FLT_SIZE)
		{
			m_MemcMe11Param.dtl_dr_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		break;
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_ME1_1_ME1_GMV_CDD_SEL_RMV || nCtrlID == IDC_RADIO_ME1_1_ME1_GMV_CDD_SEL_GMV )
		{
			m_MemcMe11Param.me1_gmv_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_ME1_1_ME2_GMV_CDD_SEL_RMV || nCtrlID == IDC_RADIO_ME1_1_ME2_GMV_CDD_SEL_GMV)
		{
			m_MemcMe11Param.me2_gmv_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if (nCtrlID == IDC_RADIO_ME1_1_ME1_GMVD_CDD_SEL_RMV || nCtrlID == IDC_RADIO_ME1_1_ME1_GMVD_CDD_SEL_GMV )
		{
			m_MemcMe11Param.me1_gmvd_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_ME1_1_ME2_GMVD_CDD_SEL_RMV || nCtrlID == IDC_RADIO_ME1_1_ME2_GMVD_CDD_SEL_GMV)
		{
			m_MemcMe11Param.me2_gmvd_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_ME1_1_RMV_INIT_MODE_BLK_MV || nCtrlID == IDC_RADIO_ME1_1_RMV_INIT_MODE_RGMV)
		{
			m_MemcMe11Param.me1_rmv_init_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_ME1_1_RMV_INIT_SEL_RMV || nCtrlID == IDC_RADIO_ME1_1_RMV_INIT_SEL_GMV)
		{
			m_MemcMe11Param.me1_rmv_init_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_ME1_1_GMV_INIT_MODE_BLK_MV || nCtrlID == IDC_RADIO_ME1_1_GMV_INIT_MODE_RGMV)
		{
			m_MemcMe11Param.me1_gmv_init_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CMemcSubMe11Dlg::OnRmvUnconf() 
{
	m_dlgRmvUnconf.ShowWindow(!m_dlgRmvUnconf.IsWindowVisible());
}

void CMemcSubMe11Dlg::OnGmvUnconf() 
{
	m_dlgGmvUnconf.ShowWindow(!m_dlgGmvUnconf.IsWindowVisible());
}

void CMemcSubMe11Dlg::OnDestroy() 
{
	CDialog::OnDestroy();
	m_dlgRmvUnconf.DestroyWindow();
	m_dlgGmvUnconf.DestroyWindow();
}