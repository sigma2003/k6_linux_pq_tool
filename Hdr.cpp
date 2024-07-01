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
#include "Hdr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CHdrDlg *g_Hdr;
CHdrDegammaDlg *g_pHdrDegamma;
CHdrRegammaDlg *g_pHdrRegamma;
CHdrToneMappingDlg *g_pHdrToneMapping;
CHdrConfigDlg *g_pHdrConfig;

/////////////////////////////////////////////////////////////////////////////
// HDR dialog

CHdrDlg::CHdrDlg(CWnd* pParent /*=NULL*/)
: CDialog(CHdrDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(HDR)
	m_Hdr_Sync = FALSE;
	//}}AFX_DATA_INIT
	g_Hdr = (CHdrDlg *)this;
	//m_dlgConfig.LoadConfig("");
	m_dlgRegamma.SetConfigList(&m_dlgConfig.m_hdrCFGFileItemList);
	m_dlgTonemapping.SetConfigList(&m_dlgConfig.m_hdrCFGFileItemList);
}

CHdrDlg::~CHdrDlg()
{
	
}

void CHdrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)
	DDX_Control(pDX, IDC_TAB_HDR, m_HDR);
	DDX_Check(pDX, IDC_CHECK_HDR_SYNC, m_Hdr_Sync);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHdrDlg, CDialog)
	//{{AFX_MSG_MAP(HDR)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_HSCROLL()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_HDR, OnSelchangeTabHdr)
	ON_BN_CLICKED(IDC_BTN_HDR_IMPORT, OnBTNHDRImportValue)
	ON_BN_CLICKED(IDC_BTN_HDR_EXPORT, OnBTNHDRExportValue)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers


BOOL CHdrDlg::OnInitDialog() 
{	
	CDialog::OnInitDialog();
	((CButton*)GetDlgItem(IDC_CHECK_HDR_SYNC))->SetCheck(m_Hdr_Sync);
	m_dlgRegamma.m_pConfigInfos = &m_dlgConfig.m_hdrCFGFileItemList;
	CreateSubWindow();
	ChangeTabSel(0);

//m_dlgTonemapping.m_pHdrCFGFileItemList = &m_dlgConfig.m_hdrCFGFileItemList;
//m_dlgRegamma.LoadDataFromXml();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHdrDlg::OnSelchangeTabHdr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	ChangeTabSel(m_HDR.GetCurSel());
	//TODO::::::!!!!!!!!!!!!!!!!!!SetDlgItem();
	
	*pResult = 0;

}

void CHdrDlg::ChangeTabSel(int nIndex) 
{
	BOOL bSub1 = FALSE, bSub2 = FALSE, bSub3 = FALSE,bSub4 = FALSE;
	
	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_HDR.GetCurSel();
	else
		m_HDR.SetCurSel(nIndex);
	
	m_HDR_TabSel = nIndex;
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
	default:
		break;
	}

	
	m_dlgConfig.EnableWindow(bSub1);
	m_dlgConfig.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);

	m_dlgTonemapping.EnableWindow(bSub2);
	m_dlgTonemapping.ShowWindow(bSub2 ? SW_SHOW : SW_HIDE);

	m_dlgRegamma.EnableWindow(bSub3);
	m_dlgRegamma.ShowWindow(bSub3 ? SW_SHOW : SW_HIDE);

	m_dlgGamutMapping.EnableWindow(bSub4);
	m_dlgGamutMapping.ShowWindow(bSub4 ? SW_SHOW : SW_HIDE);
}

void CHdrDlg::CreateSubWindow()
{
	TCHAR szSubName[4][20] = {"CFG","TM","REGAMMA","GAMUT MAPPING"};
	//TCHAR szSubName[10] = {"CFG"};

	CRect rect;
	int i = 0, num = 4;
	
	for (i=0; i<num; i++)
	{
		m_HDR.InsertItem(i, szSubName[i]);
	}
	m_HDR.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_HDR.AdjustRect(FALSE, &rect);
	
 	//m_dlgDegamma.Create(IDD_DIALOG_HDR_DEGAMMA, this);
 	//m_dlgDegamma.MoveWindow(&rect, FALSE);	
	m_dlgConfig.Create(IDD_DIALOG_HDR_CONFIG, this);
	m_dlgConfig.MoveWindow(&rect, FALSE);

 	m_dlgRegamma.Create(IDD_DIALOG_HDR_REGAMMA, this);
 	m_dlgRegamma.MoveWindow(&rect, FALSE);
	
	m_dlgTonemapping.Create(IDD_DIALOG_HDR_TONEMAPPING, this);
	m_dlgTonemapping.MoveWindow(&rect, FALSE);

	m_dlgGamutMapping.Create(IDD_DIALOG_GAMUT_MAPPING, this);
	m_dlgGamutMapping.MoveWindow(&rect, FALSE);
}

