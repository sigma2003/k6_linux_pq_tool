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
// Memc.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMemcDlg *g_pMemc;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// Memc dialog

CMemcDlg::CMemcDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(MEMC)
	m_Memc_Sync = FALSE;
	//}}AFX_DATA_INIT
	g_pMemc = (CMemcDlg *)this;
	InitDocMemcXml();
}

CMemcDlg::~CMemcDlg()
{
	
}

void CMemcDlg::InitDocMemcXml()
{
	// Get INI file
	char g_szMemcXmlPath[MAX_PATH];
	GetExeFilePath(g_szMemcXmlPath, "", MAX_PATH);
	_tcscat(g_szMemcXmlPath,_T("\\template\\enhance\\Memc.xml"));

	if (!m_docMemc.load_file(g_szMemcXmlPath)) 
	{ //加载xml文件
		AfxMessageBox(_T("Load Memc Xml Fail"));
		return;
	}
}

void CMemcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(MEMC)
	DDX_Check(pDX, IDC_CHECK_MEMC_SYNC, m_Memc_Sync);
	DDX_Control(pDX, IDC_TAB_MEMC, m_MEMC_Tab);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMemcDlg, CDialog)
	//{{AFX_MSG_MAP(MEMC)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_MEMC, OnSelchangeTabMemc)
	ON_BN_CLICKED(IDC_BTN_MEMC_IMPORT, OnBtnMemcLoadParam)
	ON_BN_CLICKED(IDC_BTN_MEMC_EXPORT, OnBtnMemcSaveParam)
	ON_BN_CLICKED(IDC_BTN_MEMC_SET_PHASE_TABLE, OnSetPhaseTable)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CMemcDlg::OnMEMCSetValue)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CMemcDlg::OnMEMCGetValue)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// MEMC message handlers


BOOL CMemcDlg::OnInitDialog() 
{	
	CDialog::OnInitDialog();
	m_dlgPhaseTable.Create(IDD_DIALOG_MEMC_PHASE_TABLE, this);
	((CButton*)GetDlgItem(IDC_CHECK_MEMC_SYNC))->SetCheck(m_Memc_Sync);
	CreateSubWindow();
	ChangeTabSel(0);
	memset(&m_drvRegInfo,0,sizeof(MEMC_DRV_REG_INFO));
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMemcDlg::OnSelchangeTabMemc(NMHDR* pNMHDR, LRESULT* pResult) 
{
	ChangeTabSel(m_MEMC_Tab.GetCurSel());
	//TODO::::::!!!!!!!!!!!!!!!!!!SetDlgItem();

	*pResult = 0;
}

void CMemcDlg::ChangeTabSel(int nIndex) 
{
	BOOL bSub1 = FALSE, bSub2 = FALSE, bSub3 = FALSE,  bSub4 = FALSE, bSub5 = FALSE, bSub6 = FALSE, bSub7 = FALSE, bSub8 = FALSE;

	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_MEMC_Tab.GetCurSel();
	else
		m_MEMC_Tab.SetCurSel(nIndex);

	m_MEMC_TabSel = nIndex;

	switch(nIndex)
	{
	case 0:
		bSub1 = TRUE;
		break;
	case 1:
		bSub2 = TRUE;
		break;
	case 2:
		bSub3 = TRUE;
		break;
	case 3:
		bSub4 = TRUE;
		break;
	case 4:
		bSub5 = TRUE;
		break;
	case 5:
		bSub6 = TRUE;
		break;
	case 6:
		bSub7 = TRUE;
		break;
	case 7:
		bSub8 = TRUE;
		break;
	default:
		break;
	}

	m_dlgMe10.EnableWindow(bSub1);
	m_dlgMe10.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);

	m_dlgMe11.EnableWindow(bSub2);
	m_dlgMe11.ShowWindow(bSub2 ? SW_SHOW : SW_HIDE);

	m_dlgMe2.EnableWindow(bSub3);
	m_dlgMe2.ShowWindow(bSub3 ? SW_SHOW : SW_HIDE);

	m_dlgMe1CddSel.EnableWindow(bSub4);
	m_dlgMe1CddSel.ShowWindow(bSub4 ? SW_SHOW : SW_HIDE);

	m_dlgMe2CddSel.EnableWindow(bSub5);
	m_dlgMe2CddSel.ShowWindow(bSub5 ? SW_SHOW : SW_HIDE);

	m_dlgMc.EnableWindow(bSub6);
	m_dlgMc.ShowWindow(bSub6 ? SW_SHOW : SW_HIDE);

	m_dlgCpr.EnableWindow(bSub7);
	m_dlgCpr.ShowWindow(bSub7 ? SW_SHOW : SW_HIDE);

	m_dlgRegisterSet.EnableWindow(bSub8);
	m_dlgRegisterSet.ShowWindow(bSub8 ? SW_SHOW : SW_HIDE);
	
}

void CMemcDlg::CreateSubWindow()
{
	TCHAR szSubName[7][20] = {"ME1_0",  "ME1_1", "ME2", "ME1_CDD_SEL", "ME2_CDD_SEL", "MC", "CPR"};
	CRect rect;
	int i = 0, num = 7;
	for (i=0; i<num; i++)
	{
		m_MEMC_Tab.InsertItem(i, szSubName[i]);
	}
	m_MEMC_Tab.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_MEMC_Tab.AdjustRect(FALSE, &rect);

	m_dlgMe10.Create(IDD_DIALOG_MEMC_ME1_0, this);
	m_dlgMe10.MoveWindow(&rect, FALSE);	

	m_dlgMe11.Create(IDD_DIALOG_MEMC_ME1_1, this);
	m_dlgMe11.MoveWindow(&rect, FALSE);	

	m_dlgMe2.Create(IDD_DIALOG_MEMC_ME2, this);
	m_dlgMe2.MoveWindow(&rect, FALSE);	

	m_dlgMe1CddSel.Create(IDD_DIALOG_MEMC_ME1_CDD_SEL, this);
	m_dlgMe1CddSel.MoveWindow(&rect, FALSE);

	m_dlgMe2CddSel.Create(IDD_DIALOG_MEMC_ME2_CDD_SEL, this);
	m_dlgMe2CddSel.MoveWindow(&rect, FALSE);

	m_dlgMc.Create(IDD_DIALOG_MEMC_MC, this);
	m_dlgMc.MoveWindow(&rect, FALSE);

	m_dlgCpr.Create(IDD_DIALOG_MEMC_CPR, this);
	m_dlgCpr.MoveWindow(&rect, FALSE);

	m_dlgRegisterSet.Create(IDD_DIALOG_MEMC_REGISTER_SET, this);
	m_dlgRegisterSet.MoveWindow(&rect, FALSE);
}

void CMemcDlg::UpdataUI() 
{
	m_dlgMe10.UpDataUI();
	m_dlgMe11.UpDataUI();
	m_dlgMe2.UpDataUI();
	m_dlgMc.UpDataUI();
	m_dlgMe1CddSel.UpDataUI();
	m_dlgMe2CddSel.UpDataUI();
	m_dlgCpr.UpDataUI();
	m_dlgPhaseTable.UpDataUI();
}

BOOL CMemcDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	return CDialog::OnNotify(wParam, lParam, pResult);
}

