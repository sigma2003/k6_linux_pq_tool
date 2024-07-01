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
// LocalDimming.cpp : implementation file

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LocalDimmingDlg.h"
//#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int m_nCSCSpinID[3][3] =	{{IDC_SPIN_LOCALDIMMING_CSC_COEF_00, IDC_SPIN_LOCALDIMMING_CSC_COEF_01, IDC_SPIN_LOCALDIMMING_CSC_COEF_02},
{IDC_SPIN_LOCALDIMMING_CSC_COEF_10, IDC_SPIN_LOCALDIMMING_CSC_COEF_11, IDC_SPIN_LOCALDIMMING_CSC_COEF_12},
{IDC_SPIN_LOCALDIMMING_CSC_COEF_20, IDC_SPIN_LOCALDIMMING_CSC_COEF_21, IDC_SPIN_LOCALDIMMING_CSC_COEF_22}};

int m_nCSCEditID[3][3] =	{{IDC_EDIT_LOCALDIMMING_CSC_COEF_00, IDC_EDIT_LOCALDIMMING_CSC_COEF_01, IDC_EDIT_LOCALDIMMING_CSC_COEF_02},
{IDC_EDIT_LOCALDIMMING_CSC_COEF_10, IDC_EDIT_LOCALDIMMING_CSC_COEF_11, IDC_EDIT_LOCALDIMMING_CSC_COEF_12},
{IDC_EDIT_LOCALDIMMING_CSC_COEF_20, IDC_EDIT_LOCALDIMMING_CSC_COEF_21, IDC_EDIT_LOCALDIMMING_CSC_COEF_22}};

int m_nCSCCONSTSpinID[3] =	{IDC_SPIN_LOCALDIMMING_CSC_COEF_CONST0, IDC_SPIN_LOCALDIMMING_CSC_COEF_CONST1, IDC_SPIN_LOCALDIMMING_CSC_COEF_CONST2};
int m_nCSCCONSTEditID[3] =	{IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST0, IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST1, IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST2};
LocalDimmingDlg *g_LocalDimming;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog

LocalDimmingDlg::LocalDimmingDlg(CWnd* pParent /*=NULL*/)
: CDialog(LocalDimmingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(HDR)
//	m_LocalDimming_Sync = FALSE;
	//}}AFX_DATA_INIT
	g_LocalDimming = (LocalDimmingDlg *)this;
	InitialLocalDimmingData();
	//InitDocLDXml();
}

LocalDimmingDlg::~LocalDimmingDlg()
{
	
}

//void LocalDimmingDlg::InitDocLDXml()
//{
//	// Get XML Template
//	char g_szMemcXmlPath[MAX_PATH];
//	GetExeFilePath(g_szMemcXmlPath, "", MAX_PATH);
//	_tcscat(g_szMemcXmlPath,_T("\\template\\LocalDimming.xml"));
//
//	if (!m_docLocalDimming.load_file(g_szMemcXmlPath)) 
//	{ //加载xml文件
//		AfxMessageBox(_T("Load LocalDimming Xml Fail"));
//	}
//}

void LocalDimmingDlg::InitialLocalDimmingData()
{
	m_LoacalDimmingCommn.lDParam.bl_zone_hor_num = 19;
	m_LoacalDimmingCommn.lDParam.bl_zone_ver_num = 17;
	m_LoacalDimmingCommn.lDParam.large_psf_ver_num = 31;
	m_LoacalDimmingCommn.lDParam.large_psf_hor_num = 35;
	m_LoacalDimmingCommn.lDParam.local_hist_hor_num = 15;
	m_LoacalDimmingCommn.lDParam.local_hist_ver_num = 17;


	m_LoacalDimmingCommn.lDParam.hist_zone_width = 57;
	m_LoacalDimmingCommn.lDParam.hist_zone_height = 44;
	m_LoacalDimmingCommn.lDParam.offset_x = 316;    //
	m_LoacalDimmingCommn.lDParam.offset_y = 3;//
	m_LoacalDimmingCommn.lDParam.img_width = 859;
	m_LoacalDimmingCommn.lDParam.img_height = 749;


	m_LoacalDimmingCommn.lDParam.hist_bin = 64;
	m_LoacalDimmingCommn.lDParam.cdf_threshold0 = 36;
	m_LoacalDimmingCommn.lDParam.cdf_threshold1 = 20;
	m_LoacalDimmingCommn.lDParam.cdf_threshold2 = 21;
	m_LoacalDimmingCommn.lDParam.cdf_threshold3 = 21;
	m_LoacalDimmingCommn.lDParam.integration_factor = 1;     //
	m_LoacalDimmingCommn.lDParam.hist_filter_en = 0;
	m_LoacalDimmingCommn.lDParam.hist_filter_number = 3;
	m_LoacalDimmingCommn.lDParam.cdf_threshold_max = 255;
	m_LoacalDimmingCommn.lDParam.threshold_clip_rate = 2;


	m_LoacalDimmingCommn.lDParam.light_level_bit = 6;
	m_LoacalDimmingCommn.lDParam.day_night_threshold = 32;
	m_LoacalDimmingCommn.lDParam.slope_speed = 96;
	m_LoacalDimmingCommn.lDParam.slope_strength = 0;
	m_LoacalDimmingCommn.lDParam.conv_stage2_number = 1;
	m_LoacalDimmingCommn.lDParam.level_adj_stage1_number = 1;
	m_LoacalDimmingCommn.lDParam.lvl_adj_min_light = 2;
	m_LoacalDimmingCommn.lDParam.lvl_adj_max_light = 4000;
	m_LoacalDimmingCommn.lDParam.gain_correct = 1024;
	m_LoacalDimmingCommn.lDParam.gain_adj = 1024;
	m_LoacalDimmingCommn.lDParam.pxl_ver_step = 383;
	m_LoacalDimmingCommn.lDParam.pxl_hor_step = 296;	
	m_LoacalDimmingCommn.lDParam.large_convolution_option = 0;
	m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode = 1;
	m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel = 0;
	m_LoacalDimmingCommn.lDParam.ddr_delay_frame_select = 1;
	m_LoacalDimmingCommn.lDParam.bl_default_val = 2048;
	m_LoacalDimmingCommn.lDParam.cpr_frame_buffer_format = 2;

	m_LoacalDimmingCommn.lDParam.lvl_adj_max_light_en = 1; 
	m_LoacalDimmingCommn.lDParam.bl_dwnsc_mode = 0;
	m_LoacalDimmingCommn.lDParam.slope_limit_en = 1;	
	m_LoacalDimmingCommn.lDParam.lvl_adj_en = 1;
	m_LoacalDimmingCommn.lDParam.gain_correct_en = 0;
	m_LoacalDimmingCommn.lDParam.dithering_en = 1;
	m_LoacalDimmingCommn.lDParam.lpsf_compression_en = 1;

	m_LoacalDimmingCommn.lDParam.CPR_en = 0;
	m_LoacalDimmingCommn.lDParam.g2l_en = 1;
	m_LoacalDimmingCommn.lDParam.pixel_comp_en = 1;
	m_LoacalDimmingCommn.lDParam.convert_en = 1;
	m_LoacalDimmingCommn.lDParam.DDR_bypass_mode = 0;
	m_LoacalDimmingCommn.lDParam.scene_change_flag = 0;
	m_LoacalDimmingCommn.lDParam.stage3_en = 1;
	
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][0] = 4096;
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][1] = 0;
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][2] = 6450;
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[0] = -806;
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][0] = 4096;
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][1] = -767;
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][2] = -1917;
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[1] = 335;
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][0] = 4096;
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][1] = 7601;
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][2] = 0;
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[2] = -950;
}

void LocalDimmingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)
//	DDX_Control(pDX, IDC_TAB_HDR, m_HDR);
	//DDX_Check(pDX, IDC_CHECK_HDR_SYNC, m_Hdr_Sync);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(LocalDimmingDlg, CDialog)
//{{AFX_MSG_MAP(HDR)
	ON_WM_HSCROLL()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_LOCALDIMMING_EXPORT, OnBtnLocalDimmingSaveParam)
	ON_BN_CLICKED(IDC_BTN_LOCALDIMMING_IMPORT, OnBtnLocalDimmingLoadParam)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnBtnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnBtnGetValue)
	ON_BN_CLICKED(IDC_BUTTON_LOCALDIMMING_WRITEXML, OnBTNWriteXml)
	ON_BN_CLICKED(IDC_BUTTON_LOCALDIMMING_READXML, OnBTNReadXml)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_00, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_01, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_02, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_10, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_20, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_22, OnDeltaposSpin)
	
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_CONST0, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_CONST1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LOCALDIMMING_CSC_COEF_CONST2, OnDeltaposSpin)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers


BOOL LocalDimmingDlg::OnInitDialog() 
{	
	CDialog::OnInitDialog();

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_BL_HOR_NUM))->SetScrollRange(1, 64, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_BL_VER_NUM))->SetScrollRange(1, 32, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_PSF_HOR_NUM))->SetScrollRange(1, 64*2+3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LGRGE_PSF_VER_NUM))->SetScrollRange(1, 32*2+3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_HOR_NUM))->SetScrollRange(1, 64, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_VER_NUM))->SetScrollRange(1, 32, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_WIDTH))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_HEIGHT))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_IMG_WIDTH))->SetScrollRange(1, 7680, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_IMG_HEIGHT))->SetScrollRange(1, 4320, TRUE);
	
//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_BIN))->SetScrollRange(32, 256, TRUE);
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("32"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("64"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("96"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("128"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("160"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("192"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("224"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->AddString(_T("256"));
	((CComboBox*)GetDlgItem(IDC_COMBO_LOCALDIMMING_HIST_BIN))->SetCurSel(1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD3))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_INTERGRATION_FACTOR))->SetScrollRange(0, 5, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_FILTER_NUMBER))->SetScrollRange(3, 4, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD_MAX))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_THRESHOLD_CLIP_RATE))->SetScrollRange(0, 7, TRUE);


	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LIGHT_LEVEL_BIT))->SetScrollRange(0, 10, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DAY_NIGHT_THRESHOLD))->SetScrollRange(1, 64, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_SLOPE_SPEED))->SetScrollRange(0, 128, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_SLOPE_STRENGTH))->SetScrollRange(0, 32, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_STAGE2_NUMBER))->SetScrollRange(1, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_ADJ_STAGE1_NUMBER))->SetScrollRange(1, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MIN_LIGHT))->SetScrollRange(2, 5, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MAX_LIGHT))->SetScrollRange(2048, 4096, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_GAIN_CORRECT))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_GAIN_ADJ))->SetScrollRange(0, 4095, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_PIXEL_VER_STEP))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_PIXEL_HOR_STEP))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_CONVOLUTION_OPTION))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_LPF_MODE))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_STG2_SEL))->SetScrollRange(0, 7, TRUE);
	//((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DDR_DELAY_FRAME_SELECT))->SetScrollRange(0, 1, TRUE);
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT))->AddString(_T("YUV444"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT))->AddString(_T("YUV422"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT))->AddString(_T("YUV420"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT))->AddString(_T("RGB"));
	((CComboBox*)GetDlgItem(IDC_COMBO_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT))->SetCurSel(2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DEFAULT_VALUE))->SetScrollRange(0, 0xffff, TRUE);
