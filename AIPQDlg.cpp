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
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "AIPQDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

// CAIPQDlg dialog
extern CFrmConnect *g_CFrmConnect;
extern CRangeDlg *g_pRange;
char g_szMapScene[MAP_SCENE_NUM][15] ={"default","bluesky","sunrise","snow","night","firework","greenplant","flower","food","building","animal","text","cartoon","people"};
IMPLEMENT_DYNAMIC(CAIPQDlg, CDialog)

CAIPQDlg::CAIPQDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAIPQDlg::IDD, pParent)
{
	m_nOSDGainBitSystem = 10;
	m_bSync = FALSE;
	InitialMapSceneIndex(m_bySceneIndex);
	m_nAIPQSceneSel = 0;
	m_nAIPQSceneIdxSel = m_bySceneIndex[m_nAIPQSceneSel];
	InitialValue();
}

CAIPQDlg::~CAIPQDlg()
{
}

void CAIPQDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAIPQDlg, CDialog)
		ON_WM_HSCROLL()
		ON_BN_CLICKED(IDC_BTN_SET_IMPORT, &CAIPQDlg::OnBtnAIPQImportValue)
		ON_BN_CLICKED(IDC_BTN_GET_EXPORT, &CAIPQDlg::OnBtnAIPQExportValue)
		ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CAIPQDlg::OnSetValue)
		ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CAIPQDlg::OnGetValue)
		ON_BN_CLICKED(IDC_BTN_AIPQ_SET_INDEX, &CAIPQDlg::OnBtnAIPQSetIndex)
END_MESSAGE_MAP()

void InitialComboMapSceneIndex(CComboBox *pCombo, BYTE *pSrcIndex, BOOL bAddSrcName)
{
	int i, j, nPos;
	char szIndex[32] = "";
	TCHAR szFullName[512] = _T(""), szFullNameFix[1024] = _T("");

	pCombo->ResetContent();

	if (bAddSrcName)
	{
		for (i=0; i<MAP_SCENE_NUM; i++)
		{
			sprintf(szFullName, "%d: ", i);
			for (j=0; j<MAP_SCENE_NUM; j++)
			{
				if (i == pSrcIndex[j])
					sprintf(szFullName, "%s%s, ", szFullName, g_szMapScene[j]);
			}
			if (strstr(szFullName, ", ") != 0)
			{
				memset(szFullNameFix, 0, sizeof(szFullNameFix));
				nPos = strrchr(szFullName, ',') - szFullName;
				strncat(szFullNameFix, szFullName, nPos);
				pCombo->AddString(szFullNameFix);
			}
			else
				pCombo->AddString(szFullName);
		}
	}
	else
	{
		for (i=0; i<MAP_SCENE_NUM; i++)
			pCombo->AddString(_itoa(i, szIndex, 10));
	}
}
void InitialComboMapScene(CComboBox *pCombo, BYTE *pSrcIndex, BOOL bAddIndex)
{
	int i;
	TCHAR szFullName[128] = _T("");

	pCombo->ResetContent();

	if (bAddIndex)
	{
		for (i=0; i<MAP_SCENE_NUM; i++)
		{
			sprintf(szFullName, "%d: %s", pSrcIndex[i], g_szMapScene[i]);
			pCombo->AddString(szFullName);
		}
	}
	else
	{
		for (i=0; i<MAP_SCENE_NUM; i++)
		{
			pCombo->AddString(g_szMapScene[i]);
		}
	}
}

BOOL CAIPQDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CComboBox *pComboScene = (CComboBox *)GetDlgItem(IDC_COMBO_AIPQ_SCENE);
	CComboBox *pComboSceneIndex = (CComboBox *)GetDlgItem(IDC_COMBO_AIPQ_SCENE_INDEX);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->SetScrollRange(-64, 63, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->SetScrollRange(-1024, 1023, TRUE);

	InitialComboMapSceneIndex(pComboSceneIndex, m_bySceneIndex, FALSE);
	pComboSceneIndex->SetCurSel(m_nAIPQSceneIdxSel);
	InitialComboMapScene(pComboScene, m_bySceneIndex, TRUE);
	pComboScene->SetCurSel(m_nAIPQSceneSel);
	SetDlgItemInt(IDC_EDIT_AIPQ_SCENE_INDEX, m_bySceneIndex[m_nAIPQSceneSel]);

	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);

	UpdateUI();
	return TRUE;
}