BOOL CMemcDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		break;	
		
	case BN_CLICKED:
		
		break;
		
	}
	return CDialog::OnCommand(wParam, lParam);
}
void CMemcDlg::GetRegInfo(xml_node paramnode, INT32 index)
{
	//m_drvRegInfo.reg_addr[index] = paramnode.attribute("Addr").as_int();
	//m_drvRegInfo.reg_bit_start[index] = paramnode.attribute("BitStart").as_int();
	//m_drvRegInfo.reg_bit_end[index] = paramnode.attribute("BitEnd").as_int();
	m_drvRegInfo.reg_value[index] = paramnode.attribute("DecValue").as_int();
}
void CMemcDlg::SetRegInfo()
{
	//Me10
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_invalid_sel] = m_dlgMe10.m_MemcMe10Param.ip_mm_invalid_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_invalid_sel] = m_dlgMe10.m_MemcMe10Param.pi_mm_invalid_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_norm_mode] = m_dlgMe10.m_MemcMe10Param.ip_dc_norm_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_norm_mode] = m_dlgMe10.m_MemcMe10Param.pi_dc_norm_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_cor_thd] = m_dlgMe10.m_MemcMe10Param.ip_dc_pix_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_cor_thd] = m_dlgMe10.m_MemcMe10Param.pi_dc_pix_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_ad_data] = m_dlgMe10.m_MemcMe10Param.ip_dc_pix_ad_data;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_ad_data] = m_dlgMe10.m_MemcMe10Param.pi_dc_pix_ad_data;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_sad_limt] = m_dlgMe10.m_MemcMe10Param.ip_dc_pix_sad_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_sad_limt] = m_dlgMe10.m_MemcMe10Param.pi_dc_pix_sad_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_sel] = m_dlgMe10.m_MemcMe10Param.ip_ac_flt_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_sel] = m_dlgMe10.m_MemcMe10Param.pi_ac_flt_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_mode] = m_dlgMe10.m_MemcMe10Param.ip_ac_flt_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_mode] = m_dlgMe10.m_MemcMe10Param.pi_ac_flt_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_shft] = m_dlgMe10.m_MemcMe10Param.ip_ac_flt_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_shft] = m_dlgMe10.m_MemcMe10Param.pi_ac_flt_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_norm_mode] = m_dlgMe10.m_MemcMe10Param.ip_ac_norm_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_norm_mode] = m_dlgMe10.m_MemcMe10Param.pi_ac_norm_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_cor_thd] = m_dlgMe10.m_MemcMe10Param.ip_ac_pix_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_cor_thd] = m_dlgMe10.m_MemcMe10Param.pi_ac_pix_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_ad_data] = m_dlgMe10.m_MemcMe10Param.ip_ac_pix_ad_data;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_ad_data] = m_dlgMe10.m_MemcMe10Param.pi_ac_pix_ad_data;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_sad_limt] = m_dlgMe10.m_MemcMe10Param.ip_ac_pix_sad_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_sad_limt] = m_dlgMe10.m_MemcMe10Param.pi_ac_pix_sad_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_psad_alp_mode] = m_dlgMe10.m_MemcMe10Param.ip_psad_alp_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_psad_alp_mode] = m_dlgMe10.m_MemcMe10Param.pi_psad_alp_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_en] = m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_en] = m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_thd] = m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_thd] = m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_mm_psad_norm_shft] = m_dlgMe10.m_MemcMe10Param.mm_psad_norm_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_alp_mode] = m_dlgMe10.m_MemcMe10Param.ip_mvd_alp_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_alp_mode] = m_dlgMe10.m_MemcMe10Param.pi_mvd_alp_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_dgain_mode] = m_dlgMe10.m_MemcMe10Param.ip_mvd_dgain_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_dgain_mode] = m_dlgMe10.m_MemcMe10Param.pi_mvd_dgain_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_pgain_mode] = m_dlgMe10.m_MemcMe10Param.ip_mvd_pgain_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_pgain_mode] = m_dlgMe10.m_MemcMe10Param.pi_mvd_pgain_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_cost_limt] = m_dlgMe10.m_MemcMe10Param.ip_mvd_cost_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_cost_limt] = m_dlgMe10.m_MemcMe10Param.pi_mvd_cost_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_en] = m_dlgMe10.m_MemcMe10Param.ip_mm_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_en] = m_dlgMe10.m_MemcMe10Param.pi_mm_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_mvd_thd] = m_dlgMe10.m_MemcMe10Param.ip_mm_mvd_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_mvd_thd] = m_dlgMe10.m_MemcMe10Param.pi_mm_mvd_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_pfv_en] = m_dlgMe10.m_MemcMe10Param.post_pfv_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_en] = m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_ppi] = m_dlgMe10.m_MemcMe10Param.ip_cddpnt_ppi;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_pnt_min] = m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_pnt_min;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ppi] = m_dlgMe10.m_MemcMe10Param.post_flagpnt_ppi;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_sad_shft] = m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_sad_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ip] = m_dlgMe10.m_MemcMe10Param.post_flagpnt_ip;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_mvd_thd] = m_dlgMe10.m_MemcMe10Param.post_mvd_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_gmvd_cost_limt] = m_dlgMe10.m_MemcMe10Param.ip_gmvd_cost_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_gmvd_cost_limt] = m_dlgMe10.m_MemcMe10Param.pi_gmvd_cost_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_en] = m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_en] = m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_gmv_en] = m_dlgMe10.m_MemcMe10Param.ip_adptpnt_gmv_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_gmv_en] = m_dlgMe10.m_MemcMe10Param.pi_adptpnt_gmv_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_en] = m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_en] = m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_en;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_mode] = m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_mode] = m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_gain] = m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_gain;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_gain] = m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_gain;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_x1] = m_dlgMe10.m_MemcMe10Param.psad_alp_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_x2] = m_dlgMe10.m_MemcMe10Param.psad_alp_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_x3] = m_dlgMe10.m_MemcMe10Param.psad_alp_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_y1] = m_dlgMe10.m_MemcMe10Param.psad_alp_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_y2] = m_dlgMe10.m_MemcMe10Param.psad_alp_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_y3] = m_dlgMe10.m_MemcMe10Param.psad_alp_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope1] = m_dlgMe10.m_MemcMe10Param.psad_alp_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope2] = m_dlgMe10.m_MemcMe10Param.psad_alp_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x1] = m_dlgMe10.m_MemcMe10Param.psad_norm_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x2] = m_dlgMe10.m_MemcMe10Param.psad_norm_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x3] = m_dlgMe10.m_MemcMe10Param.psad_norm_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x4] = m_dlgMe10.m_MemcMe10Param.psad_norm_x4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y1] = m_dlgMe10.m_MemcMe10Param.psad_norm_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y2] = m_dlgMe10.m_MemcMe10Param.psad_norm_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y3] = m_dlgMe10.m_MemcMe10Param.psad_norm_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y4] = m_dlgMe10.m_MemcMe10Param.psad_norm_y4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope1] = m_dlgMe10.m_MemcMe10Param.psad_norm_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope2] = m_dlgMe10.m_MemcMe10Param.psad_norm_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope3] = m_dlgMe10.m_MemcMe10Param.psad_norm_slope3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x1] = m_dlgMe10.m_MemcMe10Param.mvd_alp_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x2] = m_dlgMe10.m_MemcMe10Param.mvd_alp_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x3] = m_dlgMe10.m_MemcMe10Param.mvd_alp_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x4] = m_dlgMe10.m_MemcMe10Param.mvd_alp_x4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x5] = m_dlgMe10.m_MemcMe10Param.mvd_alp_x5;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y1] = m_dlgMe10.m_MemcMe10Param.mvd_alp_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y2] = m_dlgMe10.m_MemcMe10Param.mvd_alp_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y3] = m_dlgMe10.m_MemcMe10Param.mvd_alp_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y4] = m_dlgMe10.m_MemcMe10Param.mvd_alp_y4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y5] = m_dlgMe10.m_MemcMe10Param.mvd_alp_y5;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope1] = m_dlgMe10.m_MemcMe10Param.mvd_alp_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope2] = m_dlgMe10.m_MemcMe10Param.mvd_alp_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope3] = m_dlgMe10.m_MemcMe10Param.mvd_alp_slope3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope4] = m_dlgMe10.m_MemcMe10Param.mvd_alp_slope4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x1] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x2] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x3] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y1] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y2] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y3] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope1] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope2] = m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x1] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x2] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x3] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x4] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_x4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x5] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_x5;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y1] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y2] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y3] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y4] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_y4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y5] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_y5;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope1] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope2] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope3] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope4] = m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x1] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x2] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x3] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y1] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y2] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y3] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope1] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope2] = m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_slope] = m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_slope;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_base] = m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_base;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_slope] = m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_slope;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_base] = m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_base;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x1] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x2] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x3] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y1] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y2] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y3] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope1] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope2] = m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x1] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x2] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x3] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y1] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y2] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y3] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope1] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope2] = m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x1] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x2] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x3] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x4] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y1] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y2] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y3] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y4] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y4;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope1] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope2] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope3] = m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_slope1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_slope1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x1] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x2] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x3] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y1] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y2] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y3] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope1] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope2] = m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x3] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y3] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope1] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope2] = m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope2;
	//Me11
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_mode] = m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_mode] = m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain0] = m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain0;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain0] = m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain0;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain1] = m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain1] = m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain2] = m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain2] = m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_limt] = m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_limt] = m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_limt;
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode] = m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode;
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode] = m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode;
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode_sel] = m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel;
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode_sel] = m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel;
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_ac_obme_mode] = m_dlgMe11.m_MemcMe11Param.vbuf_ip_ac_obme_mode;
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_ac_obme_mode] = m_dlgMe11.m_MemcMe11Param.vbuf_pi_ac_obme_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_mode] = m_dlgMe11.m_MemcMe11Param.dtl_hf_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_shft] = m_dlgMe11.m_MemcMe11Param.dtl_hf_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_cor] = m_dlgMe11.m_MemcMe11Param.dtl_hf_cor;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_limt] = m_dlgMe11.m_MemcMe11Param.dtl_hf_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_mode] = m_dlgMe11.m_MemcMe11Param.dtl_dr_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_shft] = m_dlgMe11.m_MemcMe11Param.dtl_dr_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_cor] = m_dlgMe11.m_MemcMe11Param.dtl_dr_cor;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_limt] = m_dlgMe11.m_MemcMe11Param.dtl_dr_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_sel] = m_dlgMe11.m_MemcMe11Param.me1_gmv_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me2_gmv_sel] = m_dlgMe11.m_MemcMe11Param.me2_gmv_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmvd_sel] = m_dlgMe11.m_MemcMe11Param.me1_gmvd_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me2_gmvd_sel] = m_dlgMe11.m_MemcMe11Param.me2_gmvd_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_hact] = m_dlgMe11.m_MemcMe11Param.me1_rmv_hact;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_vact] = m_dlgMe11.m_MemcMe11Param.me1_rmv_vact;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_init_mode] = m_dlgMe11.m_MemcMe11Param.me1_rmv_init_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_init_sel] = m_dlgMe11.m_MemcMe11Param.me1_rmv_init_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_sad_thd] = m_dlgMe11.m_MemcMe11Param.me1_rmv_sad_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_cor_thd] = m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_merge_thd] = m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_merge_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_cnt_alpha] = m_dlgMe11.m_MemcMe11Param.me1_rmv_cnt_alpha;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x1] = m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x2] = m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y1] = m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y2] = m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_slp] = m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_slope;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_init_mode] = m_dlgMe11.m_MemcMe11Param.me1_gmv_init_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_cor_thd] = m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_merge_thd] = m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_merge_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_cnt_alpha] = m_dlgMe11.m_MemcMe11Param.me1_gmv_cnt_alpha;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x1] = m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x2] = m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y1] = m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y2] = m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_slp] = m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_slope;
	//Me2
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_mode] = m_dlgMe2.m_MemcMe2Param.dtl_hf_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_shft] = m_dlgMe2.m_MemcMe2Param.dtl_hf_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_cor] = m_dlgMe2.m_MemcMe2Param.dtl_hf_cor;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_limt] = m_dlgMe2.m_MemcMe2Param.dtl_hf_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_mode] = m_dlgMe2.m_MemcMe2Param.dtl_dr_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_shft] = m_dlgMe2.m_MemcMe2Param.dtl_dr_shft;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_cor] = m_dlgMe2.m_MemcMe2Param.dtl_dr_cor;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_limt] = m_dlgMe2.m_MemcMe2Param.dtl_dr_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_cost_limt] = m_dlgMe2.m_MemcMe2Param.ph_mvd_cost_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_gmvd_cost_limt] = m_dlgMe2.m_MemcMe2Param.ph_gmvd_cost_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_alp_mode] = m_dlgMe2.m_MemcMe2Param.ph_mvd_alp_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_dgain_mode] = m_dlgMe2.m_MemcMe2Param.ph_mvd_dgain_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_norm_mode] = m_dlgMe2.m_MemcMe2Param.ph_norm_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_calc_mon_mode] = m_dlgMe2.m_MemcMe2Param.calc_mon_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_rmv_hact] = m_dlgMe2.m_MemcMe2Param.rmv_hact;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_rmv_vact] = m_dlgMe2.m_MemcMe2Param.rmv_vact;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_ph_bv2_ofst_sel] = m_dlgMe2.m_MemcMe2Param.ph_bv2_ofst_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dbg_cdd_option] = m_dlgMe2.m_MemcMe2Param.dbg_cdd_option;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dbg_offset_option] = m_dlgMe2.m_MemcMe2Param.dbg_offset_option;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_ad_data] = m_dlgMe2.m_MemcMe2Param.ph_dc_pix_ad_data;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x1] = m_dlgMe2.m_MemcMe2Param.mvd_alp_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x2] = m_dlgMe2.m_MemcMe2Param.mvd_alp_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x3] = m_dlgMe2.m_MemcMe2Param.mvd_alp_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x4] = m_dlgMe2.m_MemcMe2Param.mvd_alp_x4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x5] = m_dlgMe2.m_MemcMe2Param.mvd_alp_x5;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y1] = m_dlgMe2.m_MemcMe2Param.mvd_alp_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y2] = m_dlgMe2.m_MemcMe2Param.mvd_alp_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y3] = m_dlgMe2.m_MemcMe2Param.mvd_alp_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y4] = m_dlgMe2.m_MemcMe2Param.mvd_alp_y4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y5] = m_dlgMe2.m_MemcMe2Param.mvd_alp_y5;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope1] = m_dlgMe2.m_MemcMe2Param.mvd_alp_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope2] = m_dlgMe2.m_MemcMe2Param.mvd_alp_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope3] = m_dlgMe2.m_MemcMe2Param.mvd_alp_slope3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope4] = m_dlgMe2.m_MemcMe2Param.mvd_alp_slope4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x1] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x2] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x3] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y1] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y2] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y3] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope1] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope2] = m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x1] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x2] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x3] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x4] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_x4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x5] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_x5;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y1] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y2] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y3] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y4] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_y4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y5] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_y5;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope1] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope2] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope3] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope4] = m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x1] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x2] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x3] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y1] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y2] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y3] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope1] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope2] = m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x1] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x2] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x3] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y1] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y2] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y3] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope1] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope2] = m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x1] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x2] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x3] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y1] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y2] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y3] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope1] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope2] = m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x1] = m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x2] = m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x3] = m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y1] = m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y2] = m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y3] = m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope1] = m_dlgMe2.m_MemcMe2Param.pfvgain_slope1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope2] = m_dlgMe2.m_MemcMe2Param.pfvgain_slope2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_bv_sel] = m_dlgMe2.m_MemcMe2Param.bv_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel] = m_dlgMe2.m_MemcMe2Param.ph_invalid_sel;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_mode] = m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_mode;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain0] = m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain0;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain1] = m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain2] = m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain3] = m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_limt] = m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_cor_thd] = m_dlgMe2.m_MemcMe2Param.ph_dc_pix_cor_thd;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_sad_limt] = m_dlgMe2.m_MemcMe2Param.ph_dc_pix_sad_limt;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_phme_pfvdiff_limit] = m_dlgMe2.m_MemcMe2Param.phme_pfvdiff_limit;
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ofst_pfvdiff_gain] = m_dlgMe2.m_MemcMe2Param.ofst_pfvdiff_gain;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain0] = m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain0;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain1] = m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain1;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain2] = m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain2;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain3] = m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain3;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain4] = m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain4;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pi_obme_mode] = m_dlgMe2.m_MemcMe2Param.vbuf_pi_obme_mode;
	//Me1 Cdd Sel
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand1_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand2_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand3_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand4_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[4];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand5_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[5];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand6_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[6];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand7_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[7];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand8_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[8];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand9_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[9];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand1_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand2_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand3_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand4_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[4];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand5_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[5];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand6_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[6];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand7_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[7];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand8_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[8];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand9_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[9];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand1_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand2_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand3_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand4_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[4];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand5_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[5];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand6_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[6];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand7_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[7];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand8_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[8];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand9_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[9];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st0] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[0];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st1] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[1];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st2] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[2];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st3] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[3];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st4] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[4];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st5] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[5];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st6] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[6];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st7] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[7];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st8] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[8];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st9] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[9];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand1_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand2_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand3_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand4_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[4];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand5_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[5];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand6_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[6];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand7_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[7];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand8_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[8];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand9_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[9];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand1_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand2_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand3_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand4_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[4];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand5_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[5];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand6_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[6];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand7_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[7];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand8_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[8];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand9_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[9];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand1_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand2_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand3_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand4_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[4];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand5_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[5];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand6_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[6];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand7_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[7];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand8_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[8];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand9_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[9];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st0] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[0];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st1] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[1];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st2] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[2];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st3] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[3];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st4] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[4];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st5] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[5];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st6] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[6];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st7] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[7];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st8] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[8];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st9] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[9];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update1_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update2_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update3_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update1_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update2_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update3_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update1_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update2_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update3_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[3];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd0] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[0];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd1] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[1];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd2] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[2];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd3] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask0_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask1_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask2_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask3_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask0_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask1_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask2_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask3_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update1_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update2_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update3_en] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update1_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update2_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update3_offsetx] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update1_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update2_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update3_offsety] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[3];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd0] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[0];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd1] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[1];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd2] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[2];
	m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd3] = m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask0_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask1_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask2_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask3_x] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask0_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask1_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask2_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2];
	m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask3_y] = m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3];
	//Me2 Cdd Sel
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_0_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[0];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_1_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[1];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_2_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[2];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_3_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[3];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_4_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[4];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_5_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[5];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_6_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[6];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_7_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[7];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_8_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[8];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_9_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[9];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_10_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[10];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_11_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[11];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_12_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[12];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_13_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[13];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_14_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[14];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_15_x_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[15];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_0_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[0];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_1_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[1];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_2_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[2];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_3_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[3];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_4_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[4];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_5_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[5];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_6_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[6];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_7_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[7];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_8_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[8];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_9_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[9];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_10_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[10];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_11_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[11];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_12_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[12];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_13_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[13];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_14_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[14];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_15_y_offset] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[15];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_0] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[0];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_1] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[1];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_2] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[2];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_3] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[3];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_4] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[4];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_5] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[5];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_6] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[6];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_7] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[7];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_8] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[8];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_9] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[9];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_10] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[10];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_11] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[11];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_12] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[12];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_13] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[13];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_14] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[14];
	m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_15] = m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[15];
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ph_candi_nums] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ph_candi_nums;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pfv_candi_nums] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_pfv_candi_nums;
	m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ppfv_candi_nums] = m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ppfv_candi_nums;
	//MC
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_x0] = m_dlgMc.m_MemcMcParam.cursor_x0;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_y0] = m_dlgMc.m_MemcMcParam.cursor_y0;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_y0] = m_dlgMc.m_MemcMcParam.cursor_color_y0;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_u0] = m_dlgMc.m_MemcMcParam.cursor_color_u0;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_v0] = m_dlgMc.m_MemcMcParam.cursor_color_v0;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_x1] = m_dlgMc.m_MemcMcParam.cursor_x1;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_y1] = m_dlgMc.m_MemcMcParam.cursor_y1;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_y1] = m_dlgMc.m_MemcMcParam.cursor_color_y1;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_u1] = m_dlgMc.m_MemcMcParam.cursor_color_u1;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_v1] = m_dlgMc.m_MemcMcParam.cursor_color_v1;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_en] = m_dlgMc.m_MemcMcParam.cursor_en;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_show] = m_dlgMc.m_MemcMcParam.cursor_show;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_sel] = m_dlgMc.m_MemcMcParam.show_sel;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_mv_mode] = m_dlgMc.m_MemcMcParam.show_mv_mode;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_occl_mode] = m_dlgMc.m_MemcMcParam.show_occl_mode;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_intp_mode] = m_dlgMc.m_MemcMcParam.show_intp_mode;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_pt_mode] = m_dlgMc.m_MemcMcParam.show_pt_mode;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_lbmc] = m_dlgMc.m_MemcMcParam.show_lbmc;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_scene_chg] = m_dlgMc.m_MemcMcParam.show_scene_chg;
	m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_gain] = m_dlgMc.m_MemcMcParam.show_gain;
	//CPR
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_anchor_en] = m_dlgCpr.m_MemcCprParam.anchor_en;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_k_init] = m_dlgCpr.m_MemcCprParam.k_ini;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_bp_penalty] = m_dlgCpr.m_MemcCprParam.bp_penalty;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_pred_mode] = m_dlgCpr.m_MemcCprParam.lf_pred_mode;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_pmap_shift] = m_dlgCpr.m_MemcCprParam.lf_pmap_shift;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lastline_en] = m_dlgCpr.m_MemcCprParam.lf_lastline_en;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_dict_en] = m_dlgCpr.m_MemcCprParam.lf_dict_en;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_00] = m_dlgCpr.m_MemcCprParam.lf_var_thr0;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_11] = m_dlgCpr.m_MemcCprParam.lf_var_thr1;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits0] = m_dlgCpr.m_MemcCprParam.lf_credit[0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits1] = m_dlgCpr.m_MemcCprParam.lf_credit[1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits2] = m_dlgCpr.m_MemcCprParam.lf_credit[2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits3] = m_dlgCpr.m_MemcCprParam.lf_credit[3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits4] = m_dlgCpr.m_MemcCprParam.lf_credit[4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits5] = m_dlgCpr.m_MemcCprParam.lf_credit[5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits6] = m_dlgCpr.m_MemcCprParam.lf_credit[6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits7] = m_dlgCpr.m_MemcCprParam.lf_credit[7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp0] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp1] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp2] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp3] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp4] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp5] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp6] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp7] = m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var0] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var2] = m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][7];

	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_pmap_shift] = m_dlgCpr.m_MemcCprParam.hf_pmap_shift;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_dict_en] = m_dlgCpr.m_MemcCprParam.hf_dict_en;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_00] = m_dlgCpr.m_MemcCprParam.hf_var_thr0;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_11] = m_dlgCpr.m_MemcCprParam.hf_var_thr1;
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits0] = m_dlgCpr.m_MemcCprParam.hf_credit[0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits1] = m_dlgCpr.m_MemcCprParam.hf_credit[1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits2] = m_dlgCpr.m_MemcCprParam.hf_credit[2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits3] = m_dlgCpr.m_MemcCprParam.hf_credit[3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits4] = m_dlgCpr.m_MemcCprParam.hf_credit[4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits5] = m_dlgCpr.m_MemcCprParam.hf_credit[5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits6] = m_dlgCpr.m_MemcCprParam.hf_credit[6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits7] = m_dlgCpr.m_MemcCprParam.hf_credit[7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp0] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp1] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp2] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp3] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp4] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp5] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp6] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp7] = m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var0] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][7];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][0];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][1];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][2];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][3];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][4];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][5];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][6];
	m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var2] = m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][7];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef00_h] = m_dlgCpr.m_MemcCprParam.csc_coef[0][0];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef01_h] = m_dlgCpr.m_MemcCprParam.csc_coef[0][1];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef02_h] = m_dlgCpr.m_MemcCprParam.csc_coef[0][2];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const0_h] = m_dlgCpr.m_MemcCprParam.csc_coef[0][3];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef10_h] = m_dlgCpr.m_MemcCprParam.csc_coef[1][0];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef11_h] = m_dlgCpr.m_MemcCprParam.csc_coef[1][1];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef12_h] = m_dlgCpr.m_MemcCprParam.csc_coef[1][2];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const1_h] = m_dlgCpr.m_MemcCprParam.csc_coef[1][3];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef20_h] = m_dlgCpr.m_MemcCprParam.csc_coef[2][0];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef21_h] = m_dlgCpr.m_MemcCprParam.csc_coef[2][1];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef22_h] = m_dlgCpr.m_MemcCprParam.csc_coef[2][2];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const2_h] = m_dlgCpr.m_MemcCprParam.csc_coef[2][3];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef00_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[0][0];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef01_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[0][1];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef02_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[0][2];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const0_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[0][3];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef10_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[1][0];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef11_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[1][1];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef12_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[1][2];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const1_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[1][3];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef20_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[2][0];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef21_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[2][1];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef22_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[2][2];
	m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const2_l] = m_dlgCpr.m_MemcCprParam.icsc_coef[2][3];

}

