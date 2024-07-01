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
#include "AisrDlg.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFrmConnect *g_CFrmConnect;
CAisrDlg *g_Aisr;
/////////////////////////////////////////////////////////////////////////////
// AISR dialog

CAisrDlg::CAisrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAisrDlg::IDD, pParent)
{
	//m_bAisr_Sync = FALSE;
	m_table_view = FALSE;
	g_Aisr = (CAisrDlg *)this;
	m_modeIndex = 0;
	m_headIndex = 0;
	InitialAisrData();
}

CAisrDlg::~CAisrDlg()
{	

}

void CAisrDlg::InitialAisrData()
{
	memset(&m_aisrHeader.header,0xFF,sizeof(char)*6);
	m_refParam.CnnInWidth = 1280;
	m_refParam.CnnInHeight = 720;
	m_refParam.CnnOutWidth = 3840;
	m_refParam.CnnOutHeight = 2160;
	m_refParam.BicubicInWidth = 3840;
	m_refParam.BicubicInHeight = 2160;

	strcpy(m_sceneInfo.mode_name, "4K_DTV_480i/576i");
	m_sceneInfo.length = sizeof(m_sceneInfo.mode_name);
	m_sceneInfo.panel_type = 0;
	m_sceneInfo.reso_type = 0;
	m_sceneInfo.source_type = 0;

	for(int modeid = 0; modeid <21; modeid++)
	{
		m_aisrBin.aisrData[modeid].modeidx = modeid;
		m_aisrBin.aisrData[modeid].BlendEnable = 0;
		m_aisrBin.aisrData[modeid].BlendWeight = 16;

		m_aisrBin.aisrData[modeid].AisrScale = mode4k_info[0][modeid];
		m_aisrBin.aisrData[modeid].LiteEnable = mode4k_info[1][modeid];
		m_postScale = mode4k_info[2][modeid];

		for(int idx = 0; idx < 24; idx ++)
		{
			m_aisrBin.aisrData[modeid].Bicu2346[idx] = bicu2346[mode4k_info[3][modeid]][idx];
		}

		memset(&m_aisrBin.aisrData[modeid].CnnWeight, 0, sizeof(AISR_CNN_WEIGHT));
	}
	for (int i = 0; i < 64; i++) 
	{
		m_allHead.head[i].panel_type = 0;
		m_allHead.head[i].mode_index = 0;
		m_allHead.head[i].reso_type = 0;
		m_allHead.head[i].source_type = 0;
	}

	for (int i = 0; i < 21; i++) 
	{
		m_4kmode.mode_rel[i] = i;
		m_8kmode.mode_rel[i] = i;
	}
}

void CAisrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(AISR)
	//DDX_Check(pDX, IDC_CHECK_AISR_SYNC, m_bAisr_Sync);
	//DDX_Check(pDX, IDC_CHECK_AISR_POST_SCALE,m_postScale);
	//DDX_Check(pDX, IDC_CHECK_AISR_LITE_ENABLE,m_aisrBin.aisrData[m_modeIndex].LiteEnable);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_LIST_HEAD_INDEX, m_myList);
}

BEGIN_MESSAGE_MAP(CAisrDlg, CDialog)
	//{{AFX_MSG_MAP(AISR)
	//ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_LOAD_CSV, OnBtnAisrLoadCSV)
	ON_BN_CLICKED(IDC_BTN_SAVE_CSV, OnBtnAisrSaveCSV)
	ON_BN_CLICKED(IDC_BTN_AISR_GETVALUE, OnBTNGetValue)
	ON_BN_CLICKED(IDC_BTN_AISR_SETVALUE, OnBTNSetValue)
	ON_BN_CLICKED(IDC_BTN_AISR_EXPORT, OnBtnAisrSaveParam)
	ON_BN_CLICKED(IDC_BTN_AISR_IMPORT, OnBtnAisrLoadParam)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_AISR_GET_REFINFO, &CAisrDlg::OnAisrGetRefinfo)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// AISR message handlers