void CAIPQDlg::InitialMapSceneIndex(BYTE *pSceneIndex)
{
	memset(pSceneIndex, 0, sizeof(BYTE)*MAP_SCENE_NUM);
	pSceneIndex[MAP_SCENE_DEFAULT] = 0;
	pSceneIndex[MAP_SCENE_BLUESKY] = 1;
	pSceneIndex[MAP_SCENE_SUNRISE] =  2;
	pSceneIndex[MAP_SCENE_SNOW] = 3;
	pSceneIndex[MAP_SCENE_NIGHT] = 4;
	pSceneIndex[MAP_SCENE_FIREWORK] =  5;
	pSceneIndex[MAP_SCENE_GREENPLANT] = 6;
	pSceneIndex[MAP_SCENE_FLOWER] = 7;
	pSceneIndex[MAP_SCENE_FOOD] =  8;
	pSceneIndex[MAP_SCENE_BUILDING] = 9;
	pSceneIndex[MAP_SCENE_ANIMAL] = 10;
	pSceneIndex[MAP_SCENE_TEXT] =  11;
	pSceneIndex[MAP_SCENE_CARTOON] = 12;
	pSceneIndex[MAP_SCENE_PEOPLE] = 13;
}


void CAIPQDlg::InitialValue()
{	
	int nOSDGainBitBase = 1<<m_nOSDGainBitSystem;
	for (int i=0; i<MAP_SCENE_NUM; i++)
	{
		m_AIPQData.aipq_set[i].nContrast = 0;//nOSDGainBitBase;
		m_AIPQData.aipq_set[i].nBrightness = 0;
		m_AIPQData.aipq_set[i].nSharpness = 0;
		m_AIPQData.aipq_set[i].nSaturation = 0;//nOSDGainBitBase;
		m_AIPQData.aipq_set[i].nRGain = 0;
		m_AIPQData.aipq_set[i].nGGain = 0;
		m_AIPQData.aipq_set[i].nBGain = 0;
		m_AIPQData.aipq_set[i].nROffset = 0;
		m_AIPQData.aipq_set[i].nGOffset = 0;
		m_AIPQData.aipq_set[i].nBOffset = 0;
		if(i != 13) m_AIPQData.input_mapping[i] = i;
	}
	memset(&defaultRange,0,sizeof(RANGE_DATA));
	m_AIPQData.nMajorVersion = 12;
}

void CAIPQDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	AIPQ_SET *aipqSet = &m_AIPQData.aipq_set[m_nAIPQSceneIdxSel];

	switch(nSBCode)
	{
	case SB_LINERIGHT:
		iPos+=1;
		break;
	case SB_LINELEFT:
		iPos-=1;
		break;
	case SB_PAGERIGHT:
		iPos+=6;
		break;
	case SB_PAGELEFT:
		iPos-=6;
		break;
	case SB_THUMBTRACK:
		iPos=nPos;
		break;
	case SB_ENDSCROLL:
		break;
	default:
		;
	}
	pScrollBar->SetScrollPos(iPos);

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_CONTRAST:
		aipqSet->nContrast = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_BRIGHTNESS:
		aipqSet->nBrightness = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SHARPNESS:
		aipqSet->nSharpness = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SATURATION:
		aipqSet->nSaturation = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_R:
		aipqSet->nRGain = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_OFFSET_R:
		aipqSet->nROffset = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_G:
		aipqSet->nGGain = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_OFFSET_G:
		aipqSet->nGOffset = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_B:
		aipqSet->nBGain = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_OFFSET_B:
		aipqSet->nBOffset = pScrollBar->GetScrollPos();
		break;
	default:
		;
	}
	UpdateUI();
	if (g_CFrmConnect->m_bTvConnect && nSBCode == SB_ENDSCROLL && m_bSync) OnSetValue();

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
void CAIPQDlg::UpdateUI()
{
	char szText[32];
	AIPQ_SET *aipqSet;
	aipqSet = &m_AIPQData.aipq_set[m_nAIPQSceneIdxSel];

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->SetScrollPos(aipqSet->nContrast);
	sprintf_s(szText, "%d", aipqSet->nContrast);
	SetDlgItemText(IDC_EDIT_CONTRAST, szText);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->SetScrollPos(aipqSet->nBrightness);
	sprintf_s(szText, "%d", aipqSet->nBrightness);
	SetDlgItemText(IDC_EDIT_BRIGHTNESS, szText);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->SetScrollPos(aipqSet->nSharpness);
	sprintf_s(szText, "%d", aipqSet->nSharpness);
	SetDlgItemText(IDC_EDIT_SHARPNESS, szText);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->SetScrollPos(aipqSet->nSaturation);
	sprintf_s(szText, "%d", aipqSet->nSaturation);
	SetDlgItemText(IDC_EDIT_SATURATION, szText);

	sprintf_s(szText, "%d", aipqSet->nRGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->SetScrollPos(aipqSet->nRGain);
	SetDlgItemText(IDC_EDIT_GAIN_R, szText);
	sprintf_s(szText, "%d", aipqSet->nROffset);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->SetScrollPos(aipqSet->nROffset);
	SetDlgItemText(IDC_EDIT_OFFSET_R, szText);

	sprintf_s(szText, "%d", aipqSet->nGGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->SetScrollPos(aipqSet->nGGain);
	SetDlgItemText(IDC_EDIT_GAIN_G, szText);
	sprintf_s(szText, "%d", aipqSet->nGOffset);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->SetScrollPos(aipqSet->nGOffset);
	SetDlgItemText(IDC_EDIT_OFFSET_G, szText);

	sprintf_s(szText, "%d", aipqSet->nBGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->SetScrollPos(aipqSet->nBGain);
	SetDlgItemText(IDC_EDIT_GAIN_B, szText);
	sprintf_s(szText, "%d", aipqSet->nBOffset);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->SetScrollPos(aipqSet->nBOffset);
	SetDlgItemText(IDC_EDIT_OFFSET_B, szText);

	//UpdateUIState(0 != m_nAIPQSceneIdxSel);
}

BOOL CAIPQDlg::PreTranslateMessage( MSG* pMsg )
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

BOOL CAIPQDlg::OnCommand( WPARAM wParam, LPARAM lParam )
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSceneIndex = (CComboBox *)GetDlgItem(IDC_COMBO_AIPQ_SCENE_INDEX);
	AIPQ_SET *aipqSet = &m_AIPQData.aipq_set[m_nAIPQSceneIdxSel];

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_AIPQ_SCENE_INDEX)
		{
			int nSel = pComboSceneIndex->GetCurSel();
			if (m_nAIPQSceneIdxSel == nSel) break;
			m_nAIPQSceneIdxSel = nSel;
			UpdateUI();

			if (g_CFrmConnect->m_bTvConnect && m_bSync) OnSetValue();
		}
		else if (nCtrlID == IDC_COMBO_AIPQ_SCENE)
		{
			m_nAIPQSceneSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_AIPQ_SCENE_INDEX, m_bySceneIndex[m_nAIPQSceneSel]);
		}
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if(nCtrlID == IDC_CHECK_SYNC)
		{
			m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck();
			if (g_CFrmConnect->m_bTvConnect && m_bSync) OnSetValue();
		}
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
		case IDC_EDIT_CONTRAST:
			aipqSet->nContrast = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->SetScrollPos(aipqSet->nContrast);
			break;
		case IDC_EDIT_BRIGHTNESS:
			aipqSet->nBrightness = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->SetScrollPos(aipqSet->nBrightness);
			break;
		case IDC_EDIT_SHARPNESS:
			aipqSet->nSharpness = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->SetScrollPos(aipqSet->nSharpness);
			break;
		case IDC_EDIT_SATURATION:
			aipqSet->nSaturation = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->SetScrollPos(aipqSet->nSaturation);
			break;
		case IDC_EDIT_GAIN_R:
			aipqSet->nRGain = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->SetScrollPos(aipqSet->nRGain);
			break;
		case IDC_EDIT_GAIN_G:
			aipqSet->nGGain = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->SetScrollPos(aipqSet->nGGain);
			break;
		case IDC_EDIT_GAIN_B:
			aipqSet->nBGain = GetDlgItemInt(nCtrlID);
			SetDlgItemInt(nCtrlID, aipqSet->nBGain);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->SetScrollPos(aipqSet->nBGain);
			break;
		case IDC_EDIT_OFFSET_R:
			aipqSet->nROffset = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->SetScrollPos(aipqSet->nROffset);
			break;
		case IDC_EDIT_OFFSET_G:
			aipqSet->nGOffset = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->SetScrollPos(aipqSet->nGOffset);
			break;
		case IDC_EDIT_OFFSET_B:
			aipqSet->nBOffset = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->SetScrollPos(aipqSet->nBOffset);
			break;
		}
		if (g_CFrmConnect->m_bTvConnect && m_bSync) OnSetValue();
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_AIPQ_SCENE_INDEX)
		{
			InitialComboMapSceneIndex(pComboSceneIndex, m_bySceneIndex, TRUE);
			pComboSceneIndex->SetCurSel(m_nAIPQSceneIdxSel);
			AutoSetComboWidth(pComboSceneIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_AIPQ_SCENE_INDEX)
		{
			int nIndex = pComboSceneIndex->GetCurSel();
			InitialComboMapSceneIndex(pComboSceneIndex, m_bySceneIndex, FALSE);
			pComboSceneIndex->SetCurSel(nIndex);
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}


void CAIPQDlg::OnBtnAIPQImportValue()
{
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST,_T("AIPQ Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Open AIPQ.xml Failed!"));
		return;
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) { //¼ÓÔØxmlÎÄ¼þ
		AfxMessageBox(_T("Load AIPQ.xml Failed"));
		return;
	}

	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_AIPQData.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_AIPQData.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node input_mapping_table_node = root.find_child_by_attribute("mode","Name","input_mapping_table");
	xml_node paramnode = input_mapping_table_node.first_child();
	m_AIPQData.input_mapping[0] = atoi(paramnode.attribute("DecValue").value());//bluesky

	for(int srcidx = 1; srcidx< MAP_SCENE_NUM-1; srcidx++)
	{
		paramnode = paramnode.next_sibling();
		m_AIPQData.input_mapping[srcidx] = atoi(paramnode.attribute("TabValue").value());
	}

	for(int tabidx = 0; tabidx< MAP_SCENE_NUM-1; tabidx++)
	{
		//tablist
		xml_node tab = root.find_child_by_attribute("table","Name",tablist[tabidx].c_str());

		xml_node paramnode = tab.first_child();
		m_AIPQData.aipq_set[tabidx+1].nBrightness = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nContrast = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nSharpness = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nSaturation = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nRGain = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nGGain = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nBGain = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nROffset = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nGOffset = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_AIPQData.aipq_set[tabidx+1].nBOffset = atoi(paramnode.attribute("DecValue").value());
	}

	UpdateUI();
	AfxMessageBox(_T("Import AIPQ Param Successed!"));
}