//	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT))->SetScrollRange(0, 3, TRUE);
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_DDR_DELAY_FRAME_SELECT))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_LOCALDIMMING_DDR_DELAY_FRAME_SELECT))->AddString(_T("1"));
	((CComboBox*)GetDlgItem(IDC_COMBO_LOCALDIMMING_DDR_DELAY_FRAME_SELECT))->SetCurSel(1);

	SetDlgItem();

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void LocalDimmingDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_LOCALDIMMING_BL_HOR_NUM:
		m_LoacalDimmingCommn.lDParam.bl_zone_hor_num = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.bl_zone_hor_num, 1, 64);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_BL_VER_NUM:
		m_LoacalDimmingCommn.lDParam.bl_zone_ver_num = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.bl_zone_ver_num, 1, 32);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LARGE_PSF_HOR_NUM:
		m_LoacalDimmingCommn.lDParam.large_psf_hor_num = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.large_psf_hor_num, 1, 64*2 + 3);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LARGE_PSF_VER_NUM:
		m_LoacalDimmingCommn.lDParam.large_psf_ver_num = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.large_psf_ver_num, 1, 32*2 + 3);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_HOR_NUM:
		m_LoacalDimmingCommn.lDParam.local_hist_hor_num = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.local_hist_hor_num, 1, 64);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_VER_NUM:
		m_LoacalDimmingCommn.lDParam.local_hist_ver_num = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.local_hist_ver_num, 1, 32);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_WIDTH:
		m_LoacalDimmingCommn.lDParam.hist_zone_width = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.hist_zone_width, 0, 1023);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_HEIGHT:
		m_LoacalDimmingCommn.lDParam.hist_zone_height = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.hist_zone_height, 0, 1023);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_IMG_WIDTH:
		m_LoacalDimmingCommn.lDParam.img_width = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.img_width, 0, 7680);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_IMG_HEIGHT:
		m_LoacalDimmingCommn.lDParam.img_height = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.img_height, 0, 4320);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD0:
		m_LoacalDimmingCommn.lDParam.cdf_threshold0 = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.cdf_threshold0, 0, 255);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD1:
		m_LoacalDimmingCommn.lDParam.cdf_threshold1 = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.cdf_threshold1, 0, 255);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD2:
		m_LoacalDimmingCommn.lDParam.cdf_threshold2 = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.cdf_threshold2, 0, 255);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD3:
		m_LoacalDimmingCommn.lDParam.cdf_threshold3 = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.cdf_threshold3, 0, 255);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD_MAX:
		m_LoacalDimmingCommn.lDParam.cdf_threshold_max = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.cdf_threshold_max, 0, 255);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_THRESHOLD_CLIP_RATE:
		m_LoacalDimmingCommn.lDParam.threshold_clip_rate = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.threshold_clip_rate, 0, 7);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_HIST_FILTER_NUMBER:
		m_LoacalDimmingCommn.lDParam.hist_filter_number = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.hist_filter_number, 3, 4);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_INTERGRATION_FACTOR:
		m_LoacalDimmingCommn.lDParam.integration_factor = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.integration_factor, 0, 5);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_LIGHT_LEVEL_BIT:
		m_LoacalDimmingCommn.lDParam.light_level_bit = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.light_level_bit, 0, 10);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_DAY_NIGHT_THRESHOLD:
		m_LoacalDimmingCommn.lDParam.day_night_threshold = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.day_night_threshold, 1, 64);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_SLOPE_SPEED:
		m_LoacalDimmingCommn.lDParam.slope_speed = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.slope_speed, 0, 128);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_SLOPE_STRENGTH:
		m_LoacalDimmingCommn.lDParam.slope_strength = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.slope_strength, 0, 32);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_ADJ_STAGE1_NUMBER:
		m_LoacalDimmingCommn.lDParam.level_adj_stage1_number = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.level_adj_stage1_number, 1, 3);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_STAGE2_NUMBER:
		m_LoacalDimmingCommn.lDParam.conv_stage2_number = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.conv_stage2_number, 1, 3);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MIN_LIGHT:
		m_LoacalDimmingCommn.lDParam.lvl_adj_min_light = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.lvl_adj_min_light, 2, 5);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MAX_LIGHT:
		m_LoacalDimmingCommn.lDParam.lvl_adj_max_light = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.lvl_adj_max_light, 2048, 4096);
		break;

	case IDC_SCROLLBAR_LOCALDIMMING_GAIN_CORRECT:
		m_LoacalDimmingCommn.lDParam.gain_correct = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.gain_correct, 0, 4095);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_GAIN_ADJ:
		m_LoacalDimmingCommn.lDParam.gain_adj = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.gain_adj, 0, 4095);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_PIXEL_VER_STEP:
		m_LoacalDimmingCommn.lDParam.pxl_ver_step = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.pxl_ver_step, 0, 1023);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_PIXEL_HOR_STEP:
		m_LoacalDimmingCommn.lDParam.pxl_hor_step = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.pxl_hor_step, 0, 1023);

	case IDC_SCROLLBAR_LOCALDIMMING_LARGE_CONVOLUTION_OPTION:
		m_LoacalDimmingCommn.lDParam.large_convolution_option = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.large_convolution_option, 0, 3);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_LPF_MODE:
		m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode, 0, 3);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_STG2_SEL:
		m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel, 0, 7);
		break;
		
	case IDC_SCROLLBAR_LOCALDIMMING_DEFAULT_VALUE:
		m_LoacalDimmingCommn.lDParam.bl_default_val = iPos;
		LIMIT_RANGE(m_LoacalDimmingCommn.lDParam.bl_default_val, 0, 0xffff);
		break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL LocalDimmingDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_LOCALDIMMING_HIST_BIN)
		{
			m_LoacalDimmingCommn.lDParam.hist_bin = (((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel() + 1) * 32;
			
		}
		else if (nCtrlID == IDC_COMBO_LOCALDIMMING_CPR_FRAME_BUFFER_FORMAT)
		{
			m_LoacalDimmingCommn.lDParam.cpr_frame_buffer_format = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_LOCALDIMMING_DDR_DELAY_FRAME_SELECT)
		{
			m_LoacalDimmingCommn.lDParam.ddr_delay_frame_select = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		break;
	case EN_CHANGE:
		if(nCtrlID == IDC_EDIT_LOCALDIMMING_BL_HOR_NUM)
		{
			m_LoacalDimmingCommn.lDParam.bl_zone_hor_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_BL_HOR_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.bl_zone_hor_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_BL_VER_NUM)
		{
			m_LoacalDimmingCommn.lDParam.bl_zone_ver_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_BL_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.bl_zone_ver_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LARGE_PSF_VER_NUM)
		{
			m_LoacalDimmingCommn.lDParam.large_psf_ver_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_PSF_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_psf_ver_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LARGE_PSF_HOR_NUM)
		{
			m_LoacalDimmingCommn.lDParam.large_psf_hor_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_EDIT_LOCALDIMMING_LARGE_PSF_HOR_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_psf_hor_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LARGE_PSF_VER_NUM)
		{
			m_LoacalDimmingCommn.lDParam.large_psf_ver_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_PSF_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_psf_ver_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LOCAL_HIST_HOR_NUM)
		{
			m_LoacalDimmingCommn.lDParam.local_hist_hor_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_HOR_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.local_hist_hor_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LOCAL_HIST_VER_NUM)
		{
			m_LoacalDimmingCommn.lDParam.local_hist_ver_num = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.local_hist_ver_num);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_HIST_ZONE_WIDTH)
		{
			m_LoacalDimmingCommn.lDParam.hist_zone_width = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_WIDTH))->SetScrollPos(m_LoacalDimmingCommn.lDParam.hist_zone_width);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_HIST_ZONE_HEIGHT)
		{
			m_LoacalDimmingCommn.lDParam.hist_zone_height = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_HEIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.hist_zone_height);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_IMG_WIDTH)
		{
			m_LoacalDimmingCommn.lDParam.img_width = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_IMG_WIDTH))->SetScrollPos(m_LoacalDimmingCommn.lDParam.img_width);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_IMG_HEIGHT)
		{
			m_LoacalDimmingCommn.lDParam.img_height = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_IMG_HEIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.img_height);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LIGHT_LEVEL_BIT)
		{
			m_LoacalDimmingCommn.lDParam.light_level_bit = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LIGHT_LEVEL_BIT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.light_level_bit);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_DAY_NIGHT_THRESHOLD)
		{
			m_LoacalDimmingCommn.lDParam.day_night_threshold = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DAY_NIGHT_THRESHOLD))->SetScrollPos(m_LoacalDimmingCommn.lDParam.day_night_threshold);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_SLOPE_SPEED)
		{
			m_LoacalDimmingCommn.lDParam.slope_speed = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_SLOPE_SPEED))->SetScrollPos(m_LoacalDimmingCommn.lDParam.slope_speed);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_SLOPE_STRENGTH)
		{
			m_LoacalDimmingCommn.lDParam.slope_strength = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_SLOPE_STRENGTH))->SetScrollPos(m_LoacalDimmingCommn.lDParam.slope_strength);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_ADJ_STAGE1_NUMBER)
		{
			m_LoacalDimmingCommn.lDParam.level_adj_stage1_number = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_ADJ_STAGE1_NUMBER))->SetScrollPos(m_LoacalDimmingCommn.lDParam.level_adj_stage1_number);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_STAGE2_NUMBER)
		{
			m_LoacalDimmingCommn.lDParam.conv_stage2_number = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_STAGE2_NUMBER))->SetScrollPos(m_LoacalDimmingCommn.lDParam.conv_stage2_number);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LVL_ADJ_MIN_LIGHT)
		{
			m_LoacalDimmingCommn.lDParam.lvl_adj_min_light = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MIN_LIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_min_light);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LVL_ADJ_MAX_LIGHT)
		{
			m_LoacalDimmingCommn.lDParam.lvl_adj_max_light = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MAX_LIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_max_light);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_GAIN_CORRECT)
		{
			m_LoacalDimmingCommn.lDParam.gain_correct = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_GAIN_CORRECT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.gain_correct);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_GAIN_ADJ)
		{
			m_LoacalDimmingCommn.lDParam.gain_adj = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_GAIN_ADJ))->SetScrollPos(m_LoacalDimmingCommn.lDParam.gain_adj);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_PXL_VER_STEP)
		{
			m_LoacalDimmingCommn.lDParam.pxl_ver_step = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_PIXEL_VER_STEP))->SetScrollPos(m_LoacalDimmingCommn.lDParam.pxl_ver_step);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_PXL_HOR_STEP)
		{
			m_LoacalDimmingCommn.lDParam.pxl_hor_step = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_PIXEL_HOR_STEP))->SetScrollPos(m_LoacalDimmingCommn.lDParam.pxl_hor_step);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LARGE_CONVOLUTION_OPTION)
		{
			m_LoacalDimmingCommn.lDParam.large_convolution_option = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_CONVOLUTION_OPTION))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_convolution_option);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LVL_ADJ_LPF_MODE)
		{
			m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_LPF_MODE))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_LVL_ADJ_STG2_SEL)
		{
			m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_STG2_SEL))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_DEFAULT_VALUE)
		{
			m_LoacalDimmingCommn.lDParam.bl_default_val = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DEFAULT_VALUE))->SetScrollPos(m_LoacalDimmingCommn.lDParam.bl_default_val);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD0)
		{
			m_LoacalDimmingCommn.lDParam.cdf_threshold0 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD0))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold0);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD1)
		{
			m_LoacalDimmingCommn.lDParam.cdf_threshold1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD1))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold1);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD2)
		{
			m_LoacalDimmingCommn.lDParam.cdf_threshold2 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD2))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold2);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD3)
		{
			m_LoacalDimmingCommn.lDParam.cdf_threshold3 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD3))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold3);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD_MAX)
		{
			m_LoacalDimmingCommn.lDParam.cdf_threshold_max = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD_MAX))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold_max);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_THRESHOLD_CLIP_RATE)
		{
			m_LoacalDimmingCommn.lDParam.threshold_clip_rate = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_THRESHOLD_CLIP_RATE))->SetScrollPos(m_LoacalDimmingCommn.lDParam.threshold_clip_rate);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_HIST_FILTER_NUMBER)
		{
			m_LoacalDimmingCommn.lDParam.hist_filter_number = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_FILTER_NUMBER))->SetScrollPos(m_LoacalDimmingCommn.lDParam.hist_filter_number);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_INTERGRATION_FACTOR)
		{
			m_LoacalDimmingCommn.lDParam.integration_factor = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_INTERGRATION_FACTOR))->SetScrollPos(m_LoacalDimmingCommn.lDParam.integration_factor);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_00)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[0][0] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_01)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[0][1] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_02)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[0][2] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_10)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[1][0] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_11)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[1][1] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_12)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[1][2] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_20)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[2][0] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_21)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[2][1] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_22)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef[2][2] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST0)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef_const[0] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST1)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef_const[1] = GetDlgItemInt(nCtrlID);
		}
		else if(nCtrlID == IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST2)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef_const[2] = GetDlgItemInt(nCtrlID);
		}
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_BL_DWNSC_MODE)
		{
			m_LoacalDimmingCommn.lDParam.bl_dwnsc_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_CPR_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.CPR_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_GAMMA2LINEAR_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.g2l_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_LPSF_COMPRESSION_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.lpsf_compression_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_SPSF_COMPRESSION_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.spsf_compression_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_CONVERT_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.convert_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_SCENE_CHANGE_FLAGE)
		{
			m_LoacalDimmingCommn.lDParam.scene_change_flag = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_STAGE3_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.stage3_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_PIXEL_COMP_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.pixel_comp_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_DDR_BYPASS_MODE)
		{
			m_LoacalDimmingCommn.lDParam.DDR_bypass_mode = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_DITHERING_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.dithering_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_HIST_FILTER_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.hist_filter_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_LVL_ADJ_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.lvl_adj_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_LVL_ADJ_MAX_LIGHT_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.lvl_adj_max_light_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_SLOPE_LIMIT_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.slope_limit_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		else if (nCtrlID == IDC_CHECK_LOCALDIMMING_GAIN_CORRECT_ENABLE)
		{
			m_LoacalDimmingCommn.lDParam.gain_correct_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck()?TRUE:FALSE;
		}
		break;
	}	
	return CDialog::OnCommand(wParam, lParam);
}