void CMemcDlg::GetParamInfoByReg()
{
	//Me10
	m_dlgMe10.m_MemcMe10Param.ip_mm_invalid_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_invalid_sel];
	m_dlgMe10.m_MemcMe10Param.pi_mm_invalid_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_invalid_sel];
	m_dlgMe10.m_MemcMe10Param.ip_dc_norm_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_norm_mode];
	m_dlgMe10.m_MemcMe10Param.pi_dc_norm_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_norm_mode];
	m_dlgMe10.m_MemcMe10Param.ip_dc_pix_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_cor_thd];
	m_dlgMe10.m_MemcMe10Param.pi_dc_pix_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_cor_thd];
	m_dlgMe10.m_MemcMe10Param.ip_dc_pix_ad_data = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_ad_data];
	m_dlgMe10.m_MemcMe10Param.pi_dc_pix_ad_data = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_ad_data];
	m_dlgMe10.m_MemcMe10Param.ip_dc_pix_sad_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_sad_limt];
	m_dlgMe10.m_MemcMe10Param.pi_dc_pix_sad_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_sad_limt];
	m_dlgMe10.m_MemcMe10Param.ip_ac_flt_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_sel];
	m_dlgMe10.m_MemcMe10Param.pi_ac_flt_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_sel];
	m_dlgMe10.m_MemcMe10Param.ip_ac_flt_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_mode];
	m_dlgMe10.m_MemcMe10Param.pi_ac_flt_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_mode];
	m_dlgMe10.m_MemcMe10Param.ip_ac_flt_shft = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_shft];
	m_dlgMe10.m_MemcMe10Param.pi_ac_flt_shft = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_shft];
	m_dlgMe10.m_MemcMe10Param.ip_ac_norm_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_norm_mode];
	m_dlgMe10.m_MemcMe10Param.pi_ac_norm_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_norm_mode];
	m_dlgMe10.m_MemcMe10Param.ip_ac_pix_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_cor_thd];
	m_dlgMe10.m_MemcMe10Param.pi_ac_pix_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_cor_thd];
	m_dlgMe10.m_MemcMe10Param.ip_ac_pix_ad_data = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_ad_data];
	m_dlgMe10.m_MemcMe10Param.pi_ac_pix_ad_data = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_ad_data];
	m_dlgMe10.m_MemcMe10Param.ip_ac_pix_sad_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_sad_limt];
	m_dlgMe10.m_MemcMe10Param.pi_ac_pix_sad_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_sad_limt];
	m_dlgMe10.m_MemcMe10Param.ip_psad_alp_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_psad_alp_mode];
	m_dlgMe10.m_MemcMe10Param.pi_psad_alp_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_psad_alp_mode];
	m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_en];
	m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_en];
	m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_thd];
	m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_thd];
	m_dlgMe10.m_MemcMe10Param.mm_psad_norm_shft = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_mm_psad_norm_shft];
	m_dlgMe10.m_MemcMe10Param.ip_mvd_alp_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_alp_mode];
	m_dlgMe10.m_MemcMe10Param.pi_mvd_alp_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_alp_mode];
	m_dlgMe10.m_MemcMe10Param.ip_mvd_dgain_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_dgain_mode];
	m_dlgMe10.m_MemcMe10Param.pi_mvd_dgain_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_dgain_mode];
	m_dlgMe10.m_MemcMe10Param.ip_mvd_pgain_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_pgain_mode];
	m_dlgMe10.m_MemcMe10Param.pi_mvd_pgain_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_pgain_mode];
	m_dlgMe10.m_MemcMe10Param.ip_mvd_cost_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mvd_cost_limt];
	m_dlgMe10.m_MemcMe10Param.pi_mvd_cost_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mvd_cost_limt];
	m_dlgMe10.m_MemcMe10Param.ip_mm_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_en];
	m_dlgMe10.m_MemcMe10Param.pi_mm_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_en];
	m_dlgMe10.m_MemcMe10Param.ip_mm_mvd_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_mvd_thd];
	m_dlgMe10.m_MemcMe10Param.pi_mm_mvd_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_mvd_thd];
	m_dlgMe10.m_MemcMe10Param.post_pfv_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_pfv_en];
	m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_en];
	m_dlgMe10.m_MemcMe10Param.ip_cddpnt_ppi = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_ppi];
	m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_pnt_min = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_pnt_min];
	m_dlgMe10.m_MemcMe10Param.post_flagpnt_ppi = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ppi];
	m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_sad_shft = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_sad_shft];
	m_dlgMe10.m_MemcMe10Param.post_flagpnt_ip = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ip];
	m_dlgMe10.m_MemcMe10Param.post_mvd_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_post_mvd_thd];
	m_dlgMe10.m_MemcMe10Param.ip_gmvd_cost_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_gmvd_cost_limt];
	m_dlgMe10.m_MemcMe10Param.pi_gmvd_cost_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_gmvd_cost_limt];
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_en];
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_en];
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_gmv_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_gmv_en];
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_gmv_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_gmv_en];
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_en];
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_en = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_en];
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_mode];
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_mode];
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_gain = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_gain];
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_gain = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_gain];
	m_dlgMe10.m_MemcMe10Param.psad_alp_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_x1];
	m_dlgMe10.m_MemcMe10Param.psad_alp_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_x2];
	m_dlgMe10.m_MemcMe10Param.psad_alp_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_x3];
	m_dlgMe10.m_MemcMe10Param.psad_alp_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_y1];
	m_dlgMe10.m_MemcMe10Param.psad_alp_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_y2];
	m_dlgMe10.m_MemcMe10Param.psad_alp_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_y3];
	m_dlgMe10.m_MemcMe10Param.psad_alp_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope1];
	m_dlgMe10.m_MemcMe10Param.psad_alp_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope2];
	m_dlgMe10.m_MemcMe10Param.psad_norm_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x1];
	m_dlgMe10.m_MemcMe10Param.psad_norm_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x2];
	m_dlgMe10.m_MemcMe10Param.psad_norm_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x3];
	m_dlgMe10.m_MemcMe10Param.psad_norm_x4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x4];
	m_dlgMe10.m_MemcMe10Param.psad_norm_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y1];
	m_dlgMe10.m_MemcMe10Param.psad_norm_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y2];
	m_dlgMe10.m_MemcMe10Param.psad_norm_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y3];
	m_dlgMe10.m_MemcMe10Param.psad_norm_y4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y4];
	m_dlgMe10.m_MemcMe10Param.psad_norm_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope1];
	m_dlgMe10.m_MemcMe10Param.psad_norm_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope2];
	m_dlgMe10.m_MemcMe10Param.psad_norm_slope3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope3];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x1];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x2];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x3];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x4];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x5 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x5];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y1];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y2];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y3];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y4];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y5 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y5];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope1];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope2];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope3];
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope4];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x1];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x2];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x3];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y1];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y2];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y3];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope1];
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope2];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x1];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x2];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x3];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x4];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x5 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x5];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y1];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y2];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y3];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y4];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y5 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y5];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope1];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope2];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope3];
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope4];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x1];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x2];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x3];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y1];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y2];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y3];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope1];
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope2];
	m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_slope = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_slope];
	m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_base = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_base];
	m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_slope = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_slope];
	m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_base = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_base];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x1];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x2];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x3];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y1];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y2];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y3];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope1];
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope2];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x1];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x2];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x3];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y1];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y2];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y3];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope1];
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope2];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x1];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x2];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x3];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x4];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y1];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y2];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y3];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y4 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y4];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope1];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope2];
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope3];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_slope1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_slope1];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x1];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x2];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x3];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y1];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y2];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y3];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope1];
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x3];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y2];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y3 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y3];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope1];
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope2];
	//Me11
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_mode];
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_mode];
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain0 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain0];
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain0 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain0];
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain1];
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain1];
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain2];
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain2];
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_limt];
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_limt];
	m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode];
	m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode];
	m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode_sel];
	m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode_sel];
	m_dlgMe11.m_MemcMe11Param.vbuf_ip_ac_obme_mode = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_ac_obme_mode];
	m_dlgMe11.m_MemcMe11Param.vbuf_pi_ac_obme_mode = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_ac_obme_mode];
	m_dlgMe11.m_MemcMe11Param.dtl_hf_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_mode];
	m_dlgMe11.m_MemcMe11Param.dtl_hf_shft = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_shft];
	m_dlgMe11.m_MemcMe11Param.dtl_hf_cor = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_cor];
	m_dlgMe11.m_MemcMe11Param.dtl_hf_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_hf_limt];
	m_dlgMe11.m_MemcMe11Param.dtl_dr_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_mode];
	m_dlgMe11.m_MemcMe11Param.dtl_dr_shft = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_shft];
	m_dlgMe11.m_MemcMe11Param.dtl_dr_cor = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_cor];
	m_dlgMe11.m_MemcMe11Param.dtl_dr_limt = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_dtl_dr_limt];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_sel];
	m_dlgMe11.m_MemcMe11Param.me2_gmv_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me2_gmv_sel];
	m_dlgMe11.m_MemcMe11Param.me1_gmvd_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmvd_sel];
	m_dlgMe11.m_MemcMe11Param.me2_gmvd_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me2_gmvd_sel];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_hact = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_hact];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_vact = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_vact];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_init_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_init_mode];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_init_sel = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_init_sel];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_sad_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_sad_thd];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_cor_thd];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_merge_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_merge_thd];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_cnt_alpha = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_cnt_alpha];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x1];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x2];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y1];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y2];
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_slope = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_slp];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_init_mode = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_init_mode];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_cor_thd];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_merge_thd = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_merge_thd];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_cnt_alpha = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_cnt_alpha];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x1];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x2];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y1 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y1];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y2 = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y2];
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_slope = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_slp];
	//Me2
	m_dlgMe2.m_MemcMe2Param.dtl_hf_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_mode];
	m_dlgMe2.m_MemcMe2Param.dtl_hf_shft = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_shft];
	m_dlgMe2.m_MemcMe2Param.dtl_hf_cor = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_cor];
	m_dlgMe2.m_MemcMe2Param.dtl_hf_limt = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_limt];
	m_dlgMe2.m_MemcMe2Param.dtl_dr_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_mode];
	m_dlgMe2.m_MemcMe2Param.dtl_dr_shft = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_shft];
	m_dlgMe2.m_MemcMe2Param.dtl_dr_cor = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_cor];
	m_dlgMe2.m_MemcMe2Param.dtl_dr_limt = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_limt];
	m_dlgMe2.m_MemcMe2Param.ph_mvd_cost_limt = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_cost_limt];
	m_dlgMe2.m_MemcMe2Param.ph_gmvd_cost_limt = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_gmvd_cost_limt];
	m_dlgMe2.m_MemcMe2Param.ph_mvd_alp_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_alp_mode];
	m_dlgMe2.m_MemcMe2Param.ph_mvd_dgain_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_dgain_mode];
	m_dlgMe2.m_MemcMe2Param.ph_norm_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_norm_mode];
	m_dlgMe2.m_MemcMe2Param.calc_mon_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_calc_mon_mode];
	m_dlgMe2.m_MemcMe2Param.rmv_hact = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_rmv_hact];
	m_dlgMe2.m_MemcMe2Param.rmv_vact = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_rmv_vact];
	m_dlgMe2.m_MemcMe2Param.ph_bv2_ofst_sel = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_ph_bv2_ofst_sel];
	m_dlgMe2.m_MemcMe2Param.dbg_cdd_option = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dbg_cdd_option];
	m_dlgMe2.m_MemcMe2Param.dbg_offset_option = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_dbg_offset_option];
	m_dlgMe2.m_MemcMe2Param.ph_dc_pix_ad_data = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_ad_data];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x1];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x2];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x3];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_x4 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x4];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_x5 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x5];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y1];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y2];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y3];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_y4 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y4];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_y5 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y5];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope1];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope2];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope3];
	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope4 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope4];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x1];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x2];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x3];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y1];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y2];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y3];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope1];
	m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope2];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x1];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x2];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x3];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x4 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x4];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x5 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x5];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y1];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y2];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y3];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y4 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y4];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y5 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y5];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope1];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope2];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope3];
	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope4 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope4];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x1];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x2];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x3];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y1];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y2];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y3];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope1];
	m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope2];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x1];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x2];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x3];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y1];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y2];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y3];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope1];
	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope2];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x1];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x2];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x3];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y1];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y2];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y3];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope1];
	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope2];
	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x1];
	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x2];
	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x3];
	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y1];
	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y2];
	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y3];
	m_dlgMe2.m_MemcMe2Param.pfvgain_slope1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope1];
	m_dlgMe2.m_MemcMe2Param.pfvgain_slope2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope2];
	m_dlgMe2.m_MemcMe2Param.bv_sel = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_bv_sel];
	m_dlgMe2.m_MemcMe2Param.ph_invalid_sel = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel];
	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_mode];
	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain0 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain0];
	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain1 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain1];
	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain2 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain2];
	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain3 = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain3];
	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_limt = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_limt];
	m_dlgMe2.m_MemcMe2Param.ph_dc_pix_cor_thd = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_cor_thd];
	m_dlgMe2.m_MemcMe2Param.ph_dc_pix_sad_limt = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_sad_limt];
	m_dlgMe2.m_MemcMe2Param.phme_pfvdiff_limit = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_phme_pfvdiff_limit];
	m_dlgMe2.m_MemcMe2Param.ofst_pfvdiff_gain = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_ofst_pfvdiff_gain];
	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain0 = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain0];
	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain1 = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain1];
	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain2 = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain2];
	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain3 = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain3];
	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain4 = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain4];
	m_dlgMe2.m_MemcMe2Param.vbuf_pi_obme_mode = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pi_obme_mode];
	//Me1 Cdd Sel
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand1_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand2_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand3_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[4] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand4_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[5] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand5_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[6] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand6_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[7] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand7_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[8] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand8_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[9] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand9_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand1_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand2_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand3_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[4] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand4_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[5] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand5_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[6] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand6_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[7] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand7_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[8] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand8_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[9] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand9_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand1_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand2_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand3_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[4] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand4_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[5] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand5_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[6] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand6_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[7] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand7_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[8] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand8_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[9] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand9_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[0] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st0];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[1] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st1];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[2] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st2];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[3] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st3];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[4] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st4];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[5] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st5];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[6] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st6];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[7] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st7];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[8] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st8];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[9] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st9];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand1_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand2_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand3_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[4] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand4_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[5] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand5_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[6] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand6_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[7] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand7_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[8] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand8_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[9] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand9_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand1_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand2_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand3_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[4] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand4_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[5] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand5_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[6] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand6_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[7] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand7_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[8] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand8_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[9] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand9_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand1_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand2_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand3_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[4] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand4_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[5] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand5_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[6] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand6_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[7] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand7_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[8] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand8_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[9] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand9_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[0] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st0];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[1] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st1];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[2] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st2];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[3] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st3];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[4] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st4];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[5] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st5];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[6] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st6];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[7] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st7];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[8] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st8];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[9] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st9];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update1_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update2_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update3_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update1_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update2_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update3_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update1_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update2_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update3_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[0] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd0];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[1] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd1];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[2] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd2];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[3] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd3];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask0_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask1_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask2_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask3_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask0_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask1_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask2_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask3_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update1_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update2_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update3_en];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update1_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update2_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update3_offsetx];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update1_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update2_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update3_offsety];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[0] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd0];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[1] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd1];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[2] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd2];
	m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[3] = m_drvRegInfo.reg_value[TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd3];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask0_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask1_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask2_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask3_x];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask0_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask1_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask2_y];
	m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3] = m_drvRegInfo.reg_value[TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask3_y];
	//Me2 Cdd Sel
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[0] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_0_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[1] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_1_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[2] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_2_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[3] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_3_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[4] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_4_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[5] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_5_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[6] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_6_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[7] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_7_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[8] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_8_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[9] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_9_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[10] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_10_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[11] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_11_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[12] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_12_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[13] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_13_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[14] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_14_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[15] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_15_x_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[0] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_0_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[1] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_1_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[2] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_2_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[3] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_3_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[4] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_4_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[5] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_5_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[6] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_6_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[7] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_7_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[8] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_8_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[9] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_9_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[10] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_10_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[11] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_11_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[12] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_12_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[13] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_13_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[14] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_14_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[15] = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_15_y_offset];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[0] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_0];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[1] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_1];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[2] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_2];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[3] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_3];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[4] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_4];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[5] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_5];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[6] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_6];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[7] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_7];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[8] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_8];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[9] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_9];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[10] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_10];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[11] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_11];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[12] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_12];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[13] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_13];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[14] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_14];
	m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[15] = m_drvRegInfo.reg_value[TOP__KME_ME2_TOP_REG__reg_me2_pnt_15];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ph_candi_nums = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ph_candi_nums];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_pfv_candi_nums = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pfv_candi_nums];
	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ppfv_candi_nums = m_drvRegInfo.reg_value[TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ppfv_candi_nums];
	//MC
	m_dlgMc.m_MemcMcParam.cursor_x0 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_x0];
	m_dlgMc.m_MemcMcParam.cursor_y0 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_y0];
	m_dlgMc.m_MemcMcParam.cursor_color_y0 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_y0];
	m_dlgMc.m_MemcMcParam.cursor_color_u0 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_u0];
	m_dlgMc.m_MemcMcParam.cursor_color_v0 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_v0];
	m_dlgMc.m_MemcMcParam.cursor_x1 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_x1];
	m_dlgMc.m_MemcMcParam.cursor_y1 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_y1];
	m_dlgMc.m_MemcMcParam.cursor_color_y1 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_y1];
	m_dlgMc.m_MemcMcParam.cursor_color_u1 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_u1];
	m_dlgMc.m_MemcMcParam.cursor_color_v1 = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_color_v1];
	m_dlgMc.m_MemcMcParam.cursor_en = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_en];
	m_dlgMc.m_MemcMcParam.cursor_show = m_drvRegInfo.reg_value[TOP__MC__reg_mc_cursor_show];
	m_dlgMc.m_MemcMcParam.show_sel = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_sel];
	m_dlgMc.m_MemcMcParam.show_mv_mode = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_mv_mode];
	m_dlgMc.m_MemcMcParam.show_occl_mode = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_occl_mode];
	m_dlgMc.m_MemcMcParam.show_intp_mode = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_intp_mode];
	m_dlgMc.m_MemcMcParam.show_pt_mode = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_pt_mode];
	m_dlgMc.m_MemcMcParam.show_lbmc = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_lbmc];
	m_dlgMc.m_MemcMcParam.show_scene_chg = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_scene_chg];
	m_dlgMc.m_MemcMcParam.show_gain = m_drvRegInfo.reg_value[TOP__MC__reg_mc_show_gain];
	//CPR
	m_dlgCpr.m_MemcCprParam.anchor_en = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_anchor_en];
	m_dlgCpr.m_MemcCprParam.k_ini = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_k_init];
	m_dlgCpr.m_MemcCprParam.bp_penalty = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_bp_penalty];
	m_dlgCpr.m_MemcCprParam.lf_pred_mode = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_pred_mode];
	m_dlgCpr.m_MemcCprParam.lf_pmap_shift = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_pmap_shift];
	m_dlgCpr.m_MemcCprParam.lf_lastline_en = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lastline_en];
	m_dlgCpr.m_MemcCprParam.lf_dict_en = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_dict_en];
	m_dlgCpr.m_MemcCprParam.lf_var_thr0 = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_00];
	m_dlgCpr.m_MemcCprParam.lf_var_thr1 = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_11];
	m_dlgCpr.m_MemcCprParam.lf_credit[0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits0];
	m_dlgCpr.m_MemcCprParam.lf_credit[1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits1];
	m_dlgCpr.m_MemcCprParam.lf_credit[2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits2];
	m_dlgCpr.m_MemcCprParam.lf_credit[3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits3];
	m_dlgCpr.m_MemcCprParam.lf_credit[4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits4];
	m_dlgCpr.m_MemcCprParam.lf_credit[5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits5];
	m_dlgCpr.m_MemcCprParam.lf_credit[6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits6];
	m_dlgCpr.m_MemcCprParam.lf_credit[7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_budget_credits7];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp0];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp1];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp2];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp3];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp4];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp5];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp6];
	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp7];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var0];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var2];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var2];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var2];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var2];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var2];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var2];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1];
	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var2];

	m_dlgCpr.m_MemcCprParam.hf_pmap_shift = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_pmap_shift];
	m_dlgCpr.m_MemcCprParam.hf_dict_en = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_dict_en];
	m_dlgCpr.m_MemcCprParam.hf_var_thr0 = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_00];
	m_dlgCpr.m_MemcCprParam.hf_var_thr1 = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_11];
	m_dlgCpr.m_MemcCprParam.hf_credit[0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits0];
	m_dlgCpr.m_MemcCprParam.hf_credit[1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits1];
	m_dlgCpr.m_MemcCprParam.hf_credit[2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits2];
	m_dlgCpr.m_MemcCprParam.hf_credit[3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits3];
	m_dlgCpr.m_MemcCprParam.hf_credit[4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits4];
	m_dlgCpr.m_MemcCprParam.hf_credit[5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits5];
	m_dlgCpr.m_MemcCprParam.hf_credit[6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits6];
	m_dlgCpr.m_MemcCprParam.hf_credit[7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_budget_credits7];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp0];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp1];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp2];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp3];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp4];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp5];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp6];
	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp7];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var0];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][0] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var2];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][1] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var2];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][2] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var2];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][3] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var2];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][4] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var2];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][5] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var2];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][6] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1];
	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][7] = m_drvRegInfo.reg_value[TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var2];
	m_dlgCpr.m_MemcCprParam.csc_coef[0][0] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef00_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[0][1] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef01_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[0][2] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef02_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[0][3] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const0_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[1][0] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef10_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[1][1] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef11_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[1][2] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef12_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[1][3] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const1_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[2][0] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef20_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[2][1] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef21_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[2][2] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef22_h];
	m_dlgCpr.m_MemcCprParam.csc_coef[2][3] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const2_h];
	m_dlgCpr.m_MemcCprParam.icsc_coef[0][0] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef00_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[0][1] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef01_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[0][2] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef02_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[0][3] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const0_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[1][0] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef10_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[1][1] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef11_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[1][2] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef12_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[1][3] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const1_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[2][0] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef20_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[2][1] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef21_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[2][2] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_coef22_l];
	m_dlgCpr.m_MemcCprParam.icsc_coef[2][3] = m_drvRegInfo.reg_value[TOP__IPPRE__reg_usr_const2_l];
}
void CMemcDlg::SetAttrValue(xml_node paramnode, INT32 nValue)
{
	if (NULL == paramnode)
	{
		AfxMessageBox(_T("XmlNode is empty!!"));
		return;
	}
	char hexText[32];
	sprintf_s(hexText, "%X", nValue);
	paramnode.attribute("Value").set_value(hexText);
	paramnode.attribute("DecValue").set_value(nValue);
}