BOOL CAisrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	//head
	for (UINT i = 0; i < 64; i++)
	{
		CString stri;
		stri.Format(_T("%d"), i);
		((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_INDEX))->AddString(stri);
	}
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_INDEX))->SetCurSel(m_headIndex);
	for (UINT i = 0; i < 21; i++)
	{
		CString stri;
		stri.Format(_T("%d"), i);
		((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->AddString(stri);
	}
	UpdateHeadMode(m_allHead.head[m_headIndex].panel_type, false);
	for (UINT i = 0; i < 2; i++)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->AddString(panelType[i]);
	}
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->SetCurSel(m_allHead.head[m_headIndex].panel_type);
	for (UINT i = 0; i < 6; i++)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_SOURCE))->AddString(sourceType[i]);
	}
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_SOURCE))->SetCurSel(m_allHead.head[m_headIndex].source_type);
	for (UINT i = 0; i < 7; i++)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_RESOLUTION_TYPE))->AddString(resoType[i]);
	}
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_RESOLUTION_TYPE))->SetCurSel(m_allHead.head[m_headIndex].reso_type);

	//((CButton*)GetDlgItem(IDC_CHECK_AISR_SYNC))->SetCheck(m_bAisr_Sync);
	UpdateMode(m_sceneInfo.panel_type);
	((CComboBox*)GetDlgItem(IDC_COMBO_AISR_MODE))->SetCurSel(m_modeIndex);
	GetDlgItem(IDC_EDIT_CNN_MODE_NAME)->SetWindowText(m_sceneInfo.mode_name);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_AISR_STRENGTH))->SetScrollRange(0, 32, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_AISR_STRENGTH))->SetScrollPos(16);

	((CScrollBar*)GetDlgItem(IDC_LIST_HEAD_INDEX))->ShowWindow(m_table_view);

 	SetCnnItem();
 	SetRefItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CAisrDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_AISR_MODE)
			{
				m_modeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_AISR_MODE))->GetCurSel();
				m_aisrBin.aisrData[m_modeIndex].modeidx = m_modeIndex;
				UpdateModeInfo(m_sceneInfo.panel_type);
				
				m_refParam.CnnOutWidth = m_refParam.CnnInWidth * m_aisrBin.aisrData[m_modeIndex].AisrScale;
				if(m_refParam.CnnOutWidth > 7680)
				{
					m_refParam.CnnOutWidth = 7680;
					m_refParam.CnnInWidth = 7680 / m_aisrBin.aisrData[m_modeIndex].AisrScale; 
				}
				if(m_refParam.CnnOutWidth > m_refParam.BicubicInWidth)
				{
					m_refParam.BicubicInWidth = m_refParam.CnnOutWidth;
				}
				
				m_refParam.CnnOutHeight = m_refParam.CnnInHeight * m_aisrBin.aisrData[m_modeIndex].AisrScale;
				if(m_refParam.CnnOutHeight > 4320)
				{
					m_refParam.CnnOutHeight = 4320;
					m_refParam.CnnInHeight = 4320 / m_aisrBin.aisrData[m_modeIndex].AisrScale; 
				}
				if(m_refParam.CnnOutHeight > m_refParam.BicubicInHeight)
				{
					m_refParam.BicubicInHeight = m_refParam.CnnOutHeight;
				}
				SetCnnItem();
				SetRefItem();
				UpdateData(FALSE);//For PostScale DataChange
			}
			if (nCtrlID == IDC_COMBO_HEAD_INDEX)
			{
				m_headIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_INDEX))->GetCurSel();
				if (m_allHead.head[m_headIndex].panel_type < 2)
				{
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->SetCurSel(m_allHead.head[m_headIndex].panel_type);
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_SOURCE))->SetCurSel(m_allHead.head[m_headIndex].source_type);
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_RESOLUTION_TYPE))->SetCurSel(m_allHead.head[m_headIndex].reso_type);
					UpdateHeadMode(m_allHead.head[m_headIndex].panel_type, false);
				}
				else
				{
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->SetCurSel(-1);
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_SOURCE))->SetCurSel(-1);
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_RESOLUTION_TYPE))->SetCurSel(-1);
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(-1);
					((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(-1);
				}

			}
			if (nCtrlID == IDC_COMBO_HEAD_MODE_NAME)
			{
				int modeNameIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->GetCurSel();
				int panelIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->GetCurSel();
				for (UINT i = 0; i < 21; i++)
				{
					if (panelIndex == 0) 
					{
						if (modeNameIndex == m_4kmode.mode_rel[i])
							((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(i);
					}
					else if (panelIndex == 1) 
					{
						if (modeNameIndex == m_8kmode.mode_rel[i])
							((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(i);
					}
				}
			}
			if (nCtrlID == IDC_COMBO_HEAD_MODE_INDEX)
			{
				int modeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->GetCurSel();
				int modeNameIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->GetCurSel();
				int panelIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->GetCurSel();
				if (modeIndex < 5)
				{
					if (panelIndex == 0)
					{
						((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(m_4kmode.mode_rel[modeIndex]);
					}
					else if (panelIndex == 1)
					{
						((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(m_8kmode.mode_rel[modeIndex]);
					}
				}
				else if(modeNameIndex < 5)
				{
					AfxMessageBox("The first 5 mapping relationships are fixed and cannot be modified.");
					for (UINT i = 0; i < 5; i++)
					{
						if (panelIndex == 0)
						{
							if (modeNameIndex == m_4kmode.mode_rel[i])
								((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(i);
						}
						else if (panelIndex == 1)
						{
							if (modeNameIndex == m_8kmode.mode_rel[i])
								((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(i);
						}
					}
				}
			}
			if (nCtrlID == IDC_COMBO_HEAD_PANEL)
			{
				int panelIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->GetCurSel();
				if (panelIndex == m_allHead.head[m_headIndex].panel_type)
				{
					UpdateHeadMode(panelIndex, false);
				}
				else
				{
					UpdateHeadMode(panelIndex, true);
				}
			}
			break;
		case EN_CHANGE:
			if (nCtrlID == IDC_EDIT_AISR_STRENGTH)
			{
				TCHAR szText[32];
				GetDlgItemText(nCtrlID, szText, 32);
				m_aisrBin.aisrData[m_modeIndex].BlendWeight = atoi(szText);
			}
			break;
		case BN_CLICKED:
			if (nCtrlID == IDC_CHECK_AISR_BLEND_ENABLE)
			{
				m_aisrBin.aisrData[m_modeIndex].BlendEnable = ((CButton*)GetDlgItem(IDC_CHECK_AISR_BLEND_ENABLE))->GetCheck();
			}
			if (nCtrlID == IDC_BTN_HEAD_SET_INDEX) 
			{
				int modeNameIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->GetCurSel();
				int modeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->GetCurSel();
				int panelIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->GetCurSel();
				int sourceIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_SOURCE))->GetCurSel();
				int resIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_RESOLUTION_TYPE))->GetCurSel();
				if (panelIndex == 0)
				{
					m_4kmode.mode_rel[modeIndex] = modeNameIndex;
				}
				else if (panelIndex == 1)
				{
					m_8kmode.mode_rel[modeIndex] = modeNameIndex;
				}
				m_allHead.head[m_headIndex].panel_type = panelIndex;
				m_allHead.head[m_headIndex].source_type = sourceIndex;
				m_allHead.head[m_headIndex].reso_type = resIndex;
				m_allHead.head[m_headIndex].mode_index = modeIndex;
				ViewHeadTable();
			}
			if (nCtrlID == IDC_BTN_HEAD_SHOW_TABLE)
			{
				m_table_view = m_table_view ? FALSE : TRUE;
				((CScrollBar*)GetDlgItem(IDC_LIST_HEAD_INDEX))->ShowWindow(m_table_view);
				ViewHeadTable();

			}
			break;
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CAisrDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	/*
	SCROLLINFO si;
	*/
	switch(nSBCode)
	{
		case SB_LINERIGHT:
				iPos+=1;
			break;
		case SB_LINELEFT:
				iPos-=1;
			break;
		case SB_THUMBTRACK:
			
				if(iID == IDC_SCROLLBAR_AISR_STRENGTH || iID == IDC_SCROLLBAR_AISR_IMAGE_WIDTH_IN ||
				   iID == IDC_SCROLLBAR_AISR_IMAGE_HEIGHT_IN || iID == IDC_SCROLLBAR_AISR_BICUBIC_OUT_WIDTH ||
				   iID == IDC_SCROLLBAR_AISR_BICUBIC_OUT_HEIGHT	)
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
				/*
				
	si.cbSize = sizeof(SCROLLINFO);
	si.fMask = SIF_TRACKPOS;
	::GetScrollInfo( pScrollBar, SB_HORZ, &si);

	//int scrollPos = si.nTrackPos;
				*/
			break;
		default:
			break;
	}

	pScrollBar->SetScrollPos(iPos);
	iPos = pScrollBar->GetScrollPos();
	switch(iID)
	{
		case IDC_SCROLLBAR_AISR_STRENGTH:
			m_aisrBin.aisrData[m_modeIndex].BlendWeight = iPos;
			LIMIT_RANGE(m_aisrBin.aisrData[m_modeIndex].BlendWeight, 0, 32);
			break;

		default:
			break;	
	}

	SetCnnItem();
	SetRefItem();
	//if (m_bAisr_Sync) writeReg(BSL_CMD_READ_TUNING_MODULE, TRUE);
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CAisrDlg::OnBTNSetValue()
{
	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	writeReg(BSL_CMD_WRITE_TUNING_MODULE, TRUE);
}

void CAisrDlg::OnBTNGetValue()
{
	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	if (readReg(BSL_CMD_READ_TUNING_MODULE, TRUE)) 
	{
		SetCnnItem();
	}
}

BOOL CAisrDlg::readReg(CMD_PKT_TYPE eCmdPktType, BOOL bShowMsg)
{
	INT nRet = 0;
    nRet = g_CFrmConnect->m_pfReadTuningModule(E_AISR, eCmdPktType, &m_aisrReg, sizeof(AISR_REG));
	if (nRet == sizeof(AISR_REG) && bShowMsg)
    {
		m_modeIndex = m_aisrReg.modeidx;
		m_aisrBin.aisrData[m_modeIndex].modeidx = m_modeIndex;
		memcpy(&m_aisrBin.aisrData[m_modeIndex].CnnWeight,&m_aisrReg.CnnWeight,sizeof(m_aisrReg.CnnWeight));
		memcpy(&m_aisrBin.aisrData[m_modeIndex].Bicu2346,&m_aisrReg.Bicu2346,sizeof(m_aisrReg.Bicu2346));
		m_aisrBin.aisrData[m_modeIndex].AisrScale = m_aisrReg.AisrScale;
		m_aisrBin.aisrData[m_modeIndex].LiteEnable = m_aisrReg.LiteEnable;
		m_aisrBin.aisrData[m_modeIndex].BlendEnable = m_aisrReg.BlendEnable;
		m_aisrBin.aisrData[m_modeIndex].BlendWeight = m_aisrReg.BlendWeight;
    }
    else
    {
        AfxMessageBox("Read AISR Reg Failed!");
		return false;
    }

	nRet = g_CFrmConnect->m_pfReadTuningModule(E_AISR_SCENE_SWITCH, BSL_CMD_READ_TUNING_MODULE, &m_sceneInfo, sizeof(SCENE_INFO));
	if (nRet != sizeof(SCENE_INFO))
	{
		AfxMessageBox("Read AISR Scene Info Failed!");
		return false;
	}
	AfxMessageBox("Read AISR Reg Parameter Successed!");
	return true;
}

BOOL CAisrDlg::writeReg(CMD_PKT_TYPE eCmdPktType, BOOL bShowMsg)
{
	memcpy(&m_aisrReg.CnnWeight,&m_aisrBin.aisrData[m_modeIndex].CnnWeight,sizeof(m_aisrReg.CnnWeight));
	memcpy(&m_aisrReg.Bicu2346,&m_aisrBin.aisrData[m_modeIndex].Bicu2346,sizeof(m_aisrReg.Bicu2346));
	m_aisrReg.modeidx = m_modeIndex;
	m_aisrReg.AisrScale = m_aisrBin.aisrData[m_modeIndex].AisrScale;
	m_aisrReg.LiteEnable = m_aisrBin.aisrData[m_modeIndex].LiteEnable;
	m_aisrReg.BlendEnable = m_aisrBin.aisrData[m_modeIndex].BlendEnable;
	m_aisrReg.BlendWeight = m_aisrBin.aisrData[m_modeIndex].BlendWeight;
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_AISR, eCmdPktType,&m_aisrReg, sizeof(AISR_REG));
	if (bRet && bShowMsg)
    {
        AfxMessageBox("Write AISR Reg Parameter Successed!");
    }
    else
    {
        AfxMessageBox("Write AISR Reg Parameter Failed!");
    }
	return bRet;
}

void CAisrDlg::SetCnnItem() 
{
	if (m_sceneInfo.panel_type == 0)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_AISR_SCALE))->SetCurSel(scaleIndex[mode4k_info[0][m_modeIndex]]);
	}
	else if (m_sceneInfo.panel_type == 1)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_AISR_SCALE))->SetCurSel(scaleIndex[mode8k_info[0][m_modeIndex]]);
	}

	UpdateModeInfo(m_sceneInfo.panel_type);
	((CComboBox *)GetDlgItem(IDC_COMBO_AISR_MODE))->SetCurSel(m_modeIndex);
	//((CButton*)GetDlgItem(IDC_CHECK_AISR_POST_SCALE))->SetCheck(m_postScale);
	//((CButton*)GetDlgItem(IDC_CHECK_AISR_LITE_ENABLE))->SetCheck(m_aisrBin.aisrData[m_modeIndex].LiteEnable);

 	((CButton*)GetDlgItem(IDC_CHECK_AISR_BLEND_ENABLE))->SetCheck(m_aisrBin.aisrData[m_modeIndex].BlendEnable);

	SetDlgItemInt(IDC_EDIT_AISR_STRENGTH, m_aisrBin.aisrData[m_modeIndex].BlendWeight);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_AISR_STRENGTH))->SetScrollPos(m_aisrBin.aisrData[m_modeIndex].BlendWeight);

}