void CAIPQDlg::OnBtnAIPQExportValue()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("AIPQ.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("LOCALDIMMING Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);

	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Export AIPQ Param Failed!"));
		return;
	}
	//xml	
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0= root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_AIPQData.nMajorVersion;

	xml_node enhance1= root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node= root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";

	xml_node scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "bluesky";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[0];

	scene_node= input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "sunrise";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[1];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "snow";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[2];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "night";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[3];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "firework";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[4];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "greenplant";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[5];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "flower";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[6];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "food";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[7];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "building";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[8];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "animal";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[9];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "text";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[10];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "cartoon";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[11];

	scene_node = input_mapping_table_node.append_child("param");
	scene_node.append_attribute("Name") = "people";
	scene_node.append_attribute("TabValue") = m_AIPQData.input_mapping[12];

	for(int i = 0; i< MAP_SCENE_NUM-1; i++)
	{
		xml_node tab_node= root.append_child("table");
		tab_node.append_attribute("Name") = tablist[i].c_str();

		xml_node paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "brightness";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nBrightness;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "contrast";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nContrast;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "sharpness";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nSharpness;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "sat";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nSaturation;


		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "ct_gain0";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nRGain;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "ct_gain1";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nGGain;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "ct_gain2";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nBGain;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "ct_bias0";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nROffset;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "ct_bias1";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nGOffset;

		paramnode= tab_node.append_child("param");
		paramnode.append_attribute("Name") = "ct_bias2";
		paramnode.append_attribute("DecValue") = m_AIPQData.aipq_set[i+1].nBOffset;
	}
	//Save Xml file
	AfxMessageBox(_T("Export AIPQ Parameter Successed!"));
	doc.save_file(dlg.GetPathName());
}

