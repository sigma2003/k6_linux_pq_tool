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
#include "stdafx.h"
#include "CMemcSubMe2Dlg.h"

CMemcSubMe2Dlg *g_pMemcMe2;

CMemcSubMe2Dlg::CMemcSubMe2Dlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcSubMe2Dlg::IDD, pParent)
{
	g_pMemcMe2 = (CMemcSubMe2Dlg *)this;

	memset(&m_MemcMe2Param, 0, sizeof(m_MemcMe2Param));
	m_MemcMe2Param.dtl_hf_mode = 1; //Addr:0xC0003800 [0]
	m_MemcMe2Param.dtl_hf_shft = 0; //Addr:0xC0003800 [4:1]
	m_MemcMe2Param.dtl_hf_cor = 2;  //Addr:0xC0003800 [12:5]
	m_MemcMe2Param.dtl_hf_limt = 64; //Addr:0xC0003800 [20:13]
	m_MemcMe2Param.dtl_dr_mode = 1;		//Addr:0xC0003804 [0]
	m_MemcMe2Param.dtl_dr_shft = 0;
	m_MemcMe2Param.dtl_dr_cor = 2;
	m_MemcMe2Param.dtl_dr_limt = 128;

	m_MemcMe2Param.ph_mvd_cost_limt = 10; //Addr:0xC0003874 [12:0]
	m_MemcMe2Param.ph_gmvd_cost_limt = 6; //Addr:0xC0003878 [27:15]

	m_MemcMe2Param.ph_mvd_alp_mode = 5;
	m_MemcMe2Param.ph_mvd_dgain_mode = 5;

	m_MemcMe2Param.ph_norm_mode = 0; //Addr:0xC0003800 [23:22]
	m_MemcMe2Param.calc_mon_mode = 1; //Addr:0xC0003800 [29:24]


	m_MemcMe2Param.rmv_hact = 240;//Addr:0xC0003874 [21:13]
	m_MemcMe2Param.rmv_vact = 135;//Addr:0xC0003874 [30:22]
	m_MemcMe2Param.ph_bv2_ofst_sel = 5;//Addr:0xC0003878 [2:0]

	m_MemcMe2Param.dbg_cdd_option = 0; //Addr:0xC0003860 [3:0]
	m_MemcMe2Param.dbg_offset_option = 0; //Addr:0xC0003860 [6:4]
	m_MemcMe2Param.ph_dc_pix_ad_data = 128; //Addr:0xC0003878 [10:3]

	//MVD BLD
	m_MemcMe2Param.mvd_alp_x1 = 0;   //Addr:0xC0003804 [28:21] 
	m_MemcMe2Param.mvd_alp_x2 =12;   //Addr:0xC0003808 [7:0]
	m_MemcMe2Param.mvd_alp_x3 = 28;   //Addr:0xC0003808 [15:8]
	m_MemcMe2Param.mvd_alp_x4 = 133;   //Addr:0xC0003808 [23:16]
	m_MemcMe2Param.mvd_alp_x5 = 207;   //Addr:0xC0003808 [31:24]
	m_MemcMe2Param.mvd_alp_y1 = 22;   //Addr:0xC000380C [5:0]
	m_MemcMe2Param.mvd_alp_y2 = 28;   //Addr:0xC000380C [11:6]
	m_MemcMe2Param.mvd_alp_y3 = 32;   //Addr:0xC000380C [17:12]
	m_MemcMe2Param.mvd_alp_y4 = 32;   //Addr:0xC000380C [23:18]
	m_MemcMe2Param.mvd_alp_y5 = 32;   //Addr:0xC000380C [29:24]
	m_MemcMe2Param.mvd_alp_slope1 = 8;   //Addr:0xC0003810  [8:0]
	m_MemcMe2Param.mvd_alp_slope2 = 3;   //Addr:0xC0003810  [17:9]
	m_MemcMe2Param.mvd_alp_slope3 = 0;   //Addr:0xC0003810  [26:18]
	m_MemcMe2Param.mvd_alp_slope4 = 0;   //Addr:0xC0003814  [8:0]

	//MVD
	m_MemcMe2Param.mvd_cuv_x1 = 0;   //Addr:0xC0003814  [18:9]
	m_MemcMe2Param.mvd_cuv_x2 = 110;   //Addr:0xC0003814  [28:19]
	m_MemcMe2Param.mvd_cuv_x3 = 1003;   //Addr:0xC0003818  [9:0]
	m_MemcMe2Param.mvd_cuv_y1 = 0;   //Addr:0xC0003818  [19:10]
	m_MemcMe2Param.mvd_cuv_y2 = 271;   //Addr:0xC0003818  [29:20]
	m_MemcMe2Param.mvd_cuv_y3 = 853;   //Addr:0xC000381C  [9:0]
	m_MemcMe2Param.mvd_cuv_slope1 = 157;   //Addr:0xC000381C  [22:10]
	m_MemcMe2Param.mvd_cuv_slope2 = 41;   //Addr:0xC0003820  [12:0]

	//MVD DTL GAIN
	m_MemcMe2Param.mvd_dgain_x1 = 0;   //Addr:0xC0003824  [7:0]
	m_MemcMe2Param.mvd_dgain_x2 = 41;   //Addr:0xC0003824  [15:8]
	m_MemcMe2Param.mvd_dgain_x3 = 89;   //Addr:0xC0003824  [23:16]
	m_MemcMe2Param.mvd_dgain_x4 = 130;   //Addr:0xC0003824  [31:24]
	m_MemcMe2Param.mvd_dgain_x5 = 166;   //Addr:0xC0003828  [7:0]
	m_MemcMe2Param.mvd_dgain_y1 = 527;   //Addr:0xC0003828  [17:8]
	m_MemcMe2Param.mvd_dgain_y2 = 484;   //Addr:0xC0003828  [27:18]
	m_MemcMe2Param.mvd_dgain_y3 = 451;   //Addr:0xC000382C  [9:0]
	m_MemcMe2Param.mvd_dgain_y4 = 290;   //Addr:0xC000382C  [19:10]
	m_MemcMe2Param.mvd_dgain_y5 = 95;   //Addr:0xC000382C  [29:20]
	m_MemcMe2Param.mvd_dgain_slope1 = 65502;   //Addr:0xC0003830  [15:0]
	m_MemcMe2Param.mvd_dgain_slope2 = 65514;   //Addr:0xC0003830  [31:16]
	m_MemcMe2Param.mvd_dgain_slope3 = 65410;   //Addr:0xC0003834  [15:0]
	m_MemcMe2Param.mvd_dgain_slope4 = 65362;   //Addr:0xC0003834  [31:16]

	//MVD SAD GAIN
	m_MemcMe2Param.mvd_pgain_x1 = 2;   //Addr:0xC0003838 [9:0] 
	m_MemcMe2Param.mvd_pgain_x2 = 341;   //Addr:0xC0003838 [19:10] 
	m_MemcMe2Param.mvd_pgain_x3 = 522;   //Addr:0xC0003838 [29:20] 
	m_MemcMe2Param.mvd_pgain_y1 = 57;   //Addr:0xC000383C [5:0] 
	m_MemcMe2Param.mvd_pgain_y2 = 0;   //Addr:0xC000383C [11:6] 
	m_MemcMe2Param.mvd_pgain_y3 = 0;   //Addr:0xC000383C [17:12] 
	m_MemcMe2Param.mvd_pgain_slope1 = 509;   //Addr:0xC000383C [26:18] 
	m_MemcMe2Param.mvd_pgain_slope2 = 0;   //Addr:0xC0003840 [8:0]

	//GMVD CNT
	m_MemcMe2Param.gmvd_cnt_x1 = 0;   //Addr:0xC0003840 [20:9]
	m_MemcMe2Param.gmvd_cnt_x2 = 499;   //Addr:0xC0003844 [11:0]
	m_MemcMe2Param.gmvd_cnt_x3 = 999;   //Addr:0xC0003844 [23:12]
	m_MemcMe2Param.gmvd_cnt_y1 = 0;   //Addr:0xC0003848 [7:0]
	m_MemcMe2Param.gmvd_cnt_y2 = 5;   //Addr:0xC0003848 [15:8]
	m_MemcMe2Param.gmvd_cnt_y3 = 8;   //Addr:0xC0003848 [23:16]
	m_MemcMe2Param.gmvd_cnt_slope1 = 0;   //Addr:0xC000384C [10:0]
	m_MemcMe2Param.gmvd_cnt_slope2 = 0;   //Addr:0xC000384C [21:11]

	//GMVD UCF
	m_MemcMe2Param.gmvd_ucf_x1 = 0;   //Addr:0xC0003868 [9:0] 
	m_MemcMe2Param.gmvd_ucf_x2 = 15;   //Addr:0xC0003868 [19:10] 
	m_MemcMe2Param.gmvd_ucf_x3 = 32;   //Addr:0xC0003868 [29:20]
	m_MemcMe2Param.gmvd_ucf_y1 = 8;   //Addr:0xC000386C [7:0]
	m_MemcMe2Param.gmvd_ucf_y2 = 2;   //Addr:0xC000386C [15:8]
	m_MemcMe2Param.gmvd_ucf_y3 = 0;   //Addr:0xC000386C [23:16]
	m_MemcMe2Param.gmvd_ucf_slope1 = 2041;   //Addr:0xC0003870 [10:0]
	m_MemcMe2Param.gmvd_ucf_slope2 = 2046;   //Addr:0xC0003870 [21:11]

	//PVFDIFF
	m_MemcMe2Param.pfvgain_curve_x1 = 0;   //Addr:0xC0003884 [17:8]
	m_MemcMe2Param.pfvgain_curve_x2 = 12;   //Addr:0xC0003884 [27:18]
	m_MemcMe2Param.pfvgain_curve_x3 = 199;   //Addr:0xC0003884 [9:0]
	m_MemcMe2Param.pfvgain_curve_y1 = 0;   //Addr:0xC0003888 [19:10]
	m_MemcMe2Param.pfvgain_curve_y2 = 0;   //Addr:0xC0003888 [29:20]
	m_MemcMe2Param.pfvgain_curve_y3 = 1023;   //Addr:0xC000388C [9:0]
	m_MemcMe2Param.pfvgain_slope1 = 0;//Addr:0xC000388C [20:10]
	m_MemcMe2Param.pfvgain_slope2 = 175;//Addr:0xC000388C [31:21]

	//SEL
	m_MemcMe2Param.bv_sel = 0;//Addr:0xC0003800 [21]
	m_MemcMe2Param.ph_invalid_sel = 3;//Addr:0xC0003890 [22:21]

	//ADAPT COR
	m_MemcMe2Param.ph_adpt_cor_mode = 4;//Addr:0xC000387C [3:0]
	m_MemcMe2Param.ph_adpt_cor_gain0 = 6;//Addr:0xC000387C [11:4]
	m_MemcMe2Param.ph_adpt_cor_gain1 = 12;//Addr:0xC000387C [19:12]
	m_MemcMe2Param.ph_adpt_cor_gain2 = 18;//Addr:0xC000387C [27:20]
	m_MemcMe2Param.ph_adpt_cor_gain3 = 20;//Addr:0xC0003880 [7:0]
	m_MemcMe2Param.ph_adpt_cor_limt = 4; //Addr:0xC0003880 [17:8]

	m_MemcMe2Param.ph_dc_pix_cor_thd = 1; //Addr:0xC0003880 [25:18]
	m_MemcMe2Param.ph_dc_pix_sad_limt = 192; //Addr:0xC0003884 [7:0]
	m_MemcMe2Param.phme_pfvdiff_limit = 512; //Addr:0xC0003890 [12:0]
	m_MemcMe2Param.ofst_pfvdiff_gain = 128; //Addr:0xC0003890 [20:13]

	//DH_PH
	m_MemcMe2Param.vbuf_phase_gain0 = 0; //Addr:0xC0003734 [5:0]
	m_MemcMe2Param.vbuf_phase_gain1 = 59; //Addr:0xC0003734 [11:6]
	m_MemcMe2Param.vbuf_phase_gain2 = 5; //Addr:0xC0003734 [17:12]
	m_MemcMe2Param.vbuf_phase_gain3 = 0; //Addr:0xC0003734 [23:18]
	m_MemcMe2Param.vbuf_phase_gain4 = 0; //Addr:0xC0003734 [29:24]
	m_MemcMe2Param.vbuf_phase_offset0 = 0; //Addr:0xC0003730 [7:1]
	m_MemcMe2Param.vbuf_phase_offset1 = 0; //Addr:0xC0003730 [14:8]
	m_MemcMe2Param.vbuf_phase_offset2 = 0; //Addr:0xC0003730 [21:15]
	m_MemcMe2Param.vbuf_phase_offset3 = 0; //Addr:0xC0003730 [28:22]
	m_MemcMe2Param.vbuf_phase_offset4 = 0; //Addr:0xC0003738 [6:0]

	m_MemcMe2Param.vbuf_pi_obme_mode = 0;  //Addr:0xC000374C [10:9]

}
CMemcSubMe2Dlg::~CMemcSubMe2Dlg()
{
}