void CAisrDlg::SetRefItem() 
{
	SetDlgItemInt(IDC_EDIT_BICUBIC_OUT_WIDTH, m_refParam.BicubicInWidth);
	SetDlgItemInt(IDC_EDIT_AISR_OUT_WIDTH, m_refParam.CnnOutWidth);
	SetDlgItemInt(IDC_EDIT_AISR_IN_WIDTH, m_refParam.CnnInWidth);

	SetDlgItemInt(IDC_EDIT_BICUBIC_OUT_HEIGHT, m_refParam.BicubicInHeight);
	SetDlgItemInt(IDC_EDIT_AISR_OUT_HEIGHT, m_refParam.CnnOutHeight);
	SetDlgItemInt(IDC_EDIT_AISR_IN_HEIGHT, m_refParam.CnnInHeight);
}

void CAisrDlg::SetHeadItem()
{
	m_headIndex = 0;
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_INDEX))->SetCurSel(m_headIndex);
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_PANEL))->SetCurSel(m_allHead.head[m_headIndex].panel_type);
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_SOURCE))->SetCurSel(m_allHead.head[m_headIndex].source_type);
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_RESOLUTION_TYPE))->SetCurSel(m_allHead.head[m_headIndex].reso_type);
	UpdateHeadMode(m_allHead.head[m_headIndex].panel_type, false);
}

