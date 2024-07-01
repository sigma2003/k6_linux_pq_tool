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
#include "CCprDlg.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CCprDlg *g_pCpr;
extern CFrmConnect *g_CFrmConnect;
//extern CCprEncDlg *g_pCprEnc;
//extern CCprDecDlg *g_pCprDec;
/////////////////////////////////////////////////////////////////////////////
// CPR dialog

CCprDlg::CCprDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCprDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPR)

	//}}AFX_DATA_INIT

	g_pCpr = (CCprDlg *)this;
	m_nCurMode = 0;
	InitialCprData();
}

CCprDlg::~CCprDlg()
{	

}

void CCprDlg::InitialCprData()
{

	for(int mode = 0 ; mode < 3; mode++) //HDMI VIP LocalDimming
	{
		m_cprCommon.m_cprParam[mode].gen_mode_10bit = 1;
		m_cprCommon.m_cprParam[mode].pixel_format = 2;
		m_cprCommon.m_cprParam[mode].is_lossless = 0;
		m_cprCommon.m_cprParam[mode].align_en = 0;
		m_cprCommon.m_cprParam[mode].csc_en = 0;
		m_cprCommon.m_cprParam[mode].icsc_en = 0;
		m_cprCommon.m_cprParam[mode].csc_format = 0;
		m_cprCommon.m_cprParam[mode].trans_en = 0;
		m_cprCommon.m_cprParam[mode].mirror_en = 0;
		m_cprCommon.m_cprParam[mode].flip_en = 1;
		m_cprCommon.m_cprParam[mode].core_num = 2;
		m_cprCommon.m_cprParam[mode].hop_interval = 0;
		m_cprCommon.m_cprParam[mode].anchor_en = 1;
		m_cprCommon.m_cprParam[mode].k_ini = 1;
		m_cprCommon.m_cprParam[mode].bp_penalty = 0;
		m_cprCommon.m_cprParam[mode].lf_pred_mode = 3;
		m_cprCommon.m_cprParam[mode].lf_pmap_shift = 0;
		m_cprCommon.m_cprParam[mode].lf_lastline_en = 1;
		m_cprCommon.m_cprParam[mode].lf_dict_en = 1;
		m_cprCommon.m_cprParam[mode].lf_pkt_budget_bits = 120;
		m_cprCommon.m_cprParam[mode].lf_init_budget_bits = 240;
		m_cprCommon.m_cprParam[mode].lf_var_thr0 = 16;
		m_cprCommon.m_cprParam[mode].lf_var_thr1 = 32;
		m_cprCommon.m_cprParam[mode].lf_credit[0] = -16;
		m_cprCommon.m_cprParam[mode].lf_credit[1] = -12;
		m_cprCommon.m_cprParam[mode].lf_credit[2] = -8;
		m_cprCommon.m_cprParam[mode].lf_credit[3] = -4;
		m_cprCommon.m_cprParam[mode].lf_credit[4] = 0;
		m_cprCommon.m_cprParam[mode].lf_credit[5] = 4;
		m_cprCommon.m_cprParam[mode].lf_credit[6] = 8;
		m_cprCommon.m_cprParam[mode].lf_credit[7] = 12;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[0] = 0x777;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[1] = 0x777;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[2] = 0x667;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[3] = 0x666;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[4] = 0x556;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[5] = 0x555;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[6] = 0x445;
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[7] = 0x444;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][0] = 0x111;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][1] = 0x222;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][2] = 0x222;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][3] = 0x222;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][4] = 0x332;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][5] = 0x333;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][6] = 0x443;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][7] = 0x444;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][0] = 0x222;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][1] = 0x111;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][2] = 0x221;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][3] = 0x222;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][4] = 0x332;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][5] = 0x333;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][6] = 0x443;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][7] = 0x444;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][0] = 0x111;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][1] = 0x111;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][2] = 0x221;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][3] = 0x222;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][4] = 0x332;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][5] = 0x333;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][6] = 0x443;
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][7] = 0x444;
		m_cprCommon.m_cprParam[mode].hf_pred_mode = 3;
		m_cprCommon.m_cprParam[mode].hf_pmap_shift = 0;
		m_cprCommon.m_cprParam[mode].hf_lastline_en = 1;
		m_cprCommon.m_cprParam[mode].hf_dict_en = 1;
		m_cprCommon.m_cprParam[mode].hf_pkt_budget_bits = 101;
		m_cprCommon.m_cprParam[mode].hf_init_budget_bits = 101;
		m_cprCommon.m_cprParam[mode].hf_var_thr0 = 16;
		m_cprCommon.m_cprParam[mode].hf_var_thr1 = 32;
		m_cprCommon.m_cprParam[mode].hf_credit[0] = -16;
		m_cprCommon.m_cprParam[mode].hf_credit[1] = -12;
		m_cprCommon.m_cprParam[mode].hf_credit[2] = -8;
		m_cprCommon.m_cprParam[mode].hf_credit[3] = -4;
		m_cprCommon.m_cprParam[mode].hf_credit[4] = 0;
		m_cprCommon.m_cprParam[mode].hf_credit[5] = 4;
		m_cprCommon.m_cprParam[mode].hf_credit[6] = 8;
		m_cprCommon.m_cprParam[mode].hf_credit[7] = 12;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[0] = 0x777;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[1] = 0x777;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[2] = 0x667;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[3] = 0x666;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[4] = 0x556;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[5] = 0x555;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[6] = 0x445;
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[7] = 0x444;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][0] = 0x111;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][1] = 0x222;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][2] = 0x222;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][3] = 0x222;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][4] = 0x332;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][5] = 0x333;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][6] = 0x443;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][7] = 0x444;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][0] = 0x222;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][1] = 0x111;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][2] = 0x221;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][3] = 0x222;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][4] = 0x332;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][5] = 0x333;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][6] = 0x443;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][7] = 0x444;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][0] = 0x111;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][1] = 0x111;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][2] = 0x221;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][3] = 0x222;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][4] = 0x332;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][5] = 0x333;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][6] = 0x443;
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][7] = 0x444;
		m_cprCommon.m_cprParam[mode].csc_coef[0][0] = 871;
		m_cprCommon.m_cprParam[mode].csc_coef[0][1] = 2929;
		m_cprCommon.m_cprParam[mode].csc_coef[0][2] = 296;
		m_cprCommon.m_cprParam[mode].csc_coef[0][3] = 0;
		m_cprCommon.m_cprParam[mode].csc_coef[1][0] = -496;
		m_cprCommon.m_cprParam[mode].csc_coef[1][1] = -1579;
		m_cprCommon.m_cprParam[mode].csc_coef[1][2] = 2048;
		m_cprCommon.m_cprParam[mode].csc_coef[1][3] = 512;
		m_cprCommon.m_cprParam[mode].csc_coef[2][0] = 2048;
		m_cprCommon.m_cprParam[mode].csc_coef[2][1] = -1860;
		m_cprCommon.m_cprParam[mode].csc_coef[2][2] = -188;
		m_cprCommon.m_cprParam[mode].csc_coef[2][3] = 512;
		m_cprCommon.m_cprParam[mode].icsc_coef[0][0] = 4096;
		m_cprCommon.m_cprParam[mode].icsc_coef[0][1] = 0;
		m_cprCommon.m_cprParam[mode].icsc_coef[0][2] = 6450;
		m_cprCommon.m_cprParam[mode].icsc_coef[0][3] = -806;
		m_cprCommon.m_cprParam[mode].icsc_coef[1][0] = 4096;
		m_cprCommon.m_cprParam[mode].icsc_coef[1][1] = -767;
		m_cprCommon.m_cprParam[mode].icsc_coef[1][2] = -1917;
		m_cprCommon.m_cprParam[mode].icsc_coef[1][3] = 7335;
		m_cprCommon.m_cprParam[mode].icsc_coef[2][0] = 4096;
		m_cprCommon.m_cprParam[mode].icsc_coef[2][1] = 7601;
		m_cprCommon.m_cprParam[mode].icsc_coef[2][2] = 0;
		m_cprCommon.m_cprParam[mode].icsc_coef[2][3] = 950;
	}

}

void CCprDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPR)
	DDX_Control(pDX, IDC_TAB_CPR, m_CPR);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCprDlg, CDialog)
	//{{AFX_MSG_MAP(CPR)
	//ON_WM_PAINT()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_CPR, OnSelchangeTabCpr)
	ON_BN_CLICKED(IDC_BTN_CPR_EXPORT, OnBtnCprSaveParam)
	ON_BN_CLICKED(IDC_BTN_CPR_IMPORT, OnBtnCprLoadParam)
	ON_BN_CLICKED(IDC_BUTTON_CPR_WRITEXML, OnBTNWriteXml)
	ON_BN_CLICKED(IDC_BUTTON_CPR_READXML, OnBTNReadXml)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_CPR_SETVALUE, &CCprDlg::OnCprSetvalue)
	ON_BN_CLICKED(IDC_BTN_CPR_GETVALUE, &CCprDlg::OnCprGetvalue)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPR message handlers


BOOL CCprDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	((CComboBox *)GetDlgItem(IDC_COMBO_CPR_MODE))->SetCurSel(m_nCurMode);
 	CreateSubWindow();
 	ChangeTabSel(0);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CCprDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_CPR_MODE)
		{
			m_nCurMode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			m_dlgEnc.UpdataUI();
			m_dlgDec.UpdataUI();
		}
		break;
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_CPR_ALIGN_ENABLE)
		{
			m_cprCommon.m_cprParam[m_nCurMode].align_en = ((CButton*)GetDlgItem(IDC_CHECK_CPR_ALIGN_ENABLE))->GetCheck();
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CCprDlg::OnSelchangeTabCpr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	ChangeTabSel(m_CPR.GetCurSel());
	//TODO::::::!!!!!!!!!!!!!!!!!!SetDlgItem();

	*pResult = 0;
}