BEGIN_MESSAGE_MAP(CMemcSubMe2Dlg,CDialog)
	ON_WM_DESTROY()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_ME2_MVD_BLD, OnME2MvdBld)
	ON_BN_CLICKED(IDC_BUTTON_ME2_MVD_CUV, OnME2Mvd)
	ON_BN_CLICKED(IDC_BUTTON_ME2_MVD_DTL_GAIN, OnME2MvdDtlGain)
	ON_BN_CLICKED(IDC_BUTTON_ME2_MVD_SAD_GAIN, OnME2MvdSadGain)
	ON_BN_CLICKED(IDC_BUTTON_ME2_GMVD_CNT, OnME2GmvdCnt)
	ON_BN_CLICKED(IDC_BUTTON_ME2_GMVD_UCF, OnME2GmvdUcf)
	ON_BN_CLICKED(IDC_BUTTON_ME2_PFVDIFF_CURVE, OnME2PfvDiff)
END_MESSAGE_MAP()

void CMemcSubMe2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

}

void CMemcSubMe2Dlg::UpDataUI()
{
	SetDlgItem();
	m_me2DlgMvdBld.UpDataUI();
	m_me2DlgMvd.UpDataUI();
	m_me2DlgMvdDtlGain.UpDataUI();
	m_me2DlgMvdSadGain.UpDataUI();
	m_me2DlgGmvdCnt.UpDataUI();
}