void CAIPQDlg::OnSetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	
	if(MAP_SCENE_DEFAULT == m_nAIPQSceneIdxSel){
		AfxMessageBox(_T("Default scene do not support debugging!"));
		return;
	}
	cm_reg cmDefault;
	AIPQ_SET* delta = &m_AIPQData.aipq_set[m_nAIPQSceneIdxSel];
	//g_pRange->m_pfinit_colormatrix_buff(&m_CmData);
	m_CmData.input = (struct colormatrix_para*)malloc(sizeof(struct colormatrix_para) * 2);
	m_CmData.output = (struct colormatrix_para*)malloc(sizeof(struct colormatrix_para) * 2);
	//pt_buff->pt_para = malloc(sizeof(struct range_data_t));
	m_CmData.cur_lut = (struct gamma_data_t*)malloc(sizeof(struct gamma_data_t) * 2);
	m_CmData.gamma_out = (struct gamma_data_t*)malloc(sizeof(struct gamma_data_t));

	g_pRange->m_pfinit_sharpness_buff(&m_SharpnessData);
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_GAMMA, BSL_CMD_READ_TUNING_MODULE, m_CmData.cur_lut, sizeof(UINT32)*GAMMA_LEVEL_TOTAL);
	if (nRet != sizeof(UINT32)*GAMMA_LEVEL_TOTAL)
	{
		AfxMessageBox("Read GammaTable Failed For AIPQ!");
		return;
	}
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrixDefault, BSL_CMD_READ_TUNING_MODULE, &cmDefault, sizeof(cm_reg));
	if (nRet != sizeof(cm_reg))
	{
		AfxMessageBox("Read ColorMatrix Failed For AIPQ!");
		return;
	}
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_RANGE_SHARPNESS, BSL_CMD_READ_TUNING_MODULE, &m_SharpnessData.input, sizeof(SHARPNESS_DATA));
	if (nRet != sizeof(SHARPNESS_DATA))
	{
		AfxMessageBox("Read Sharpness DATA Failed For AIPQ!");
		return;
	}

	nRet = g_CFrmConnect->m_pfReadTuningModule(E_DPY_SHARPNESS_MODE, BSL_CMD_READ_TUNING_MODULE, &m_SharpnessData.input_m, sizeof(SHARPNESS_MODE));
	if (nRet != sizeof(SHARPNESS_MODE))
	{
		AfxMessageBox("Read Sharpness MODE Failed For AIPQ!");
		return;
	}

	memcpy(m_CmData.input,&cmDefault.cmt,sizeof(COLOR_MATRIX));
	m_CmData.pt_para.brightness = defaultRange.brightness + delta->nBrightness;
	m_CmData.pt_para.contrast = defaultRange.contrast + delta->nContrast;
	m_CmData.pt_para.saturation = defaultRange.saturation + delta->nSaturation;
	m_CmData.pt_para.sharpness = defaultRange.sharpness + delta->nSharpness;
	m_CmData.pt_para.hue = defaultRange.hue;
	m_CmData.pt_para.ct_gain[0] = defaultRange.ct_gain[0] + delta->nRGain;
	m_CmData.pt_para.ct_gain[1] = defaultRange.ct_gain[1] + delta->nGGain;
	m_CmData.pt_para.ct_gain[2] = defaultRange.ct_gain[2] + delta->nBGain;
	m_CmData.pt_para.ct_bias[0] = defaultRange.ct_bias[0] + delta->nROffset;
	m_CmData.pt_para.ct_bias[1] = defaultRange.ct_bias[1] + delta->nGOffset;
	m_CmData.pt_para.ct_bias[2] = defaultRange.ct_bias[2] + delta->nBOffset;

	g_pRange->m_pfColormatrixValueMap(m_CmData.input,m_CmData.pt_para,m_CmData.output);//input_colormatrix
	g_pRange->m_pfgammaValueMap(m_CmData.cur_lut, m_CmData.pt_para,m_CmData.gamma_out);
	g_pRange->m_pfSharpnessValueMap(m_CmData.pt_para.sharpness, m_SharpnessData.input_m, m_SharpnessData.input, m_SharpnessData.output);

	memcpy(&m_AIPQReg.cm_out.cmt,m_CmData.output,sizeof(COLOR_MATRIX));
	m_AIPQReg.cm_out.cm_type = 1;
	memcpy(&m_AIPQReg.aipq_set,delta,sizeof(AIPQ_SET));
	memcpy(&m_AIPQReg.gamma_out,m_CmData.gamma_out,sizeof(m_AIPQReg.gamma_out));
	memcpy(&m_AIPQReg.sharpness_out,m_SharpnessData.output,sizeof(m_AIPQReg.sharpness_out));

	//g_pRange->m_pffree_colormatrix_buff(&m_CmData);
	free(m_CmData.output);
	m_CmData.output = NULL;
	free(m_CmData.input);
	m_CmData.input = NULL;
	free(m_CmData.cur_lut);
	m_CmData.cur_lut = NULL;
	free(m_CmData.gamma_out);
	m_CmData.gamma_out = NULL;

	g_pRange->m_ppffree_sharpness_buff(&m_SharpnessData);
	m_AIPQReg.aipq_set.nContrast = 2066;
	m_AIPQReg.aipq_set.nBrightness = max(-1024, min(m_AIPQReg.aipq_set.nBrightness, 1023));
	m_AIPQReg.aipq_set.nContrast = max(0, min(m_AIPQReg.aipq_set.nContrast, 2048));
	m_AIPQReg.aipq_set.nSaturation = max(0, min(m_AIPQReg.aipq_set.nSaturation, 2048));
	m_AIPQReg.aipq_set.nSharpness = max(0, min(m_AIPQReg.aipq_set.nSharpness, 127));
	m_AIPQReg.aipq_set.nRGain = max(0, min(m_AIPQReg.aipq_set.nRGain, 2048));
	m_AIPQReg.aipq_set.nGGain = max(0, min(m_AIPQReg.aipq_set.nGGain, 2048));
	m_AIPQReg.aipq_set.nBGain = max(0, min(m_AIPQReg.aipq_set.nBGain, 2048));
	m_AIPQReg.aipq_set.nROffset = max(-1024, min(m_AIPQReg.aipq_set.nROffset, 1023));
	m_AIPQReg.aipq_set.nGOffset = max(-1024, min(m_AIPQReg.aipq_set.nGOffset, 1023));
	m_AIPQReg.aipq_set.nBOffset = max(-1024, min(m_AIPQReg.aipq_set.nBOffset, 1023));
	nRet = g_CFrmConnect->m_pfWriteTuningModule(E_AIPQ_SETVALUE, BSL_CMD_WRITE_TUNING_MODULE, &m_AIPQReg, sizeof(AIPQ_REG));
	if (!nRet)
	{
		AfxMessageBox("Write ImageQuality Data Failed!");
		return;
	} else {
		AfxMessageBox("Write ImageQuality Data Successed!");
	}

}