void CHdrDlg::OnBTNHDRExportValue()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("HDR.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("HDR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Export HDR Parameter Successed!"));
    }
	string HdrModeList[3] = {"PQ", "HLG", "HDR10PLUS"};
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
    declaration_node.append_attribute("version") = "1.0";
    declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	xml_node root = doc.append_child("root");

	//Degamma
	xml_node degamma = root.append_child("degamma");

	xml_node paramnode = degamma.append_child("param");
 	paramnode.append_attribute("Degamma_bypass") = m_dlgDegamma.m_hdrDgData.m_bDegamma_Bypass;

	int mode;
	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = degamma.append_child(HdrModeList[mode].c_str());
		xml_node LutTable = HdrMode.append_child("LutTable");
		for (int i=0; i < HDR_DEGAMMA_LEVEL; i++)
		{
			xml_node paramnode = LutTable.append_child("param");
			paramnode.append_attribute("value") = m_dlgDegamma.m_hdrDgData.HdrDegammaLut[mode][i];
		}
	}

	//Regamma
	xml_node regamma = root.append_child("regamma");
	paramnode = regamma.append_child("param");
 	//paramnode.append_attribute("Regamma_bypass") = m_dlgRegamma.m_hdrRgData.m_bRegamma_Bypass;
	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = regamma.append_child(HdrModeList[mode].c_str());
		xml_node regammaParam = HdrMode.append_child("regammaParam");
		xml_node paramnode = regammaParam.append_child("param");
		paramnode.append_attribute("Step1") = m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step1;
		paramnode = regammaParam.append_child("param");
		paramnode.append_attribute("Step2") = m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step2;
		paramnode = regammaParam.append_child("param");
		paramnode.append_attribute("Step3") = m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step3;
		paramnode = regammaParam.append_child("param");
		paramnode.append_attribute("Step4") = m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step4;
		xml_node LutTable = HdrMode.append_child("LutTable");
		for (int i=0; i < HDR_REGAMMA_LEVEL; i++)
		{
			xml_node paramnode = LutTable.append_child("param");
			paramnode.append_attribute("value") = m_dlgRegamma.m_hdrRgData.HdrRegammaLut[mode][i];
		}
	}

	//ToneMapping
	xml_node tonemapping = root.append_child("tonemapping");
	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = tonemapping.append_child(HdrModeList[mode].c_str());
		xml_node tonemappingParam = HdrMode.append_child("tonemappingParam");
		xml_node paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("NormGain") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].NormGain;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("BetaGain1") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].BetaGain1;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("UseSel") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].UseSel;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("Step1") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step1;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("Step2") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step2;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("Step3") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step3;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("Step4") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step4;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("TMBypass") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].TMBypass;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("TMForceInRange") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].TMForceInRange;
		paramnode = tonemappingParam.append_child("param");
		paramnode.append_attribute("TMForceRwCur") = m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].TMForceRwCur;
		xml_node LutTable = HdrMode.append_child("LutTable");
		for (int i=0; i < HDR_REGAMMA_LEVEL; i++)
		{
			xml_node paramnode = LutTable.append_child("param");
			paramnode.append_attribute("value") = m_dlgTonemapping.m_hdrTMData.HdrTMLut[mode][i];
		}
	}

	//Config
	xml_node config = root.append_child("config");
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ycr") = m_dlgConfig.m_hdrCFGData.Csc1[0][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ucr") = m_dlgConfig.m_hdrCFGData.Csc1[0][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_vcr") = m_dlgConfig.m_hdrCFGData.Csc1[0][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ycg") = m_dlgConfig.m_hdrCFGData.Csc1[1][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ucg") = m_dlgConfig.m_hdrCFGData.Csc1[1][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_vcg") = m_dlgConfig.m_hdrCFGData.Csc1[1][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ycb") = m_dlgConfig.m_hdrCFGData.Csc1[2][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ucb") = m_dlgConfig.m_hdrCFGData.Csc1[2][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_vcb") = m_dlgConfig.m_hdrCFGData.Csc1[2][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_ucb2") = m_dlgConfig.m_hdrCFGData.Csc1_ucb2;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_vcr2") = m_dlgConfig.m_hdrCFGData.Csc1_vcr2;

	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c11") = m_dlgConfig.m_hdrCFGData.Csc2[0][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c12") = m_dlgConfig.m_hdrCFGData.Csc2[0][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c13") = m_dlgConfig.m_hdrCFGData.Csc2[0][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c21") = m_dlgConfig.m_hdrCFGData.Csc2[1][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c22") = m_dlgConfig.m_hdrCFGData.Csc2[1][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c23") = m_dlgConfig.m_hdrCFGData.Csc2[1][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c31") = m_dlgConfig.m_hdrCFGData.Csc2[2][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c32") = m_dlgConfig.m_hdrCFGData.Csc2[2][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c33") = m_dlgConfig.m_hdrCFGData.Csc2[2][2];

	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c11_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[0][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c12_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[0][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c13_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[0][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c21_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[1][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c22_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[1][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c23_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[1][2];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c31_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[2][0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c32_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[2][1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_c33_2") = m_dlgConfig.m_hdrCFGData.Csc2_2[2][2];

	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_offset_r") = m_dlgConfig.m_hdrCFGData.Csc2_Offset[0];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_offset_g") = m_dlgConfig.m_hdrCFGData.Csc2_Offset[1];
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_offset_b") = m_dlgConfig.m_hdrCFGData.Csc2_Offset[2];

	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_bypass") = m_dlgConfig.m_hdrCFGData.Csc1_bypass;
//	paramnode = config.append_child("param");
//	paramnode.append_attribute("Degamma_bypass") = m_dlgConfig.m_hdrCFGData.m_bDegamma_bypass;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc2_bypass") = m_dlgConfig.m_hdrCFGData.Csc2_bypass;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Maxc11_gain_bypass") = m_dlgConfig.m_hdrCFGData.Maxc11_gain_bypass;
//	paramnode = config.append_child("param");
//	paramnode.append_attribute("Gamma_bypass") = m_dlgConfig.m_hdrCFGData.m_bGamma_bypass;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc3_bypass") = m_dlgConfig.m_hdrCFGData.Csc3_bypass;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Force_in_range_csc1") = m_dlgConfig.m_hdrCFGData.Hdr_force_in_range_csc1;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Force_in_range_csc3") = m_dlgConfig.m_hdrCFGData.Hdr_force_in_range_csc3;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Gamut_map_en") = m_dlgConfig.m_hdrCFGData.Gamut_map_en;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Csc1_c1_en") = m_dlgConfig.m_hdrCFGData.Csc1_c1_en;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Hdr_avg_en") = m_dlgConfig.m_hdrCFGData.Hdr_avg_en;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Hdr_alpha_gain") = m_dlgConfig.m_hdrCFGData.Hdr_alpha_gain;
	paramnode = config.append_child("param");
	paramnode.append_attribute("Hdr_sat_thr") = m_dlgConfig.m_hdrCFGData.Hdr_sat_thr;

	xml_node narrownode = config.append_child("narrow_range");
	paramnode = narrownode.append_child("param");
	paramnode.append_attribute("Csc1_yls") = m_dlgConfig.m_hdrCFGData.Csc1_yls[0];
	paramnode = narrownode.append_child("param");
	paramnode.append_attribute("Csc1_uls") = m_dlgConfig.m_hdrCFGData.Csc1_uls[0];
	paramnode = narrownode.append_child("param");
	paramnode.append_attribute("Csc1_vls") = m_dlgConfig.m_hdrCFGData.Csc1_vls[0];
	
	xml_node fullnode = config.append_child("full_range");
	paramnode = fullnode.append_child("param");
	paramnode.append_attribute("Csc1_yls") = m_dlgConfig.m_hdrCFGData.Csc1_yls[1];
	paramnode = fullnode.append_child("param");
	paramnode.append_attribute("Csc1_uls") = m_dlgConfig.m_hdrCFGData.Csc1_uls[1];
	paramnode = fullnode.append_child("param");
	paramnode.append_attribute("Csc1_vls") = m_dlgConfig.m_hdrCFGData.Csc1_vls[1];

	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = config.append_child(HdrModeList[mode].c_str());
		paramnode = HdrMode.append_child("param");
		paramnode.append_attribute("Csc2_gain") = m_dlgConfig.m_hdrCFGData.Csc2_gain[mode];
	}

	//Save Xml file
	AfxMessageBox(_T("Export HDR Parameter Successed!"));
    doc.save_file(dlg.GetPathName());
}

void CHdrDlg::OnBTNHDRImportValue()
{
	string HdrModeList[3] = {"PQ", "HLG", "HDR10PLUS"};
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST,_T("HDR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
    if (IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Import HDR Parameter Fail!"));
		return;
    }
	
	USES_CONVERSION;
	xml_document doc;
    if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) 
	{ //¼ÓÔØxmlÎÄ¼þ
        AfxMessageBox(_T("Import HDR Parameter Fail!"));
		return;
    }
	
	//root
	xml_node root = doc.child("root");

	//degamma
	xml_node degamma = root.child("degamma");
	xml_node paramnode = degamma.next_sibling();
	m_dlgDegamma.m_hdrDgData.m_bDegamma_Bypass = atoi(paramnode.attribute("Degamma_bypass").value());

	int mode;
	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = degamma.child(HdrModeList[mode].c_str());
		xml_node LutTable = HdrMode.child("LutTable");

		xml_node paramnode = LutTable.first_child();
		for (int i=0; i < HDR_DEGAMMA_LEVEL; i++)
		{
			m_dlgDegamma.m_hdrDgData.HdrDegammaLut[mode][i]  =  atoi(paramnode.attribute("value").value());
			if ( i != HDR_DEGAMMA_LEVEL - 1) paramnode = paramnode.next_sibling();
		}
	}

	//regamma
	xml_node regamma = root.child("regamma");
	paramnode = regamma.next_sibling();
	//m_dlgRegamma.m_hdrRgData.m_bRegamma_Bypass = atoi(paramnode.attribute("Regamma_bypass").value());
	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = regamma.child(HdrModeList[mode].c_str());
		xml_node LutTable = HdrMode.child("LutTable");
		
		xml_node paramnode = LutTable.first_child();
		for (int i=0; i < HDR_REGAMMA_LEVEL; i++)
		{
			m_dlgRegamma.m_hdrRgData.HdrRegammaLut[mode][i]  =  atoi(paramnode.attribute("value").value());
			if ( i != HDR_REGAMMA_LEVEL - 1) paramnode = paramnode.next_sibling();
		}
		
		xml_node regammaParam = HdrMode.child("regammaParam");
		paramnode = regammaParam.first_child();
		m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step1 = atoi(paramnode.attribute("Step1").value());
		paramnode = paramnode.next_sibling();
		m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step2 = atoi(paramnode.attribute("Step2").value());
		paramnode = paramnode.next_sibling();
		m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step3 = atoi(paramnode.attribute("Step3").value());
		paramnode = paramnode.next_sibling();
		m_dlgRegamma.m_hdrRgData.HdrRgParam[mode].Step4 = atoi(paramnode.attribute("Step4").value());
	}

	//ToneMapping
	xml_node tonemapping = root.child("tonemapping");
	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = tonemapping.child(HdrModeList[mode].c_str());
		xml_node LutTable = HdrMode.child("LutTable");
		
		xml_node paramnode = LutTable.first_child();
		for (int i=0; i < HDR_TMLUT_LEVEL; i++)
		{
			m_dlgTonemapping.m_hdrTMData.HdrTMLut[mode][i]  =  atoi(paramnode.attribute("value").value());
			if ( i != HDR_TMLUT_LEVEL - 1) paramnode = paramnode.next_sibling();
		}
		
		xml_node tonemappingParam = HdrMode.child("tonemappingParam");
		paramnode = tonemappingParam.first_child();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].NormGain = atoi(paramnode.attribute("NormGain").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].BetaGain1 = atoi(paramnode.attribute("BetaGain1").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].UseSel = atoi(paramnode.attribute("UseSel").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step1 = atoi(paramnode.attribute("Step1").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step2 = atoi(paramnode.attribute("Step2").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step3 = atoi(paramnode.attribute("Step3").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].Step4 = atoi(paramnode.attribute("Step4").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].TMBypass = atoi(paramnode.attribute("TMBypass").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].TMForceInRange = atoi(paramnode.attribute("TMForceInRange").value());
		paramnode = paramnode.next_sibling();
		m_dlgTonemapping.m_hdrTMData.HdrTMParam[mode].TMForceRwCur = atoi(paramnode.attribute("TMForceRwCur").value());
	}

	//Config
	xml_node Config = root.child("config");
	paramnode = Config.first_child();
	m_dlgConfig.m_hdrCFGData.Csc1[0][0] = atoi(paramnode.attribute("Csc1_ycr").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[0][1] = atoi(paramnode.attribute("Csc1_ucr").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[0][2] = atoi(paramnode.attribute("Csc1_vcr").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[1][0] = atoi(paramnode.attribute("Csc1_ycg").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[1][1] = atoi(paramnode.attribute("Csc1_ucg").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[1][2] = atoi(paramnode.attribute("Csc1_vcg").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[2][0] = atoi(paramnode.attribute("Csc1_ycb").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[2][1] = atoi(paramnode.attribute("Csc1_ucb").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1[2][2] = atoi(paramnode.attribute("Csc1_vcb").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_ucb2 = atoi(paramnode.attribute("Csc1_ucb2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_vcr2 = atoi(paramnode.attribute("Csc1_vcr2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[0][0] = atoi(paramnode.attribute("Csc2_c11").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[0][1] = atoi(paramnode.attribute("Csc2_c12").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[0][2] = atoi(paramnode.attribute("Csc2_c13").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[1][0] = atoi(paramnode.attribute("Csc2_c21").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[1][1] = atoi(paramnode.attribute("Csc2_c22").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[1][2] = atoi(paramnode.attribute("Csc2_c23").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[2][0] = atoi(paramnode.attribute("Csc2_c31").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[2][1] = atoi(paramnode.attribute("Csc2_c32").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2[2][2] = atoi(paramnode.attribute("Csc2_c33").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[0][0] = atoi(paramnode.attribute("Csc2_c11_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[0][1] = atoi(paramnode.attribute("Csc2_c12_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[0][2] = atoi(paramnode.attribute("Csc2_c13_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[1][0] = atoi(paramnode.attribute("Csc2_c21_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[1][1] = atoi(paramnode.attribute("Csc2_c22_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[1][2] = atoi(paramnode.attribute("Csc2_c23_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[2][0] = atoi(paramnode.attribute("Csc2_c31_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[2][1] = atoi(paramnode.attribute("Csc2_c32_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_2[2][2] = atoi(paramnode.attribute("Csc2_c33_2").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_Offset[0] = atoi(paramnode.attribute("Csc2_offset_r").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_Offset[1] = atoi(paramnode.attribute("Csc2_offset_g").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_Offset[2] = atoi(paramnode.attribute("Csc2_offset_b").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_bypass = atoi(paramnode.attribute("Csc1_bypass").value());
//	paramnode = paramnode.next_sibling();
//	m_dlgConfig.m_hdrCFGData.m_bDegamma_bypass = atoi(paramnode.attribute("Degamma_bypass").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc2_bypass = atoi(paramnode.attribute("Csc2_bypass").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Maxc11_gain_bypass = atoi(paramnode.attribute("Maxc11_gain_bypass").value());
//	paramnode = paramnode.next_sibling();
//	m_dlgConfig.m_hdrCFGData.m_bGamma_bypass = atoi(paramnode.attribute("Gamma_bypass").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc3_bypass = atoi(paramnode.attribute("Csc3_bypass").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Hdr_force_in_range_csc1 = atoi(paramnode.attribute("Force_in_range_csc1").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Hdr_force_in_range_csc3 = atoi(paramnode.attribute("Force_in_range_csc3").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Gamut_map_en = atoi(paramnode.attribute("Gamut_map_en").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_c1_en = atoi(paramnode.attribute("Csc1_c1_en").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Hdr_avg_en = atoi(paramnode.attribute("Hdr_avg_en").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Hdr_alpha_gain = atoi(paramnode.attribute("Hdr_alpha_gain").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Hdr_sat_thr = atoi(paramnode.attribute("Hdr_sat_thr").value());

	xml_node narrownode = Config.child("narrow_range");
	paramnode = narrownode.first_child();
	m_dlgConfig.m_hdrCFGData.Csc1_yls[0] = atoi(paramnode.attribute("Csc1_yls").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_uls[0] = atoi(paramnode.attribute("Csc1_uls").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_vls[0] = atoi(paramnode.attribute("Csc1_vls").value());

	xml_node fullnode = Config.child("full_range");
	paramnode = fullnode.first_child();
	m_dlgConfig.m_hdrCFGData.Csc1_yls[1] = atoi(paramnode.attribute("Csc1_yls").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_uls[1] = atoi(paramnode.attribute("Csc1_uls").value());
	paramnode = paramnode.next_sibling();
	m_dlgConfig.m_hdrCFGData.Csc1_vls[1] = atoi(paramnode.attribute("Csc1_vls").value());


	for (mode = 0; mode < 3; mode++)
	{
		xml_node HdrMode = Config.child(HdrModeList[mode].c_str());
		paramnode = HdrMode.child("param");
		m_dlgConfig.m_hdrCFGData.Csc2_gain[mode] = atoi(paramnode.attribute("Csc2_gain").value());
	}
	
	AfxMessageBox(_T("Import HDR Parameter Successed!"));
	UpdataUI();
}

void CHdrDlg::UpdataUI() 
{
	//m_dlgDegamma.UpDataUI();
	m_dlgRegamma.UpDataUI();
	m_dlgTonemapping.UpDataUI();
	m_dlgConfig.UpDataUI();
}