void LocalDimmingDlg::SetDlgItem()
{
	//ENABLE
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_LVL_ADJ_MAX_LIGHT_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.lvl_adj_max_light_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_BL_DWNSC_MODE))->SetCheck(m_LoacalDimmingCommn.lDParam.bl_dwnsc_mode);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_SLOPE_LIMIT_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.slope_limit_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_LVL_ADJ_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.lvl_adj_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_GAIN_CORRECT_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.gain_correct_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_DITHERING_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.dithering_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_LPSF_COMPRESSION_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.lpsf_compression_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_SPSF_COMPRESSION_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.spsf_compression_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_CPR_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.CPR_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_GAMMA2LINEAR_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.g2l_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_PIXEL_COMP_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.pixel_comp_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_CONVERT_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.convert_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_DDR_BYPASS_MODE))->SetCheck(m_LoacalDimmingCommn.lDParam.DDR_bypass_mode);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_SCENE_CHANGE_FLAGE))->SetCheck(m_LoacalDimmingCommn.lDParam.scene_change_flag);
	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_STAGE3_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.stage3_en);

	
	//CSC
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_00, m_LoacalDimmingCommn.lDParam.Csc_coef[0][0]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_01, m_LoacalDimmingCommn.lDParam.Csc_coef[0][1]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_02, m_LoacalDimmingCommn.lDParam.Csc_coef[0][2]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_10, m_LoacalDimmingCommn.lDParam.Csc_coef[1][0]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_11, m_LoacalDimmingCommn.lDParam.Csc_coef[1][1]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_12, m_LoacalDimmingCommn.lDParam.Csc_coef[1][2]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_20, m_LoacalDimmingCommn.lDParam.Csc_coef[2][0]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_21, m_LoacalDimmingCommn.lDParam.Csc_coef[2][1]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_22, m_LoacalDimmingCommn.lDParam.Csc_coef[2][2]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST0, m_LoacalDimmingCommn.lDParam.Csc_coef_const[0]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST1, m_LoacalDimmingCommn.lDParam.Csc_coef_const[1]);
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CSC_COEF_CONST2, m_LoacalDimmingCommn.lDParam.Csc_coef_const[2]);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_BL_HOR_NUM, m_LoacalDimmingCommn.lDParam.bl_zone_hor_num);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_BL_HOR_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.bl_zone_hor_num);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_BL_VER_NUM, m_LoacalDimmingCommn.lDParam.bl_zone_ver_num);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_BL_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.bl_zone_ver_num);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LARGE_PSF_HOR_NUM, m_LoacalDimmingCommn.lDParam.large_psf_hor_num);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_PSF_HOR_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_psf_hor_num);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LARGE_PSF_VER_NUM, m_LoacalDimmingCommn.lDParam.large_psf_ver_num);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LGRGE_PSF_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_psf_ver_num);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LOCAL_HIST_HOR_NUM, m_LoacalDimmingCommn.lDParam.local_hist_hor_num);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_HOR_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.local_hist_hor_num);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LOCAL_HIST_VER_NUM, m_LoacalDimmingCommn.lDParam.local_hist_ver_num);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LOCAL_HIST_VER_NUM))->SetScrollPos(m_LoacalDimmingCommn.lDParam.local_hist_ver_num);



	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_HIST_ZONE_HEIGHT, m_LoacalDimmingCommn.lDParam.hist_zone_height);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_HEIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.hist_zone_height);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_HIST_ZONE_WIDTH, m_LoacalDimmingCommn.lDParam.hist_zone_width);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_ZONE_WIDTH))->SetScrollPos(m_LoacalDimmingCommn.lDParam.hist_zone_width);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_IMG_HEIGHT, m_LoacalDimmingCommn.lDParam.img_height);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_IMG_HEIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.img_height);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_IMG_WIDTH, m_LoacalDimmingCommn.lDParam.img_width);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_IMG_WIDTH))->SetScrollPos(m_LoacalDimmingCommn.lDParam.img_width);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD0, m_LoacalDimmingCommn.lDParam.cdf_threshold0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD0))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold0);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD1, m_LoacalDimmingCommn.lDParam.cdf_threshold1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD1))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold1);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD2, m_LoacalDimmingCommn.lDParam.cdf_threshold2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD2))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold2);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD3, m_LoacalDimmingCommn.lDParam.cdf_threshold3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD3))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold3);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_INTERGRATION_FACTOR, m_LoacalDimmingCommn.lDParam.integration_factor);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_INTERGRATION_FACTOR))->SetScrollPos(m_LoacalDimmingCommn.lDParam.integration_factor);

	((CButton*)GetDlgItem(IDC_CHECK_LOCALDIMMING_HIST_FILTER_ENABLE))->SetCheck(m_LoacalDimmingCommn.lDParam.hist_filter_en);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_HIST_FILTER_NUMBER, m_LoacalDimmingCommn.lDParam.hist_filter_number);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_HIST_FILTER_NUMBER))->SetScrollPos(m_LoacalDimmingCommn.lDParam.hist_filter_number);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_CDF_THRESHOLD_MAX, m_LoacalDimmingCommn.lDParam.cdf_threshold_max);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_CDF_THRESHOLD_MAX))->SetScrollPos(m_LoacalDimmingCommn.lDParam.cdf_threshold_max);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_THRESHOLD_CLIP_RATE, m_LoacalDimmingCommn.lDParam.threshold_clip_rate);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_THRESHOLD_CLIP_RATE))->SetScrollPos(m_LoacalDimmingCommn.lDParam.threshold_clip_rate);



	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LIGHT_LEVEL_BIT, m_LoacalDimmingCommn.lDParam.light_level_bit);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LIGHT_LEVEL_BIT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.light_level_bit);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_DAY_NIGHT_THRESHOLD, m_LoacalDimmingCommn.lDParam.day_night_threshold);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DAY_NIGHT_THRESHOLD))->SetScrollPos(m_LoacalDimmingCommn.lDParam.day_night_threshold);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_SLOPE_SPEED, m_LoacalDimmingCommn.lDParam.slope_speed);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_SLOPE_SPEED))->SetScrollPos(m_LoacalDimmingCommn.lDParam.slope_speed);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_SLOPE_STRENGTH, m_LoacalDimmingCommn.lDParam.slope_strength);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_SLOPE_STRENGTH))->SetScrollPos(m_LoacalDimmingCommn.lDParam.slope_strength);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_STAGE2_NUMBER, m_LoacalDimmingCommn.lDParam.conv_stage2_number);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_STAGE2_NUMBER))->SetScrollPos(m_LoacalDimmingCommn.lDParam.conv_stage2_number);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_ADJ_STAGE1_NUMBER, m_LoacalDimmingCommn.lDParam.level_adj_stage1_number);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_ADJ_STAGE1_NUMBER))->SetScrollPos(m_LoacalDimmingCommn.lDParam.level_adj_stage1_number);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LVL_ADJ_MIN_LIGHT, m_LoacalDimmingCommn.lDParam.lvl_adj_min_light);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MIN_LIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_min_light);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LVL_ADJ_MAX_LIGHT, m_LoacalDimmingCommn.lDParam.lvl_adj_max_light);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_MAX_LIGHT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_max_light);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_GAIN_CORRECT, m_LoacalDimmingCommn.lDParam.gain_correct);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_GAIN_CORRECT))->SetScrollPos(m_LoacalDimmingCommn.lDParam.gain_correct);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_GAIN_ADJ, m_LoacalDimmingCommn.lDParam.gain_adj);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_GAIN_ADJ))->SetScrollPos(m_LoacalDimmingCommn.lDParam.gain_adj);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_PXL_VER_STEP, m_LoacalDimmingCommn.lDParam.pxl_ver_step);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_PIXEL_VER_STEP))->SetScrollPos(m_LoacalDimmingCommn.lDParam.pxl_ver_step);
	
	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_PXL_HOR_STEP, m_LoacalDimmingCommn.lDParam.pxl_hor_step);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_PIXEL_HOR_STEP))->SetScrollPos(m_LoacalDimmingCommn.lDParam.pxl_hor_step);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LARGE_CONVOLUTION_OPTION, m_LoacalDimmingCommn.lDParam.large_convolution_option);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LARGE_CONVOLUTION_OPTION))->SetScrollPos(m_LoacalDimmingCommn.lDParam.large_convolution_option);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LVL_ADJ_LPF_MODE, m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_LPF_MODE))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_LVL_ADJ_STG2_SEL, m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_LVL_ADJ_STG2_SEL))->SetScrollPos(m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel);

	SetDlgItemInt(IDC_EDIT_LOCALDIMMING_DEFAULT_VALUE, m_LoacalDimmingCommn.lDParam.bl_default_val);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCALDIMMING_DEFAULT_VALUE))->SetScrollPos(m_LoacalDimmingCommn.lDParam.bl_default_val);
}