void CMemcDlg::OnBtnMemcLoadParam()
{
	CFileDialog dlg(TRUE, _T("xml"), _T("Memc.xml"),OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("MEMC Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
    if (IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Load Memc Param Fail!"));
		return;
    }

	USES_CONVERSION;
	if (!m_docMemc.load_file(dlg.GetPathName().GetBuffer(0))) 
	{ //加载xml文件
		AfxMessageBox(_T("Load Memc xml Fail"));
		return;
	}
	char st_AttrName[64];
	//root
	xml_node rootnode = m_docMemc.first_child();

	//xml_node enhance = rootnode.first_child();
	//nMajorVersion = atoi(enhance.attribute("major_version").value());
	//enhance = enhance.next_sibling();
	//char* ptr;
	//version = strtoul(enhance.attribute("version").value(),&ptr, 10);
	
	xml_node MC_node = rootnode.find_child_by_attribute("mode", "Name", "MC");
	xml_node MC2_node = rootnode.find_child_by_attribute("mode", "Name", "MC2");
	xml_node KME_VBUF_TOP_node = rootnode.find_child_by_attribute("mode", "Name", "KME_VBUF_TOP");
	xml_node KME_ME1_TOP2_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME1_TOP2");
	xml_node KME_ME1_TOP1_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME1_TOP1");
	xml_node KME_ME1_TOP0_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME1_TOP0");
	xml_node KME_ME2_TOP_REG_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME2_TOP_REG");
	xml_node KME_ME2_VBUF_TOP_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME2_VBUF_TOP");
	xml_node KMC_CPR_TOP0_node = rootnode.find_child_by_attribute("mode", "Name", "KMC_CPR_TOP0");
	xml_node IPPRE_node = rootnode.find_child_by_attribute("mode", "Name", "IPPRE");
	xml_node kphase_node = rootnode.find_child_by_attribute("mode", "Name", "kphase");



	//UI  ME1_0
	xml_node paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_invalid_sel");
	m_dlgMe10.m_MemcMe10Param.ip_mm_invalid_sel = paramnode.attribute("DecValue").as_bool();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_invalid_sel);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_invalid_sel");
	m_dlgMe10.m_MemcMe10Param.pi_mm_invalid_sel = paramnode.attribute("DecValue").as_bool();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_invalid_sel);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_norm_mode");
	m_dlgMe10.m_MemcMe10Param.ip_dc_norm_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_dc_norm_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_norm_mode");
	m_dlgMe10.m_MemcMe10Param.pi_dc_norm_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_dc_norm_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_cor_thd");
	m_dlgMe10.m_MemcMe10Param.ip_dc_pix_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_cor_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_cor_thd");
	m_dlgMe10.m_MemcMe10Param.pi_dc_pix_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_cor_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_ad_data");
	m_dlgMe10.m_MemcMe10Param.ip_dc_pix_ad_data = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_ad_data);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_ad_data");
	m_dlgMe10.m_MemcMe10Param.pi_dc_pix_ad_data = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_ad_data);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_sad_limt");
	m_dlgMe10.m_MemcMe10Param.ip_dc_pix_sad_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_sad_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_sad_limt");
	m_dlgMe10.m_MemcMe10Param.pi_dc_pix_sad_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_sad_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_sel");
	m_dlgMe10.m_MemcMe10Param.ip_ac_flt_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_sel);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_sel");
	m_dlgMe10.m_MemcMe10Param.pi_ac_flt_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_sel);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_mode");
	m_dlgMe10.m_MemcMe10Param.ip_ac_flt_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_mode");
	m_dlgMe10.m_MemcMe10Param.pi_ac_flt_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_shft");
	m_dlgMe10.m_MemcMe10Param.ip_ac_flt_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_shft);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_shft");
	m_dlgMe10.m_MemcMe10Param.pi_ac_flt_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_shft);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_norm_mode");
	m_dlgMe10.m_MemcMe10Param.ip_ac_norm_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_norm_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_norm_mode");
	m_dlgMe10.m_MemcMe10Param.pi_ac_norm_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_norm_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_cor_thd");
	m_dlgMe10.m_MemcMe10Param.ip_ac_pix_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_cor_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_cor_thd");
	m_dlgMe10.m_MemcMe10Param.pi_ac_pix_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_cor_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_ad_data");
	m_dlgMe10.m_MemcMe10Param.ip_ac_pix_ad_data = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_ad_data);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_ad_data");
	m_dlgMe10.m_MemcMe10Param.pi_ac_pix_ad_data = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_ad_data);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_sad_limt");
	m_dlgMe10.m_MemcMe10Param.ip_ac_pix_sad_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_sad_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_sad_limt");
	m_dlgMe10.m_MemcMe10Param.pi_ac_pix_sad_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_sad_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_psad_alp_mode");
	m_dlgMe10.m_MemcMe10Param.ip_psad_alp_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_psad_alp_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_psad_alp_mode");
	m_dlgMe10.m_MemcMe10Param.pi_psad_alp_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_psad_alp_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_en");
	m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_en");
	m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_thd");
	m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_thd");
	m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_mm_psad_norm_shft");
	m_dlgMe10.m_MemcMe10Param.mm_psad_norm_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_mm_psad_norm_shft);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_alp_mode");
	m_dlgMe10.m_MemcMe10Param.ip_mvd_alp_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mvd_alp_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_alp_mode");
	m_dlgMe10.m_MemcMe10Param.pi_mvd_alp_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mvd_alp_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_dgain_mode");
	m_dlgMe10.m_MemcMe10Param.ip_mvd_dgain_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mvd_dgain_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_dgain_mode");
	m_dlgMe10.m_MemcMe10Param.pi_mvd_dgain_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mvd_dgain_mode);


	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_pgain_mode");
	m_dlgMe10.m_MemcMe10Param.ip_mvd_pgain_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mvd_pgain_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_pgain_mode");
	m_dlgMe10.m_MemcMe10Param.pi_mvd_pgain_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mvd_pgain_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_cost_limt");
	m_dlgMe10.m_MemcMe10Param.ip_mvd_cost_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mvd_cost_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_cost_limt");
	m_dlgMe10.m_MemcMe10Param.pi_mvd_cost_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mvd_cost_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_en");
	m_dlgMe10.m_MemcMe10Param.ip_mm_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_en");
	m_dlgMe10.m_MemcMe10Param.pi_mm_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_mvd_thd");
	m_dlgMe10.m_MemcMe10Param.ip_mm_mvd_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_mvd_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_mvd_thd");
	m_dlgMe10.m_MemcMe10Param.pi_mm_mvd_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_mvd_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_pfv_en");
	m_dlgMe10.m_MemcMe10Param.post_pfv_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_pfv_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_en");
	m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_ppi");
	m_dlgMe10.m_MemcMe10Param.ip_cddpnt_ppi = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_ppi);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_pnt_min");
	m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_pnt_min = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_pnt_min);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ppi");
	m_dlgMe10.m_MemcMe10Param.post_flagpnt_ppi = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ppi);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_sad_shft");
	m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_sad_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_sad_shft);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ip");
	m_dlgMe10.m_MemcMe10Param.post_flagpnt_ip = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ip);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_mvd_thd");
	m_dlgMe10.m_MemcMe10Param.post_mvd_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_post_mvd_thd);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_gmvd_cost_limt");
	m_dlgMe10.m_MemcMe10Param.ip_gmvd_cost_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_gmvd_cost_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_gmvd_cost_limt");
	m_dlgMe10.m_MemcMe10Param.pi_gmvd_cost_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_gmvd_cost_limt);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_en");
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_en");
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_gmv_en");
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_gmv_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_gmv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_gmv_en");
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_gmv_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_gmv_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_en");
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_en");
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_en);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_mode");
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_mode");
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_mode);

	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_gain");
	m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_gain = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_gain);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_gain");
	m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_gain = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_gain);

		//ACDC_BLD
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_x1");
	m_dlgMe10.m_MemcMe10Param.psad_alp_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_x2");
	m_dlgMe10.m_MemcMe10Param.psad_alp_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_x3");
	m_dlgMe10.m_MemcMe10Param.psad_alp_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_y1");
	m_dlgMe10.m_MemcMe10Param.psad_alp_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_y2");
	m_dlgMe10.m_MemcMe10Param.psad_alp_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_y3");
	m_dlgMe10.m_MemcMe10Param.psad_alp_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope1");
	m_dlgMe10.m_MemcMe10Param.psad_alp_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope2");
	m_dlgMe10.m_MemcMe10Param.psad_alp_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope2);

	//PSAD_NORM
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x1");
	m_dlgMe10.m_MemcMe10Param.psad_norm_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x2");
	m_dlgMe10.m_MemcMe10Param.psad_norm_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x3");
	m_dlgMe10.m_MemcMe10Param.psad_norm_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x4");
	m_dlgMe10.m_MemcMe10Param.psad_norm_x4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y1");
	m_dlgMe10.m_MemcMe10Param.psad_norm_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y2");
	m_dlgMe10.m_MemcMe10Param.psad_norm_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y3");
	m_dlgMe10.m_MemcMe10Param.psad_norm_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y4");
	m_dlgMe10.m_MemcMe10Param.psad_norm_y4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope1");
	m_dlgMe10.m_MemcMe10Param.psad_norm_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope2");
	m_dlgMe10.m_MemcMe10Param.psad_norm_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope3");
	m_dlgMe10.m_MemcMe10Param.psad_norm_slope3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope3);
	//MVD_BLD
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x1");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x2");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x3");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x4");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x5");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_x5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y1");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y2");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y3");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y4");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y5");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_y5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope1");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope2");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope3");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope4");
	m_dlgMe10.m_MemcMe10Param.mvd_alp_slope4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope4);
	//MVD
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x1");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x2");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x3");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y1");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y2");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y3");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope1");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope2");
	m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope2);
	//MVD_DTL_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x1");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x2");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x3");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x4");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x5");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_x5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y1");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y2");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y3");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y4");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y5");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_y5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope1");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope2");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope3");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope4");
	m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope4);
	//MVD_PSAD_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x1");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x2");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x3");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y1");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y2");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y3");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope1");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope2");
	m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope2);
	//MULTIMIN_IP_MAP
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_slope");
	m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_slope = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_slope);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_base");
	m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_base = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_base);
	//MULTIMIN_PI_MAP
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_slope");
	m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_slope = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_slope);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_base");
	m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_base = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_base);
	//GMVD_UNCONF_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x1");
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x2");
	paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x3");
	paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y1");
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y2");
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y3");
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope1");
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope2");
	m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope2);
	//GMVD_CNT_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x1");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x2");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x3");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y1");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y2");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y3");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope1");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope2");
	m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope2);
	//UPDATE_ADPT_PNT_DTL
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x1");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x2");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x3");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x4");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y1");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y2");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y3");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y4");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope1");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope2");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope3");
	m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope3);
	//GMV_ADPT_PNT_CNT
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_slope1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_slope1);
	//GMV_ADPT_PNT_UNCONF
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_slope1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_slope1);
	//ZMV_PSAD_PNT
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x1");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x2");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x3");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y1");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y2");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y3");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope1");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope2");
	m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope2);
	//GMV_PSAD_PNT
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x3");
    m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y3");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope1");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope2");
	m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope2);

	//ME1_1
		//Adpt Coring Thr
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_mode");
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_mode");
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain0");
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain0);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain0");
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain0);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain1");
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain1);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain1");
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain1);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain2");
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain2);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain2");
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain2);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_limt");
	m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_limt");
	m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_limt);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode");
	m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode");
	m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode_sel");
	m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode_sel);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode_sel");
	m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode_sel);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_ip_ac_obme_mode");
	m_dlgMe11.m_MemcMe11Param.vbuf_ip_ac_obme_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_ac_obme_mode);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_pi_ac_obme_mode");
	m_dlgMe11.m_MemcMe11Param.vbuf_pi_ac_obme_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_ac_obme_mode);
		//DTL
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_mode");
	m_dlgMe11.m_MemcMe11Param.dtl_hf_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_hf_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_shft");
	m_dlgMe11.m_MemcMe11Param.dtl_hf_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_hf_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_cor");
	m_dlgMe11.m_MemcMe11Param.dtl_hf_cor = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_hf_cor);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_limt");
	m_dlgMe11.m_MemcMe11Param.dtl_hf_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_hf_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_mode");
	m_dlgMe11.m_MemcMe11Param.dtl_dr_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_dr_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_shft");
	m_dlgMe11.m_MemcMe11Param.dtl_dr_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_dr_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_cor");
	m_dlgMe11.m_MemcMe11Param.dtl_dr_cor = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_dr_cor);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_limt");
	m_dlgMe11.m_MemcMe11Param.dtl_dr_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_dtl_dr_limt);
		//RMV
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_sel");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me2_gmv_sel");
	m_dlgMe11.m_MemcMe11Param.me2_gmv_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me2_gmv_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmvd_sel");
	m_dlgMe11.m_MemcMe11Param.me1_gmvd_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmvd_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me2_gmvd_sel");
	m_dlgMe11.m_MemcMe11Param.me2_gmvd_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me2_gmvd_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_hact");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_hact = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_hact);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_vact");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_vact = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_vact);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_init_mode");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_init_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_init_mode);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_init_sel");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_init_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_init_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_sad_thd");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_sad_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_sad_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_cor_thd");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_cor_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_merge_thd");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_merge_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_merge_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_cnt_alpha");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_cnt_alpha = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_cnt_alpha);
		//RMV UNCONF
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x1");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x2");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y1");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y2");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_slp");
	m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_slope = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_slp);
		//GMV
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_init_mode");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_init_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_init_mode);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_cor_thd");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_cor_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_merge_thd");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_merge_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_merge_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_cnt_alpha");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_cnt_alpha = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_cnt_alpha);
		//GMV UNCONF
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x1");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x2");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y1");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y2");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_slp");
	m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_slope = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_slp);

