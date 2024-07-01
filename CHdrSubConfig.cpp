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
// Hdr.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CHdrSubConfig.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int Csc1SpinID[3][3] =	{{IDC_SPIN_CSC1_YCR, IDC_SPIN_CSC1_UCR, IDC_SPIN_CSC1_VCR},
							{IDC_SPIN_CSC1_YCG, IDC_SPIN_CSC1_UCG, IDC_SPIN_CSC1_VCG},
							{IDC_SPIN_CSC1_YCB, IDC_SPIN_CSC1_UCB, IDC_SPIN_CSC1_VCB}};

int Csc1EditID[3][3] =	{{IDC_EDIT_HDR_CSC1_YCR, IDC_EDIT_HDR_CSC1_UCR, IDC_EDIT_HDR_CSC1_VCR},
							{IDC_EDIT_HDR_CSC1_YCG, IDC_EDIT_HDR_CSC1_UCG, IDC_EDIT_HDR_CSC1_VCG},
							{IDC_EDIT_HDR_CSC1_YCB, IDC_EDIT_HDR_CSC1_UCB, IDC_EDIT_HDR_CSC1_VCB}};

int Csc2SpinID[3][3] =	{{IDC_SPIN_CSC2_C11, IDC_SPIN_CSC2_C12, IDC_SPIN_CSC2_C13},
							{IDC_SPIN_CSC2_C21, IDC_SPIN_CSC2_C22, IDC_SPIN_CSC2_C23},
							{IDC_SPIN_CSC2_C31, IDC_SPIN_CSC2_C32, IDC_SPIN_CSC2_C33}};

int Csc2EditID[3][3] =	{{IDC_EDIT_HDR_CSC2_C11, IDC_EDIT_HDR_CSC2_C12, IDC_EDIT_HDR_CSC2_C13},
							{IDC_EDIT_HDR_CSC2_C21, IDC_EDIT_HDR_CSC2_C22, IDC_EDIT_HDR_CSC2_C23},
							{IDC_EDIT_HDR_CSC2_C31, IDC_EDIT_HDR_CSC2_C32, IDC_EDIT_HDR_CSC2_C33}};

int Csc2_2SpinID[3][3] =	{{IDC_SPIN_CSC2_C11_2, IDC_SPIN_CSC2_C12_2, IDC_SPIN_CSC2_C13_2},
							{IDC_SPIN_CSC2_C21_2, IDC_SPIN_CSC2_C22_2, IDC_SPIN_CSC2_C23_2},
							{IDC_SPIN_CSC2_C31_2, IDC_SPIN_CSC2_C32_2, IDC_SPIN_CSC2_C33_2}};

int Csc2_2EditID[3][3] =	{{IDC_EDIT_HDR_CSC2_C11_2, IDC_EDIT_HDR_CSC2_C12_2, IDC_EDIT_HDR_CSC2_C13_2},
							{IDC_EDIT_HDR_CSC2_C21_2, IDC_EDIT_HDR_CSC2_C22_2, IDC_EDIT_HDR_CSC2_C23_2},
							{IDC_EDIT_HDR_CSC2_C31_2, IDC_EDIT_HDR_CSC2_C32_2, IDC_EDIT_HDR_CSC2_C33_2}};

int Csc2_2OFFSETSpinID[3] =	{IDC_SPIN_CSC2_OFFSET_R, IDC_SPIN_CSC2_OFFSET_G, IDC_SPIN_CSC2_OFFSET_B};

int Csc2_2OFFSETEditID[3] =	{IDC_EDIT_HDR_CSC2_OFFSET_R, IDC_EDIT_HDR_CSC2_OFFSET_G, IDC_EDIT_HDR_CSC2_OFFSET_B};

int Csc3EditID[3][3] = {{IDC_EDIT_HDR_CSC3_C11, IDC_EDIT_HDR_CSC3_C12, IDC_EDIT_HDR_CSC3_C13},
							{IDC_EDIT_HDR_CSC3_C21, IDC_EDIT_HDR_CSC3_C22, IDC_EDIT_HDR_CSC3_C23},
							{IDC_EDIT_HDR_CSC3_C31, IDC_EDIT_HDR_CSC3_C32, IDC_EDIT_HDR_CSC3_C33}};

int Csc3SpinID[3][3] =	{{IDC_SPIN_HDR_CSC3_C11, IDC_SPIN_HDR_CSC3_C12, IDC_SPIN_HDR_CSC3_C13},
							{IDC_SPIN_HDR_CSC3_C21, IDC_SPIN_HDR_CSC3_C22, IDC_SPIN_HDR_CSC3_C23},
							{IDC_SPIN_HDR_CSC3_C31, IDC_SPIN_HDR_CSC3_C32, IDC_SPIN_HDR_CSC3_C33}};


extern CFrmConnect *g_CFrmConnect;
CHdrConfigDlg *g_HdrConfig;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog

CHdrConfigDlg::CHdrConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHdrConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHdrConfigDlg)
	g_HdrConfig = (CHdrConfigDlg *)this;
	m_bRangeMode = 0;
	memset(&m_hdrCFGData, 0, sizeof(m_hdrCFGData));
	m_nHdrMode = 0;
	m_hdrCFGData.Csc1_bypass = TRUE;
	m_hdrCFGData.Csc2_bypass = TRUE;
	m_hdrCFGData.Csc3_bypass = TRUE;
	//m_hdrCFGData.m_bDegamma_bypass = TRUE;
	m_hdrCFGData.Maxc11_gain_bypass = TRUE;
	//m_hdrCFGData.m_bGamma_bypass = TRUE;
	m_hdrCFGData.Hdr_force_in_range_csc1 = TRUE;
	m_hdrCFGData.Hdr_force_in_range_csc3 = TRUE;
	m_hdrCFGData.Gamut_map_en = TRUE;
	m_hdrCFGData.Csc1_c1_en = FALSE;
	m_hdrCFGData.Hdr_avg_en = FALSE;
	
	m_hdrCFGData.Csc1[0][0] = 1192;
	m_hdrCFGData.Csc1[0][1] = 0;
	m_hdrCFGData.Csc1[0][2] = 1719;
	m_hdrCFGData.Csc1[1][0] = 1192;
	m_hdrCFGData.Csc1[1][1] = 65344;
	m_hdrCFGData.Csc1[1][2] = 64870;
	m_hdrCFGData.Csc1[2][0] = 1192;
	m_hdrCFGData.Csc1[2][1] = 2193;
	m_hdrCFGData.Csc1[2][2] = 0;
	m_hdrCFGData.Csc1_vcr2 = 1836;
	m_hdrCFGData.Csc1_ucb2 = 2163;
	m_hdrCFGData.Csc1_yls[0] = 992;  //narrow range
	m_hdrCFGData.Csc1_uls[0] = 768;
	m_hdrCFGData.Csc1_vls[0] = 768;
	m_hdrCFGData.Csc1_yls[1] = 0;    //full range
	m_hdrCFGData.Csc1_uls[1] = 0;
	m_hdrCFGData.Csc1_vls[1] = 0;
	
	m_hdrCFGData.Csc2[0][0] = 6801;
	m_hdrCFGData.Csc2[0][1] = 63129;
	m_hdrCFGData.Csc2[0][2] = 65238;
	m_hdrCFGData.Csc2[1][0] = 65026;
	m_hdrCFGData.Csc2[1][1] = 4641;
	m_hdrCFGData.Csc2[1][2] = 65502;
	m_hdrCFGData.Csc2[2][0] = 65462;
	m_hdrCFGData.Csc2[2][1] = 65124;
	m_hdrCFGData.Csc2[2][2] = 4582;
	/*m_hdrCFGData.Csc2_c11 = 6801;
	m_hdrCFGData.Csc2_c12 = 63129;
	m_hdrCFGData.Csc2_c13 = 65238;
	m_hdrCFGData.Csc2_c21 = 65026;
	m_hdrCFGData.Csc2_c22 = 4641;
	m_hdrCFGData.Csc2_c23 = 65502;
	m_hdrCFGData.Csc2_c31 = 65462;
	m_hdrCFGData.Csc2_c32 = 65124;
	m_hdrCFGData.Csc2_c33 = 4582;*/

	m_hdrCFGData.Csc2_2[0][0] = 4096;
	m_hdrCFGData.Csc2_2[0][1] = 0;
	m_hdrCFGData.Csc2_2[0][2] = 0;
	m_hdrCFGData.Csc2_2[1][0] = 0;
	m_hdrCFGData.Csc2_2[1][1] = 4096;
	m_hdrCFGData.Csc2_2[1][2] = 0;
	m_hdrCFGData.Csc2_2[2][0] = 0;
	m_hdrCFGData.Csc2_2[2][1] = 0;
	m_hdrCFGData.Csc2_2[2][2] = 4096;
	m_hdrCFGData.Csc2_Offset[0] = 0; 
	m_hdrCFGData.Csc2_Offset[1] = 0; 
	m_hdrCFGData.Csc2_Offset[2] = 0; 

	m_hdrCFGData.Csc3[0][0] = 231;
	m_hdrCFGData.Csc3[0][1] = 596;
	m_hdrCFGData.Csc3[0][2] = 52;
	m_hdrCFGData.Csc3[1][0] = 3970;
	m_hdrCFGData.Csc3[1][1] = 3771;
	m_hdrCFGData.Csc3[1][2] = 450;
	m_hdrCFGData.Csc3[2][0] = 450;
	m_hdrCFGData.Csc3[2][1] = 3682;
	m_hdrCFGData.Csc3[2][2] = 4060;

	/*m_hdrCFGData.Csc2_c11_2 = 4096;
	m_hdrCFGData.Csc2_c12_2 = 0;
	m_hdrCFGData.Csc2_c13_2 = 0;
	m_hdrCFGData.Csc2_c21_2 = 0;
	m_hdrCFGData.Csc2_c22_2 = 4096;
	m_hdrCFGData.Csc2_c23_2 = 0;
	m_hdrCFGData.Csc2_c31_2 = 0;
	m_hdrCFGData.Csc2_c32_2 = 0;
	m_hdrCFGData.Csc2_c33_2 = 4096;
	m_hdrCFGData.Csc2_offset_r = 0;
	m_hdrCFGData.Csc2_offset_g = 0;
	m_hdrCFGData.Csc2_offset_b = 0;*/
	m_hdrCFGData.Csc2_gain[0] = 4096;
	m_hdrCFGData.Csc2_gain[1] = 4096;
	m_hdrCFGData.Csc2_gain[2] = 4096;

	//Blending
	m_hdrCFGData.Hdr_alpha_gain = 0;
	m_hdrCFGData.Hdr_sat_thr = 128;
	//}}AFX_DATA_INIT
	LoadConfig("");
}
BOOL CHdrConfigDlg::LoadConfig(CString configFilePath) 
{
	m_hdrCFGFileItemList.RemoveAll();
	GetExeFilePath(g_szHdrXmlPath, "", MAX_PATH);
	_tcscat(g_szHdrXmlPath, _T("\\template\\HDR.xml"));
	if (!configFilePath.IsEmpty())
	{
		if (!m_docHdr.load_file(configFilePath))
		{ //加载xml文件
			AfxMessageBox(_T("Load HDR Xml Fail"));
			return false;
		}
	}
	else if(!m_docHdr.load_file(g_szHdrXmlPath))
	{ //加载xml文件
			AfxMessageBox(_T("Load HDR Xml Fail"));
			return false;
	}

	xml_node rootnode = m_docHdr.first_child();
	xml_node input_mapping_node = rootnode.find_child_by_attribute("mode", "Name", "input_mapping_table");
	xml_node next = input_mapping_node.first_child();
	while (next != NULL)
	{

		HDR_CONFIG_FILE_ITEM item ;
		item.m_hdr_map_name = next.attribute("Name").value();
		item.m_hdr_table_index = next.attribute("DecValue").as_int();
		CString tableIndex;
		tableIndex.Format("tab_idx_%d", item.m_hdr_table_index);
		xml_node table = rootnode.find_child_by_attribute("table", "Name", tableIndex);
		xml_node firstMode = table.first_child();
		int iIndex = 0;
		while (firstMode != NULL)
		{
			if (strcmp(firstMode.attribute("Name").value(), "hdr_cfg") == 0)
			{
				item.m_hdr_cfg_param.Csc1[0][0] = firstMode.find_child_by_attribute("param", "Name", "csc1_00").attribute("DecValue").as_int();
				int test = item.m_hdr_cfg_param.Csc1[0][0];
				item.m_hdr_cfg_param.Csc1[0][1] = firstMode.find_child_by_attribute("param", "Name", "csc1_01").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[0][2] = firstMode.find_child_by_attribute("param", "Name", "csc1_02").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[1][0] = firstMode.find_child_by_attribute("param", "Name", "csc1_10").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[1][1] = firstMode.find_child_by_attribute("param", "Name", "csc1_11").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[1][2] = firstMode.find_child_by_attribute("param", "Name", "csc1_12").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[2][0] = firstMode.find_child_by_attribute("param", "Name", "csc1_20").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[2][1] = firstMode.find_child_by_attribute("param", "Name", "csc1_21").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1[2][2] = firstMode.find_child_by_attribute("param", "Name", "csc1_22").attribute("DecValue").as_int();

				item.m_hdr_cfg_param.Csc1_ucb2 = firstMode.find_child_by_attribute("param", "Name", "csc1_ucb2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1_vcr2 = firstMode.find_child_by_attribute("param", "Name", "csc1_vcr2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1_yls[0] = firstMode.find_child_by_attribute("param", "Name", "csc1_yls").attribute("DecValue").as_int();///修改前这个值是一个数组，需要确认该变化
				item.m_hdr_cfg_param.Csc1_uls[0] = firstMode.find_child_by_attribute("param", "Name", "csc1_uls").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1_vls[0] = firstMode.find_child_by_attribute("param", "Name", "csc1_vls").attribute("DecValue").as_int();

				item.m_hdr_cfg_param.Csc2[0][0] = firstMode.find_child_by_attribute("param", "Name", "csc2_00").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[0][1] = firstMode.find_child_by_attribute("param", "Name", "csc2_01").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[0][2] = firstMode.find_child_by_attribute("param", "Name", "csc2_02").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[1][0] = firstMode.find_child_by_attribute("param", "Name", "csc2_10").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[1][1] = firstMode.find_child_by_attribute("param", "Name", "csc2_11").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[1][2] = firstMode.find_child_by_attribute("param", "Name", "csc2_12").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[2][0] = firstMode.find_child_by_attribute("param", "Name", "csc2_20").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[2][1] = firstMode.find_child_by_attribute("param", "Name", "csc2_21").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2[2][2] = firstMode.find_child_by_attribute("param", "Name", "csc2_22").attribute("DecValue").as_int();

				item.m_hdr_cfg_param.Csc2_Offset[0] = firstMode.find_child_by_attribute("param", "Name", "csc2_offset0").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_Offset[1] = firstMode.find_child_by_attribute("param", "Name", "csc2_offset1").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_Offset[2] = firstMode.find_child_by_attribute("param", "Name", "csc2_offset2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_gain[0] = firstMode.find_child_by_attribute("param", "Name", "csc2_gain").attribute("DecValue").as_int();

				item.m_hdr_cfg_param.Csc2_2[0][0] = firstMode.find_child_by_attribute("param", "Name", "csc2_00_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[0][1] = firstMode.find_child_by_attribute("param", "Name", "csc2_01_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[0][2] = firstMode.find_child_by_attribute("param", "Name", "csc2_02_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[1][0] = firstMode.find_child_by_attribute("param", "Name", "csc2_10_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[1][1] = firstMode.find_child_by_attribute("param", "Name", "csc2_11_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[1][2] = firstMode.find_child_by_attribute("param", "Name", "csc2_12_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[2][0] = firstMode.find_child_by_attribute("param", "Name", "csc2_20_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[2][1] = firstMode.find_child_by_attribute("param", "Name", "csc2_21_2").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_2[2][2] = firstMode.find_child_by_attribute("param", "Name", "csc2_22_2").attribute("DecValue").as_int();

				item.m_hdr_cfg_param.Csc3[0][0] = firstMode.find_child_by_attribute("param", "Name", "csc3_00").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[0][1] = firstMode.find_child_by_attribute("param", "Name", "csc3_01").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[0][2] = firstMode.find_child_by_attribute("param", "Name", "csc3_02").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[1][0] = firstMode.find_child_by_attribute("param", "Name", "csc3_10").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[1][1] = firstMode.find_child_by_attribute("param", "Name", "csc3_11").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[1][2] = firstMode.find_child_by_attribute("param", "Name", "csc3_12").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[2][0] = firstMode.find_child_by_attribute("param", "Name", "csc3_20").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[2][1] = firstMode.find_child_by_attribute("param", "Name", "csc3_21").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3[2][2] = firstMode.find_child_by_attribute("param", "Name", "csc3_22").attribute("DecValue").as_int();

				item.m_hdr_cfg_param.Csc1_bypass = firstMode.find_child_by_attribute("param", "Name", "csc1_bypass").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc2_bypass = firstMode.find_child_by_attribute("param", "Name", "csc2_bypass").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Maxc11_gain_bypass = firstMode.find_child_by_attribute("param", "Name", "csc3_bypass").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc3_bypass = firstMode.find_child_by_attribute("param", "Name", "maxcll_gain_bypass").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Hdr_force_in_range_csc1 = firstMode.find_child_by_attribute("param", "Name", "hdr_force_in_range_csc1").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Hdr_force_in_range_csc3 = firstMode.find_child_by_attribute("param", "Name", "hdr_force_in_range_csc3").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Gamut_map_en = firstMode.find_child_by_attribute("param", "Name", "gamut_map_en").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Csc1_c1_en = firstMode.find_child_by_attribute("param", "Name", "csc1_cl_en").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Hdr_avg_en = firstMode.find_child_by_attribute("param", "Name", "hdr_avg_en").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Hdr_alpha_gain = firstMode.find_child_by_attribute("param", "Name", "hdr_alpha_gain").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Hdr_sat_thr = firstMode.find_child_by_attribute("param", "Name", "hdr_sat_thr").attribute("DecValue").as_int();
				item.m_hdr_cfg_param.Hdr_surface_luminance = firstMode.find_child_by_attribute("param", "Name", "surface_luminance").attribute("DecValue").as_int();

			}
			if (strcmp(firstMode.attribute("Name").value(), "hdr_tm") == 0)
			{

				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].NormGain = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_norm_gain").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].BetaGain1 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_beta_gain1").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].UseSel = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_usesel").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMBypass = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_bypass").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMForceInRange = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_force_in_range").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMForceRwCur = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_force_rw_cur").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG1 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_g1").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG2 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_g2").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG3 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_g3").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG4 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_g4").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step1 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_step1").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step2 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_step2").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step3 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_step3").attribute("DecValue").as_int();
				item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step4 = firstMode.find_child_by_attribute("param", "Name", "hdr_tm_step4").attribute("DecValue").as_int();
			}
			if (strcmp(firstMode.attribute("Name").value(), "hdr_rg") == 0)
			{
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step1 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_step1").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step2 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_step2").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step3 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_step3").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step4 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_step4").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step1 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_lut_step1").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step2 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_lut_step2").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step3 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_lut_step3").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step4 = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_lut_step4").attribute("DecValue").as_int();
				item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Hdr_Reg_Type = firstMode.find_child_by_attribute("param", "Name", "hdr_rg_lut_type").attribute("DecValue").as_int();

			}
			if (strcmp(firstMode.attribute("Name").value(), "hdr_rg_data") == 0)
			{
				xml_node data_node = firstMode.first_child();
				int index = 0;
				while (data_node != NULL)
				{
					item.m_hdr_rg_data.HdrRegammaLut[item.m_hdr_table_index][index] = data_node.attribute("DecValue").as_int();
					data_node = data_node.next_sibling();
					index++;
				}
			}
			firstMode = firstMode.next_sibling();
		}

		next = next.next_sibling();
		m_hdrCFGFileItemList.AddTail(item);
	}
	
	return true;
}
CHdrConfigDlg::~CHdrConfigDlg()
{
	
}

void CHdrConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHdrConfigDlg, CDialog)
	//{{AFX_MSG_MAP(HDR)
	ON_WM_HSCROLL()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_HDR_CFG_SETVALUE, OnBTNSetValue)
	ON_BN_CLICKED(IDC_BTN_HDR_CFG_GETVALUE, OnBTNGetValue)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_YCR, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_UCR, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_VCR, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_YCG, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_UCG, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_VCG, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_YCB, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_UCB, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC1_VCB, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C33, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C11_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C12_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C13_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C21_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C22_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C23_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C31_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C32_2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_C33_2, OnDeltaposSpin)
	
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_OFFSET_R, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_OFFSET_G, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSC2_OFFSET_B, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HDR_CSC3_C33, OnDeltaposSpin)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_HDR_CONFIG_EXPORT, &CHdrConfigDlg::OnBnClickedButtonHdrConfigExport)
	ON_BN_CLICKED(IDC_BUTTON_HDR_CONFIG_IMPORT, &CHdrConfigDlg::OnBnClickedButtonHdrConfigImport)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers


BOOL CHdrConfigDlg::OnInitDialog() 
{

	CDialog::OnInitDialog();
	POSITION pos = m_hdrCFGFileItemList.GetHeadPosition();
	for (int i = 0;i < m_hdrCFGFileItemList.GetCount();i++) {
		((CComboBox*)GetDlgItem(IDC_COMBO_HDRCFG_SCENE))->AddString(m_hdrCFGFileItemList.GetNext(pos).m_hdr_map_name);
	}
	//((CComboBox *)GetDlgItem(IDC_COMBO_HDRCFG_SCENE))->AddString(_T("PQ"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_HDRCFG_SCENE))->AddString(_T("HLG"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_HDRCFG_SCENE))->AddString(_T("HDR10+"));
	((CComboBox *)GetDlgItem(IDC_COMBO_HDRCFG_SCENE))->SetCurSel(m_nHdrMode);
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_YLS))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_ULS))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VLS))->SetScrollRange(0, 1023, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_UCB2))->SetScrollRange(0, 65535, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VCR2))->SetScrollRange(0, 65535, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC2_GAIN))->SetScrollRange(0, 65535, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_ALPHA_GAIN))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_SAT_THR))->SetScrollRange(0, 4096-1, TRUE);
	
	SetDlgItem(m_nHdrMode);
	m_pCurHdrConfig = GetConfigBySceneFromList(m_nHdrMode);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CHdrConfigDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CHdrConfigDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	m_pCurHdrConfig = GetConfigBySceneFromList(m_nHdrMode);
	switch (wNotify)
	{	
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_HDRCFG_SCENE)
			{
				m_nHdrMode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				m_pCurHdrConfig = GetConfigBySceneFromList(m_nHdrMode);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC2_GAIN))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_pCurHdrConfig->m_hdr_table_index]);
				SetDlgItemInt(IDC_EDIT_HDR_CSC2_GAIN, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_pCurHdrConfig->m_hdr_table_index]);
				SetDlgItem(m_nHdrMode);
			}
			break;	
		
		case BN_CLICKED:
			if (nCtrlID == IDC_CHECK_HDR_CSC1_BYPASS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC1_BYPASS))->GetCheck();
			}
			//else if (nCtrlID == IDC_CHECK_HDR_DEGAMMA_BYPASS)
			//{
			//	m_hdrCFGData.m_bDegamma_bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_DEGAMMA_BYPASS))->GetCheck();
			//}
			else if (nCtrlID == IDC_CHECK_HDR_CSC2_BYPASS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC2_BYPASS))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_HDR_CSC1_C1_EN)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_c1_en = ((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC1_C1_EN))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_HDR_FORCE_IN_RANGE_CSC1)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc1 = ((CButton*)GetDlgItem(IDC_CHECK_HDR_FORCE_IN_RANGE_CSC1))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_HDR_MAXC11_GAIN_BYPASS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Maxc11_gain_bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_MAXC11_GAIN_BYPASS))->GetCheck();
			}
			//else if (nCtrlID == IDC_CHECK_HDR_GAMMA_BYPASS)
			//{
				//m_hdrCFGData.m_bGamma_bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_GAMMA_BYPASS))->GetCheck();
			//}
			else if (nCtrlID == IDC_CHECK_HDR_CSC3_BYPASS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3_bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC3_BYPASS))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_HDR_AVG_EN)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Hdr_avg_en = ((CButton*)GetDlgItem(IDC_CHECK_HDR_AVG_EN))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_HDR_GAMUT_MAP_EN)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Gamut_map_en = ((CButton*)GetDlgItem(IDC_CHECK_HDR_GAMUT_MAP_EN))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_HDR_FORCE_IN_RANGE_CSC3)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc3 = ((CButton*)GetDlgItem(IDC_CHECK_HDR_FORCE_IN_RANGE_CSC3))->GetCheck();
			}

			else if(nCtrlID == IDC_RADIO_HDR_NARROW_RANGE || nCtrlID == IDC_RADIO_HDR_FULL_RANGE)
			{
				if(nCtrlID == IDC_RADIO_HDR_NARROW_RANGE)
				{
					m_bRangeMode = 0;	
				}
				else if(nCtrlID == IDC_RADIO_HDR_FULL_RANGE)
				{
					m_bRangeMode = 1;	
				}
				SetDlgItem(m_nHdrMode);
				//UpdateUI();
			}
		break;
		case EN_CHANGE:
			if(nCtrlID == IDC_EDIT_HDR_CSC2_C11)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[0][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C12)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[0][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C13)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[0][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C21)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[1][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C22)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[1][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C23)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[1][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C31)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[2][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C32)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[2][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C33)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[2][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_ALPHA_GAIN)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_ALPHA_GAIN))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain);
			}
			else if(nCtrlID == IDC_EDIT_HDR_SAT_THR)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_SAT_THR))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_YCR)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[0][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_UCR)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[0][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_VCR)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[0][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_YCG)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[1][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_UCG)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[1][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_VCG)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[1][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_YCB)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[2][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_UCB)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[2][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_VCB)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[2][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_YLS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode] = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_YLS))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode]);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_ULS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode] = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_ULS))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode]);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_VLS)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode] = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VLS))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode]);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_UCB2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2= GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_UCB2))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC1_VCR2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2 = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VCR2))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_GAIN)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_pCurHdrConfig->m_hdr_table_index] = GetDlgItemInt(nCtrlID);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC2_GAIN))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_pCurHdrConfig->m_hdr_table_index]);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C11_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[0][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C12_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[0][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C13_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[0][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C21_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[1][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C22_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[1][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C23_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[1][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C31_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[2][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C32_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[2][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_C33_2)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[2][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_OFFSET_R)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_OFFSET_G)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC2_OFFSET_B)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C11)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[0][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C12)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[0][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C13)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[0][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C21)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[1][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C22)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[1][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C23)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[1][2] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C31)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[2][0] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C32)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[2][1] = GetDlgItemInt(nCtrlID);
			}
			else if(nCtrlID == IDC_EDIT_HDR_CSC3_C33)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[2][2] = GetDlgItemInt(nCtrlID);
			}

			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CHdrConfigDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

		if(pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_HDR_CSC1_UCB2 || pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_HDR_CSC1_VCR2 ||
			pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_HDR_CSC2_GAIN || pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_HDR_SAT_THR
			)
		{
			SCROLLINFO si;
			memset(&si, 0, sizeof(SCROLLINFO));
			si.cbSize = sizeof(SCROLLINFO);
			pScrollBar->GetScrollInfo(&si);
			iPos = si.nTrackPos;	
		}
		else	
		{
			iPos=nPos;
		}

		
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
		case IDC_SCROLLBAR_HDR_CSC1_YLS:

			m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode] = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode], 0, 65535);
			break;

		case IDC_SCROLLBAR_HDR_CSC1_ULS:
			m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode] = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode], 0, 65535);
			break;

		case IDC_SCROLLBAR_HDR_CSC1_VLS:
			m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode] = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode], 0, 65535);
			break;

		case IDC_SCROLLBAR_HDR_CSC1_UCB2:
			m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2 = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2, 0, 65535);
			break;

		case IDC_SCROLLBAR_HDR_CSC1_VCR2:
			m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2 = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2, 0, 65535);
			break;

		case IDC_SCROLLBAR_HDR_ALPHA_GAIN:
			m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain, 0, 255);
			break;
			
		case IDC_SCROLLBAR_HDR_SAT_THR:
			m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr, 0, 4095);
			break;

		case IDC_SCROLLBAR_HDR_CSC2_GAIN:
			m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_nHdrMode] = iPos;
			LIMIT_RANGE(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_nHdrMode], 0, 65535);
			break;
	}
	SetDlgItem(m_nHdrMode);
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
HDR_CONFIG_FILE_ITEM* CHdrConfigDlg::GetConfigBySceneFromList(int scene) {
	POSITION pos = m_hdrCFGFileItemList.GetHeadPosition();
	for (int i = 0;i < m_hdrCFGFileItemList.GetCount();i++) {
		HDR_CONFIG_FILE_ITEM* temp = &m_hdrCFGFileItemList.GetNext(pos);
		if (i == scene) {
			return temp;
		}
	}
	return NULL;
}
void CHdrConfigDlg::SetDlgItem(int nSence)
{
    m_pCurHdrConfig = GetConfigBySceneFromList(nSence);
	((CButton*)GetDlgItem(IDC_RADIO_HDR_NARROW_RANGE))->SetCheck(m_bRangeMode == 0);
	((CButton*)GetDlgItem(IDC_RADIO_HDR_FULL_RANGE))->SetCheck(m_bRangeMode == 1);
	//ENABLE
	if (m_pCurHdrConfig != NULL) {
		((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC1_BYPASS))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_bypass);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC2_BYPASS))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_bypass);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC3_BYPASS))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Csc3_bypass);
		//((CButton*)GetDlgItem(IDC_CHECK_HDR_DEGAMMA_BYPASS))->SetCheck(m_hdrCFGData.m_bDegamma_bypass);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC1_C1_EN))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_c1_en);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_FORCE_IN_RANGE_CSC1))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc1);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_FORCE_IN_RANGE_CSC3))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc3);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_MAXC11_GAIN_BYPASS))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Maxc11_gain_bypass);
		//((CButton*)GetDlgItem(IDC_CHECK_HDR_GAMMA_BYPASS))->SetCheck(m_hdrCFGData.m_bGamma_bypass);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_AVG_EN))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_avg_en);
		((CButton*)GetDlgItem(IDC_CHECK_HDR_GAMUT_MAP_EN))->SetCheck(m_pCurHdrConfig->m_hdr_cfg_param.Gamut_map_en);

		//CSC1
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_YCR, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[0][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCR, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[0][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCR, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[0][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_YCG, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[1][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCG, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[1][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCG, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[1][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_YCB, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[2][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCB, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[2][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCB, m_pCurHdrConfig->m_hdr_cfg_param.Csc1[2][2]);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_UCB2))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCB2, m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VCR2))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCR2, m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2);

		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_YLS))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_YLS, m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode]);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_ULS))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_ULS, m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode]);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VLS))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC1_VLS, m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode]);

		//CSC2
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C11, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[0][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C12, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[0][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C13, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[0][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C21, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[1][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C22, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[1][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C23, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[1][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C31, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[2][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C32, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[2][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C33, m_pCurHdrConfig->m_hdr_cfg_param.Csc2[2][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C11_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[0][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C12_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[0][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C13_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[0][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C21_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[1][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C22_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[1][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C23_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[1][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C31_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[2][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C32_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[2][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_C33_2, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[2][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_OFFSET_R, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_OFFSET_G, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_OFFSET_B, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[2]);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC2_GAIN))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[0]);///-------需要修改m_nHdrMode 对应xml table_index,而不是场景
		SetDlgItemInt(IDC_EDIT_HDR_CSC2_GAIN, m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[0]);//-------需要修改

		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C11, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[0][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C12, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[0][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C13, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[0][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C21, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[1][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C22, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[1][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C23, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[1][2]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C31, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[2][0]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C32, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[2][1]);
		SetDlgItemInt(IDC_EDIT_HDR_CSC3_C33, m_pCurHdrConfig->m_hdr_cfg_param.Csc3[2][2]);

		//blending
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_ALPHA_GAIN))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain);
		SetDlgItemInt(IDC_EDIT_HDR_ALPHA_GAIN, m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_SAT_THR))->SetScrollPos(m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr);
		SetDlgItemInt(IDC_EDIT_HDR_SAT_THR, m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr);
	}
}
void CHdrConfigDlg::SetDlgItem()
{
	((CButton*)GetDlgItem(IDC_RADIO_HDR_NARROW_RANGE))->SetCheck(m_bRangeMode == 0);
	((CButton*)GetDlgItem(IDC_RADIO_HDR_FULL_RANGE))->SetCheck(m_bRangeMode == 1);
	//ENABLE
	((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC1_BYPASS))->SetCheck(m_hdrCFGData.Csc1_bypass);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC2_BYPASS))->SetCheck(m_hdrCFGData.Csc2_bypass);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC3_BYPASS))->SetCheck(m_hdrCFGData.Csc3_bypass);
	//((CButton*)GetDlgItem(IDC_CHECK_HDR_DEGAMMA_BYPASS))->SetCheck(m_hdrCFGData.m_bDegamma_bypass);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC1_C1_EN))->SetCheck(m_hdrCFGData.Csc1_c1_en);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_FORCE_IN_RANGE_CSC1))->SetCheck(m_hdrCFGData.Hdr_force_in_range_csc1);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_FORCE_IN_RANGE_CSC3))->SetCheck(m_hdrCFGData.Hdr_force_in_range_csc3);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_MAXC11_GAIN_BYPASS))->SetCheck(m_hdrCFGData.Maxc11_gain_bypass);
	//((CButton*)GetDlgItem(IDC_CHECK_HDR_GAMMA_BYPASS))->SetCheck(m_hdrCFGData.m_bGamma_bypass);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_AVG_EN))->SetCheck(m_hdrCFGData.Hdr_avg_en);
	((CButton*)GetDlgItem(IDC_CHECK_HDR_GAMUT_MAP_EN))->SetCheck(m_hdrCFGData.Gamut_map_en);

	//CSC1
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_YCR, m_hdrCFGData.Csc1[0][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCR, m_hdrCFGData.Csc1[0][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCR, m_hdrCFGData.Csc1[0][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_YCG, m_hdrCFGData.Csc1[1][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCG, m_hdrCFGData.Csc1[1][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCG, m_hdrCFGData.Csc1[1][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_YCB, m_hdrCFGData.Csc1[2][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCB, m_hdrCFGData.Csc1[2][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCB, m_hdrCFGData.Csc1[2][2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_UCB2))->SetScrollPos(m_hdrCFGData.Csc1_ucb2);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_UCB2, m_hdrCFGData.Csc1_ucb2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VCR2))->SetScrollPos(m_hdrCFGData.Csc1_vcr2);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_VCR2, m_hdrCFGData.Csc1_vcr2);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_YLS))->SetScrollPos(m_hdrCFGData.Csc1_yls[m_bRangeMode]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_YLS, m_hdrCFGData.Csc1_yls[m_bRangeMode]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_ULS))->SetScrollPos(m_hdrCFGData.Csc1_uls[m_bRangeMode]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_ULS, m_hdrCFGData.Csc1_uls[m_bRangeMode]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC1_VLS))->SetScrollPos(m_hdrCFGData.Csc1_vls[m_bRangeMode]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC1_VLS, m_hdrCFGData.Csc1_vls[m_bRangeMode]);

	//CSC2
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C11, m_hdrCFGData.Csc2[0][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C12, m_hdrCFGData.Csc2[0][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C13, m_hdrCFGData.Csc2[0][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C21, m_hdrCFGData.Csc2[1][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C22, m_hdrCFGData.Csc2[1][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C23, m_hdrCFGData.Csc2[1][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C31, m_hdrCFGData.Csc2[2][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C32, m_hdrCFGData.Csc2[2][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C33, m_hdrCFGData.Csc2[2][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C11_2, m_hdrCFGData.Csc2_2[0][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C12_2, m_hdrCFGData.Csc2_2[0][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C13_2, m_hdrCFGData.Csc2_2[0][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C21_2, m_hdrCFGData.Csc2_2[1][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C22_2, m_hdrCFGData.Csc2_2[1][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C23_2, m_hdrCFGData.Csc2_2[1][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C31_2, m_hdrCFGData.Csc2_2[2][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C32_2, m_hdrCFGData.Csc2_2[2][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_C33_2, m_hdrCFGData.Csc2_2[2][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_OFFSET_R, m_hdrCFGData.Csc2_Offset[0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_OFFSET_G, m_hdrCFGData.Csc2_Offset[1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_OFFSET_B, m_hdrCFGData.Csc2_Offset[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_CSC2_GAIN))->SetScrollPos(m_hdrCFGData.Csc2_gain[m_nHdrMode]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC2_GAIN, m_hdrCFGData.Csc2_gain[m_nHdrMode]);

	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C11, m_hdrCFGData.Csc3[0][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C12, m_hdrCFGData.Csc3[0][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C13, m_hdrCFGData.Csc3[0][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C21, m_hdrCFGData.Csc3[1][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C22, m_hdrCFGData.Csc3[1][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C23, m_hdrCFGData.Csc3[1][2]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C31, m_hdrCFGData.Csc3[2][0]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C32, m_hdrCFGData.Csc3[2][1]);
	SetDlgItemInt(IDC_EDIT_HDR_CSC3_C33, m_hdrCFGData.Csc3[2][2]);

	//blending
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_ALPHA_GAIN))->SetScrollPos(m_hdrCFGData.Hdr_alpha_gain);
	SetDlgItemInt(IDC_EDIT_HDR_ALPHA_GAIN, m_hdrCFGData.Hdr_alpha_gain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_SAT_THR))->SetScrollPos(m_hdrCFGData.Hdr_sat_thr);
	SetDlgItemInt(IDC_EDIT_HDR_SAT_THR, m_hdrCFGData.Hdr_sat_thr);

}

void CHdrConfigDlg::UpDataUI()
{
	SetDlgItem(m_nHdrMode);
}

void CHdrConfigDlg::OnDeltaposSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	INT Step;
	Step = 1;
	
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (Csc1SpinID[i][j] == pNMHDR->idFrom)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc1[i][j] -= pNMUpDown->iDelta*Step;
				sprintf(szText, "%d", m_pCurHdrConfig->m_hdr_cfg_param.Csc1[i][j]);
				SetDlgItemText(Csc1EditID[i][j], szText);
			}
			else if (Csc2SpinID[i][j] == pNMHDR->idFrom)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2[i][j] -= pNMUpDown->iDelta*Step;
				sprintf(szText, "%d", m_pCurHdrConfig->m_hdr_cfg_param.Csc2[i][j]);
				SetDlgItemText(Csc2EditID[i][j], szText);
			}
			else if (Csc2_2SpinID[i][j] == pNMHDR->idFrom)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2[i][j] -= pNMUpDown->iDelta*Step;
				sprintf(szText, "%d", m_hdrCFGData.Csc2_2[i][j]);
				SetDlgItemText(Csc2_2EditID[i][j], szText);				
			}

			else if (Csc3SpinID[i][j] == pNMHDR->idFrom)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc3[i][j] -= pNMUpDown->iDelta*Step;
				sprintf(szText, "%d", m_pCurHdrConfig->m_hdr_cfg_param.Csc3[i][j]);
				SetDlgItemText(Csc3EditID[i][j], szText);				
			}

		}
	}
	
	for (int i = 0; i < 3; i++)
	{
			if (Csc2_2OFFSETSpinID[i] == pNMHDR->idFrom)
			{
				m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[i] -= pNMUpDown->iDelta*Step;
				sprintf(szText, "%d", m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset[i]);
				SetDlgItemText(Csc2_2OFFSETEditID[i], szText);
			}
	}
	//if (Connect && m_bSync)	SetMatrix(m_dMTune[m_nColMatrixSrcIdxSel]);
	
	*pResult = 0;
}

void CHdrConfigDlg::OnBTNSetValue()
{
	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	SetValue();
}

void CHdrConfigDlg::OnBTNGetValue()
{
	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	GetValue();
	UpDataUI();
}

void CHdrConfigDlg::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_CFG, BSL_CMD_READ_TUNING_MODULE, &m_hdrCFGReg, sizeof(m_hdrCFGReg));
	if (nRet != sizeof(m_hdrCFGReg))
	{
		AfxMessageBox("Read HDR Config data Failed!");
		return;
	}
	memcpy(&(m_pCurHdrConfig->m_hdr_cfg_param.Csc1),&m_hdrCFGReg.Csc1,sizeof(m_hdrCFGReg.Csc1));
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2 = m_hdrCFGReg.Csc1_ucb2;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2 = m_hdrCFGReg.Csc1_vcr2;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode] = m_hdrCFGReg.Csc1_yls;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode] = m_hdrCFGReg.Csc1_uls;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode] = m_hdrCFGReg.Csc1_vls;
	memcpy(&(m_pCurHdrConfig->m_hdr_cfg_param.Csc2),&m_hdrCFGReg.Csc2,sizeof(m_hdrCFGReg.Csc2));
	memcpy(&(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2),&m_hdrCFGReg.Csc2_2,sizeof(m_hdrCFGReg.Csc2_2));
	memcpy(&(m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset),&m_hdrCFGReg.Csc2_Offset,sizeof(m_hdrCFGReg.Csc2_Offset));
	m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_pCurHdrConfig->m_hdr_table_index] = m_hdrCFGReg.Csc2_gain;
	memcpy(&(m_pCurHdrConfig->m_hdr_cfg_param.Csc3),&m_hdrCFGReg.Csc3,sizeof(m_hdrCFGReg.Csc3));
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_bypass = m_hdrCFGReg.Csc1_bypass;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc2_bypass = m_hdrCFGReg.Csc2_bypass;
	m_pCurHdrConfig->m_hdr_cfg_param.Maxc11_gain_bypass = m_hdrCFGReg.Maxc11_gain_bypass;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc3_bypass = m_hdrCFGReg.Csc3_bypass;
	m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc1 = m_hdrCFGReg.Hdr_force_in_range_csc1;
	m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc3 = m_hdrCFGReg.Hdr_force_in_range_csc3;
	m_pCurHdrConfig->m_hdr_cfg_param.Gamut_map_en = m_hdrCFGReg.Gamut_map_en;
	m_pCurHdrConfig->m_hdr_cfg_param.Csc1_c1_en = m_hdrCFGReg.Csc1_c1_en;
	m_pCurHdrConfig->m_hdr_cfg_param.Hdr_avg_en = m_hdrCFGReg.Hdr_avg_en;
	m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain = m_hdrCFGReg.Hdr_alpha_gain;
	m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr = m_hdrCFGReg.Hdr_sat_thr;

	AfxMessageBox("Read HDR Config Data Successed!");
}

void CHdrConfigDlg::SetValue()
{
	memcpy(&m_hdrCFGReg.Csc1,&(m_pCurHdrConfig->m_hdr_cfg_param.Csc1),sizeof(m_hdrCFGReg.Csc1));
	m_hdrCFGReg.Csc1_ucb2 = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_ucb2;
	m_hdrCFGReg.Csc1_vcr2 = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vcr2;
	m_hdrCFGReg.Csc1_yls = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_yls[m_bRangeMode];
	m_hdrCFGReg.Csc1_uls = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_uls[m_bRangeMode];
	m_hdrCFGReg.Csc1_vls = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_vls[m_bRangeMode];
	memcpy(&m_hdrCFGReg.Csc2,&m_pCurHdrConfig->m_hdr_cfg_param.Csc2,sizeof(m_hdrCFGReg.Csc2));
	memcpy(&m_hdrCFGReg.Csc2_2,&m_pCurHdrConfig->m_hdr_cfg_param.Csc2_2,sizeof(m_hdrCFGReg.Csc2_2));
	memcpy(&m_hdrCFGReg.Csc2_Offset,&m_pCurHdrConfig->m_hdr_cfg_param.Csc2_Offset,sizeof(m_hdrCFGReg.Csc2_Offset));
	m_hdrCFGReg.Csc2_gain = m_pCurHdrConfig->m_hdr_cfg_param.Csc2_gain[m_pCurHdrConfig->m_hdr_table_index];
	memcpy(&m_hdrCFGReg.Csc3,&m_pCurHdrConfig->m_hdr_cfg_param.Csc3,sizeof(m_hdrCFGReg.Csc3));
	m_hdrCFGReg.Csc1_bypass = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_bypass;
	m_hdrCFGReg.Csc2_bypass = m_pCurHdrConfig->m_hdr_cfg_param.Csc2_bypass;
	m_hdrCFGReg.Maxc11_gain_bypass = m_pCurHdrConfig->m_hdr_cfg_param.Maxc11_gain_bypass;
	m_hdrCFGReg.Csc3_bypass = m_pCurHdrConfig->m_hdr_cfg_param.Csc3_bypass;
	m_hdrCFGReg.Hdr_force_in_range_csc1 = m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc1;
	m_hdrCFGReg.Hdr_force_in_range_csc3 = m_pCurHdrConfig->m_hdr_cfg_param.Hdr_force_in_range_csc3;
	m_hdrCFGReg.Gamut_map_en = m_pCurHdrConfig->m_hdr_cfg_param.Gamut_map_en;
	m_hdrCFGReg.Csc1_c1_en = m_pCurHdrConfig->m_hdr_cfg_param.Csc1_c1_en;
	m_hdrCFGReg.Hdr_avg_en = m_pCurHdrConfig->m_hdr_cfg_param.Hdr_avg_en;
	m_hdrCFGReg.Hdr_alpha_gain = m_pCurHdrConfig->m_hdr_cfg_param.Hdr_alpha_gain;
	m_hdrCFGReg.Hdr_sat_thr = m_pCurHdrConfig->m_hdr_cfg_param.Hdr_sat_thr;
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_CFG, BSL_CMD_WRITE_TUNING_MODULE, &m_hdrCFGReg, sizeof(HDR_CONFIG_REG));
	if (bRet != sizeof(HDR_CONFIG_REG)) {
		AfxMessageBox("Data Struct size is different,It need to synchronize data struct");
	}
	if (!bRet)
	{
		AfxMessageBox("Write HDR Config Data Failed!");
	}
	else
	{
		AfxMessageBox("Write HDR Config Data Successed!");
	}
	SaveConfig();
}
void CHdrConfigDlg::SaveConfig() 
{
	POSITION pos = m_hdrCFGFileItemList.GetHeadPosition();
	xml_node* pRoot = &m_docHdr.first_child();
	for (int i = 0;i < m_hdrCFGFileItemList.GetCount();i++)
	{
		HDR_CONFIG_FILE_ITEM item = m_hdrCFGFileItemList.GetNext(pos);
		CString tableIndex;
		tableIndex.Format("tab_idx_%d", i);
		xml_node* pTableNode = &pRoot->find_child_by_attribute("table", "Name", tableIndex);
		xml_node* pModeNode = &pTableNode->find_child_by_attribute("mode", "Name", "hdr_cfg");
		pModeNode->find_child_by_attribute("param", "Name", "csc1_00").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[0][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_01").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[0][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_02").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[0][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_10").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[1][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_11").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[1][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_12").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[1][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_20").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[2][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_21").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[2][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_22").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1[2][2]);

		pModeNode->find_child_by_attribute("param", "Name", "csc2_00").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[0][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_01").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[0][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_02").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[0][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_10").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[1][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_11").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[1][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_12").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[1][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_20").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[2][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_21").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[2][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_22").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2[2][2]);

		pModeNode->find_child_by_attribute("param", "Name", "csc3_00").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[0][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_01").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[0][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_02").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[0][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_10").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[1][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_11").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[1][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_12").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[1][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_20").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[2][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_21").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[2][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_22").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3[2][2]);

		pModeNode->find_child_by_attribute("param", "Name", "csc2_00_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[0][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_01_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[0][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_02_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[0][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_10_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[1][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_11_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[1][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_12_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[1][2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_20_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[2][0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_21_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[2][1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_22_2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_2[2][2]);

		pModeNode->find_child_by_attribute("param", "Name", "csc1_ucb2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_ucb2);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_vcr2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_vcr2);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_yls").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_yls[item.m_hdr_table_index]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_uls").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_uls[item.m_hdr_table_index]);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_vls").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_vls[item.m_hdr_table_index]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_offset0").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_Offset[0]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_offset1").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_Offset[1]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_offset2").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_Offset[2]);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_gain").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_gain[item.m_hdr_table_index]);

		pModeNode->find_child_by_attribute("param", "Name", "csc1_bypass").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_bypass);
		pModeNode->find_child_by_attribute("param", "Name", "csc2_bypass").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc2_bypass);
		pModeNode->find_child_by_attribute("param", "Name", "csc3_bypass").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc3_bypass);
		pModeNode->find_child_by_attribute("param", "Name", "maxcll_gain_bypass").attribute("DecValue").set_value(item.m_hdr_cfg_param.Maxc11_gain_bypass);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_force_in_range_csc1").attribute("DecValue").set_value(item.m_hdr_cfg_param.Hdr_force_in_range_csc1);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_force_in_range_csc3").attribute("DecValue").set_value(item.m_hdr_cfg_param.Hdr_force_in_range_csc3);
		pModeNode->find_child_by_attribute("param", "Name", "gamut_map_en").attribute("DecValue").set_value(item.m_hdr_cfg_param.Gamut_map_en);
		pModeNode->find_child_by_attribute("param", "Name", "csc1_cl_en").attribute("DecValue").set_value(item.m_hdr_cfg_param.Csc1_c1_en);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_avg_en").attribute("DecValue").set_value(item.m_hdr_cfg_param.Hdr_avg_en);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_alpha_gain").attribute("DecValue").set_value(item.m_hdr_cfg_param.Hdr_alpha_gain);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_sat_thr").attribute("DecValue").set_value(item.m_hdr_cfg_param.Hdr_sat_thr);
		pModeNode->find_child_by_attribute("param", "Name", "surface_luminance").attribute("DecValue").set_value(item.m_hdr_cfg_param.Hdr_surface_luminance);

		pModeNode = &pTableNode->find_child_by_attribute("mode", "Name", "hdr_tm");

		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_norm_gain").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].NormGain);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_beta_gain1").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].BetaGain1);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_usesel").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].UseSel);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_bypass").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMBypass);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_force_in_range").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMForceInRange);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_force_rw_cur").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMForceRwCur);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_g1").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG1);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_g2").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG2);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_g3").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG3);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_g4").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].TMG4);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_step1").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step1);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_step2").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step2);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_step3").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step3);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_tm_step4").attribute("DecValue").set_value(item.m_hdr_tm_data.HdrTMParam[item.m_hdr_table_index].Step4);
		
		pModeNode = &pTableNode->find_child_by_attribute("mode", "Name", "hdr_rg");

		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_step1").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step1);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_step2").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step2);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_step3").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step3);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_step4").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Step4);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_lut_step1").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step1);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_lut_step2").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step2);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_lut_step3").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step3);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_lut_step4").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Lut_Step4);
		pModeNode->find_child_by_attribute("param", "Name", "hdr_rg_lut_type").attribute("DecValue").set_value(item.m_hdr_rg_data.HdrRgParam[item.m_hdr_table_index].Hdr_Reg_Type);
	}
}