BOOL CAisrDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

void CAisrDlg::Split(const string& s, vector<string>& sv, const char flag) 
{
    sv.clear();
    istringstream iss(s);
    string temp;
	
    while (getline(iss, temp, flag)) 
	{
        sv.push_back(temp);
    }
    return;
}

void CAisrDlg::OnBtnAisrLoadCSV()
{
	CFileDialog dlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST,_T("CNN Weight Data(*.csv)|*.csv|All Files (*.*)|*.*||"),this);
    if (IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Load AISR CSV Fail!"));
		return;
    }

 	int i = 0;
    vector<string> row;
    string line;
	std::locale::global(std::locale(""));
    ifstream in(dlg.GetPathName().GetBuffer(0));
    if (in.fail())
 	{
		AfxMessageBox("CSV File not find!! retry again.");
		return;
 	}
	CString strErr;
	AISR_CNN_WEIGHT &CnnWeight = m_aisrBin.aisrData[m_modeIndex].CnnWeight;
	UINT16 modeIdCSV = 0;
    while(getline(in, line)  && in.good())
    {
		Split(line, row, ',');
        for(int j=1, leng=rowSize[i]; j<=leng; j++)
		{
			if (i == 0 && j ==1)
			{
				modeIdCSV = atoi(row[j].c_str());
				if(modeIdCSV != m_modeIndex)
				{
					strErr.Format(_T("Mode ID mismatching, Please Import the CSV for mode %d."),m_modeIndex);
					AfxMessageBox(strErr);
					return;
				}
			}
			if (i == 1 && j == 1)
			{
				m_aisrBin.aisrData[m_modeIndex].AisrScale = atoi(row[j].c_str());
			}
			if (i == 2 && j == 1)
			{
				m_aisrBin.aisrData[m_modeIndex].LiteEnable = atoi(row[j].c_str());
			}
			if (i == 3 && j == 1)
			{
				m_aisrBin.aisrData[m_modeIndex].BlendEnable = atoi(row[j].c_str());
			}
			if (i == 4 && j == 1)
			{
				m_aisrBin.aisrData[m_modeIndex].BlendWeight = atoi(row[j].c_str());
			}
			if (i == 5)
			{
				m_aisrBin.aisrData[m_modeIndex].Bicu2346[j-1] = atoi(row[j].c_str());
			}
			if (i == 6)
			{
				CnnWeight.CnnWeightsLayer0[j-1] =  atoi(row[j].c_str());
			}
			if (i == 7)
			{
				CnnWeight.CnnWeightsLayer1[j-1] =  atoi(row[j].c_str());
			}
			if (i == 8)
			{
				CnnWeight.CnnWeightsLayer2[j-1] =  atoi(row[j].c_str());
			}
			if (i == 9)
			{
				CnnWeight.CnnWeightsLayer3[j-1] =  atoi(row[j].c_str());
			}
			if (i == 10)
			{
				CnnWeight.CnnWeightsLayer4[j-1] =  atoi(row[j].c_str());
			}
			if (i == 11)
			{
				CnnWeight.CnnWeightsLayer5[j-1] =  atoi(row[j].c_str());
			}
			if (i == 12)
			{
				CnnWeight.CnnWeightsLayer6[j-1] =  atoi(row[j].c_str());
			}
			if (i == 13)
			{
				CnnWeight.CnnWeightsLayer7[j-1] =  atoi(row[j].c_str());
			}
			if (i == 14)
			{
				CnnWeight.CnnWeightsLayer8[j-1] =  atoi(row[j].c_str());
			}
			if (i == 15)
			{
				CnnWeight.CnnWeightsLayer9[j-1] =  atoi(row[j].c_str());
			}
			if (i == 16)
			{
				CnnWeight.CnnWeightsLayer10[j-1] =  atoi(row[j].c_str());
			}
			if (i == 17)
			{
				CnnWeight.CnnWeightsLayer11[j-1] =  atoi(row[j].c_str());
			}
			if (i == 18)
			{
				CnnWeight.CnnWeightsLayer12[j-1] =  atoi(row[j].c_str());
			}
			if (i == 19)
			{
				CnnWeight.CnnWeightsLayer13[j-1] =  atoi(row[j].c_str());
			}
			if (i == 20)
			{
				CnnWeight.CnnWeightsLayer14[j-1] =  atoi(row[j].c_str());
			}
			if (i == 21)
			{
				CnnWeight.CnnWeightsLayer15[j-1] =  atoi(row[j].c_str());
			}
			if (i == 22)
			{
				CnnWeight.CnnWeightsLayer16[j-1] =  atoi(row[j].c_str());
			}
			if (i == 23)
			{
				CnnWeight.CnnWeightsLayer17[j-1] =  atoi(row[j].c_str());
			}
			if (i == 24)
			{
				CnnWeight.CnnWeightsLayer18[j-1] =  atoi(row[j].c_str());
			}
			if (i == 25)
			{
				CnnWeight.CnnWeightsLayer19[j-1] =  atoi(row[j].c_str());
			}
			if (i == 26)
			{
				CnnWeight.CnnWeightsLayer20[j-1] =  atoi(row[j].c_str());
			}
			if (i == 27)
			{
				CnnWeight.CnnWeightsLayer21[j-1] =  atoi(row[j].c_str());
			}
			if (i == 28)
			{
				CnnWeight.CnnWeightsLayer22[j-1] =  atoi(row[j].c_str());
			}
			if (i == 29)
			{
				CnnWeight.CnnWeightsLayer23[j-1] =  atoi(row[j].c_str());
			}
			if (i == 30)
			{
				CnnWeight.CnnWeightsLayer24[j-1] =  atoi(row[j].c_str());
			}
        }
		i = i + 1;
    }
	std::locale::global(std::locale("C"));
    in.close();
	AfxMessageBox("AISR CSV Load Success!");
	GetDlgItem(IDC_EDIT_CNN_WEIGHT_LOADPATH)->SetWindowText(dlg.GetPathName().GetBuffer(0));
	SetCnnItem();
}