void CCprDlg::ChangeTabSel(int nIndex) 
{
	BOOL bSub1 = FALSE, bSub2 = FALSE;

	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_CPR.GetCurSel();
	else
		m_CPR.SetCurSel(nIndex);

	switch(nIndex)
	{
	case 0:
		bSub1 = TRUE;
		break;
	case 1:
		bSub2 = TRUE;
		break;
	default:
		break;
	}

	m_dlgEnc.EnableWindow(bSub1);
	m_dlgEnc.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);
	if(bSub1) m_dlgEnc.SetDlgItem();

	m_dlgDec.EnableWindow(bSub2);
	m_dlgDec.ShowWindow(bSub2 ? SW_SHOW : SW_HIDE);
	if(bSub2) m_dlgDec.SetDlgItem();
}

void CCprDlg::CreateSubWindow()
{
	TCHAR szSubName[2][10] = {"Enc", "Dec"};
	CRect rect;
	int i = 0, num = 2;

	for (i=0; i<num; i++)
	{
		m_CPR.InsertItem(i, szSubName[i]);
	}

	m_CPR.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_CPR.AdjustRect(FALSE, &rect);

	m_dlgEnc.Create(IDD_DIALOG_CPR_ENC, this);
	m_dlgEnc.MoveWindow(&rect, FALSE);	

	m_dlgDec.Create(IDD_DIALOG_CPR_DEC, this);
	m_dlgDec.MoveWindow(&rect, FALSE);
}

void CCprDlg::OnBTNWriteXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_CPR, BSL_CMD_WRITE_TUNING_MODULE_XML, &m_cprCommon, sizeof(m_cprCommon));
		if (!bRet)
		{
			AfxMessageBox("Write Cpr xml Failed!");
			return;
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
	AfxMessageBox("Write Cpr xml Successed!");
}