void CHdrConfigDlg::OnBnClickedButtonHdrConfigExport()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("HDR.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("HDR Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Save HDR Param Fail!"));
		return;
	}
	SaveConfig();
	m_docHdr.save_file(dlg.GetPathName());
}


void CHdrConfigDlg::OnBnClickedButtonHdrConfigImport()
{

	BOOL bRet = FALSE;
	if (!g_CFrmConnect->m_bTvConnect) {
		CFileDialog dlg(TRUE, _T("xml"), _T("HDR.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("HDR Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			AfxMessageBox(_T("Load HDR Param Fail!"));
			return;
		}
		LoadConfig(dlg.GetPathName());
		SetDlgItem(m_nHdrMode);
	}
	else {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);
		CFileDialog dlgEx(TRUE, _T("xml"), _T("HDR.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("HDR Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		switch (nSelection)
		{
		case 100:
			
			if (IDOK != dlgEx.DoModal())
			{
				AfxMessageBox(_T("Load HDR Param Fail!"));
				return;
			}
			LoadConfig(dlgEx.GetPathName());
			SetDlgItem(m_nHdrMode);
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				if (g_CFrmConnect->m_bTvConnect)
				{
					char g_szXmldic[MAX_PATH];
					GetExeFilePath(g_szXmldic, "", MAX_PATH);
					_tcscat(g_szXmldic, _T("\\template\\enhance\\HDR.xml"));
					CString g_strXmldic(g_szXmldic);
					system("adb pull /mnt/vendor/enhance/HDR.xml " + g_strXmldic);
					if (FILE* file = fopen(g_szXmldic, "r")) {
						fclose(file);
					}
					else {
						AfxMessageBox("From TV Get HDR XML Failed!");
						return ;
					}
					LoadConfig(g_strXmldic);
					SetDlgItem(m_nHdrMode);
				}
				else
				{
					AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
				}
			}
			break;
		}
	}

	// TODO: 在此添加控件通知处理程序代码
}
