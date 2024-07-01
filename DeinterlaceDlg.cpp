/*
*SPDX-FileContributor:  Deinterlace implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DeinterlaceDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDeinterlaceDlg dialog

CDeinterlaceDlg* g_pDeinterlace;
extern CFrmConnect *g_CFrmConnect;
CDeinterlaceDlg::CDeinterlaceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDeinterlaceDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDeinterlaceDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pDeinterlace = (CDeinterlaceDlg*) this;

	m_bCheckSrcMatch = FALSE;
	m_nRes = 0;
	m_bSync = FALSE;

	InitialMapSrcIndex(m_DeinterParam.SrcIndex);
	m_nDeinterSrcSel = MAP_SRC_DTV_SD;
	m_nDeinterSrcIdxSel = m_DeinterParam.SrcIndex[m_nDeinterSrcSel];
	InitialValue();
}


void CDeinterlaceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDeinterlaceDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDeinterlaceDlg, CDialog)
	//{{AFX_MSG_MAP(CDeinterlaceDlg)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET, OnReset)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_DEINTERLACE_SET_INDEX, OnBtnDeinterlaceSetIndex)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_IMPORT_XML, OnImportXml)
	ON_BN_CLICKED(IDC_BTN_EXPORT_XML, &CDeinterlaceDlg::OnExportXml)
	ON_BN_CLICKED(IDC_BTN_WRITE_XML, &CDeinterlaceDlg::OnWriteXml)
	ON_BN_CLICKED(IDC_BTN_READ_XML, &CDeinterlaceDlg::OnReadXml)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDeinterlaceDlg message handlers

BOOL CDeinterlaceDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_DEINTERLACE_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_DEINTERLACE_SRC_INDEX);

	CDialog::OnInitDialog();

	InitialComboMapSrcIndex(pComboSrcIndex, m_DeinterParam.SrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nDeinterSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_DeinterParam.SrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nDeinterSrcSel);
	SetDlgItemInt(IDC_EDIT_DEINTERLACE_SRC_INDEX, m_DeinterParam.SrcIndex[m_nDeinterSrcSel]);

	((CButton*)GetDlgItem(IDC_RADIO_SD))->SetCheck(0 == m_nRes);
	((CButton*)GetDlgItem(IDC_RADIO_MD))->SetCheck(1 == m_nRes);
	((CButton*)GetDlgItem(IDC_RADIO_HD))->SetCheck(2 == m_nRes);

	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_MIX_ACH))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_MIX_BCH))->SetScrollRange(0, 3, TRUE);

	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDeinterlaceDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_DEINTERLACE_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_DEINTERLACE_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nDeinterSrcIdxSel == nSel) break;
				m_nDeinterSrcIdxSel = nSel;
				SetDlgItem();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_COMBO_DEINTERLACE_SRC)
			{
				m_nDeinterSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_DEINTERLACE_SRC_INDEX, m_DeinterParam.SrcIndex[m_nDeinterSrcSel]);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SYNC)
			{
				m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck()?TRUE:FALSE;
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_BTN_GET_VALUE)
			{
				if (g_bThreadRunning) break;

				if (!g_CFrmConnect->m_bTvConnect)
				{
					AfxMessageBox("Please connect TV first.");
					break;
				}

				CheckSrcMatch(m_bCheckSrcMatch, m_nDeinterSrcSel);
				if (!m_bCheckSrcMatch)
				{
					if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) break;
				}

				GetValue();
			}
			else if (nCtrlID == IDC_BTN_SET_VALUE)
			{
				if (g_bThreadRunning) break;

				if (!g_CFrmConnect->m_bTvConnect)
				{
					AfxMessageBox("Please connect TV first.");
					break;
				}

				CheckSrcMatch(m_bCheckSrcMatch, m_nDeinterSrcSel);
				if (!m_bCheckSrcMatch)
				{
					if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) break;
				}
				SetValue();
			}
			else if (nCtrlID == IDC_RADIO_SD)
			{
				m_nRes = 0;
				SetDlgItem();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_RADIO_MD)
			{
				m_nRes = 1;
				SetDlgItem();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_RADIO_HD)
			{
				m_nRes = 2;
				SetDlgItem();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_CHECK_VDI_MAD_HLP_EN)
			{
				m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].bMadHLPEn = ((CButton*)GetDlgItem(IDC_CHECK_VDI_MAD_HLP_EN))->GetCheck()?TRUE:FALSE;
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_DEINTERLACE_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_DeinterParam.SrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nDeinterSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_DEINTERLACE_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_DeinterParam.SrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CDeinterlaceDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CDeinterlaceDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

	switch(nSBCode)
	{
		case SB_LINERIGHT:
		case SB_PAGERIGHT:
			iPos+=1;
			break;
		case SB_LINELEFT:
		case SB_PAGELEFT:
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
	pScrollBar->SetScrollPos(iPos);

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_SLR_MIX_ACH:
		m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_ach = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SLR_MIX_BCH:
		m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_bch = pScrollBar->GetScrollPos();
		break;
	default:
		;
	}

	SetDlgItem();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDeinterlaceDlg::InitialValue()
{
	int i, j;

	for (j=0; j<3; j++)
	{
		for (i=0 ; i<MAP_SRCINDEX_MAX_NUM; i++)
		{
			if (m_DeinterParam.SrcIndex[MAP_SRC_DTV_SD] == i || m_DeinterParam.SrcIndex[MAP_SRC_DTV_HD] == i)
				m_DeinterParam.deinterlace_cfg[i][j].bMadHLPEn = TRUE;
			else
				m_DeinterParam.deinterlace_cfg[i][j].bMadHLPEn = FALSE;
			m_DeinterParam.deinterlace_cfg[i][j].nSlr_mix_ach = 2;
			m_DeinterParam.deinterlace_cfg[i][j].nSlr_mix_bch = 2;
		}
	}
}

void CDeinterlaceDlg::SetDlgItem()
{
	char szText[32];
	
	((CButton*)GetDlgItem(IDC_CHECK_VDI_MAD_HLP_EN))->SetCheck(m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].bMadHLPEn);
	sprintf_s(szText, "%d", m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_ach);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_MIX_ACH))->SetScrollPos(m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_ach);
	SetDlgItemText(IDC_EDIT_SLR_MIX_ACH, szText);
	sprintf_s(szText, "%d", m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_bch);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_MIX_BCH))->SetScrollPos(m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_bch);
	SetDlgItemText(IDC_EDIT_SLR_MIX_BCH, szText);
}

void CDeinterlaceDlg::OnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	int i, j;

	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		for (j=0; j<3; j++)
		{
			memcpy(&m_DeinterParam.deinterlace_cfg[i][j], &m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][j], sizeof(DI_FILTER));
		}
	}	
}

void CDeinterlaceDlg::OnApplyTo() 
{
	int i, j;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	InitialCMenuMapSrc(&SubMenu, m_DeinterParam.SrcIndex, 100);

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100 && nSelection <= (100+MAP_SRCINDEX_MAX_NUM))
	{
		int nIndex = nSelection-100;
		if (nIndex == MAP_SRCINDEX_MAX_NUM)
		{
			for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
			{
				if (i == m_nDeinterSrcIdxSel) continue;
				for (j=0; j<3; j++)
				{
					memcpy(&m_DeinterParam.deinterlace_cfg[i][j], &m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][j], sizeof(DI_FILTER));
				}
			}
		}
		else
		{
			for (j=0; j<3; j++)
			{
				memcpy(&m_DeinterParam.deinterlace_cfg[nIndex][j], &m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][j], sizeof(DI_FILTER));
			}
		}
	}
}

void CDeinterlaceDlg::SetValue() 
{
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_Deinterlace, BSL_CMD_WRITE_TUNING_MODULE, &m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes], sizeof(DI_FILTER));
	if (!bRet)
	{
		AfxMessageBox("Write Deinterlace Parameter Failed!");
	}
	else 
	{
		AfxMessageBox("Write Deinterlace Parameter Successed!");
	}
}

void CDeinterlaceDlg::GetValue() 
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_Deinterlace, BSL_CMD_READ_TUNING_MODULE, &m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes], sizeof(DI_FILTER));
	if (nRet != sizeof(DI_FILTER))
	{
		AfxMessageBox("Read Deinterlace parameter Failed!");
		return;
	}
	else
	{
		AfxMessageBox("Read Deinterlace parameter Successed!");
	}

	SetDlgItem();
}

void CDeinterlaceDlg::OnReset() 
{
	if (m_nDeinterSrcSel == MAP_SRC_DTV_SD || m_nDeinterSrcSel == MAP_SRC_DTV_HD)
		m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].bMadHLPEn = TRUE;
	else
		m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].bMadHLPEn = FALSE;

	m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_ach = 0;
	m_DeinterParam.deinterlace_cfg[m_nDeinterSrcIdxSel][m_nRes].nSlr_mix_bch = 0;
	
	SetDlgItem();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CDeinterlaceDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CDeinterlaceDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	if (bShow)
	{
		SetDlgItem();
		CheckSrcMatch(m_bCheckSrcMatch, m_nDeinterSrcSel);
	}
}

void CDeinterlaceDlg::OnBtnDeinterlaceSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_DEINTERLACE_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_DEINTERLACE_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}

	m_DeinterParam.SrcIndex[m_nDeinterSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_DeinterParam.SrcIndex, TRUE);
	pCombo->SetCurSel(m_nDeinterSrcSel);
}


void CDeinterlaceDlg::OnImportXml()
{
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST,_T("Deinterlace Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Import Deinterlace Parameter Fail!"));
		return;
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) { //¼ÓÔØxmlÎÄ¼þ
		AfxMessageBox(_T("Import Deinterlace Parameter Fail!"));
		return;
	}

	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_DeinterParam.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_DeinterParam.version = strtoul(enhance.attribute("version").value(),&ptr, 10);


	//input_mapping_table
	xml_node input_mapping_table_node = root.find_child_by_attribute("mode","Name","input_mapping_table");

	xml_node paramnode = input_mapping_table_node.first_child();
	m_DeinterParam.SrcIndex[0] = atoi(paramnode.attribute("DecValue").value());//DTV_SD

	for(int srcidx = 1; srcidx< MAP_SRC_NUM; srcidx++)
	{
		paramnode = paramnode.next_sibling();
		m_DeinterParam.SrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());
	}

	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		//tablist
		xml_node tab = root.find_child_by_attribute("table","Name",tablist[tabidx].c_str());
		xml_node mode = tab.first_child();//SD
		
		xml_node paramnode = mode.first_child();
		m_DeinterParam.deinterlace_cfg[tabidx][0].bMadHLPEn = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_DeinterParam.deinterlace_cfg[tabidx][0].nSlr_mix_ach = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_DeinterParam.deinterlace_cfg[tabidx][0].nSlr_mix_bch = atoi(paramnode.attribute("DecValue").value());
	
		mode = mode.next_sibling();//MD

		paramnode = mode.first_child();
		m_DeinterParam.deinterlace_cfg[tabidx][2].bMadHLPEn = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_DeinterParam.deinterlace_cfg[tabidx][2].nSlr_mix_ach = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_DeinterParam.deinterlace_cfg[tabidx][2].nSlr_mix_bch = atoi(paramnode.attribute("DecValue").value());
	
		mode = mode.next_sibling();//SD

		paramnode = mode.first_child();
		m_DeinterParam.deinterlace_cfg[tabidx][1].bMadHLPEn = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_DeinterParam.deinterlace_cfg[tabidx][1].nSlr_mix_ach = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		m_DeinterParam.deinterlace_cfg[tabidx][1].nSlr_mix_bch = atoi(paramnode.attribute("DecValue").value());

	}
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_DEINTERLACE_SRC);
	InitialComboMapSrc(pComboSrc, m_DeinterParam.SrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nDeinterSrcSel);
	SetDlgItem();
	AfxMessageBox(_T("Import Deinterlace Parameter Successed!"));
}

void CDeinterlaceDlg::OnExportXml()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("Deinterlace.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Color Lut Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Export Deinterlace Parameter Fail!"));
		return;
	}
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_DeinterParam.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";

	xml_node paramnode;
	for(int srcidx = 0; srcidx< MAP_SRC_NUM; srcidx++)
	{
		paramnode = input_mapping_table_node.append_child("param");
		paramnode.append_attribute("Name") = g_szMapSrc[srcidx];
		paramnode.append_attribute("DecValue") = m_DeinterParam.SrcIndex[srcidx];
	}

	for(int i = 0; i< MAP_SRCINDEX_MAX_NUM; i++)
	{
		xml_node tab_node= root.append_child("table");
		tab_node.append_attribute("Name") = tablist[i].c_str();

		//SD
		xml_node mode_node= tab_node.append_child("mode");
		mode_node.append_attribute("Name") = "SD";

		xml_node paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "vdi_mad_hlp_en";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][0].bMadHLPEn;

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "slr_mix_ach";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][0].nSlr_mix_ach;

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "slr_mix_bch";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][0].nSlr_mix_bch;

		//MD
		mode_node = tab_node.append_child("mode");
		mode_node.append_attribute("Name")= "MD";

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "vdi_mad_hlp_en";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][2].bMadHLPEn;

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "slr_mix_ach";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][2].nSlr_mix_ach;

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "slr_mix_bch";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][2].nSlr_mix_bch;

		//HD
		mode_node = tab_node.append_child("mode");
		mode_node.append_attribute("Name")= "HD";

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "vdi_mad_hlp_en";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][1].bMadHLPEn;

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "slr_mix_ach";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][1].nSlr_mix_ach;

		paramnode = mode_node.append_child("param");
		paramnode.append_attribute("Name") = "slr_mix_bch";
		paramnode.append_attribute("DecValue") = m_DeinterParam.deinterlace_cfg[i][1].nSlr_mix_bch;
	}
	//Save Xml file
	AfxMessageBox(_T("Export Deinterlace Parameter Successed!"));
	doc.save_file(dlg.GetPathName());
}

void CDeinterlaceDlg::OnWriteXml()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->m_pfWriteTuningModule(E_Deinterlace, BSL_CMD_WRITE_TUNING_MODULE_XML, &(m_DeinterParam), sizeof(deinterlace_common));
		if (nRet != sizeof(deinterlace_common))
		{
			AfxMessageBox("Write Deinterlace XML Failed!");
		}
	}
}

void CDeinterlaceDlg::OnReadXml()
{
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_Deinterlace, BSL_CMD_READ_TUNING_MODULE_XML, &m_DeinterParam, sizeof(deinterlace_common));
		if (nRet != sizeof(deinterlace_common))
		{
			AfxMessageBox("Read Deinterlace XML Failed!");
		}
		else
		{
			CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_DEINTERLACE_SRC);
			InitialComboMapSrc(pComboSrc, m_DeinterParam.SrcIndex, TRUE);
			pComboSrc->SetCurSel(m_nDeinterSrcSel);
			SetDlgItem();
			AfxMessageBox("Read Deinterlace XML Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}