//ME2
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_mode");
 	m_dlgMe2.m_MemcMe2Param.dtl_hf_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_shft");
 	m_dlgMe2.m_MemcMe2Param.dtl_hf_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_shft);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_cor");
 	m_dlgMe2.m_MemcMe2Param.dtl_hf_cor = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_cor);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_limt");
 	m_dlgMe2.m_MemcMe2Param.dtl_hf_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_mode");
 	m_dlgMe2.m_MemcMe2Param.dtl_dr_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_shft");
 	m_dlgMe2.m_MemcMe2Param.dtl_dr_shft = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_shft);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_cor");
 	m_dlgMe2.m_MemcMe2Param.dtl_dr_cor = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_cor);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_limt");
 	m_dlgMe2.m_MemcMe2Param.dtl_dr_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_limt);
 
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_cost_limt");
 	m_dlgMe2.m_MemcMe2Param.ph_mvd_cost_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_cost_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_gmvd_cost_limt");
 	m_dlgMe2.m_MemcMe2Param.ph_gmvd_cost_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_gmvd_cost_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_alp_mode");
 	m_dlgMe2.m_MemcMe2Param.ph_mvd_alp_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_alp_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_dgain_mode");
 	m_dlgMe2.m_MemcMe2Param.ph_mvd_dgain_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_dgain_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_norm_mode");
 	m_dlgMe2.m_MemcMe2Param.ph_norm_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_norm_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_calc_mon_mode");
 	m_dlgMe2.m_MemcMe2Param.calc_mon_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_calc_mon_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_rmv_hact");
 	m_dlgMe2.m_MemcMe2Param.rmv_hact = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_rmv_hact);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_rmv_vact");
 	m_dlgMe2.m_MemcMe2Param.rmv_vact = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_rmv_vact);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_ph_bv2_ofst_sel");
 	m_dlgMe2.m_MemcMe2Param.ph_bv2_ofst_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_ph_bv2_ofst_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dbg_cdd_option");
 	m_dlgMe2.m_MemcMe2Param.dbg_cdd_option = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dbg_cdd_option);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dbg_offset_option");
 	m_dlgMe2.m_MemcMe2Param.dbg_offset_option = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_dbg_offset_option);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_ad_data");
 	m_dlgMe2.m_MemcMe2Param.ph_dc_pix_ad_data = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_ad_data);
 
 	//MVD BLD
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x1");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x2");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x3");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x4");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_x4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x5");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_x5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y1");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y2");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y3");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y4");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_y4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y5");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_y5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope1");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope2");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope3");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope4");
 	m_dlgMe2.m_MemcMe2Param.mvd_alp_slope4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope4);
 
 	//MVD
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x1");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x2");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x3");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y1");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y2");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y3");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope1");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope2");
 	m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope2);
 
 	//MVD DTL GAIN
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x1");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x2");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x3");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x4");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x5");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_x5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y1");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y2");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y3");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y4");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y5");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_y5 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope1");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope2");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope3");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope4");
 	m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope4);
 
 	//MVD SAD GAIN
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x1");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x2");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x3");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y1");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y2");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y3");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope1");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope2");
 	m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope2);
 
 	//GMVD CNT
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x1");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x2");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x3");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y1");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y2");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y3");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope1");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope2");
 	m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope2);
 
 	//GMVD UCF
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x1");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x2");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x3");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y1");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y2");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y3");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope1");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope2");
 	m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope2);
 
 	//PVFDIFF
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x1");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x2");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x3");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y1");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y2");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y3");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope1");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_slope1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope2");
 	m_dlgMe2.m_MemcMe2Param.pfvgain_slope2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope2);
 
 	//SEL
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_bv_sel");
 	m_dlgMe2.m_MemcMe2Param.bv_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_bv_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel");
 	m_dlgMe2.m_MemcMe2Param.ph_invalid_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 
 	//ADAPT COR
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_mode");
 	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain0");
 	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain0);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain1");
 	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain2");
 	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain3");
 	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_limt");
 	m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_cor_thd");
 	m_dlgMe2.m_MemcMe2Param.ph_dc_pix_cor_thd = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_sad_limt");
 	m_dlgMe2.m_MemcMe2Param.ph_dc_pix_sad_limt = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_phme_pfvdiff_limit");
 	m_dlgMe2.m_MemcMe2Param.phme_pfvdiff_limit = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ofst_pfvdiff_gain");
 	m_dlgMe2.m_MemcMe2Param.ofst_pfvdiff_gain = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel);
 
 	//DH_PH
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain0");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain0);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain1");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain1);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain2");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain2);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain3");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain3);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain4");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain4);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset0");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset0);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset1");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset1);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset2");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset2 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset2);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset3");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset3 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset3);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset4");
 	m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset4 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset4);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pi_obme_mode");
 	m_dlgMe2.m_MemcMe2Param.vbuf_pi_obme_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pi_obme_mode);


	//Me1 Cdd Sel
	for (int i = 0; i <10;  i++)
	{
		//IP
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_en+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_offsetx+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand0_offsety+i);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st0+i);

		//PI
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_en+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_offsetx+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand0_offsety+i);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st0+i);
	}

	for (int i = 0; i <4;  i++)
	{
		//IP
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_en+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_offsetx+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update0_offsety+i);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd0+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask%d_x", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask0_x+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask%d_y", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask0_y+i);

		//PI
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_en+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_offsetx+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update0_offsety+i);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd0+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask%d_x", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask0_x+i);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask%d_y", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask0_y+i);
	}
	//Me2 Cdd Sel
 	for (int i = 0; i <16;  i++)
 	{
 		sprintf_s(st_AttrName, "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_%d_x_offset", i);
 		paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
 		m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_0_x_offset+i);
 		sprintf_s(st_AttrName, "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_%d_y_offset", i);
 		paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
 		m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_0_y_offset+i);
 		sprintf_s(st_AttrName, "TOP__KME_ME2_TOP_REG__reg_me2_pnt_%d", i);
 		paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", st_AttrName);
 		m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[i] = paramnode.attribute("DecValue").as_int();
		GetRegInfo(paramnode,TOP__KME_ME2_TOP_REG__reg_me2_pnt_0+i);
 	}
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ph_candi_nums");
 	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ph_candi_nums = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ph_candi_nums);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pfv_candi_nums");
 	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_pfv_candi_nums = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pfv_candi_nums);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ppfv_candi_nums");
 	m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ppfv_candi_nums = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ppfv_candi_nums);

	//MC
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_x0");
	m_dlgMc.m_MemcMcParam.cursor_x0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_x0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_y0");
	m_dlgMc.m_MemcMcParam.cursor_y0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_y0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_y0");
	m_dlgMc.m_MemcMcParam.cursor_color_y0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_color_y0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_u0");
	m_dlgMc.m_MemcMcParam.cursor_color_u0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_color_u0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_v0");
	m_dlgMc.m_MemcMcParam.cursor_color_v0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_color_v0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_x1");
	m_dlgMc.m_MemcMcParam.cursor_x1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_x1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_y1");
	m_dlgMc.m_MemcMcParam.cursor_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_y1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_y1");
	m_dlgMc.m_MemcMcParam.cursor_color_y1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_color_y1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_u1");
	m_dlgMc.m_MemcMcParam.cursor_color_u1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_color_u1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_v1");
	m_dlgMc.m_MemcMcParam.cursor_color_v1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_color_v1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_en");
	m_dlgMc.m_MemcMcParam.cursor_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_en);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_show");
	m_dlgMc.m_MemcMcParam.cursor_show = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_cursor_show);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_sel");
	m_dlgMc.m_MemcMcParam.show_sel = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_sel);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_mv_mode");
	m_dlgMc.m_MemcMcParam.show_mv_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_mv_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_occl_mode");
	m_dlgMc.m_MemcMcParam.show_occl_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_occl_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_intp_mode");
	m_dlgMc.m_MemcMcParam.show_intp_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_intp_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_pt_mode");
	m_dlgMc.m_MemcMcParam.show_pt_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_pt_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_lbmc");
	m_dlgMc.m_MemcMcParam.show_lbmc = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_lbmc);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_scene_chg");
	m_dlgMc.m_MemcMcParam.show_scene_chg = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_scene_chg);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_gain");
	m_dlgMc.m_MemcMcParam.show_gain = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__MC__reg_mc_show_gain);
	//CPR
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_anchor_en");
 	m_dlgCpr.m_MemcCprParam.anchor_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_anchor_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_k_init");
 	m_dlgCpr.m_MemcCprParam.k_ini = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_k_init);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_bp_penalty");
 	m_dlgCpr.m_MemcCprParam.bp_penalty = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_bp_penalty);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_pred_mode");
 	m_dlgCpr.m_MemcCprParam.lf_pred_mode = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_pred_mode);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_pmap_shift");
 	m_dlgCpr.m_MemcCprParam.lf_pmap_shift = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_pmap_shift);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lastline_en");
 	m_dlgCpr.m_MemcCprParam.lf_lastline_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lastline_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_dict_en");
 	m_dlgCpr.m_MemcCprParam.lf_dict_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_dict_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_00");
 	m_dlgCpr.m_MemcCprParam.lf_var_thr0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_00);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_11");
 	m_dlgCpr.m_MemcCprParam.lf_var_thr1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_11);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits0");
 	m_dlgCpr.m_MemcCprParam.lf_credit[0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits1");
 	m_dlgCpr.m_MemcCprParam.lf_credit[1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits2");
 	m_dlgCpr.m_MemcCprParam.lf_credit[2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits3");
 	m_dlgCpr.m_MemcCprParam.lf_credit[3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits3);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits4");
 	m_dlgCpr.m_MemcCprParam.lf_credit[4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits4);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits5");
 	m_dlgCpr.m_MemcCprParam.lf_credit[5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits5);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits6");
 	m_dlgCpr.m_MemcCprParam.lf_credit[6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits6);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits7");
 	m_dlgCpr.m_MemcCprParam.lf_credit[7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_budget_credits7);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp3");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp3);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp4");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp4);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp5");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp5);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp6");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp6);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp7");
 	m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp7);
 	
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var0");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var1");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var2");
 	m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var2);
 
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_pmap_shift");
 	m_dlgCpr.m_MemcCprParam.hf_pmap_shift = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_pmap_shift);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_dict_en");
 	m_dlgCpr.m_MemcCprParam.hf_dict_en = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_dict_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_00");
 	m_dlgCpr.m_MemcCprParam.hf_var_thr0 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_00);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_11");
 	m_dlgCpr.m_MemcCprParam.hf_var_thr1 = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_11);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits0");
 	m_dlgCpr.m_MemcCprParam.hf_credit[0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits1");
 	m_dlgCpr.m_MemcCprParam.hf_credit[1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits2");
 	m_dlgCpr.m_MemcCprParam.hf_credit[2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits3");
 	m_dlgCpr.m_MemcCprParam.hf_credit[3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits3);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits4");
 	m_dlgCpr.m_MemcCprParam.hf_credit[4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits4);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits5");
 	m_dlgCpr.m_MemcCprParam.hf_credit[5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits5);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits6");
 	m_dlgCpr.m_MemcCprParam.hf_credit[6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits6);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits7");
 	m_dlgCpr.m_MemcCprParam.hf_credit[7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_budget_credits7);
 
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp3");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp3);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp4");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp4);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp5");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp5);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp6");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp6);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp7");
 	m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp7);
 
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var0");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var1");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][4] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][5] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][6] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var2);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var2");
 	m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][7] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var2);
 
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef00_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[0][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef00_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef01_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[0][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef01_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef02_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[0][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef02_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const0_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[0][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_const0_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef10_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[1][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef10_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef11_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[1][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef11_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef12_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[1][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef12_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const1_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[1][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_const1_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef20_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[2][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef20_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef21_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[2][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef21_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef22_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[2][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef22_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const2_h");
 	m_dlgCpr.m_MemcCprParam.csc_coef[2][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_const2_h);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef00_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[0][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef00_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef01_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[0][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef01_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef02_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[0][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef02_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const0_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[0][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_const0_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef10_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[1][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef10_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef11_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[1][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef11_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef12_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[1][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef12_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const1_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[1][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_const1_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef20_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[2][0] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef20_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef21_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[2][1] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef21_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef22_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[2][2] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_coef22_l);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const2_l");
 	m_dlgCpr.m_MemcCprParam.icsc_coef[2][3] = paramnode.attribute("DecValue").as_int();
	GetRegInfo(paramnode,TOP__IPPRE__reg_usr_const2_l);

	//PhaseTable
	UINT8 nValue;
	for (int i = 0; i < 64;  i++)
	{
		sprintf_s(st_AttrName, "TOP__kphase__reg_kphase_in_me2_p%02d", i);
		paramnode = kphase_node.find_child_by_attribute("Name", st_AttrName);
		m_dlgPhaseTable.m_FilmInfoData.me2_index[i] = paramnode.attribute("DecValue").as_int();

		sprintf_s(st_AttrName, "TOP__kphase__reg_kphase_in_p%02d", i);
		paramnode = kphase_node.find_child_by_attribute("Name", st_AttrName);
		nValue = paramnode.attribute("DecValue").as_int();

		//nValue = (m_dlgPhaseTable.m_FilmInfoData.mc_in_idx[i] << 5) | (m_dlgPhaseTable.m_FilmInfoData.mc_finalPhase[i] << 4) | (m_dlgPhaseTable.m_FilmInfoData.me1_in_idx[i] << 1) + m_dlgPhaseTable.m_FilmInfoData.logo_en[i];
		
		m_dlgPhaseTable.m_FilmInfoData.mc_in_idx[i] = (nValue & 0xe0) >> 5;
		m_dlgPhaseTable.m_FilmInfoData.mc_finalPhase[i] = (nValue & 0x10) >> 4;
		m_dlgPhaseTable.m_FilmInfoData.me1_in_idx[i] = (nValue & 0x0e) >> 1;
		m_dlgPhaseTable.m_FilmInfoData.logo_en[i] = (nValue & 0x01);
	}
	paramnode = kphase_node.find_child_by_attribute("Name", "TOP__kphase__reg_kphase_lut_sel");
	m_dlgPhaseTable.kphase_lut_sel = paramnode.attribute("DecValue").as_int();
	paramnode = kphase_node.find_child_by_attribute("Name", "TOP__kphase__reg_kphase_meter_enable");
	m_dlgPhaseTable.m_FilmInfoData.kphase_meter_enable = paramnode.attribute("DecValue").as_int();
	AfxMessageBox(_T("Import Memc Parameter Successed!"));
	//if(m_docMemc.save_file(dlg.GetPathName()))
	//{
	//	AfxMessageBox(_T("Import Memc Parameter Successed!"));
	//}
	//else
	//{
	//	AfxMessageBox(_T("Import Memc Parameter Failed!"));
	//}
	UpdataUI();
}

void CMemcDlg::OnBtnMemcSaveParam()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("Memc.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("MEMC Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	
	if(IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Save Memc Param Fail!"));
		return;
    }

	//declaration
	//xml_node declaration_node = m_docMemc.append_child(pugi::node_declaration);
	//declaration_node.append_attribute("version") = "1.0";
	//declaration_node.append_attribute("encoding") = "UTF-8";
	//declaration_node.append_attribute("standalone") = "yes";
	//xml_node enhance0= rootnode.append_child("enhance");
	//enhance0.append_attribute("major_version") = nMajorVersion;

	//xml_node enhance1= rootnode.append_child("enhance");
	//enhance1.append_attribute("version") = version;
	char st_AttrName[64];
	xml_node rootnode = m_docMemc.first_child();
	xml_node versionNode = rootnode.first_child();
	versionNode = versionNode.next_sibling();
	xml_attribute attr = versionNode.attribute("version");
//
	versionNode.attribute("version").set_value(GetCurrentTimeByMinite());
	xml_node MC_node = rootnode.find_child_by_attribute("mode", "Name", "MC");
	xml_node MC2_node = rootnode.find_child_by_attribute("mode", "Name", "MC2");
	xml_node KME_VBUF_TOP_node = rootnode.find_child_by_attribute("mode", "Name", "KME_VBUF_TOP");
	xml_node KME_ME1_TOP2_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME1_TOP2");
	xml_node KME_ME1_TOP1_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME1_TOP1");
	xml_node KME_ME1_TOP0_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME1_TOP0");
	xml_node KME_ME2_TOP_REG_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME2_TOP_REG");
	xml_node KME_ME2_VBUF_TOP_node = rootnode.find_child_by_attribute("mode", "Name", "KME_ME2_VBUF_TOP");
	xml_node KMC_CPR_TOP0_node = rootnode.find_child_by_attribute("mode", "Name", "KMC_CPR_TOP0");
	xml_node IPPRE_node = rootnode.find_child_by_attribute("mode", "Name", "IPPRE");
	xml_node kphase_node = rootnode.find_child_by_attribute("mode", "Name", "kphase");

	//UI  ME1_0
	xml_node paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_invalid_sel");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_invalid_sel);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_invalid_sel");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_invalid_sel);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_norm_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_dc_norm_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_norm_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_dc_norm_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_cor_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_dc_pix_cor_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_cor_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_dc_pix_cor_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_ad_data");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_dc_pix_ad_data);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_ad_data");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_dc_pix_ad_data);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_dc_pix_sad_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_dc_pix_sad_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_dc_pix_sad_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_dc_pix_sad_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_sel");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_flt_sel);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_sel");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_flt_sel);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_flt_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_flt_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_flt_shft");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_flt_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_flt_shft");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_flt_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_norm_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_norm_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_norm_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_norm_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_cor_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_pix_cor_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_cor_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_pix_cor_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_ad_data");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_pix_ad_data);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_ad_data");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_pix_ad_data);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_ac_pix_sad_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_ac_pix_sad_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_ac_pix_sad_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_ac_pix_sad_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_psad_alp_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_psad_alp_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_psad_alp_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_psad_alp_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_psad_norm_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_psad_norm_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_psad_norm_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_psad_norm_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_mm_psad_norm_shft");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mm_psad_norm_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_alp_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mvd_alp_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_alp_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mvd_alp_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_dgain_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mvd_dgain_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_dgain_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mvd_dgain_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_pgain_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mvd_pgain_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_pgain_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mvd_pgain_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mvd_cost_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mvd_cost_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mvd_cost_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mvd_cost_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_mvd_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_mvd_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_mvd_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_mvd_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_pfv_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_pfv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_ppi");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_cddpnt_ppi);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_pnt_min");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_pnt_min);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ppi");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_flagpnt_ppi);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_adptpnt_ppi_sad_shft");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_adptpnt_ppi_sad_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_flagpnt_ip");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_flagpnt_ip);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_post_mvd_thd");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.post_mvd_thd);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_gmvd_cost_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_gmvd_cost_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_gmvd_cost_limt");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_gmvd_cost_limt);
		//ADPT PNT
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_gmv_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_adptpnt_gmv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_gmv_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_adptpnt_gmv_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_en");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_en);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_rnd_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_adptpnt_rnd_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_rnd_mode");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_adptpnt_rnd_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adptpnt_zmv_gain");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_adptpnt_zmv_gain);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adptpnt_zmv_gain");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_adptpnt_zmv_gain);
		//ACDC_BLD
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_psad_alp_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_alp_slope2);
		//PSAD_NORM
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_x4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_y4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mm_psad_norm_slope3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.psad_norm_slope3);
		//MVD_BLD
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_x5");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_x5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_y5");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_y5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_slope3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_alp_slope4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_alp_slope4);
		//MVD
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_cuv_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_cuv_slope2);
		//MVD_DTL_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_x5");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_x5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_y5");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_y5);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_dgain_slope4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_dgain_slope4);
		//MVD_PSAD_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_mvd_pgain_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.mvd_pgain_slope2);
		//MULTIMIN_IP_MAP
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_slope");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_slope);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_mm_sadth_base");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.ip_mm_sadth_base);
		//MULTIMIN_PI_MAP
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_slope");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_slope);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_mm_sadth_base");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.pi_mm_sadth_base);
		//GMVD_UNCONF_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_ucf_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_ucf_slope2);
		//GMVD_CNT_GAIN
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_gmvd_cnt_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmvd_cnt_slope2);
		//UPDATE_ADPT_PNT_DTL
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_x4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_x4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_y4");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_y4);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_rnd_slope3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.rnd_adptpntgain_slope3);
		//GMV_ADPT_PNT_CNT
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_cnt_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_cnt_slope1);
		//GMV_ADPT_PNT_UNCONF
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_ucf_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_ucf_slope1);
		//ZMV_PSAD_PNT
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_zmv_sad_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.zmv_adptpntgain_sad_slope2);
		//GMV_PSAD_PNT
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_x3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_x3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y2);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_y3");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_y3);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope1");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope1);
	paramnode = KME_ME1_TOP1_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP1__reg_me1_adptpnt_gmv_sad_slope2");
	SetAttrValue(paramnode, m_dlgMe10.m_MemcMe10Param.gmv_adptpntgain_sad_slope2);

	//ME1_1
		//Adpt Coring Thr
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain0");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain0);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain0");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain0);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain1");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain1);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain1");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain1);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_gain2");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_gain2);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_gain2");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_gain2);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_ip_adpt_cor_limt");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.ip_adpt_cor_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_pi_adpt_cor_limt");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.pi_adpt_cor_limt);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_ip_dc_obme_mode_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.vbuf_ip_dc_obme_mode_sel);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_pi_dc_obme_mode_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.vbuf_pi_dc_obme_mode_sel);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_ip_ac_obme_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.vbuf_ip_ac_obme_mode);
	paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_VBUF_TOP__reg_vbuf_pi_ac_obme_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.vbuf_pi_ac_obme_mode);
		//DTL
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_hf_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_shft");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_hf_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_cor");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_hf_cor);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_hf_limt");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_hf_limt);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_dr_mode);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_shft");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_dr_shft);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_cor");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_dr_cor);
	paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP0__reg_me1_dtl_dr_limt");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.dtl_dr_limt);
		//RMV
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me2_gmv_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me2_gmv_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmvd_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmvd_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me2_gmvd_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me2_gmvd_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_hact");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_hact);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_vact");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_vact);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_init_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_init_mode);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_init_sel");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_init_sel);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_sad_thd");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_sad_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_cor_thd");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_cor_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_mvd_merge_thd");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_mvd_merge_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_cnt_alpha");
		//RMV UNCONF
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_cnt_alpha);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x1");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_x2");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_x2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y1");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_y2");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_y2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_rmv_unconf_slp");
		//GMV
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_rmv_unconf_slope);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_init_mode");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_init_mode);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_cor_thd");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_cor_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_mvd_merge_thd");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_mvd_merge_thd);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_cnt_alpha");
		//GMV UNCONF
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_cnt_alpha);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x1");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_x2");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_x2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y1");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y1);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_y2");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_y2);
	paramnode = KME_ME1_TOP2_node.find_child_by_attribute("Name", "TOP__KME_ME1_TOP2__reg_me1_gmv_unconf_slp");
	SetAttrValue(paramnode, m_dlgMe11.m_MemcMe11Param.me1_gmv_unconf_slope);


	//ME2
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_hf_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_shft");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_hf_shft);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_cor");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_hf_cor);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_hf_limt");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_hf_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_hf_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_shft");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_dr_shft);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_cor");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_dr_cor);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dtl_dr_limt");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dtl_dr_limt);
 
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_cost_limt");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_mvd_cost_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_gmvd_cost_limt");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_gmvd_cost_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_alp_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_mvd_alp_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_mvd_dgain_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_mvd_dgain_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_norm_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_norm_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_calc_mon_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.calc_mon_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_rmv_hact");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.rmv_hact);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_rmv_vact");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.rmv_vact);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_ph_bv2_ofst_sel");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_bv2_ofst_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dbg_cdd_option");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dbg_cdd_option);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_dbg_offset_option");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.dbg_offset_option);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_ad_data");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_dc_pix_ad_data);
 
 	//MVD BLD
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_x4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_x5");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_x5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_y4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_y5");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_y5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_slope2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_slope3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_alp_slope4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_alp_slope4);
 
 	//MVD
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_cuv_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_cuv_slope2);
 
 	//MVD DTL GAIN
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_x4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_x5");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_x5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_y4);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_y5");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_y5);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_dgain_slope4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_dgain_slope4);
 
 	//MVD SAD GAIN
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_mvd_pgain_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.mvd_pgain_slope2);
 
 	//GMVD CNT
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_cnt_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_cnt_slope2);
 
 	//GMVD UCF
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_gmvd_ucf_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.gmvd_ucf_slope2);
 
 	//PVFDIFF
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_x3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_curve_x3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_curve_y3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_curve_y3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_slope1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_pfvgain_slope2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.pfvgain_slope2);
 
 	//SEL
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_bv_sel");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.bv_sel);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_invalid_sel");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_invalid_sel);
 
 	//ADAPT COR
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_mode);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain0");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain0);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain1);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain2);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_gain3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_gain3);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_adpt_cor_limt");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_adpt_cor_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_cor_thd");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_dc_pix_cor_thd);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ph_dc_pix_sad_limt");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ph_dc_pix_sad_limt);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_phme_pfvdiff_limit");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.phme_pfvdiff_limit);
 	paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", "TOP__KME_ME2_TOP_REG__reg_me2_ofst_pfvdiff_gain");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.ofst_pfvdiff_gain);
 
 	//DH_PH
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain0");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain0);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain1);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain2);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain3);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_gain4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_gain4);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset0");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset0);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset1");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset1);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset2");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset2);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset3");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset3);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_phase_offset4");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_phase_offset4);
 
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pi_obme_mode");
 	SetAttrValue(paramnode, m_dlgMe2.m_MemcMe2Param.vbuf_pi_obme_mode);