void CAIPQDlg::OnGetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_AIPQ_SCENE, BSL_CMD_READ_TUNING_MODULE, &m_nAIPQSceneIdxSel, sizeof(int));
	if (nRet != sizeof(int))
	{
		AfxMessageBox("Get AIPQ Scene Failed!");
		return;
	}
	CComboBox *pComboSceneIndex = (CComboBox *)GetDlgItem(IDC_COMBO_AIPQ_SCENE_INDEX);
	pComboSceneIndex->SetCurSel(m_nAIPQSceneIdxSel);
	if(MAP_SCENE_DEFAULT == m_nAIPQSceneIdxSel){
		AfxMessageBox(_T("Default scene do not support debugging!!"));
	}

	nRet = g_CFrmConnect->m_pfReadTuningModule(E_RANGE_DEFAULT, BSL_CMD_READ_TUNING_MODULE, &defaultRange, sizeof(RANGE_DATA));
	if (nRet != sizeof(RANGE_DATA))
	{
		AfxMessageBox("Get Default Range Value Failed!");
		return;
	}
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_AIPQ_DELTA, BSL_CMD_READ_TUNING_MODULE, &m_AIPQData.aipq_set[m_nAIPQSceneIdxSel], sizeof(AIPQ_SET));
	if (nRet != sizeof(AIPQ_SET))
	{
		AfxMessageBox("Get AIPQ delta Value Failed!");
		return;
	}

	UpdateUI();
	AfxMessageBox(_T("Get AIPQ Param Successed!"));
}

void CAIPQDlg::OnBtnAIPQSetIndex()
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_AIPQ_SCENE);
	int nIndex = GetDlgItemInt(IDC_EDIT_AIPQ_SCENE_INDEX);

	if (nIndex >= MAP_SCENE_NUM)
	{
		AfxMessageBox("we only have 0~13 tables!! retry again.");
		return;
	}
	m_bySceneIndex[m_nAIPQSceneSel] = nIndex;
	InitialComboMapScene(pCombo, m_bySceneIndex, TRUE);
	pCombo->SetCurSel(m_nAIPQSceneSel);
}

void CAIPQDlg::UpdateUIState(bool enable)
{

		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_CONTRAST))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_BRIGHTNESS))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_SHARPNESS))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_SATURATION))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_GAIN_R))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_GAIN_G))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_GAIN_B))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_OFFSET_R))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_OFFSET_G))->EnableWindow(enable);
		((CScrollBar*)GetDlgItem(IDC_EDIT_OFFSET_B))->EnableWindow(enable);
}
