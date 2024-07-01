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
#define CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CKeyStoneDlg.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef __WXMSW__
#include <wx/msw/msvcrt.h>      // redefines the new() operator 
#endif

extern CFrmConnect *g_CFrmConnect;
CKeyStoneDlg *g_KeyStone;
/////////////////////////////////////////////////////////////////////////////
// KeyStone dialog


inline void EnableMemLeakCheck()
{
	_CrtSetDbgFlag(_CrtSetDbgFlag(_CRTDBG_REPORT_FLAG|_CRTDBG_LEAK_CHECK_DF));
	_CrtSetBreakAlloc(81);
}

CKeyStoneDlg::CKeyStoneDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CKeyStoneDlg::IDD, pParent)
{
	EnableMemLeakCheck();
	//{{AFX_DATA_INIT(KeyStone)
	m_bKeyStone_Sync = FALSE;
	//}}AFX_DATA_INIT

	g_KeyStone = (CKeyStoneDlg *)this;
	InitialData();
	LoadKeyStoneLib();
}

CKeyStoneDlg::~CKeyStoneDlg()
{	
	if(!pKeyStone)
	{
		FreeLibrary(pKeyStone);
	}

	return;
}

VOID CKeyStoneDlg::LoadKeyStoneLib()
{
	char szPath[MAX_PATH] = {0};
	GetExeFilePath(szPath, "keystone.dll", MAX_PATH);
	pKeyStone = LoadLibrary(szPath);
	if(NULL == pKeyStone)
	{
		CString strErr;
		strErr.Format(_T("Cannot load KeyStone DLL (%s),ErrorCode=0x%X."), szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
		
	}

	m_pfkeystoe_sw_top = (pfkeystoe_sw_top)GetProcAddress(pKeyStone,"keystoe_sw_top");
	if (!m_pfkeystoe_sw_top)
	{
		CString strErr;
		strErr.Format(_T("Cannot load keystoe_sw_top function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}

}

void CKeyStoneDlg::InitialData()
{
	m_keystoneInData.EnVH = 0;
	m_keystoneInData.V = 0;
	m_keystoneInData.H = 0;
	m_keystoneInData.x1 = 3840;
	m_keystoneInData.y1 = 2160;
	m_keystoneInData.x2 = 0;
	m_keystoneInData.y2 = 2160;
	m_keystoneInData.x3 = 3840;
	m_keystoneInData.y3 = 0;
	m_keystoneInData.x4 = 0;
	m_keystoneInData.y4 = 0;
	m_keystoneInData.is_bmp = 1;
	m_keystoneInData.width = 0xf00;
	m_keystoneInData.height = 0x870;
	m_keystoneInData.block3_422_even_avg = 0;
	m_keystoneInData.block3_422 = 0;
	m_keystoneInData.boundary_black = 1;
	m_keystoneInData.line_delay = 0;
	m_keystoneInData.hpf_gain = 1;
	m_keystoneInData.y_max = 0x870;
	m_keystoneInData.x_max = 0xf00;
	m_keystoneInData.keystone_rgb_full_e = 1;
	m_keystoneInData.keystone_ycc_709 = 0;
	m_keystoneInData.keystone_ycc_clip = 1;
	m_keystoneInData.lpf_gain_sel = 0;
	m_keystoneInData.no_dram_mode = 0;

	m_keystoneParam.homography_coeff1_low = 300618848;
	m_keystoneParam.homography_coeff2_low = 31775254;
	m_keystoneParam.homography_coeff3_low = 1196699648;
	m_keystoneParam.homography_coeff4_low = 0;
	m_keystoneParam.homography_coeff5_low = 336200512;
	m_keystoneParam.homography_coeff6_low = 0;
	m_keystoneParam.homography_coeff7_low = 0;
	m_keystoneParam.homography_coeff8_low = 259;
	m_keystoneParam.homography_coeff1_high = 0;
	m_keystoneParam.homography_coeff2_high = 0;
	m_keystoneParam.homography_coeff3_high = 526;
	m_keystoneParam.homography_coeff4_high = 0;
	m_keystoneParam.homography_coeff5_high = 0;
	m_keystoneParam.homography_coeff6_high = 0;
	m_keystoneParam.homography_coeff7_high = 8;
	m_keystoneParam.homography_coeff8_high = 0;
	m_keystoneParam.R_para_shift_bit = 0;
	m_keystoneParam.R_homo_para_h33 = 4194304;
	m_keystoneParam.width = 3840;
	m_keystoneParam.height = 2160;
	m_keystoneParam.block3_422_even_avg = 1;
	m_keystoneParam.block3_422 = 1;
	m_keystoneParam.boundary_black = 1;
	m_keystoneParam.line_delay = 1350;
	m_keystoneParam.hpf_gain = 1;
	m_keystoneParam.y_max = 2160;
	m_keystoneParam.x_max = 3840;
	m_keystoneParam.keystone_rgb_full_e = 1;
	m_keystoneParam.keystone_ycc_709 = 0;
	m_keystoneParam.keystone_ycc_clip = 1;
	m_keystoneParam.no_dram_mode = 0;
	m_keystoneParam.lpf_gain_sel = 0;
}

void CKeyStoneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(AISR)
	DDX_Check(pDX, IDC_CHECK_KEYSTONE_SYNC, m_bKeyStone_Sync);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CKeyStoneDlg, CDialog)
	//{{AFX_MSG_MAP(AISR)
	//ON_WM_PAINT()
 	ON_BN_CLICKED(IDC_BUTTON_READ_XML, OnBTNReadXml)
 	ON_BN_CLICKED(IDC_BUTTON_WRITE_XML, OnBTNWriteXml)
 	ON_BN_CLICKED(IDC_BUTTON_EXPORT_XML, OnBtnSaveParam)
 	ON_BN_CLICKED(IDC_BUTTON_IMPORT_XML, OnBtnLoadParam)
	ON_BN_CLICKED(IDC_BUTTON_CALI, OnBTNCalculate)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// AISR message handlers


BOOL CKeyStoneDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_SYNC))->SetCheck(m_bKeyStone_Sync);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_V))->SetScrollRange(-30, 30, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_H))->SetScrollRange(-30, 30, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X1))->SetScrollRange(1920, 3840, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X2))->SetScrollRange(0, 1920, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X3))->SetScrollRange(1920, 3840,  TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X4))->SetScrollRange(0, 1920, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y1))->SetScrollRange(1080, 2160, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y2))->SetScrollRange(1080, 2160, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y3))->SetScrollRange(0, 1080, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y4))->SetScrollRange(0, 1080, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_WIDTH))->SetScrollRange(0, 3840, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_HEIGHT))->SetScrollRange(0, 2160, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_XMAX))->SetScrollRange(0, 3840, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_YMAX))->SetScrollRange(0, 2160, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_HPF_GAIN))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_LPF_GAIN))->SetScrollRange(0, 4, TRUE);
	UpdateUI();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