//Me1 Cdd Sel
	for (int i = 0; i <10;  i++)
	{
		//IP
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_cand_en[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_cand%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[i]);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_st%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_st[i]);

		//PI
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_cand_en[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_cand%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[i]);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_st%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_st[i]);
	}

	for (int i = 0; i <4;  i++)
	{
			//IP
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_updata_en[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_update%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[i]);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_ip_cddpnt_rnd%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.me1_ip_cddpnt_rand[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask%d_x", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_ip_1st_lfsr_mask%d_y", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[i]);

			//PI
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update%d_en", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_updata_en[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update%d_offsetx", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_update%d_offsety", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[i]);
		sprintf_s(st_AttrName, "TOP__KME_ME1_TOP0__reg_me1_pi_cddpnt_rnd%d", i);
		paramnode = KME_ME1_TOP0_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.me1_pi_cddpnt_rand[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask%d_x", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[i]);
		sprintf_s(st_AttrName, "TOP__KME_VBUF_TOP__reg_vbuf_pi_1st_lfsr_mask%d_y", i);
		paramnode = KME_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgMe1CddSel.m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[i]);
	}
//Me2 Cdd Sel
 	for (int i = 0; i <16;  i++)
 	{
 		sprintf_s(st_AttrName, "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_%d_x_offset", i);
 		paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
 		SetAttrValue(paramnode, m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_x_offset[i]);
 
 		sprintf_s(st_AttrName, "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_candi_%d_y_offset", i);
 		paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", st_AttrName);
 		SetAttrValue(paramnode, m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_candi_y_offset[i]);
 
 		sprintf_s(st_AttrName, "TOP__KME_ME2_TOP_REG__reg_me2_pnt_%d", i);
 		paramnode = KME_ME2_TOP_REG_node.find_child_by_attribute("Name", st_AttrName);
 		SetAttrValue(paramnode, m_dlgMe2CddSel.m_Me2CddSelParam.me2_pnt[i]);
 	}
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ph_candi_nums");
 	SetAttrValue(paramnode, m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ph_candi_nums);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_pfv_candi_nums");
 	SetAttrValue(paramnode, m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_pfv_candi_nums);
 	paramnode = KME_ME2_VBUF_TOP_node.find_child_by_attribute("Name", "TOP__KME_ME2_VBUF_TOP__reg_kme_me2_vbuf_ppfv_candi_nums");
 	SetAttrValue(paramnode, m_dlgMe2CddSel.m_Me2CddSelParam.vbuf_ppfv_candi_nums);