void CAisrDlg::OnBtnAisrSaveCSV()
{
	CString strpth;
	strpth.Format("8bit_x%d_I3_F7_python_32_32.csv", m_aisrBin.aisrData[m_modeIndex].AisrScale);
	CFileDialog dlg(FALSE, _T("csv"), strpth, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("CNN Weight Data(*.xml)|*.csv|All Files (*.*)|*.*||"),this);

	if(IDOK != dlg.DoModal())
    {
           AfxMessageBox(_T("Save Cnn Weight Fail!"));
		   return;
    }
	
	ofstream outFile;
	std::locale::global(std::locale("")); 
	outFile.open(dlg.GetPathName().GetBuffer(0), ios::out); 

	AISR_CNN_WEIGHT &CnnWeight = m_aisrBin.aisrData[m_modeIndex].CnnWeight;

	for(int i=0, depth=31; i<depth; i++)
	{
		if (i == 0)
		{	
			outFile << "mode_num" << ',';
			outFile << m_modeIndex << endl;;
		}
		if (i == 1)
		{	
			outFile << "scale" << ',';
			outFile << m_aisrBin.aisrData[m_modeIndex].AisrScale << endl;;
		}
		if (i == 2)
		{	
			outFile << "lite_en" << ',';
			outFile << m_aisrBin.aisrData[m_modeIndex].LiteEnable << endl;;
		}
		if (i == 3)
		{
			outFile << "blend_en" << ',';
			outFile << m_aisrBin.aisrData[m_modeIndex].BlendEnable << endl;
		}
		if (i == 4)
		{	
			outFile << "blend_weight" << ',';
			outFile << m_aisrBin.aisrData[m_modeIndex].BlendWeight << endl;
		}
		if (i == 5)
		{
			outFile << "bicu2_3_4_6";
			for(int j=0, num = sizeof(m_aisrBin.aisrData[m_modeIndex].Bicu2346)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << m_aisrBin.aisrData[m_modeIndex].Bicu2346[j];
			}
			outFile << endl;
		}
		if (i == 6)
		{	
			outFile << "layer_0";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer0)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer0[j];
			}
			outFile << endl;
		}
		if (i == 7)
		{	
			outFile << "layer_1";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer1)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer1[j];
			}
			outFile << endl;
		}
		if (i == 8)
		{	
			outFile << "layer_2";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer2)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer2[j];
			}
			outFile << endl;
		}
		if (i == 9)
		{	
			outFile << "layer_3";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer3)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer3[j];
			}
			outFile << endl;
		}
		if (i == 10)
		{	
			outFile << "layer_4";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer4)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer4[j];
			}
			outFile << endl;
		}
		if (i == 11)
		{	
			outFile << "layer_5";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer5)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer5[j];
			}
			outFile << endl;
		}
		if (i == 12)
		{	
			outFile << "layer_6";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer6)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer6[j];
			}
			outFile << endl;
		}
		if (i == 13)
		{	
			outFile << "layer_7";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer7)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer7[j];
			}
			outFile << endl;
		}
		if (i == 14)
		{	
			outFile << "layer_8";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer8)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer8[j];
			}
			outFile << endl;
		}
		if (i == 15)
		{	
			outFile << "layer_9";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer9)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer9[j];
			}
			outFile << endl;
		}
		if (i == 16)
		{	
			outFile << "layer_10";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer10)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer10[j];
			}
			outFile << endl;
		}
		if (i == 17)
		{	
			outFile << "layer_11";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer11)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer11[j];
			}
			outFile << endl;
		}
		if (i == 18)
		{	
			outFile << "layer_12";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer12)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer12[j];
			}
			outFile << endl;
		}
		if (i == 19)
		{	
			outFile << "layer_13";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer13)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer13[j];
			}
			outFile << endl;
		}
		if (i == 20)
		{	
			outFile << "layer_14";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer14)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer14[j];
			}
			outFile << endl;
		}
		if (i == 21)
		{	
			outFile << "layer_15";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer15)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer15[j];
			}
			outFile << endl;
		}
		if (i == 22)
		{	
			outFile << "layer_16";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer16)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer16[j];
			}
			outFile << endl;
		}
		if (i == 23)
		{	
			outFile << "layer_17";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer17)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer17[j];
			}
			outFile << endl;
		}
		if (i == 24)
		{	
			outFile << "layer_18";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer18)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer18[j];
			}
			outFile << endl;
		}
		if (i == 25)
		{	
			outFile << "layer_19";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer19)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer19[j];
			}
			outFile << endl;
		}
		if (i == 26)
		{	
			outFile << "layer_20";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer20)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer20[j];
			}
			outFile << endl;
		}
		if (i == 27)
		{	
			outFile << "layer_21";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer21)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer21[j];
			}
			outFile << endl;
		}
		if (i == 28)
		{	
			outFile << "layer_22";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer22)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer22[j];
			}
			outFile << endl;
		}
		if (i == 29)
		{	
			outFile << "layer_23";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer23)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer23[j];
			}
			outFile << endl;
		}
		if (i == 30)
		{	
			outFile << "layer_24";
			for(int j=0, num=sizeof(CnnWeight.CnnWeightsLayer24)/sizeof(INT16); j < num; j++)
			{
				outFile << ',' << CnnWeight.CnnWeightsLayer24[j];
			}
			outFile << endl;
		}
	}
	std::locale::global(std::locale("C"));
    outFile.close(); 
	AfxMessageBox("AISR CSV Save Success!");
	GetDlgItem(IDC_EDIT_CNN_WEIGHT_SAVEPATH)->SetWindowText(dlg.GetPathName().GetBuffer(0));
}
void CAisrDlg::OnBtnAisrLoadParam()
{
	CFileDialog dlg(TRUE, _T("bin"), _T("aisr_firmware.bin"),OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("AISR Data(*.bin)|*.bin|All Files (*.*)|*.*||"),this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Load Aisr Param Fail!"));
		return;
	}
	try
	{
		FILE* fpIn = fopen(dlg.GetPathName(), "rb");
		int headidx = 0;
		while (headidx < 64)
		{
			fread((void*)&m_allHead.head[headidx], sizeof(char), sizeof(AISR_HEAD), fpIn);
			headidx++;
		}
		int datalen = 0;
		UINT16 modeidx = 0;
		datalen = sizeof(AISR_DATA);
		while (modeidx < 21)
		{
			fread((void*)&m_aisrHeader.header, sizeof(char), sizeof(m_aisrHeader.header), fpIn);
			fread((void*)&(m_aisrBin.aisrData[modeidx]), sizeof(char), datalen, fpIn);
			modeidx++;
		}
		fclose(fpIn);
		UpdateUI();
		ViewHeadTable();
		AfxMessageBox(_T("Load Aisr Param Success!"));
	}
	catch (const std::exception&)
	{
		AfxMessageBox(_T("Load Aisr Param Fail!"));
	}	
}