void LocalDimmingDlg::OnDeltaposSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	INT Step;
	Step = 1;
	
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (m_nCSCSpinID[i][j] == pNMHDR->idFrom)
			{
				m_LoacalDimmingCommn.lDParam.Csc_coef[i][j] -= pNMUpDown->iDelta*Step;
				sprintf_s(szText, "%d", m_LoacalDimmingCommn.lDParam.Csc_coef[i][j]);
				SetDlgItemText(m_nCSCEditID[i][j], szText);
			}
			
		}
	}
	
	for (int i = 0; i < 3; i++)
	{
		if (m_nCSCCONSTSpinID[i] == pNMHDR->idFrom)
		{
			m_LoacalDimmingCommn.lDParam.Csc_coef_const[i] -= pNMUpDown->iDelta*Step;
			sprintf_s(szText, "%d", m_LoacalDimmingCommn.lDParam.Csc_coef_const[i]);
			SetDlgItemText(m_nCSCCONSTEditID[i], szText);
		}
	}
	//if (m_bSync)	SetMatrix(m_dMTune[m_nColMatrixSrcIdxSel]);
	
	*pResult = 0;
}

VOID LocalDimmingDlg::OnBtnLocalDimmingLoadParam()
{
	CFileDialog dlg(TRUE, _T("xml"), _T("LocalDimming.xml"),OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("LOCALDIMMING Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
    if (IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Open LocalDimming.xml Fail!"));
		return;
    }
	xml_document doc;
	USES_CONVERSION;
	if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) 
	{ //加载xml文件
		AfxMessageBox(_T("Load LocalDimming xml Fail"));
		return;
	}
	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_LoacalDimmingCommn.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_LoacalDimmingCommn.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//localdimming
	xml_node local_dimming_param = root.child("mode");
	
	xml_node paramnode = local_dimming_param.first_child();
	m_LoacalDimmingCommn.lDParam.bl_zone_hor_num = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.bl_zone_ver_num = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.large_psf_hor_num = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.large_psf_ver_num = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.local_hist_hor_num = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.local_hist_ver_num = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.hist_zone_width = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.hist_zone_height = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.offset_x = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.offset_y = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.img_width = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.img_height = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.hist_bin = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.cdf_threshold0 = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.cdf_threshold1 = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.cdf_threshold2 = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.cdf_threshold3 = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.integration_factor = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.hist_filter_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.hist_filter_number = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.threshold_clip_rate = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.light_level_bit = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.bl_dwnsc_mode = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.slope_limit_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lvl_adj_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.day_night_threshold = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.slope_speed = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.slope_strength = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.conv_stage2_number = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.level_adj_stage1_number = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lvl_adj_min_light = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lvl_adj_max_light_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lvl_adj_max_light = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.gain_correct_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.gain_correct = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.gain_adj = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.dithering_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.CPR_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lpsf_compression_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.spsf_compression_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.DDR_bypass_mode = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.g2l_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.pxl_ver_step = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.pxl_hor_step = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.pixel_comp_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.large_convolution_option = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.cdf_threshold_max = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.scene_change_flag = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.convert_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.cpr_frame_buffer_format = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][0] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][1] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][2] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[0] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][0] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][1] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][2] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[1] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][0] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][1] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][2] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[2] = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.stage3_en = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.ddr_delay_frame_select = paramnode.attribute("DecValue").as_int();
	paramnode = paramnode.next_sibling();
	m_LoacalDimmingCommn.lDParam.bl_default_val = paramnode.attribute("DecValue").as_int();

	SetDlgItem();
	AfxMessageBox(_T("Load LocalDimming Param Success!"));	
}