void CMemcSubMe2Dlg::OnME2MvdBld(){
	m_me2DlgMvdBld.ShowWindow(!m_me2DlgMvdBld.IsWindowVisible());
}

void CMemcSubMe2Dlg::OnME2Mvd(){
	m_me2DlgMvd.ShowWindow(!m_me2DlgMvd.IsWindowVisible());
}

void CMemcSubMe2Dlg::OnME2MvdDtlGain(){
	m_me2DlgMvdDtlGain.ShowWindow(!m_me2DlgMvdDtlGain.IsWindowVisible());
}

void CMemcSubMe2Dlg::OnME2MvdSadGain(){
	m_me2DlgMvdSadGain.ShowWindow(!m_me2DlgMvdSadGain.IsWindowVisible());
}

void CMemcSubMe2Dlg::OnME2GmvdCnt(){
	m_me2DlgGmvdCnt.ShowWindow(!m_me2DlgGmvdCnt.IsWindowVisible());
}
void CMemcSubMe2Dlg::OnME2GmvdUcf(){
	m_me2DlgGmvdUcf.ShowWindow(!m_me2DlgGmvdUcf.IsWindowVisible());
}
void CMemcSubMe2Dlg::OnME2PfvDiff(){
	m_me2DlgPfvDiff.ShowWindow(!m_me2DlgPfvDiff.IsWindowVisible());
}