BOOL CKeyStoneDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_KEYSTONE_SYNC)
		{
			m_bKeyStone_Sync = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_SYNC))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_KEYSTONE_ENVH)
		{
			m_keystoneInData.EnVH = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_ENVH))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_KEYSTONE_BLOCK3_422_EVEN_AVG)
		{
			m_keystoneInData.block3_422_even_avg = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_BLOCK3_422_EVEN_AVG))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_KEYSTONE_BLOCK3_422)
		{
			m_keystoneInData.block3_422 = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_BLOCK3_422))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_KEYSTONE_BOUNDARY_BLACK)
		{
			m_keystoneInData.boundary_black = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_BOUNDARY_BLACK))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_KEYSTONE_YCC_CLIP)
		{
			m_keystoneInData.keystone_ycc_clip = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_YCC_CLIP))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_KEYSTONE_DRAM_MODE)
		{
			m_keystoneInData.no_dram_mode = ((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_DRAM_MODE))->GetCheck();
		}
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
		case IDC_EDIT_KEYSTONE_V:
			m_keystoneInData.V = GetDlgItemInt(IDC_EDIT_KEYSTONE_V);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_V))->SetScrollPos(m_keystoneInData.V);
			LIMIT_RANGE(m_keystoneInData.V, -30, 30);
			break;
		case IDC_EDIT_KEYSTONE_H:
			m_keystoneInData.H = GetDlgItemInt(IDC_EDIT_KEYSTONE_H);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_H))->SetScrollPos(m_keystoneInData.H);
			LIMIT_RANGE(m_keystoneInData.H, -30, 30);
			break;
		case IDC_EDIT_KEYSTONE_WIDTH:
			m_keystoneInData.width = GetDlgItemInt(IDC_EDIT_KEYSTONE_WIDTH);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_WIDTH))->SetScrollPos(m_keystoneInData.width);
			LIMIT_RANGE(m_keystoneInData.width, 0, 3840);
			break;
		case IDC_EDIT_KEYSTONE_HEIGHT:
			m_keystoneInData.height = GetDlgItemInt(IDC_EDIT_KEYSTONE_HEIGHT);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_HEIGHT))->SetScrollPos(m_keystoneInData.height);
			LIMIT_RANGE(m_keystoneInData.height, 0, 2160);
			break;
		case IDC_EDIT_KEYSTONE_XMAX:
			m_keystoneInData.x_max = GetDlgItemInt(IDC_EDIT_KEYSTONE_XMAX);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_XMAX))->SetScrollPos(m_keystoneInData.x_max);
			LIMIT_RANGE(m_keystoneInData.x_max, 0, 3840);
			break;
		case IDC_EDIT_KEYSTONE_YMAX:
			m_keystoneInData.y_max = GetDlgItemInt(IDC_EDIT_KEYSTONE_YMAX);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_YMAX))->SetScrollPos(m_keystoneInData.y_max);
			LIMIT_RANGE(m_keystoneInData.y_max, 0, 2160);
			break;
		case IDC_EDIT_KEYSTONE_LPF_GAIN:
			m_keystoneInData.lpf_gain_sel = GetDlgItemInt(IDC_EDIT_KEYSTONE_LPF_GAIN);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_LPF_GAIN))->SetScrollPos(m_keystoneInData.lpf_gain_sel);
			LIMIT_RANGE(m_keystoneInData.lpf_gain_sel, 0, 4);
			break;
		case IDC_EDIT_KEYSTONE_HPF_GAIN:
			m_keystoneInData.hpf_gain = GetDlgItemInt(IDC_EDIT_KEYSTONE_HPF_GAIN);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_HPF_GAIN))->SetScrollPos(m_keystoneInData.hpf_gain);
			LIMIT_RANGE(m_keystoneInData.hpf_gain, 0, 255);
			break;
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CKeyStoneDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case SB_ENDSCROLL:
		break;
	default:
		;
	}
	//if(nSBCode!=SB_ENDSCROLL)
	//{
		pScrollBar->SetScrollPos(iPos);	
	//}

	switch(iID)
	{
	case IDC_SCROLLBAR_KEYSTONE_V:
		m_keystoneInData.V = iPos;
		break;

	case IDC_SCROLLBAR_KEYSTONE_H:
		m_keystoneInData.H = iPos;
		//LIMIT_RANGE(m_keystoneInData.H, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_WIDTH:
		m_keystoneInData.width = iPos;
		//LIMIT_RANGE(m_keystoneInData.width, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_HEIGHT:
		m_keystoneInData.height = iPos;
		//LIMIT_RANGE(m_keystoneInData.height , -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_X1:
		m_keystoneInData.x1 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x1, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_X2:
		m_keystoneInData.x2 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x2, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_X3:
		m_keystoneInData.x3 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x3, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_X4:
		m_keystoneInData.x4 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x4, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_Y1:
		m_keystoneInData.y1 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x1, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_Y2:
		m_keystoneInData.y2 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x2, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_Y3:
		m_keystoneInData.y3 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x3, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_Y4:
		m_keystoneInData.y4 = iPos;
		//LIMIT_RANGE(m_keystoneInData.x4, -128, 127);
		break;

	case IDC_SCROLLBAR_KEYSTONE_XMAX:
		m_keystoneInData.x_max = iPos;
		//LIMIT_RANGE(m_keystoneInData.x_max, 0, 10);
		break;

	case IDC_SCROLLBAR_KEYSTONE_YMAX:
		m_keystoneInData.y_max = iPos;
		//LIMIT_RANGE(m_keystoneInData.y_max, 0, 10);
		break;

	case IDC_SCROLLBAR_KEYSTONE_HPF_GAIN:
		m_keystoneInData.hpf_gain= iPos;
		//LIMIT_RANGE(m_keystoneInData.x_max, 0, 10);
		break;

	case IDC_SCROLLBAR_KEYSTONE_LPF_GAIN:
		m_keystoneInData.lpf_gain_sel= iPos;
		//LIMIT_RANGE(m_keystoneInData.x_max, 0, 10);
		break;
	}
	UpdateUI();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CKeyStoneDlg::OnBTNWriteXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		m_keystoneCommon.m_keystoneXml.block3_422_even_avg = m_keystoneInData.block3_422_even_avg;
		m_keystoneCommon.m_keystoneXml.block3_422 = m_keystoneInData.block3_422;
		m_keystoneCommon.m_keystoneXml.boundary_black = m_keystoneInData.boundary_black;
		m_keystoneCommon.m_keystoneXml.line_delay = m_keystoneInData.line_delay;
		m_keystoneCommon.m_keystoneXml.hpf_gain = m_keystoneInData.hpf_gain;
		m_keystoneCommon.m_keystoneXml.y_max = m_keystoneInData.y_max;
		m_keystoneCommon.m_keystoneXml.x_max = m_keystoneInData.x_max;
		m_keystoneCommon.m_keystoneXml.keystone_rgb_full_e = m_keystoneInData.keystone_rgb_full_e;
		m_keystoneCommon.m_keystoneXml.keystone_ycc_709 = m_keystoneInData.keystone_ycc_709;
		m_keystoneCommon.m_keystoneXml.keystone_ycc_clip = m_keystoneInData.keystone_ycc_clip;
		m_keystoneCommon.m_keystoneXml.no_dram_mode = m_keystoneInData.no_dram_mode;
		m_keystoneCommon.m_keystoneXml.lpf_gain_sel = m_keystoneInData.lpf_gain_sel;
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_KeyStone, BSL_CMD_WRITE_TUNING_MODULE_XML, &m_keystoneCommon, sizeof(KeyStoneCommon));
		if (!bRet)
		{
			AfxMessageBox("Write KeyStone XML Failed!");
		}
		else
		{
			AfxMessageBox("Write keystone XML Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}

void CKeyStoneDlg::OnBTNReadXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_KeyStone, BSL_CMD_READ_TUNING_MODULE_XML, &m_keystoneCommon, sizeof(KeyStoneCommon));
		if (nRet != sizeof(KeyStoneCommon))
		{
			AfxMessageBox("Read KeyStone XML Failed!");
			return;
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
	m_keystoneInData.block3_422_even_avg = m_keystoneCommon.m_keystoneXml.block3_422_even_avg;
	m_keystoneInData.block3_422 = m_keystoneCommon.m_keystoneXml.block3_422;
	m_keystoneInData.boundary_black = m_keystoneCommon.m_keystoneXml.boundary_black;
	m_keystoneInData.line_delay = m_keystoneCommon.m_keystoneXml.line_delay;
	m_keystoneInData.hpf_gain = m_keystoneCommon.m_keystoneXml.hpf_gain;
	m_keystoneInData.y_max = m_keystoneCommon.m_keystoneXml.y_max;
	m_keystoneInData.x_max = m_keystoneCommon.m_keystoneXml.x_max;
	m_keystoneInData.keystone_rgb_full_e = m_keystoneCommon.m_keystoneXml.keystone_rgb_full_e;
	m_keystoneInData.keystone_ycc_709 = m_keystoneCommon.m_keystoneXml.keystone_ycc_709;
	m_keystoneInData.keystone_ycc_clip = m_keystoneCommon.m_keystoneXml.keystone_ycc_clip;
	m_keystoneInData.no_dram_mode = m_keystoneCommon.m_keystoneXml.no_dram_mode;
	m_keystoneInData.lpf_gain_sel = m_keystoneCommon.m_keystoneXml.lpf_gain_sel;
	UpdateUI();
}

BOOL CKeyStoneDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

void CKeyStoneDlg::OnBtnLoadParam()
{

	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST,_T("KeyStone Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Import KeyStone Parameter Faild!"));
		return;
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) 
	{ //¼ÓÔØxmlÎÄ¼þ
		AfxMessageBox(_T("Import KeyStone Parameter Faild!"));
		return;
	}
	char* ptr;
	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_keystoneCommon.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	m_keystoneCommon.version = strtoul(enhance.attribute("version").value(),&ptr, 10);


	xml_node REG_KEYSTONE_T = root.child("keystone_param");

	xml_node paramnode = REG_KEYSTONE_T.first_child();
	m_keystoneInData.block3_422_even_avg = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.block3_422 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.boundary_black = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.line_delay = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.hpf_gain = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.y_max = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.x_max = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.keystone_rgb_full_e = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.keystone_ycc_709 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.keystone_ycc_clip = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.no_dram_mode = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_keystoneInData.lpf_gain_sel = atoi(paramnode.attribute("DecValue").value());

	AfxMessageBox(_T("Import KeyStone Parameter Successed!"));
	UpdateUI();
}