VOID LocalDimmingDlg::OnBtnLocalDimmingSaveParam()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("LocalDimming.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("LOCALDIMMING Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);

	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Save LocalDimming Param Fail!"));
		return;
	}
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "yes";
	//root
	xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_LoacalDimmingCommn.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//local_dimming_param
	xml_node local_dimming_param = root.append_child("mode");
	local_dimming_param.append_attribute("Name") = "local_dimming";

	//param
	xml_node paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "bl_zone_hor_num";
	paramnode.append_attribute("DecValue") = m_LoacalDimmingCommn.lDParam.bl_zone_hor_num;

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "bl_zone_ver_num";
	paramnode.append_attribute("DecValue") = m_LoacalDimmingCommn.lDParam.bl_zone_ver_num;

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "large_psf_hor_num";
	paramnode.append_attribute("DecValue") = m_LoacalDimmingCommn.lDParam.large_psf_hor_num;

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "large_psf_ver_num";
	paramnode.append_attribute("DecValue") = m_LoacalDimmingCommn.lDParam.large_psf_ver_num;

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "local_hist_hor_num";
	paramnode.append_attribute("DecValue") = m_LoacalDimmingCommn.lDParam.local_hist_hor_num;

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "local_hist_ver_num";
	paramnode.append_attribute("DecValue") = m_LoacalDimmingCommn.lDParam.local_hist_ver_num;

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "hist_zone_width";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.hist_zone_width);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "hist_zone_height";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.hist_zone_height);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "offset_x";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.offset_x);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "offset_y";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.offset_y);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "img_width";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.img_width);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "img_height";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.img_height);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "hist_bin";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.hist_bin);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "cdf_threshold0";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.cdf_threshold0);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "cdf_threshold1";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.cdf_threshold1);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "cdf_threshold2";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.cdf_threshold2);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "cdf_threshold3";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.cdf_threshold3);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "integration_factor";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.integration_factor);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "hist_filter_en";
    paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.hist_filter_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "hist_filter_number";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.hist_filter_number);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "threshold_clip_rate";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.threshold_clip_rate);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "light_level_bit";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.light_level_bit);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "bl_dwnsc_mode";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.bl_dwnsc_mode);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "slope_limit_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.slope_limit_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lvl_adj_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lvl_adj_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "day_night_threshold";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.day_night_threshold);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "slope_speed";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.slope_speed);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "slope_strength";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.slope_strength);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "conv_stage2_number";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.conv_stage2_number);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "level_adj_stage1_number";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.level_adj_stage1_number);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lvl_adj_min_light";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lvl_adj_min_light);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lvl_adj_max_light_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lvl_adj_max_light_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lvl_adj_max_light";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lvl_adj_max_light);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "gain_correct_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.gain_correct_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "gain_correct";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.gain_correct);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "gain_adj";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.gain_adj);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "dithering_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.dithering_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "CPR_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.CPR_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lpsf_compression_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lpsf_compression_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "spsf_compression_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.spsf_compression_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "DDR_bypass_mode";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.DDR_bypass_mode);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "g2l_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.g2l_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "pxl_ver_step";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.pxl_ver_step);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "pxl_hor_step";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.pxl_hor_step);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "pixel_comp_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.pixel_comp_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "large_convolution_option";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.large_convolution_option);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "cdf_threshold_max";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.cdf_threshold_max);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "scene_change_flag";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.scene_change_flag);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "convert_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.convert_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "cpr_frame_buffer_format";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.cpr_frame_buffer_format);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_00";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[0][0]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_01";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[0][1]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_02";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[0][2]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_const0";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef_const[0]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_10";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[1][0]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_11";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[1][1]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_12";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[1][2]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_const1";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef_const[1]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_20";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[2][0]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_21";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[2][1]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_22";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef[2][2]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "csc_coef_const2";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.Csc_coef_const[2]);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lvl_adj_lpf_mode";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "lvl_adj_stg2_sel";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "stage3_en";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.stage3_en);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "ddr_delay_frame_select";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.ddr_delay_frame_select);

	paramnode = local_dimming_param.append_child("param");
	paramnode.append_attribute("Name") = "bl_default_val";
	paramnode.append_attribute("DecValue").set_value(m_LoacalDimmingCommn.lDParam.bl_default_val);

	if(doc.save_file(dlg.GetPathName()))
	{
		AfxMessageBox(_T("Export LocalDimming Parameter Successed!"));
	}
	else
	{
		AfxMessageBox(_T("Export LocalDimming Parameter Failed!"));
	}
}