BOOL CMemcSubMe2Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_me2DlgMvdBld.Create(IDD_DIALOG_MEMC_ME2_MVD_BLD, this);
	m_me2DlgMvd.Create(IDD_DIALOG_MEMC_ME2_MVD, this);
	m_me2DlgMvdDtlGain.Create(IDD_DIALOG_MEMC_ME2_MVD_DTL_GAIN, this);
	m_me2DlgMvdSadGain.Create(IDD_DIALOG_MEMC_ME2_MVD_PSAD_GAIN, this);
	m_me2DlgGmvdCnt.Create(IDD_DIALOG_MEMC_ME2_GMVD_CNT, this);
	m_me2DlgGmvdUcf.Create(IDD_DIALOG_MEMC_ME2_GMVD_UCF, this);
	m_me2DlgPfvDiff.Create(IDD_DIALOG_MEMC_ME2_PFVDIFF, this);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_HF_FLT_SHIFT))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_HF_FLT_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_HF_LIMIT))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_MVD_COST_LIMIT))->SetScrollRange(0,8191,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PIX_AD_DATA))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DBG_CDD_IDX))->SetScrollRange(0,15,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DBG_OFFSET_IDX))->SetScrollRange(0,7,TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DR_FLT_SHIFT))->SetScrollRange(0,15,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DR_FLT_CORING))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DR_LIMIT))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_GMVD_COST_LIMIT))->SetScrollRange(0,8191,TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN0))->SetScrollRange(0,15,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN1))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN2))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN3))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PH_ADPT_COR_LIMIT))->SetScrollRange(0,1023,TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN2))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN3))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PH_ADPT_COR_LIMIT))->SetScrollRange(0,1023,TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PIX_COR_THD))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PIX_SAD_LIMIT))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PFVDIFF_LIMIT))->SetScrollRange(0,8191,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_OFST_PFVDIFF_GAIN))->SetScrollRange(0,255,TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN0))->SetScrollRange(-32,31,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN1))->SetScrollRange(-32,31,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN2))->SetScrollRange(-32,31,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN3))->SetScrollRange(-32,31,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN4))->SetScrollRange(-32,31,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET0))->SetScrollRange(-64,63,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET1))->SetScrollRange(-64,63,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET2))->SetScrollRange(-64,63,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET3))->SetScrollRange(-64,63,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET4))->SetScrollRange(-64,63,TRUE);

	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->AddString(_T("HF-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->AddString(_T("HF-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->AddString(_T("HF-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->AddString(_T("DR-AVG"));

	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_DC_NORM_MODE))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_DC_NORM_MODE))->AddString(_T("1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_DC_NORM_MODE))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_DC_NORM_MODE))->AddString(_T("3"));

	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("6"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("7"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("9"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("10"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("11"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("12"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("13"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("14"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("15"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->AddString(_T("16"));//Need more


	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_VBUF_PI_OBME_MODE))->AddString(_T("4*4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_VBUF_PI_OBME_MODE))->AddString(_T("8*8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_VBUF_PI_OBME_MODE))->AddString(_T("2*2"));

	SetDlgItem();
	return TRUE;
}

void CMemcSubMe2Dlg::SetDlgItem()
{

	((CButton*)GetDlgItem(IDC_RADIO_DTL_HF_MODE_33))->SetCheck(m_MemcMe2Param.dtl_hf_mode == 0);
	((CButton*)GetDlgItem(IDC_RADIO_DTL_HF_MODE_55))->SetCheck(m_MemcMe2Param.dtl_hf_mode == 1);
	((CButton*)GetDlgItem(IDC_RADIO_DTL_DR_MODE_33))->SetCheck(m_MemcMe2Param.dtl_dr_mode == 0);
	((CButton*)GetDlgItem(IDC_RADIO_DTL_DR_MODE_55))->SetCheck(m_MemcMe2Param.dtl_dr_mode == 1);
	((CButton*)GetDlgItem(IDC_RADIO_OFST_BV))->SetCheck(m_MemcMe2Param.bv_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_BV))->SetCheck(m_MemcMe2Param.bv_sel == 1);
	((CButton*)GetDlgItem(IDC_RADIO_INVALID_ZMV))->SetCheck(m_MemcMe2Param.ph_invalid_sel == 0);
	((CButton*)GetDlgItem(IDC_RADIO_INVALID_GMV))->SetCheck(m_MemcMe2Param.ph_invalid_sel == 1);
	((CButton*)GetDlgItem(IDC_RADIO_INVALID_PFV0))->SetCheck(m_MemcMe2Param.ph_invalid_sel == 2);
	((CButton*)GetDlgItem(IDC_RADIO_INVALID_PFV1))->SetCheck(m_MemcMe2Param.ph_invalid_sel == 3);

	

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_HF_FLT_SHIFT))->SetScrollPos(m_MemcMe2Param.dtl_hf_shft);
	SetDlgItemInt(IDC_EDIT_ME2_HF_FLT_SHIFT, m_MemcMe2Param.dtl_hf_shft);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_HF_FLT_CORING))->SetScrollPos(m_MemcMe2Param.dtl_hf_cor);
	SetDlgItemInt(IDC_EDIT_ME2_HF_FLT_CORING, m_MemcMe2Param.dtl_hf_cor);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_HF_LIMIT))->SetScrollPos(m_MemcMe2Param.dtl_hf_limt);
	SetDlgItemInt(IDC_EDIT_ME2_HF_LIMIT, m_MemcMe2Param.dtl_hf_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_MVD_COST_LIMIT))->SetScrollPos(m_MemcMe2Param.ph_mvd_cost_limt);
	SetDlgItemInt(IDC_EDIT_ME2_MVD_COST_LIMIT, m_MemcMe2Param.ph_mvd_cost_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PIX_AD_DATA))->SetScrollPos(m_MemcMe2Param.ph_dc_pix_ad_data);
	SetDlgItemInt(IDC_EDIT_ME2_PIX_AD_DATA, m_MemcMe2Param.ph_dc_pix_ad_data);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DBG_CDD_IDX))->SetScrollPos(m_MemcMe2Param.dbg_cdd_option);
	SetDlgItemInt(IDC_EDIT_ME2_DBG_CDD_IDX, m_MemcMe2Param.dbg_cdd_option);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DBG_OFFSET_IDX))->SetScrollPos(m_MemcMe2Param.dbg_offset_option);
	SetDlgItemInt(IDC_EDIT_ME2_DBG_OFFSET_IDX, m_MemcMe2Param.dbg_offset_option);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DR_FLT_SHIFT))->SetScrollPos(m_MemcMe2Param.dtl_dr_shft);
	SetDlgItemInt(IDC_EDIT_ME2_DR_FLT_SHIFT, m_MemcMe2Param.dtl_dr_shft);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DR_FLT_CORING))->SetScrollPos(m_MemcMe2Param.dtl_dr_cor);
	SetDlgItemInt(IDC_EDIT_ME2_DR_FLT_CORING, m_MemcMe2Param.dtl_dr_cor);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_DR_LIMIT))->SetScrollPos(m_MemcMe2Param.dtl_dr_limt);
	SetDlgItemInt(IDC_EDIT_ME2_DR_LIMIT, m_MemcMe2Param.dtl_dr_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_GMVD_COST_LIMIT))->SetScrollPos(m_MemcMe2Param.ph_gmvd_cost_limt);
	SetDlgItemInt(IDC_EDIT_ME2_GMVD_COST_LIMIT, m_MemcMe2Param.ph_gmvd_cost_limt);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN0))->SetScrollPos(m_MemcMe2Param.ph_adpt_cor_gain0);
	SetDlgItemInt(IDC_EDIT_ME2_ADPT_CORING_GAIN0, m_MemcMe2Param.ph_adpt_cor_gain0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN1))->SetScrollPos(m_MemcMe2Param.ph_adpt_cor_gain1);
	SetDlgItemInt(IDC_EDIT_ME2_ADPT_CORING_GAIN1, m_MemcMe2Param.ph_adpt_cor_gain1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN2))->SetScrollPos(m_MemcMe2Param.ph_adpt_cor_gain2);
	SetDlgItemInt(IDC_EDIT_ME2_ADPT_CORING_GAIN2, m_MemcMe2Param.ph_adpt_cor_gain2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN3))->SetScrollPos(m_MemcMe2Param.ph_adpt_cor_gain3);
	SetDlgItemInt(IDC_EDIT_ME2_ADPT_CORING_GAIN3, m_MemcMe2Param.ph_adpt_cor_gain3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PH_ADPT_COR_LIMIT))->SetScrollPos(m_MemcMe2Param.ph_adpt_cor_limt);
	SetDlgItemInt(IDC_EDIT_ME2_PH_ADPT_COR_LIMIT, m_MemcMe2Param.ph_adpt_cor_limt);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PIX_COR_THD))->SetScrollPos(m_MemcMe2Param.ph_dc_pix_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME2_PIX_COR_THD, m_MemcMe2Param.ph_dc_pix_cor_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PIX_SAD_LIMIT))->SetScrollPos(m_MemcMe2Param.ph_dc_pix_sad_limt);
	SetDlgItemInt(IDC_EDIT_ME2_PIX_SAD_LIMIT, m_MemcMe2Param.ph_dc_pix_sad_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_PFVDIFF_LIMIT))->SetScrollPos(m_MemcMe2Param.phme_pfvdiff_limit);
	SetDlgItemInt(IDC_EDIT_ME2_PFVDIFF_LIMIT, m_MemcMe2Param.phme_pfvdiff_limit);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_OFST_PFVDIFF_GAIN))->SetScrollPos(m_MemcMe2Param.ofst_pfvdiff_gain);
	SetDlgItemInt(IDC_EDIT_ME2_OFST_PFVDIFF_GAIN, m_MemcMe2Param.ofst_pfvdiff_gain);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN0))->SetScrollPos(m_MemcMe2Param.vbuf_phase_gain0);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_GAIN0, m_MemcMe2Param.vbuf_phase_gain0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN1))->SetScrollPos(m_MemcMe2Param.vbuf_phase_gain1);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_GAIN1, m_MemcMe2Param.vbuf_phase_gain1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN2))->SetScrollPos(m_MemcMe2Param.vbuf_phase_gain2);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_GAIN2, m_MemcMe2Param.vbuf_phase_gain2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN3))->SetScrollPos(m_MemcMe2Param.vbuf_phase_gain3);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_GAIN3, m_MemcMe2Param.vbuf_phase_gain3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN4))->SetScrollPos(m_MemcMe2Param.vbuf_phase_gain4);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_GAIN4, m_MemcMe2Param.vbuf_phase_gain4);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET0))->SetScrollPos(m_MemcMe2Param.vbuf_phase_offset0);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_OFFSET0, m_MemcMe2Param.vbuf_phase_offset0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET1))->SetScrollPos(m_MemcMe2Param.vbuf_phase_offset1);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_OFFSET1, m_MemcMe2Param.vbuf_phase_offset1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET2))->SetScrollPos(m_MemcMe2Param.vbuf_phase_offset2);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_OFFSET2, m_MemcMe2Param.vbuf_phase_offset2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET3))->SetScrollPos(m_MemcMe2Param.vbuf_phase_offset3);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_OFFSET3, m_MemcMe2Param.vbuf_phase_offset3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET4))->SetScrollPos(m_MemcMe2Param.vbuf_phase_offset4);
	SetDlgItemInt(IDC_EDIT_ME2_VBUF_PHASE_OFFSET4, m_MemcMe2Param.vbuf_phase_offset4);


	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_BLD_DTL_MODE))->SetCurSel(m_MemcMe2Param.ph_mvd_alp_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_MVD_DTL_GAIN_MODE))->SetCurSel(m_MemcMe2Param.ph_mvd_dgain_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_DC_NORM_MODE))->SetCurSel(m_MemcMe2Param.ph_norm_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_CAL_MON_MODE))->SetCurSel(m_MemcMe2Param.calc_mon_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_ADPT_COR_MODE))->SetCurSel(m_MemcMe2Param.ph_adpt_cor_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME2_VBUF_PI_OBME_MODE))->SetCurSel(m_MemcMe2Param.vbuf_pi_obme_mode);

	SetDlgItemInt(IDC_EDIT_ME2_RMV_HACT, m_MemcMe2Param.rmv_hact);
	SetDlgItemInt(IDC_EDIT_ME2_RMV_VACT, m_MemcMe2Param.rmv_vact);
	SetDlgItemInt(IDC_EDIT_BV2_OFST_SEL, m_MemcMe2Param.ph_bv2_ofst_sel);
	
}