void CKeyStoneDlg::OnBtnSaveParam()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("KeyStone.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("HDR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Export KeyStone Parameter Successed!"));
	}

	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	xml_node root = doc.append_child("root");

	xml_node enhance = root.append_child("enhance");
	enhance.append_attribute("major_version") = m_keystoneCommon.nMajorVersion;
	enhance = root.append_child("enhance");
	enhance.append_attribute("version") = GetCurrentTimeByMinite();

	//REG_KEYSTONE_T
	xml_node REG_KEYSTONE_T = root.append_child("keystone_param");

	xml_node paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "block3_422_even_avg";
	paramnode.append_attribute("DecValue") = m_keystoneInData.block3_422_even_avg;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "block3_422";
	paramnode.append_attribute("DecValue") = m_keystoneInData.block3_422;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "boundary_black";
	paramnode.append_attribute("DecValue") = m_keystoneInData.boundary_black;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "line_delay";
	paramnode.append_attribute("DecValue") = m_keystoneInData.line_delay;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "hpf_gain";
	paramnode.append_attribute("DecValue") = m_keystoneInData.hpf_gain;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "y_max";
	paramnode.append_attribute("DecValue") = m_keystoneInData.y_max;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "x_max";
	paramnode.append_attribute("DecValue") = m_keystoneInData.x_max;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "keystone_rgb_full_e";
	paramnode.append_attribute("DecValue") = m_keystoneInData.keystone_rgb_full_e;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "keystone_ycc_709";
	paramnode.append_attribute("DecValue") = m_keystoneInData.keystone_ycc_709;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "keystone_ycc_clip";
	paramnode.append_attribute("DecValue") = m_keystoneInData.keystone_ycc_clip;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "no_dram_mode";
	paramnode.append_attribute("DecValue") = m_keystoneInData.no_dram_mode;

	paramnode = REG_KEYSTONE_T.append_child("param");
	paramnode.append_attribute("Name") = "lpf_gain_sel";
	paramnode.append_attribute("DecValue") = m_keystoneInData.lpf_gain_sel;
	//Save Xml file
	AfxMessageBox(_T("Export KeyStone Parameter Successed!"));
	doc.save_file(dlg.GetPathName());

}