//MC
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_x0");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_x0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_y0");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_y0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_y0");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_color_y0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_u0");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_color_u0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_v0");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_color_v0);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_x1");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_x1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_y1");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_y1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_y1");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_color_y1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_u1");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_color_u1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_color_v1");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_color_v1);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_en");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_en);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_cursor_show");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.cursor_show);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_sel");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_sel);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_mv_mode");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_mv_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_occl_mode");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_occl_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_intp_mode");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_intp_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_pt_mode");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_pt_mode);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_lbmc");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_lbmc);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_scene_chg");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_scene_chg);
	paramnode = MC_node.find_child_by_attribute("Name", "TOP__MC__reg_mc_show_gain");
	SetAttrValue(paramnode, m_dlgMc.m_MemcMcParam.show_gain);

//CPR
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_anchor_en");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.anchor_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_k_init");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.k_ini);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_bp_penalty");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.bp_penalty);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_pred_mode");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_pred_mode);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_pmap_shift");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_pmap_shift);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lastline_en");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_lastline_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_dict_en");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_dict_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_00");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_var_thr0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_varchk_thd_11");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_var_thr1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits3");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits4");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits5");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits6");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_budget_credits7");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_credit[7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp3");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp4");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp5");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp6");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_qbpp7");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_qbpp[7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[0][7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[1][7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc0_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc1_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc2_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc3_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc4_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc5_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc6_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_lf_curve_trunc7_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.lf_curve_trunc_var[2][7]);
 	//paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_pred_mode");
 	//SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_pred_mode);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_pmap_shift");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_pmap_shift);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_dict_en");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_dict_en);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_00");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_var_thr0);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_varchk_thd_11");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_var_thr1);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits3");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits4");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits5");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits6");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_budget_credits7");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_credit[7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp3");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp4");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp5");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp6");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_qbpp7");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_qbpp[7]);
 
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var0");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[0][7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var1");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[1][7]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc0_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][0]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc1_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][1]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc2_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][2]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc3_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][3]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc4_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][4]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc5_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][5]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc6_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][6]);
 	paramnode = KMC_CPR_TOP0_node.find_child_by_attribute("Name", "TOP__KMC_CPR_TOP0__reg_hf_curve_trunc7_var2");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.hf_curve_trunc_var[2][7]);
 
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef00_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[0][0]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef01_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[0][1]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef02_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[0][2]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const0_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[0][3]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef10_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[1][0]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef11_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[1][1]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef12_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[1][2]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const1_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[1][3]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef20_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[2][0]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef21_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[2][1]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef22_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[2][2]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const2_h");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.csc_coef[2][3]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef00_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[0][0]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef01_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[0][1]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef02_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[0][2]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const0_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[0][3]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef10_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[1][0]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef11_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[1][1]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef12_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[1][2]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const1_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[1][3]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef20_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[2][0]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef21_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[2][1]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_coef22_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[2][2]);
 	paramnode = IPPRE_node.find_child_by_attribute("Name", "TOP__IPPRE__reg_usr_const2_l");
 	SetAttrValue(paramnode, m_dlgCpr.m_MemcCprParam.icsc_coef[2][3]);


	//PhaseTable
	UINT8 nValue;
	for (int i = 0; i < 64;  i++)
	{
		sprintf_s(st_AttrName, "TOP__kphase__reg_kphase_in_me2_p%02d", i);
		paramnode = kphase_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, m_dlgPhaseTable.m_FilmInfoData.me2_index[i]);

		nValue = (m_dlgPhaseTable.m_FilmInfoData.mc_in_idx[i] << 5) | (m_dlgPhaseTable.m_FilmInfoData.mc_finalPhase[i] << 4) | (m_dlgPhaseTable.m_FilmInfoData.me1_in_idx[i] << 1) + m_dlgPhaseTable.m_FilmInfoData.logo_en[i];
		sprintf_s(st_AttrName, "TOP__kphase__reg_kphase_in_p%02d", i);
		paramnode = kphase_node.find_child_by_attribute("Name", st_AttrName);
		SetAttrValue(paramnode, nValue);
	}
	paramnode = kphase_node.find_child_by_attribute("Name", "TOP__kphase__reg_kphase_lut_sel");
	SetAttrValue(paramnode, m_dlgPhaseTable.kphase_lut_sel);
	paramnode = kphase_node.find_child_by_attribute("Name", "TOP__kphase__reg_kphase_meter_enable");
	SetAttrValue(paramnode, m_dlgPhaseTable.m_FilmInfoData.kphase_meter_enable);

	if(m_docMemc.save_file(dlg.GetPathName()))
	{
		AfxMessageBox(_T("Export Memc Parameter Successed!"));
	}
	else
	{
		AfxMessageBox(_T("Export Memc Parameter Failed!"));
	}
}