void CAisrDlg::OnBtnAisrSaveParam()
{
	UINT16 modeidx = 0;
	CString filename = "";
	if (m_allHead.head[0].panel_type == 0) 
	{
		filename = "aisr_firmware_4k.bin";
	}
	else
	{
		filename = "aisr_firmware_8k.bin";
	}

	CFileDialog dlg(FALSE, _T("bin"), filename, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("AISR Data(*.bin)|*.bin|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Save Aisr Param Fail!"));
		return;
	}
	try
	{
		int headidx = 0;
		FILE* fpOut = fopen(dlg.GetPathName(), "wb");
		while (headidx < 64)
		{
			fwrite((void*)&m_allHead.head[headidx], sizeof(char), sizeof(AISR_HEAD), fpOut);
			headidx++;
		}
		int datalen = 0;
		datalen = sizeof(AISR_DATA);
		while (modeidx < 21)
		{
			fwrite(&(m_aisrHeader.header), sizeof(char), 6, fpOut);
			//fwrite(&modeidx, sizeof(char), 2, fpOut);
			fwrite(&(m_aisrBin.aisrData[modeidx]), sizeof(char), datalen, fpOut);
			modeidx++;
		}
		fclose(fpOut);
		AfxMessageBox(_T("Save Aisr Param Success!"));
	}
	catch (const std::exception&)
	{
		AfxMessageBox(_T("Save Aisr Param Fail!"));
	}
}