void CKeyStoneDlg::UpdateUI()
{	
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_ENVH))->SetCheck(m_keystoneInData.EnVH);
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_BLOCK3_422_EVEN_AVG))->SetCheck(m_keystoneInData.block3_422_even_avg);
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_BLOCK3_422))->SetCheck(m_keystoneInData.block3_422);
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_BOUNDARY_BLACK))->SetCheck(m_keystoneInData.boundary_black);
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_YCC_CLIP))->SetCheck(m_keystoneInData.keystone_ycc_clip);
	((CButton*)GetDlgItem(IDC_CHECK_KEYSTONE_DRAM_MODE))->SetCheck(m_keystoneInData.no_dram_mode);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_V))->SetScrollPos(m_keystoneInData.V);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_V, m_keystoneInData.V);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_H))->SetScrollPos(m_keystoneInData.H);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_H, m_keystoneInData.H);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X1))->SetScrollPos(m_keystoneInData.x1);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_X1, m_keystoneInData.x1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X2))->SetScrollPos(m_keystoneInData.x2);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_X2, m_keystoneInData.x2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X3))->SetScrollPos(m_keystoneInData.x3);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_X3, m_keystoneInData.x3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X4))->SetScrollPos(m_keystoneInData.x4);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_X4, m_keystoneInData.x4);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y1))->SetScrollPos(m_keystoneInData.y1);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_Y1, m_keystoneInData.y1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y2))->SetScrollPos(m_keystoneInData.y2);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_Y2, m_keystoneInData.y2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y3))->SetScrollPos(m_keystoneInData.y3);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_Y3, m_keystoneInData.y3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y4))->SetScrollPos(m_keystoneInData.y4);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_Y4, m_keystoneInData.y4);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_WIDTH))->SetScrollPos(m_keystoneInData.width);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_WIDTH, m_keystoneInData.width);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_HEIGHT))->SetScrollPos(m_keystoneInData.height);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_HEIGHT, m_keystoneInData.height);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_XMAX))->SetScrollPos(m_keystoneInData.x_max);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_XMAX, m_keystoneInData.x_max);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_YMAX))->SetScrollPos(m_keystoneInData.y_max);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_YMAX, m_keystoneInData.y_max);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_HPF_GAIN))->SetScrollPos(m_keystoneInData.hpf_gain);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_HPF_GAIN, m_keystoneInData.hpf_gain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_KEYSTONE_LPF_GAIN))->SetScrollPos(m_keystoneInData.lpf_gain_sel);
	SetDlgItemInt(IDC_EDIT_KEYSTONE_LPF_GAIN, m_keystoneInData.lpf_gain_sel);

	//if(m_keystoneInData.EnVH)
	//{
	//	 GetDlgItem(IDC_CHECK_KEYSTONE_ENVH)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X1)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X2)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X3)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_X4)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y1)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y2)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y3)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_SCROLLBAR_KEYSTONE_Y4)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_EDIT_KEYSTONE_X1)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_EDIT_KEYSTONE_X2)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_EDIT_KEYSTONE_X3)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_EDIT_KEYSTONE_X4)->ShowWindow(FALSE);
 //		 GetDlgItem(IDC_EDIT_KEYSTONE_Y1)->ShowWindow(FALSE);
 //		 GetDlgItem(IDC_EDIT_KEYSTONE_Y2)->ShowWindow(FALSE);
 //		 GetDlgItem(IDC_EDIT_KEYSTONE_Y3)->ShowWindow(FALSE);
	//	 GetDlgItem(IDC_EDIT_KEYSTONE_Y4)->ShowWindow(FALSE);
	//}

}

void CKeyStoneDlg::OnBTNCalculate()
{
	if (g_bThreadRunning) return;
	int ret = m_pfkeystoe_sw_top(&m_keystoneInData, &m_keystoneParam);
	if(ret == -1){
		AfxMessageBox("The coordinate order is reversed! PleaseCheck!");
		return;
	} 
	else if(ret == 1)
	{
		AfxMessageBox("The coordinates are out of range! PleaseCheck!");
		return;
	}
	else if(ret == 2)
	{
		AfxMessageBox("The slope value is too large!");
	}
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_KeyStone,BSL_CMD_WRITE_TUNING_MODULE, &m_keystoneParam, sizeof(m_keystoneParam));
	if (!bRet)
	{
		AfxMessageBox("Write keystone parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write keystone parameter Successed!");
	}

}