void CMemcDlg::OnSetPhaseTable()
{
	m_dlgPhaseTable.ShowWindow(!m_dlgPhaseTable.IsWindowVisible());
}

void CMemcDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	m_dlgPhaseTable.DestroyWindow();
}

void CMemcDlg::OnMEMCSetValue()
{
	SetRegInfo();
	if (g_CFrmConnect->m_bTvConnect) 
	{
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_MEMC,BSL_CMD_WRITE_TUNING_MODULE,&m_drvRegInfo,sizeof(MEMC_DRV_REG_INFO));
		if (!bRet)
		{
			AfxMessageBox("Write MEMC Parameter Failed!");
		}else
		{
			AfxMessageBox("Write MEMC Parameter Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect TV!", MB_ICONERROR);
	}
}

void CMemcDlg::OnMEMCGetValue()
{
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_MEMC, BSL_CMD_READ_TUNING_MODULE, &m_drvRegInfo, sizeof(MEMC_DRV_REG_INFO));
		if (nRet != sizeof(MEMC_DRV_REG_INFO))
		{
			AfxMessageBox("Read MEMC Parameter Failed!");
			return;
		}

		GetParamInfoByReg();
		UpdataUI();
		AfxMessageBox("Read MEMC Parameter Success!");

	}
	else
	{
		AfxMessageBox("Please Connect TV!", MB_ICONERROR);
	}
}
//void CMemcDlg::OnMEMCGetValue()
//{
//	if (g_CFrmConnect->m_bTvConnect) 
//	{
//		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_MEMC, BSL_CMD_READ_TUNING_MODULE, &m_drvRegSingle, sizeof(MEMC_DRV_REG_SINGLE));
//		if (nRet != sizeof(MEMC_DRV_REG_SINGLE))
//		{
//			AfxMessageBox("Read MEMC First Part Parameter Failed!");
//			return;
//		}
//		for(int i=0;i<MEMC_DRV_REG_COUNT_MAX/2;i++){
//			m_drvRegInfo.reg_addr[i] = m_drvRegSingle.reg_addr[i];
//			m_drvRegInfo.reg_bit_start[i] = m_drvRegSingle.reg_bit_start[i];
//			m_drvRegInfo.reg_bit_end[i] = m_drvRegSingle.reg_bit_end[i];
//			m_drvRegInfo.reg_value[i] = m_drvRegSingle.reg_value[i];
//		}
//		nRet = g_CFrmConnect->m_pfReadTuningModule(E_MEMC, BSL_CMD_READ_TUNING_MODULE, &m_drvRegSingle, sizeof(MEMC_DRV_REG_SINGLE));
//		if (nRet != sizeof(MEMC_DRV_REG_SINGLE))
//		{
//			AfxMessageBox("Read MEMC Second Part Parameter Failed!");
//			return;
//		}
//		for(int i=0;i<MEMC_DRV_REG_COUNT_MAX/2;i++){
//			m_drvRegInfo.reg_addr[MEMC_DRV_REG_COUNT_MAX/2+i] = m_drvRegSingle.reg_addr[i];
//			m_drvRegInfo.reg_bit_start[MEMC_DRV_REG_COUNT_MAX/2+i] = m_drvRegSingle.reg_bit_start[i];
//			m_drvRegInfo.reg_bit_end[MEMC_DRV_REG_COUNT_MAX/2+i] = m_drvRegSingle.reg_bit_end[i];
//			m_drvRegInfo.reg_value[MEMC_DRV_REG_COUNT_MAX/2+i] = m_drvRegSingle.reg_value[i];
//		}
//
//		GetParamInfoByReg();
//		UpdataUI();
//		AfxMessageBox("Read MEMC Parameter Success!");
//
//	}
//	else
//	{
//		AfxMessageBox("Please Connect TV!", MB_ICONERROR);
//	}
//}