BOOL CMemcSubMe2Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case EN_CHANGE:	
		switch(nCtrlID)
		{
		case IDC_EDIT_ME2_RMV_HACT:
			m_MemcMe2Param.rmv_hact = GetDlgItemInt(IDC_EDIT_ME2_RMV_HACT);
			LIMIT_RANGE(m_MemcMe2Param.rmv_hact, 0, 511);
			break;	
		case IDC_EDIT_ME2_RMV_VACT:
			m_MemcMe2Param.rmv_vact = GetDlgItemInt(IDC_EDIT_ME2_RMV_VACT);
			LIMIT_RANGE(m_MemcMe2Param.rmv_vact, 0, 511);
			break;
		case IDC_EDIT_BV2_OFST_SEL:
			m_MemcMe2Param.ph_bv2_ofst_sel = GetDlgItemInt(IDC_EDIT_BV2_OFST_SEL);
			LIMIT_RANGE(m_MemcMe2Param.ph_bv2_ofst_sel, 0, 7);
			break;
		}
		break;
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_ME2_MVD_BLD_DTL_MODE)
		{
			m_MemcMe2Param.ph_mvd_alp_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME2_MVD_DTL_GAIN_MODE)
		{
			m_MemcMe2Param.ph_mvd_dgain_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME2_DC_NORM_MODE)
		{
			m_MemcMe2Param.ph_norm_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME2_CAL_MON_MODE)
		{
			m_MemcMe2Param.calc_mon_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME2_ADPT_COR_MODE)
		{
			m_MemcMe2Param.ph_adpt_cor_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME2_VBUF_PI_OBME_MODE)
		{
			m_MemcMe2Param.vbuf_pi_obme_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		break;
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_DTL_HF_MODE_33 || nCtrlID == IDC_RADIO_DTL_HF_MODE_55)
		{
			m_MemcMe2Param.dtl_hf_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_DTL_DR_MODE_33 || nCtrlID == IDC_RADIO_DTL_DR_MODE_55)
		{
			m_MemcMe2Param.dtl_dr_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_OFST_BV || nCtrlID == IDC_RADIO_BV)
		{
			m_MemcMe2Param.bv_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		else if(nCtrlID == IDC_RADIO_INVALID_ZMV || nCtrlID == IDC_RADIO_INVALID_GMV || nCtrlID == IDC_RADIO_INVALID_PFV0 || nCtrlID == IDC_RADIO_INVALID_PFV1)
		{
			m_MemcMe2Param.ph_invalid_sel = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();	
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}
BOOL CMemcSubMe2Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMemcSubMe2Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_ME2_HF_FLT_SHIFT:
		m_MemcMe2Param.dtl_hf_shft = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dtl_hf_shft, 0, 15);
		break;
	case IDC_SCROLLBAR_ME2_HF_FLT_CORING:
		m_MemcMe2Param.dtl_hf_cor = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dtl_hf_cor, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_HF_LIMIT:
		m_MemcMe2Param.dtl_hf_limt = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dtl_hf_limt, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_MVD_COST_LIMIT:
		m_MemcMe2Param.ph_mvd_cost_limt = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_mvd_cost_limt, 0, 8191);
		break;
	case IDC_SCROLLBAR_ME2_PIX_AD_DATA:
		m_MemcMe2Param.ph_dc_pix_ad_data = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_dc_pix_ad_data, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_DBG_CDD_IDX:
		m_MemcMe2Param.dbg_cdd_option = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dbg_cdd_option, 0, 15);
		break;
	case IDC_SCROLLBAR_ME2_DBG_OFFSET_IDX:
		m_MemcMe2Param.dbg_offset_option = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dbg_offset_option, 0, 7);
		break;
	case IDC_SCROLLBAR_ME2_DR_FLT_SHIFT:
		m_MemcMe2Param.dtl_dr_shft = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dtl_dr_shft, 0, 15);
		break;
	case IDC_SCROLLBAR_ME2_DR_FLT_CORING:
		m_MemcMe2Param.dtl_dr_cor = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dtl_dr_cor, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_DR_LIMIT:
		m_MemcMe2Param.dtl_dr_limt = iPos;
		LIMIT_RANGE(m_MemcMe2Param.dtl_dr_limt, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_GMVD_COST_LIMIT:
		m_MemcMe2Param.ph_gmvd_cost_limt = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_gmvd_cost_limt, 0, 8191);
		break;
	case IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN0:
		m_MemcMe2Param.ph_adpt_cor_gain0 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_adpt_cor_gain0, 0, 15);
		break;
	case IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN1:
		m_MemcMe2Param.ph_adpt_cor_gain1 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_adpt_cor_gain1, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN2:
		m_MemcMe2Param.ph_adpt_cor_gain2 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_adpt_cor_gain2, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_ADPT_CORING_GAIN3:
		m_MemcMe2Param.ph_adpt_cor_gain3 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_adpt_cor_gain3, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_PH_ADPT_COR_LIMIT:
		m_MemcMe2Param.ph_adpt_cor_limt = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_adpt_cor_limt, 0, 1023);
		break;
	case IDC_SCROLLBAR_ME2_PIX_COR_THD:
		m_MemcMe2Param.ph_dc_pix_cor_thd = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_dc_pix_cor_thd, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_PIX_SAD_LIMIT:
		m_MemcMe2Param.ph_dc_pix_sad_limt = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ph_dc_pix_sad_limt, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_PFVDIFF_LIMIT:
		m_MemcMe2Param.phme_pfvdiff_limit = iPos;
		LIMIT_RANGE(m_MemcMe2Param.phme_pfvdiff_limit, 0, 8191);
		break;
	case IDC_SCROLLBAR_ME2_OFST_PFVDIFF_GAIN:
		m_MemcMe2Param.ofst_pfvdiff_gain = iPos;
		LIMIT_RANGE(m_MemcMe2Param.ofst_pfvdiff_gain, 0, 255);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN0:
		m_MemcMe2Param.vbuf_phase_gain0 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_gain0, -32, 31);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN1:
		m_MemcMe2Param.vbuf_phase_gain1 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_gain1, 0, 15, -32, 31);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN2:
		m_MemcMe2Param.vbuf_phase_gain2 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_gain2, -32, 31);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN3:
		m_MemcMe2Param.vbuf_phase_gain3 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_gain3, -32, 31);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_GAIN4:
		m_MemcMe2Param.vbuf_phase_gain4 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_gain4, -32, 31);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET0:
		m_MemcMe2Param.vbuf_phase_offset0 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_offset0, -64, 63);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET1:
		m_MemcMe2Param.vbuf_phase_offset1 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_offset1, -64, 63);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET2:
		m_MemcMe2Param.vbuf_phase_offset2 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_offset2, -64, 63);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET3:
		m_MemcMe2Param.vbuf_phase_offset3 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_offset3, -64, 63);
		break;
	case IDC_SCROLLBAR_ME2_VBUF_PHASE_OFFSET4:
		m_MemcMe2Param.vbuf_phase_offset4 = iPos;
		LIMIT_RANGE(m_MemcMe2Param.vbuf_phase_offset4, -64, 63);
		break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CMemcSubMe2Dlg::OnDestroy() 
{
	CDialog::OnDestroy();
	m_me2DlgMvdBld.DestroyWindow();
	m_me2DlgMvd.DestroyWindow();
	m_me2DlgMvdDtlGain.DestroyWindow();
	m_me2DlgMvdSadGain.DestroyWindow();
	m_me2DlgGmvdCnt.DestroyWindow();
	m_me2DlgGmvdUcf.DestroyWindow();
	m_me2DlgPfvDiff.DestroyWindow();
}