void CAisrDlg::UpdateUI()
{	
	SetCnnItem();
	SetRefItem();
	SetHeadItem();
}

void CAisrDlg::UpdateHeadMode(int panel, bool init)
{
	((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->ResetContent();
	switch (panel)
	{
	case 0:
		for (UINT i = 0; i < 21; i++)
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->AddString(modeName4K[i]);
		}
		if (init) 
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(m_4kmode.mode_rel[0]);
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(0);
		}
		else 
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(m_4kmode.mode_rel[m_allHead.head[m_headIndex].mode_index]);
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(m_allHead.head[m_headIndex].mode_index);
		}
		break;
	case 1:
		for (UINT i = 0; i < 21; i++)
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->AddString(modeName8K[i]);
		}
		if (init) 
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(m_8kmode.mode_rel[0]);
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(0);
		}
		else 
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_NAME))->SetCurSel(m_8kmode.mode_rel[m_allHead.head[m_headIndex].mode_index]);
			((CComboBox*)GetDlgItem(IDC_COMBO_HEAD_MODE_INDEX))->SetCurSel(m_allHead.head[m_headIndex].mode_index);
		}
		break;
	default:
		break;
	}

}

void CAisrDlg::UpdateMode(int panel) 
{
	((CComboBox*)GetDlgItem(IDC_COMBO_AISR_MODE))->ResetContent();
	switch (panel)
	{
	case 0:
		for (UINT i = 0; i < 21; i++)
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_AISR_MODE))->AddString(modeName4K[i]);
		}
		break;
	case 1:
		for (UINT i = 0; i < 21; i++)
		{
			((CComboBox*)GetDlgItem(IDC_COMBO_AISR_MODE))->AddString(modeName8K[i]);
		}
		break;
	default:
		break;
	}
}