void LocalDimmingDlg::OnBTNWriteXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect)
	{
		localdimming LDParam;
		memset(&LDParam, 0, sizeof(LOCALDIMMING_PARAM));
		memcpy(&LDParam, &m_LoacalDimmingCommn.lDParam, sizeof(LOCALDIMMING_PARAM));
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_LOCALDIMMING, BSL_CMD_WRITE_TUNING_MODULE_XML, &LDParam, sizeof(localdimming));
		if (!bRet)
		{
			AfxMessageBox("Write LocalDimming XML Failed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}

void LocalDimmingDlg::OnBTNReadXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		localdimming LDParam;
		memset(&LDParam, 0, sizeof(LOCALDIMMING_PARAM));
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_LOCALDIMMING, BSL_CMD_READ_TUNING_MODULE_XML, &LDParam, sizeof(localdimming));
		if (nRet != sizeof(LOCALDIMMING_PARAM))
		{
			AfxMessageBox("Read LocalDimming XML Failed!");
			return;
		}
		memcpy(&m_LoacalDimmingCommn.lDParam, &LDParam, sizeof(LOCALDIMMING_PARAM));
		SetDlgItem();
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}

void LocalDimmingDlg::OnBtnSetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	SetValue();
}

void LocalDimmingDlg::OnBtnGetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	GetValue();
	SetDlgItem();
}

void LocalDimmingDlg::SetValue()
{
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_LOCALDIMMING, BSL_CMD_WRITE_TUNING_MODULE, &m_LoacalDimmingCommn.lDParam, sizeof(LOCALDIMMING_PARAM));
	if (!bRet)
	{
		AfxMessageBox("Write LoacalDimming parameter Failed!");
	}
	else 
	{
		AfxMessageBox("Write LoacalDimming parameter Successed!");
	}
}