void CCprDlg::OnBTNReadXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_CPR, BSL_CMD_READ_TUNING_MODULE_XML, &m_cprCommon, sizeof(m_cprCommon));
		if (nRet != sizeof(CPR_PARAM))
		{
			AfxMessageBox("Read Cpr XML Failed!");
			return;
		}
		else
		{
			m_dlgEnc.UpdataUI();
			m_dlgDec.UpdataUI();
			((CButton*)GetDlgItem(IDC_CHECK_CPR_ALIGN_ENABLE))->SetCheck(m_cprCommon.m_cprParam[m_nCurMode].align_en);
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}

VOID CCprDlg::OnBtnCprLoadParam()
{
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST,_T("Cpr Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Open xml File Fail"));
		return;
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) 
	{ //¼ÓÔØxmlÎÄ¼þ
		AfxMessageBox(_T("Load Cpr Param Fail"));
		return;
	}

	string CprMode[3] = {"HDMI", "VIP", "Local_dimming"};
	int decNum = 1;
	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_cprCommon.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_cprCommon.version = strtoul(enhance.attribute("version").value(),&ptr, 10);


	for(int mode = 0; mode < 3; mode++)
	{		
		xml_node cprmode = root.find_child_by_attribute("mode","Name",CprMode[mode].c_str());
		
		xml_node paramnode = cprmode.first_child();
		m_cprCommon.m_cprParam[mode].gen_mode_10bit = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].pixel_format = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].is_lossless = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].align_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_format = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].trans_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].mirror_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].flip_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].core_num = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hop_interval = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].anchor_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].k_ini = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].bp_penalty = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_pred_mode = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_pmap_shift = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_lastline_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_dict_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_pkt_budget_bits = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_init_budget_bits = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_var_thr0 = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_var_thr1 = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_credit[7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_qbpp[7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][7] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_pred_mode = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_pmap_shift = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_lastline_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_dict_en = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_pkt_budget_bits = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_init_budget_bits = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_var_thr0 = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_var_thr1 = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_credit[7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_qbpp[7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][7] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][4] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][5] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][6] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][7] = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[0][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[0][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[0][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[0][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[1][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[1][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[1][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[1][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[2][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[2][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[2][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].csc_coef[2][3] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[0][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[0][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[0][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[0][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[1][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[1][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[1][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[1][3] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[2][0] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[2][1] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[2][2] = atoi(paramnode.attribute("DecValue").value());
		paramnode = paramnode.next_sibling();
		m_cprCommon.m_cprParam[mode].icsc_coef[2][3] = atoi(paramnode.attribute("DecValue").value());

	}
	m_dlgEnc.UpdataUI();
	m_dlgDec.UpdataUI();
	AfxMessageBox(_T("Import MEMC Parameter Successed!"));
}

VOID CCprDlg::OnBtnCprSaveParam()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("Cpr.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("CPR Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Save Param Fail!"));
		return;
	}
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "yes";
	int decNum = 1;
	string CprMode[3] = {"HDMI", "VIP", "Local_dimming"};
	//root
	xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_cprCommon.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	for(int mode = 0; mode < 3; mode++)
	{

		xml_node cprmode = root.append_child("mode"); // HDMI VIP LOCALDIMMING
		cprmode.append_attribute("Name") = CprMode[mode].c_str();

		xml_node paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "gen_mode_10bit";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].gen_mode_10bit;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "pixel_format";
		paramnode.append_attribute("DecValue") =  m_cprCommon.m_cprParam[mode].pixel_format;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "is_lossless";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].is_lossless;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "align_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].align_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_format";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_format;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "trans_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].trans_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "mirror_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].mirror_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "flip_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].flip_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "core_num";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].core_num;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hop_interval";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hop_interval;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "anchor_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].anchor_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "k_ini";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].k_ini;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "bp_penalty";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].bp_penalty;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_pred_mode";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_pred_mode;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_pmap_shift";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_pmap_shift;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_lastline_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_lastline_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_dict_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_dict_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_pkt_budget_bits";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_pkt_budget_bits;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_init_budget_bits";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_init_budget_bits;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_var_thr0";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_var_thr0;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_var_thr1";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_var_thr1;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit0";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit1";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit2";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit3";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit4";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit5";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit6";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_credit7";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_credit[7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp0";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp1";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp2";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp3";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp4";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp5";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp6";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_qbpp7";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_qbpp[7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var00";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var01";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var02";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var03";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var04";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var05";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var06";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var07";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[0][7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var10";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var11";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var12";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var13";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var14";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var15";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var16";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var17";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[1][7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var20";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var21";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var22";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var23";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var24";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var25";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var26";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "lf_curve_trunc_var27";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].lf_curve_trunc_var[2][7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_pred_mode";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_pred_mode;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_pmap_shift";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_pmap_shift;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_lastline_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_lastline_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_dict_en";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_dict_en;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_pkt_budget_bits";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_pkt_budget_bits;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_init_budget_bits";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_init_budget_bits;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_var_thr0";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_var_thr0;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_var_thr1";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_var_thr1;

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit0";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit1";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit2";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit3";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit4";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit5";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit6";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_credit7";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_credit[7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp0";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp1";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp2";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp3";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp4";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp5";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp6";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_qbpp7";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_qbpp[7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var00";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][0];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var01";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][1];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var02";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][2];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var03";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][3];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var04";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][4];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var05";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][5];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var06";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][6];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var07";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[0][7];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var10";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var11";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var12";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var13";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][3];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var14";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][4];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var15";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][5];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var16";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][6];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var17";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[1][7];

		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var20";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var21";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var22";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var23";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][3];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var24";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][4];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var25";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][5];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var26";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][6];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "hf_curve_trunc_var27";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].hf_curve_trunc_var[2][7];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef00";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[0][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef01";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[0][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef02";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[0][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef03";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[0][3];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef10";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[1][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef11";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[1][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef12";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[1][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef13";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[1][3];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef20";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[2][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef21";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[2][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef22";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[2][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "csc_coef23";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].csc_coef[2][3];


		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef00";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[0][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef01";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[0][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef02";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[0][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef03";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[0][3];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef10";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[1][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef11";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[1][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef12";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[1][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef13";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[1][3];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef20";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[2][0];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef21";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[2][1];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef22";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[2][2];
		paramnode = cprmode.append_child("param");
		paramnode.append_attribute("Name") = "icsc_coef23";
		paramnode.append_attribute("DecValue") = m_cprCommon.m_cprParam[mode].icsc_coef[2][3];

	}

	//Save Xml file
	if(doc.save_file(dlg.GetPathName()))
	{
		AfxMessageBox(_T("Export Cpr Parameter Successed!"));
	}
	else
	{
		AfxMessageBox(_T("Export Cpr Parameter Failed!"));
	}
}


void CCprDlg::OnCprSetvalue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_CPR,BSL_CMD_WRITE_TUNING_MODULE, &m_cprCommon.m_cprParam[m_nCurMode], sizeof(m_cprCommon.m_cprParam[m_nCurMode]));
	if (!bRet)
	{
		AfxMessageBox("Write CPR parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write CPR parameter Successed!");
	}
}

void CCprDlg::OnCprGetvalue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_CPR, BSL_CMD_READ_TUNING_MODULE, &m_cprCommon.m_cprParam[m_nCurMode], sizeof(m_cprCommon.m_cprParam[m_nCurMode]));
	if (nRet != sizeof(m_cprCommon.m_cprParam[m_nCurMode]))
	{
		AfxMessageBox("Read CPR parameter Failed!");
		return;
	}
	((CButton*)GetDlgItem(IDC_CHECK_CPR_ALIGN_ENABLE))->SetCheck(m_cprCommon.m_cprParam[m_nCurMode].align_en);
	m_dlgEnc.UpdataUI();
	m_dlgDec.UpdataUI();
}