void CAisrDlg::UpdateModeInfo(int panel)
{
	if (panel == 0)
	{
		m_aisrBin.aisrData[m_modeIndex].AisrScale = mode4k_info[0][m_modeIndex];
		m_aisrBin.aisrData[m_modeIndex].LiteEnable = mode4k_info[1][m_modeIndex];
		m_postScale = mode4k_info[2][m_modeIndex];

		for (int idx = 0; idx < 24; idx++)
		{
			m_aisrBin.aisrData[m_modeIndex].Bicu2346[idx] = bicu2346[mode4k_info[3][m_modeIndex]][idx];
		}
	}
	else if (panel == 1)
	{
		m_aisrBin.aisrData[m_modeIndex].AisrScale = mode8k_info[0][m_modeIndex];
		m_aisrBin.aisrData[m_modeIndex].LiteEnable = mode8k_info[1][m_modeIndex];
		m_postScale = mode8k_info[2][m_modeIndex];

		for (int idx = 0; idx < 24; idx++)
		{
			m_aisrBin.aisrData[m_modeIndex].Bicu2346[idx] = bicu2346[mode8k_info[3][m_modeIndex]][idx];
		}
	}
}

void CAisrDlg::ViewHeadTable() 
{
	if (m_table_view)
	{
		m_myList.DeleteAllItems();
		//网格线样式
		m_myList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

		m_myList.SetItemCount(64);
		m_myList.InsertColumn(0, "Index", LVCFMT_CENTER, 50);
		m_myList.InsertColumn(1, "Mode Name", LVCFMT_CENTER, 200);
		m_myList.InsertColumn(2, "Mode Index", LVCFMT_CENTER, 120);
		m_myList.InsertColumn(3, "Panel", LVCFMT_CENTER, 80);
		m_myList.InsertColumn(4, "Source", LVCFMT_CENTER, 200);
		m_myList.InsertColumn(5, "Resolution", LVCFMT_CENTER, 95);

		//第一列居中
		LVCOLUMN lvc;
		lvc.mask = LVCF_FMT;
		m_myList.GetColumn(0, &lvc);
		lvc.fmt &= ~LVCFMT_JUSTIFYMASK;
		lvc.fmt |= LVCFMT_CENTER;
		m_myList.SetColumn(0, &lvc);

		for (int i = 0; i < 64; i++) 
		{
			CString str_index;
			CString str_mode_name;
			CString str_mode_index;
			CString str_panel_type;
			CString str_source_type;
			CString str_reso_type;
			
			str_index.Format(_T("%d"), i);
			if (m_allHead.head[i].panel_type < 2) 
			{
				if(m_allHead.head[i].panel_type == 0)
				{
					str_mode_name = modeName4K[m_4kmode.mode_rel[m_allHead.head[i].mode_index]];
				}
				else 
				{
					str_mode_name = modeName8K[m_8kmode.mode_rel[m_allHead.head[i].mode_index]];
				}
				str_mode_index.Format(_T("%d"), m_allHead.head[i].mode_index);
				str_panel_type = panelType[m_allHead.head[i].panel_type];
				str_source_type = sourceType[m_allHead.head[i].source_type];
				str_reso_type = resoType[m_allHead.head[i].reso_type];
			}
			else
			{
				str_mode_name = "";
				str_mode_index = "";
				str_panel_type = "";
				str_source_type = "";
				str_reso_type = "";
			}
			m_myList.InsertItem(i, str_index);
			m_myList.SetItemText(i, 1, str_mode_name);
			m_myList.SetItemText(i, 2, str_mode_index);
			m_myList.SetItemText(i, 3, str_panel_type);
			m_myList.SetItemText(i, 4, str_source_type);
			m_myList.SetItemText(i, 5, str_reso_type);
		}
	}
}

void CAisrDlg::OnAisrGetRefinfo()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_AISR_PARAM, BSL_CMD_READ_TUNING_MODULE, &m_refParam, sizeof(REF_PARAM));
	if (nRet == sizeof(REF_PARAM))
	{
		AfxMessageBox("Read Aisr Ref Parameter Successed!");
	}
	else
	{
		AfxMessageBox("Read Aisr Ref Parameter Failed!");
		return;
	}
	SetRefItem();
}