void LocalDimmingDlg::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_LOCALDIMMING, BSL_CMD_READ_TUNING_MODULE, &m_LoacalDimmingCommn.lDParam, sizeof(LOCALDIMMING_PARAM));
	if (nRet != sizeof(LOCALDIMMING_PARAM))
	{
		AfxMessageBox("Read LOCALDIMMING parameter Failed!");
	}
	else
	{
		AfxMessageBox("Read LOCALDIMMING parameter Successed!");
	}
	/*
	UINT32 u32_temp = g_CFrmConnect->ReadRegByAddr(reg_00h);
	m_LoacalDimmingCommn.lDParam.bl_zone_ver_num = (u32_temp >> 24) & 0x0000007f;
	m_LoacalDimmingCommn.lDParam.bl_zone_hor_num = (u32_temp >> 16) & 0x0000007f;
	m_LoacalDimmingCommn.lDParam.local_hist_ver_num = (u32_temp >> 8) & 0x0000007f;
	m_LoacalDimmingCommn.lDParam.local_hist_hor_num = (u32_temp >> 0) & 0x0000007f;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_04h);
	m_LoacalDimmingCommn.lDParam.hist_zone_width = (u32_temp >> 0) & 0x00001fff;
	m_LoacalDimmingCommn.lDParam.hist_zone_height = (u32_temp >> 16) & 0x00001fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_08h);
	m_LoacalDimmingCommn.lDParam.img_width = (u32_temp >> 16) & 0x00001fff;
	m_LoacalDimmingCommn.lDParam.img_height = (u32_temp >> 0) & 0x00001fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_0ch);
	m_LoacalDimmingCommn.lDParam.DDR_bypass_mode = (u32_temp >> 30) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.ddr_delay_frame_select = (u32_temp >> 29) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.CPR_en = (u32_temp >> 28) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.slope_strength = (u32_temp >> 20) & 0x0000003f;
	m_LoacalDimmingCommn.lDParam.threshold_clip_rate = (u32_temp >> 16) & 0x00000003;
	m_LoacalDimmingCommn.lDParam.hist_filter_number = (u32_temp >> 13) & 0x00000003;
	m_LoacalDimmingCommn.lDParam.hist_bin = (u32_temp >> 0) & 0x0000000f;


	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_10h);
	m_LoacalDimmingCommn.lDParam.integration_factor = (u32_temp >> 0) & 0x0000003f;
	m_LoacalDimmingCommn.lDParam.light_level_bit = (u32_temp >> 6) & 0x0000000f;
	m_LoacalDimmingCommn.lDParam.bl_dwnsc_mode = (u32_temp >> 10) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.slope_limit_en = (u32_temp >> 11) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.scene_change_flag = (u32_temp >> 12) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.slope_speed = (u32_temp >> 13) & 0x000000ff;
	m_LoacalDimmingCommn.lDParam.day_night_threshold = (u32_temp >> 24) & 0x0000007f;
	m_LoacalDimmingCommn.lDParam.hist_filter_en = (u32_temp >> 31) & 0x00000001;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_14h);
	m_LoacalDimmingCommn.lDParam.lvl_adj_min_light = (u32_temp >> 0) & 0x0000ffff;
	m_LoacalDimmingCommn.lDParam.lvl_adj_max_light = (u32_temp >> 16) & 0x0000ffff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_18h);
	m_LoacalDimmingCommn.lDParam.stage3_en = (u32_temp >> 3) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.lvl_adj_max_light_en = (u32_temp >> 26) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.lvl_adj_en = (u32_temp >> 27) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.conv_stage2_number = (u32_temp >> 28) & 0x00000003;
	m_LoacalDimmingCommn.lDParam.level_adj_stage1_number = (u32_temp >> 30) & 0x00000003;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_30h);
	m_LoacalDimmingCommn.lDParam.large_psf_hor_num = (u32_temp >> 0) & 0x000000ff;
	m_LoacalDimmingCommn.lDParam.large_psf_ver_num = (u32_temp >> 8) & 0x000000ff;
	m_LoacalDimmingCommn.lDParam.large_convolution_option = (u32_temp >> 16) & 0x00000003;
	m_LoacalDimmingCommn.lDParam.lvl_adj_stg2_sel = (u32_temp >> 20) & 0x00000007;
	m_LoacalDimmingCommn.lDParam.lvl_adj_lpf_mode = (u32_temp >> 23) & 0x00000003;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_60h);
	m_LoacalDimmingCommn.lDParam.pxl_hor_step = (u32_temp >> 0) & 0x000003ff;
	m_LoacalDimmingCommn.lDParam.pxl_ver_step = (u32_temp >> 16) & 0x000003ff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_74h);
	m_LoacalDimmingCommn.lDParam.cdf_threshold0 = (u32_temp >> 0) & 0x000000ff;
	m_LoacalDimmingCommn.lDParam.cdf_threshold1 = (u32_temp >> 8) & 0x000000ff;
	m_LoacalDimmingCommn.lDParam.cdf_threshold2 = (u32_temp >> 16) & 0x000000ff;
	m_LoacalDimmingCommn.lDParam.cdf_threshold3 = (u32_temp >> 24) & 0x000000ff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_78h);
	m_LoacalDimmingCommn.lDParam.cdf_threshold_max = (u32_temp >> 24) & 0x000000ff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_80h);
	m_LoacalDimmingCommn.lDParam.gain_correct = (u32_temp >> 0) & 0x00000fff;
	m_LoacalDimmingCommn.lDParam.gain_correct_en = (u32_temp >> 12) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.gain_adj = (u32_temp >> 16) & 0x00000fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_84h);
	m_LoacalDimmingCommn.lDParam.pixel_comp_en = (u32_temp >> 26) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.dithering_en = (u32_temp >> 27) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.spsf_compression_en = (u32_temp >> 28) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.lpsf_compression_en = (u32_temp >> 29) & 0x00000001;
	m_LoacalDimmingCommn.lDParam.g2l_en = (u32_temp >> 31) & 0x00000001;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_bch);
	m_LoacalDimmingCommn.lDParam.bl_default_val = (u32_temp >> 16) & 0x0000ffff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_d8h);
	m_LoacalDimmingCommn.lDParam.cpr_frame_buffer_format = (u32_temp >> 0) & 0x00000003;
	m_LoacalDimmingCommn.lDParam.convert_en = (u32_temp >> 8) & 0x00000001;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_dch);
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][0] = (u32_temp >> 0) & 0x00007fff;
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][1] = (u32_temp >> 16) & 0x00007fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_e0h);
	m_LoacalDimmingCommn.lDParam.Csc_coef[0][2] = (u32_temp >> 0) & 0x00007fff;
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][0] = (u32_temp >> 16) & 0x00007fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_e4h);
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][1] = (u32_temp >> 0) & 0x00007fff;
	m_LoacalDimmingCommn.lDParam.Csc_coef[1][2] = (u32_temp >> 16) & 0x00007fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_e8h);
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][0] = (u32_temp >> 0) & 0x00007fff;
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][1] = (u32_temp >> 16) & 0x00007fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_ech);
	m_LoacalDimmingCommn.lDParam.Csc_coef[2][2] = (u32_temp >> 0) & 0x00007fff;
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[0] = (u32_temp >> 16) & 0x00007fff;

	u32_temp = g_CFrmConnect->ReadRegByAddr(reg_f0h);
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[1] = (u32_temp >> 0) & 0x00007fff;
	m_LoacalDimmingCommn.lDParam.Csc_coef_const[2] = (u32_temp >> 16) & 0x00007fff;
	*/

}