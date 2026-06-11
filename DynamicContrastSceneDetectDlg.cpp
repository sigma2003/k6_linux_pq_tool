/*
*SPDX-FileContributor:  DCC implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UserCurveDlg.h"
#include "DynamicContrastSceneDetectDlg.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDynamicContrastSceneDetectDlg *g_pDCSceneDetectDlg;
extern CFrmConnect *g_CFrmConnect;
extern CUserCurveDlg *g_pUserCurve;
/////////////////////////////////////////////////////////////////////////////
// CDynamicContrastSceneDetectDlg dialog

CDynamicContrastSceneDetectDlg::CDynamicContrastSceneDetectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDynamicContrastSceneDetectDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDynamicContrastSceneDetectDlg)
	m_bSync = FALSE;
	//}}AFX_DATA_INIT
	m_bShowAllItems = FALSE;
	g_pDCSceneDetectDlg = (CDynamicContrastSceneDetectDlg *)this;
}


void CDynamicContrastSceneDetectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDynamicContrastSceneDetectDlg)
	DDX_Control(pDX, IDC_STATIC_DO_ID, m_staticDoID);
	DDX_Control(pDX, IDC_BTN_REDO, m_btnRedo);
	DDX_Control(pDX, IDC_BTN_UNDO, m_btnUndo);
	DDX_Control(pDX, IDC_TAB, m_ctrlTab);
	DDX_Check(pDX, IDC_CHECK_SYNC, m_bSync);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDynamicContrastSceneDetectDlg, CDialog)
	//{{AFX_MSG_MAP(CDynamicContrastSceneDetectDlg)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB, OnSelchangeTab)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)

	ON_BN_CLICKED(IDC_BUTTON_WRITE_XML, OnWriteXml)
	ON_BN_CLICKED(IDC_BUTTON_READ_XML, OnReadXml)

	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO_SCENE, OnApplyToScene)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE_ALL, OnGetValueALL)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO_CHROMA_SCENE, OnBtnApplyToChromaScene)
	ON_BN_CLICKED(IDC_BTN_DCC_ExportValue, OnBTNDCCExportValue)
	ON_BN_CLICKED(IDC_BTN_DCC_ImportValue, OnBTNDCCImportValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDynamicContrastSceneDetectDlg message handlers

BOOL CDynamicContrastSceneDetectDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CreatTab();
	ShowVirtualHistogram();
	InitSceneSelComboBox(g_pUserCurve->m_nCurSceneSel);
	((CComboBox*)GetDlgItem(IDC_COMBO_SCENE_EN))->SetCurSel(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg.dcc_en);
	
	for (int iSrc=0; iSrc<MAP_SRCINDEX_MAX_NUM; iSrc++)
	{
		m_undoQueueSceneDC[iSrc].InitialQueue(&g_pUserCurve->m_dcSWSceneDet.dcc_config[iSrc]);
		m_undoQueueSceneDC[iSrc].InitialUI(&m_btnUndo, &m_btnRedo, &m_staticDoID);
	}
	m_undoQueueSceneDC[g_pUserCurve->m_nUserCurveSrcIdxSel].RefreshUI();
	g_pUserCurve->dlc_sync = FALSE;	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDynamicContrastSceneDetectDlg::CreatTab()
{
	CRect rect;
	
	m_ctrlTab.InsertItem(SUB_DLG_1, "General");
	if(m_bShowAllItems == TRUE)
	{
	        m_ctrlTab.InsertItem(SUB_DLG_2, "Professional");

	}		
	m_dlgSub1.Create(IDD_DIALOG_DC_SCENEDET_SUB1, this);
	m_dlgSub2.Create(IDD_DIALOG_DC_SCENEDET_SUB2, this);
	
	m_ctrlTab.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTab.AdjustRect(FALSE, &rect);
	
	m_dlgSub1.MoveWindow(&rect, FALSE);
	m_dlgSub2.MoveWindow(&rect, FALSE);
	m_dlgSub1.ShowWindow(TRUE);
    m_ctrlTab.SetCurSel(0);

}

void CDynamicContrastSceneDetectDlg::OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int nSel;
	nSel = m_ctrlTab.GetCurSel();
	
	BOOL bSub1 = FALSE;
	BOOL bSub2 = FALSE;
	
	switch(nSel)
	{
	case SUB_DLG_1:
		bSub1 = TRUE;
		break;
	case SUB_DLG_2:
		bSub2 = TRUE;
		break;
	}
	
	m_dlgSub1.EnableWindow(bSub1);
	m_dlgSub1.ShowWindow(bSub1?SW_SHOW:SW_HIDE);

	if (m_bShowAllItems ==TRUE)
	{

		m_dlgSub2.EnableWindow(1);
		m_dlgSub2.ShowWindow(bSub2?SW_SHOW:SW_HIDE);
		
	}
	else
	{
		m_dlgSub2.EnableWindow(0);
		m_dlgSub2.ShowWindow(bSub2?SW_SHOW:SW_HIDE);
}

	*pResult = 0;
}

void CDynamicContrastSceneDetectDlg::OnWriteXml() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->m_pfWriteTuningModule(E_DCC_Config, BSL_CMD_WRITE_TUNING_MODULE_XML, &(g_pUserCurve->m_dcSWSceneDet), sizeof(dcc_common));
		if (nRet != sizeof(dcc_common))
		{
			AfxMessageBox("Write DCC XML Failed!");
		}
	}
}

void CDynamicContrastSceneDetectDlg::OnReadXml() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DCC_Config, BSL_CMD_READ_TUNING_MODULE_XML, &(g_pUserCurve->m_dcSWSceneDet), sizeof(dcc_common));
		if (nRet != sizeof(dcc_common))
		{
			AfxMessageBox("Read DCC XML Failed!");
		}
	}
}

void CDynamicContrastSceneDetectDlg::OnGetValue() 
{
	if (g_bThreadRunning) return;

 	if (!g_CFrmConnect->m_bTvConnect)
 	{
 		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
 		return;
 	}
	GetValue();
}

void CDynamicContrastSceneDetectDlg::OnGetValueALL() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	GetValueAll();
}

void CDynamicContrastSceneDetectDlg::GetValue()
{
	ST_SWDC_Info HistInfo;

	GetCurValue(&(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel]));

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DCC_HistInfo, BSL_CMD_READ_TUNING_MODULE, &HistInfo, sizeof(ST_SWDC_Info));
	if (nRet == sizeof(ST_SWDC_Info))
	{
		g_pUserCurve->m_nCurSceneSel = HistInfo.ulHistCaseCur-1;
		if (g_pUserCurve->m_nCurSceneSel < 0) g_pUserCurve->m_nCurSceneSel = 0;
	}
	else
	{
		AfxMessageBox("Get Hist Info Fail!", MB_ICONERROR);
		return;
	}
	UpdateSceneNo();
	m_dlgSub2.UpdateUI();
	m_dlgSub1.UpdateUI();
	UpdateUIValue();
	AfxMessageBox("Get DCC Param Successed!");
}

void CDynamicContrastSceneDetectDlg::GetCurValue(dcc_cfg* pSWDCSet)
{
	int i, j, k;
	dcc_cfg dcc_config;
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DCC_Config, BSL_CMD_READ_TUNING_MODULE, &dcc_config, sizeof(dcc_cfg));

	if (nRet == sizeof(dcc_cfg))
	{
		for (i = 0; i < 36; i++)
		{
			for (j = 0; j < 2; j++)
			{
				for (k = 0; k < 16; k++)
				{
					pSWDCSet->dcc_slope[i][j][k] = (dcc_config.dcc_slope[i][j][k]);
				}
			}
		}
		memcpy(&pSWDCSet->dcc_general_cfg,&dcc_config.dcc_general_cfg,sizeof(general_cfg));
	}
	else
	{
		AfxMessageBox("Get DCC Config Fail!", MB_ICONERROR);
		return;
	}

}

void CDynamicContrastSceneDetectDlg::GetValueAll()
{
	int i;
	ST_SWDC_Info HistInfo;

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DCC_HistInfo, BSL_CMD_READ_TUNING_MODULE, &HistInfo, sizeof(ST_SWDC_Info));
	if (nRet == sizeof(ST_SWDC_Info))
	{
		g_pUserCurve->m_nCurSceneSel = HistInfo.ulHistCaseCur-1;
		if (g_pUserCurve->m_nCurSceneSel < 0) g_pUserCurve->m_nCurSceneSel = 0;
	}
	else
	{
		AfxMessageBox("Get Hist Info Fail!", MB_ICONERROR);
		return;
	}
	UpdateSceneNo();

	for(i=0;i<MAP_SRCINDEX_MAX_NUM;i++)
	{
		GetCurValue(&(g_pUserCurve->m_dcSWSceneDet.dcc_config[i]));		
		m_dlgSub2.UpdateUI();
		m_dlgSub1.UpdateUI();
	}
	UpdateUIValue();
}

void CDynamicContrastSceneDetectDlg::OnSetValue() 
{
	if (g_bThreadRunning) return;
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	/* // Remove alpha reset before SetValue
	else
	{		
		m_dlgSub2.ResetAlphaValue();
	}
	*/
	SetValue();
}

void CDynamicContrastSceneDetectDlg::SetValue()
{
	int i, j, k;
	dcc_cfg dcc_config;
	dcc_cfg *pSWDCSet = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel]);
	for (i = 0; i < 36; i++)
	{
		for (j = 0; j < 2; j++)
		{
			for (k = 0; k < 16; k++)		
			{
				dcc_config.dcc_slope[i][j][k] = pSWDCSet->dcc_slope[i][j][k];
			}
		}
	}

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DCC_Config, BSL_CMD_WRITE_TUNING_MODULE, pSWDCSet, sizeof(dcc_cfg));
	if (!bRet)
		AfxMessageBox("Set DCC Config Fail!", MB_ICONERROR);
	else
		AfxMessageBox("Set DCC Config Succeed!");
}

void CDynamicContrastSceneDetectDlg::InitSceneSelComboBox(int nInitSel/*=0*/)
{
	int i;
	char szText[36] = "";
	CComboBox *pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_SCENE_SEL);

	for (i = 0; i < 36; i++)
	{
		switch(i)
		{
			case 32:
				pCombo->AddString("Mode1");
				break;
			case 33:
				pCombo->AddString("Mode2");
				break;
			case 34:
				pCombo->AddString("Mode3");

				break;
			case 35:
				pCombo->AddString("Mode4");

				break;
			default:
				pCombo->AddString(_itoa(i+1, szText, 10));
				break;
		}		
	}
	pCombo->SetCurSel(nInitSel);
}

void CDynamicContrastSceneDetectDlg::ShowVirtualHistogram()
{
	UINT nID[32] = 
	{
		IDB_BITMAP_HIST_01, IDB_BITMAP_HIST_02, IDB_BITMAP_HIST_03, IDB_BITMAP_HIST_04,
		IDB_BITMAP_HIST_05, IDB_BITMAP_HIST_06, IDB_BITMAP_HIST_07, IDB_BITMAP_HIST_08,
		IDB_BITMAP_HIST_09, IDB_BITMAP_HIST_10, IDB_BITMAP_HIST_11, IDB_BITMAP_HIST_12,
		IDB_BITMAP_HIST_13, IDB_BITMAP_HIST_14, IDB_BITMAP_HIST_15, IDB_BITMAP_HIST_16,
		IDB_BITMAP_HIST_17, IDB_BITMAP_HIST_18, IDB_BITMAP_HIST_19, IDB_BITMAP_HIST_20,
		IDB_BITMAP_HIST_21, IDB_BITMAP_HIST_22, IDB_BITMAP_HIST_23, IDB_BITMAP_HIST_24,
		IDB_BITMAP_HIST_25, IDB_BITMAP_HIST_26, IDB_BITMAP_HIST_27, IDB_BITMAP_HIST_28,
		IDB_BITMAP_HIST_29, IDB_BITMAP_HIST_30, IDB_BITMAP_HIST_31, IDB_BITMAP_HIST_32
	};

	HBITMAP hBitmap;    
	hBitmap =(HBITMAP)LoadImage(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(nID[g_pUserCurve->m_nCurSceneSel]),
		IMAGE_BITMAP,0,0,   
		LR_LOADMAP3DCOLORS);
	CStatic *pStatic=(CStatic *)GetDlgItem(IDC_STATIC_VIRTUAL_HIST);
	pStatic->ModifyStyle(0xF,SS_BITMAP|SS_CENTERIMAGE);
	pStatic->SetBitmap(hBitmap);

}


BOOL CDynamicContrastSceneDetectDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (IDC_COMBO_SCENE_SEL == nCtrlID)
		{
			g_pUserCurve->m_nCurSceneSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			m_dlgSub1.UpdateUI();
			ShowVirtualHistogram();
			g_pUserCurve->DrawUserCurve();

		}
		else if(IDC_COMBO_SCENE_EN == nCtrlID)
		{
			g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg.dcc_en =((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();

			m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck();
			if (m_bSync)
			{
				OnSetValue();

			}
		}
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
		{
			return TRUE;
		}
		else if (IDC_CHECK_SYNC == nCtrlID)
		{
			m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck();
			if (m_bSync)
			{
				OnSetValue();
			    g_pUserCurve->dlc_sync = TRUE;	
			}
			else
			{
				g_pUserCurve->dlc_sync = FALSE;	
			}
		}
		
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CDynamicContrastSceneDetectDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	for (int iSrc=0; iSrc<MAP_SRCINDEX_MAX_NUM; iSrc++)
		m_undoQueueSceneDC[iSrc].UninitialUI();
	
	UpdateData(TRUE);
}

void CDynamicContrastSceneDetectDlg::OnUndo() 
{
	dcc_cfg *pdcTemp;
	m_undoQueueSceneDC[g_pUserCurve->m_nUserCurveSrcIdxSel].GetUndo(&pdcTemp);
	UpdateAllAndSync();
}

void CDynamicContrastSceneDetectDlg::OnRedo() 
{
	dcc_cfg *pdcTemp;
	m_undoQueueSceneDC[g_pUserCurve->m_nUserCurveSrcIdxSel].GetRedo(&pdcTemp);
	UpdateAllAndSync();
	
}
void CDynamicContrastSceneDetectDlg::UpdateAllAndSync()
{
	UpdateUIValue();
	g_pUserCurve->DrawUserCurve();
	if (m_bSync) SetValue();
}

void CDynamicContrastSceneDetectDlg::UpdateUIValue()
{
	((CComboBox*)GetDlgItem(IDC_COMBO_SCENE_EN))->SetCurSel(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg.dcc_en);
	ShowVirtualHistogram();
	g_pUserCurve->DrawUserCurve();
	g_pUserCurve->GetHistogramAll();
	g_pUserCurve->ResetComboMapSrc();
}

void CDynamicContrastSceneDetectDlg::UpdateSceneNo()
{
	((CComboBox*)GetDlgItem(IDC_COMBO_SCENE_SEL))->SetCurSel(g_pUserCurve->m_nCurSceneSel);
	ShowVirtualHistogram();
	
}

void CDynamicContrastSceneDetectDlg::OnApplyAll() 
{
	g_pUserCurve->SceneDCApplyAll();
	
}

void CDynamicContrastSceneDetectDlg::OnApplyTo() 
{
	g_pUserCurve->SceneDCApplyTo();
	
}

BOOL CDynamicContrastSceneDetectDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message == WM_KEYDOWN)
	{
		BOOL bCtrlDown = GetAsyncKeyState(VK_LSHIFT);

		if(bCtrlDown)
		{
			if(pMsg->wParam >= _T('A') && pMsg->wParam <= _T('Z') )
				strPassword += (TCHAR)pMsg->wParam;

			if((strPassword == _T("SHOW")&&(m_bShowAllItems == FALSE)))
			{
				m_bShowAllItems = TRUE;
				strPassword = _T("");
				m_ctrlTab.InsertItem(SUB_DLG_2, "Professional");
			}
			else if(strPassword == _T("HIDE"))
			{
				m_bShowAllItems = FALSE;
				strPassword = _T("");
				m_ctrlTab.DeleteItem(SUB_DLG_2);
				//m_ctrlTab.SetCurSel(0);
				//m_dlgSub1.EnableWindow(1);
				//m_dlgSub1.ShowWindow(SW_SHOW);
				//UpdateData(0);
				m_ctrlTab.SetCurFocus(0); 
				m_dlgSub1.EnableWindow(1);
				m_dlgSub1.ShowWindow(SW_SHOW);


			}
		}
	}
	else if(pMsg->message == WM_KEYUP)
	{
		BOOL bCtrlDown = GetAsyncKeyState(VK_LSHIFT);
		if(!bCtrlDown)
			strPassword = _T("");
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CDynamicContrastSceneDetectDlg::OnApplyToScene() 
{
	// TODO: Add your control notification handler code here
	g_pUserCurve->DcApplyToScene();
		
}
	
void CDynamicContrastSceneDetectDlg::OnBtnApplyToChromaScene() 
{
	// TODO: Add your control notification handler code here
	g_pUserCurve->DcApplyToSceneChroma();
}

void CDynamicContrastSceneDetectDlg::OnBTNDCCImportValue() 
{
	BOOL bRet = FALSE;
	if (!g_CFrmConnect->m_bTvConnect) {
		bRet = ImportXml();
	}
	else {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

		switch (nSelection)
		{
		case 100:
			bRet = ImportXml(nSelection);
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				bRet = ImportXml(nSelection);
			}
			break;
		}
	}
  
    if (bRet)
	{
		UpdateSceneNo();
		m_dlgSub2.UpdateUI();
		m_dlgSub1.UpdateUI();
		g_pUserCurve->ResetComboMapSrc();
		g_pUserCurve->DrawUserCurve();
	    AfxMessageBox(_T("Import DCC Parameter Successed!"));
	}
    else
	{
	    AfxMessageBox(_T("Import DCC Parameter Failed!")); 
		return;
	}
}

void CDynamicContrastSceneDetectDlg::OnBTNDCCExportValue() 
{
	BOOL bRet = ExportXml();
   
	if (bRet)
	{
	   AfxMessageBox(_T("Export DCC Parameter Successed!"));
	}
	else
	{
	   AfxMessageBox(_T("Export DCC Parameter Failed!"));  
    }
}


BOOL CDynamicContrastSceneDetectDlg::ExportXml()
{

	CFileDialog dlg(FALSE, _T("xml"), _T("DCC.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("DCC Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
    
	if(IDOK != dlg.DoModal())
    {
        return FALSE;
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
	enhance0.append_attribute("major_version") = g_pUserCurve->m_dcSWSceneDet.nMajorVersion;

    xml_node enhance1= root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node= root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";

	xml_node DTV_SD_node= input_mapping_table_node.append_child("param");
	DTV_SD_node.append_attribute("Name") = "DTV_SD";
	DTV_SD_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[0];

	xml_node DTV_HD_node= input_mapping_table_node.append_child("param");
	DTV_HD_node.append_attribute("Name") = "DTV_HD";
	DTV_HD_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[1];

	xml_node DTV_UHD_node= input_mapping_table_node.append_child("param");
	DTV_UHD_node.append_attribute("Name") = "DTV_UHD";
	DTV_UHD_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[2];

	xml_node HDMI_SD_node= input_mapping_table_node.append_child("param");
	HDMI_SD_node.append_attribute("Name") = "HDMI_SD";
	HDMI_SD_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[3];

	xml_node HDMI_HD_node= input_mapping_table_node.append_child("param");
	HDMI_HD_node.append_attribute("Name") = "HDMI_HD";
	HDMI_HD_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[4];

	xml_node HDMI_UHD_node= input_mapping_table_node.append_child("param");
	HDMI_UHD_node.append_attribute("Name") = "HDMI_UHD";
	HDMI_UHD_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[5];

	xml_node DVI_node= input_mapping_table_node.append_child("param");
	DVI_node.append_attribute("Name") = "DVI";
	DVI_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[6];

	xml_node JPEG_node= input_mapping_table_node.append_child("param");
	JPEG_node.append_attribute("Name") = "JPEG";
	JPEG_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[7];
	
	xml_node NETWORK_node= input_mapping_table_node.append_child("param");
	NETWORK_node.append_attribute("Name") = "NETWORK";
	NETWORK_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[8];
	
	xml_node HDR10_node= input_mapping_table_node.append_child("param");
	HDR10_node.append_attribute("Name") = "HDR10";
	HDR10_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[9];

	xml_node HDR10_PLUS_node = input_mapping_table_node.append_child("param");
	HDR10_PLUS_node.append_attribute("Name") = "HDR10_PLUS";
	HDR10_PLUS_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[10];

	xml_node HDR_HLG_node = input_mapping_table_node.append_child("param");
	HDR_HLG_node.append_attribute("Name") = "HDR_HLG";
	HDR_HLG_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[11];

	xml_node HDR_DOLBY_node = input_mapping_table_node.append_child("param");
	HDR_DOLBY_node.append_attribute("Name") = "HDR_DOLBY";
	HDR_DOLBY_node.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.SrcIndex[12];

	//DCC
	for(int i = 0; i< MAP_SRCINDEX_MAX_NUM; i++)
	{
		xml_node tab_node= root.append_child("table");
		tab_node.append_attribute("Name") = tablist[i].c_str();

		xml_node general_config_node= tab_node.append_child("mode");
		general_config_node.append_attribute("Name") = "general";

		xml_node dcc_en= general_config_node.append_child("param");
		dcc_en.append_attribute("Name") = "dcc_en";
		dcc_en.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.dcc_en;

		xml_node var_cond_en= general_config_node.append_child("param");
		var_cond_en.append_attribute("Name") = "var_cond_en";
		var_cond_en.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.var_cond_en;

		xml_node ratio_0= general_config_node.append_child("param");
		ratio_0.append_attribute("Name") = "ratio_0";
		ratio_0.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.ratio_0;

		xml_node ratio_1= general_config_node.append_child("param");
		ratio_1.append_attribute("Name") = "ratio_1";
		ratio_1.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.ratio_1;

		xml_node ratio_2= general_config_node.append_child("param");
		ratio_2.append_attribute("Name") = "ratio_2";
		ratio_2.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.ratio_2;

		xml_node ratio_3= general_config_node.append_child("param");
		ratio_3.append_attribute("Name") = "ratio_3";
		ratio_3.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.ratio_3;

		xml_node ratio_4= general_config_node.append_child("param");
		ratio_4.append_attribute("Name") = "ratio_4";
		ratio_4.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.ratio_4;

		xml_node ratio_5= general_config_node.append_child("param");
		ratio_5.append_attribute("Name") = "ratio_5";
		ratio_5.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.ratio_5;

		xml_node factor_0= general_config_node.append_child("param");
		factor_0.append_attribute("Name") = "factor_0";
		factor_0.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.factor_0;
		
		xml_node factor_1= general_config_node.append_child("param");
		factor_1.append_attribute("Name") = "factor_1";
		factor_1.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.factor_1;
		
		xml_node factor_2= general_config_node.append_child("param");
		factor_2.append_attribute("Name") = "factor_2";
		factor_2.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.factor_2;
		
		xml_node factor_3= general_config_node.append_child("param");
		factor_3.append_attribute("Name") = "factor_3";
		factor_3.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.factor_3;
		
		xml_node factor_4= general_config_node.append_child("param");
		factor_4.append_attribute("Name") = "factor_4";
		factor_4.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.factor_4;

		xml_node alpha= general_config_node.append_child("param");
		alpha.append_attribute("Name") = "alpha";
		alpha.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.alpha;
		
		for(int modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node strength_config_node= tab_node.append_child("config");
			strength_config_node.append_attribute("mode") = strengthlist[modeidx].c_str();

			if(modeidx == 1){
				xml_node contrast_lv= strength_config_node.append_child("param");
				contrast_lv.append_attribute("Name") = "contrast_lv";
				contrast_lv.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.contrast_lv;

				xml_node chroma_lv= strength_config_node.append_child("param");
				chroma_lv.append_attribute("Name") = "chroma_lv";
				chroma_lv.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.chroma_lv;

				xml_node static_alpha_0= strength_config_node.append_child("param");
				static_alpha_0.append_attribute("Name") = "static_alpha_0";
				static_alpha_0.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.static_alpha_0;

				xml_node static_alpha_1= strength_config_node.append_child("param");
				static_alpha_1.append_attribute("Name") = "static_alpha_1";
				static_alpha_1.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.static_alpha_1;

				xml_node static_alpha_2= strength_config_node.append_child("param");
				static_alpha_2.append_attribute("Name") = "static_alpha_2";
				static_alpha_2.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.static_alpha_2;

				xml_node static_alpha_3= strength_config_node.append_child("param");
				static_alpha_3.append_attribute("Name") = "static_alpha_3";
				static_alpha_3.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.static_alpha_3;

				xml_node flesh_tone = strength_config_node.append_child("param");
				flesh_tone.append_attribute("Name") = "flesh_tone";
				flesh_tone.append_attribute("DecValue") = g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_general_cfg.flesh_tone;
			}
			else
			{
				xml_node contrast_lv= strength_config_node.append_child("param");
				contrast_lv.append_attribute("Name") = "contrast_lv";
				contrast_lv.append_attribute("DecValue") = m_dropCfg[modeidx].contrast_lv;

				xml_node chroma_lv= strength_config_node.append_child("param");
				chroma_lv.append_attribute("Name") = "chroma_lv";
				chroma_lv.append_attribute("DecValue") = m_dropCfg[modeidx].chroma_lv;

				xml_node static_alpha_0= strength_config_node.append_child("param");
				static_alpha_0.append_attribute("Name") = "static_alpha_0";
				static_alpha_0.append_attribute("DecValue") = m_dropCfg[modeidx].static_alpha_0;

				xml_node static_alpha_1= strength_config_node.append_child("param");
				static_alpha_1.append_attribute("Name") = "static_alpha_1";
				static_alpha_1.append_attribute("DecValue") = m_dropCfg[modeidx].static_alpha_1;

				xml_node static_alpha_2= strength_config_node.append_child("param");
				static_alpha_2.append_attribute("Name") = "static_alpha_2";
				static_alpha_2.append_attribute("DecValue") = m_dropCfg[modeidx].static_alpha_2;

				xml_node static_alpha_3= strength_config_node.append_child("param");
				static_alpha_3.append_attribute("Name") = "static_alpha_3";
				static_alpha_3.append_attribute("DecValue") = m_dropCfg[modeidx].static_alpha_3;

				xml_node flesh_tone = strength_config_node.append_child("param");
				flesh_tone.append_attribute("Name") = "flesh_tone";
				flesh_tone.append_attribute("DecValue") = m_dropCfg[modeidx].flesh_tone;

			}
		}



		for (int sceneidx = 0; sceneidx < 36; sceneidx++)
		{

			xml_node scene_node= tab_node.append_child("scene");
			scene_node.append_attribute("index") = sceneidx;

			for (int typeidx = 0; typeidx < 2; typeidx++)
			{
				xml_node channel_node= scene_node.append_child("channel");
				
				channel_node.append_attribute("type") = (typeidx == 0) ? "luma":"chroma";

				xml_node slope_0= channel_node.append_child("param");
				slope_0.append_attribute("Name") = "slope_0";
				slope_0.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][0] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][0];

				xml_node slope_1= channel_node.append_child("param");
				slope_1.append_attribute("Name") = "slope_1";
				slope_1.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][1] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][1];

				xml_node slope_2= channel_node.append_child("param");
				slope_2.append_attribute("Name") = "slope_2";
				slope_2.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][2] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][2];

				xml_node slope_3= channel_node.append_child("param");
				slope_3.append_attribute("Name") = "slope_3";
				slope_3.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][3] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][3];

				xml_node slope_4= channel_node.append_child("param");
				slope_4.append_attribute("Name") = "slope_4";
				slope_4.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][4] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][4];

				xml_node slope_5= channel_node.append_child("param");
				slope_5.append_attribute("Name") = "slope_5";
				slope_5.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][5] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][5];;

				xml_node slope_6= channel_node.append_child("param");
				slope_6.append_attribute("Name") = "slope_6";
				slope_6.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][6] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][6];

				xml_node slope_7= channel_node.append_child("param");
				slope_7.append_attribute("Name") = "slope_7";
				slope_7.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][7] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][7];

				xml_node slope_8= channel_node.append_child("param");
				slope_8.append_attribute("Name") = "slope_8";
				slope_8.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][8] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][8];

				xml_node slope_9= channel_node.append_child("param");
				slope_9.append_attribute("Name") = "slope_9";
				slope_9.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][9] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][9];

				xml_node slope_10= channel_node.append_child("param");
				slope_10.append_attribute("Name") = "slope_10";
				slope_10.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][10] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][10];
				
				xml_node slope_11= channel_node.append_child("param");
				slope_11.append_attribute("Name") = "slope_11";
				slope_11.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][11] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][11];
				
				xml_node slope_12= channel_node.append_child("param");
				slope_12.append_attribute("Name") = "slope_12";
				slope_12.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][12] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][12];
				
				xml_node slope_13= channel_node.append_child("param");
				slope_13.append_attribute("Name") = "slope_13";
				slope_13.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][13] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][13];
				
				xml_node slope_14= channel_node.append_child("param");
				slope_14.append_attribute("Name") = "slope_14";
				slope_14.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][14] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][14];
				
				xml_node slope_15= channel_node.append_child("param");
				slope_15.append_attribute("Name") = "slope_15";
				slope_15.append_attribute("DecValue") = (typeidx == 0) ? g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][0][15] : g_pUserCurve->m_dcSWSceneDet.dcc_config[i].dcc_slope[sceneidx][1][15];
			}
		}
	}
    //Save Xml file
    doc.save_file(dlg.GetPathName());	
    return true;
}

BOOL CDynamicContrastSceneDetectDlg::ImportXml(int nSelection)
{
	char xmlPath[MAX_PATH] = "";
	if (nSelection == 100) {
		CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("DCC Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			return FALSE;
		}
		strcpy(xmlPath, dlg.GetPathName().GetBuffer(0));
	}
	else if(nSelection == 101)
	{
		if (g_CFrmConnect->m_bTvConnect)
		{
			//»ñÈ¡µ±Ç°PCµÄÅäÖÃ
			char g_szXmldic[MAX_PATH];
			GetExeFilePath(g_szXmldic, "", MAX_PATH);
			_tcscat(g_szXmldic, _T("\\template"));
			CString g_strXmldic(g_szXmldic);
			system("adb pull /mnt/vendor/enhance " + g_strXmldic);

			//¼ì²âÎÄ¼þÊÇ·ñ´æÔÚ
			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\DCC.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV DCC XML Failed!");
				return FALSE;
			}
		}
		else
		{
			AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
			return FALSE;
		}
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //¼ÓÔØxmlÎÄ¼þ
		return FALSE;
	}
	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	g_pUserCurve->m_dcSWSceneDet.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	g_pUserCurve->m_dcSWSceneDet.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node input_mapping_table_node = root.find_child_by_attribute("mode","Name","input_mapping_table");

	xml_node paramnode = input_mapping_table_node.first_child();
	g_pUserCurve->m_dcSWSceneDet.SrcIndex[0] = atoi(paramnode.attribute("DecValue").value());//DTV_SD

	for(int srcidx = 1; srcidx< MAP_SRC_NUM; srcidx++)
	{
		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.SrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());
	}

	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		//tablist
		xml_node tab = root.find_child_by_attribute("table","Name",tablist[tabidx].c_str());

		//general_mode
		xml_node general_mode = tab.first_child();

		paramnode = general_mode.first_child();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.dcc_en = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.var_cond_en = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.ratio_0 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.ratio_1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.ratio_2 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.ratio_3 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.ratio_4 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.ratio_5 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.factor_0 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.factor_1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.factor_2 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.factor_3 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.factor_4 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.alpha = atoi(paramnode.attribute("DecValue").value());

		xml_node strength_config_node;
		for(int modeidx = 0; modeidx < 3; modeidx++)
		{
			strength_config_node = (modeidx == 0) ? general_mode.next_sibling(): strength_config_node.next_sibling();
			if(modeidx == 1)
			{
				paramnode = strength_config_node.first_child();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.contrast_lv = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.chroma_lv = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.static_alpha_0 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.static_alpha_1 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.static_alpha_2 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.static_alpha_3 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_general_cfg.flesh_tone = atoi(paramnode.attribute("DecValue").value());
			}
			else
			{
				paramnode = strength_config_node.first_child();
				m_dropCfg[modeidx].contrast_lv = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dropCfg[modeidx].chroma_lv = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dropCfg[modeidx].static_alpha_0 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dropCfg[modeidx].static_alpha_1 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dropCfg[modeidx].static_alpha_2 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dropCfg[modeidx].static_alpha_3 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dropCfg[modeidx].flesh_tone = atoi(paramnode.attribute("DecValue").value());
			}
		}

		xml_node scene = strength_config_node.next_sibling();
		for (int sceneidx = 0; sceneidx < 36; sceneidx++)
		{
			//luma
			xml_node channel = scene.first_child();
			paramnode = channel.first_child();
			for(int slopeidx=0; slopeidx < 16; slopeidx++)
			{
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_slope[sceneidx][0][slopeidx] = atoi(paramnode.attribute("DecValue").value());
				if(slopeidx <= 14) paramnode = paramnode.next_sibling();
			}

			//chrome
			channel = channel.next_sibling();	
			paramnode = channel.first_child();
			for(int slopeidx=0; slopeidx < 16; slopeidx++)
			{
				g_pUserCurve->m_dcSWSceneDet.dcc_config[tabidx].dcc_slope[sceneidx][1][slopeidx] = atoi(paramnode.attribute("DecValue").value());
				if(slopeidx <= 14) paramnode = paramnode.next_sibling();
			}
							
			if(sceneidx <= 34) scene = scene.next_sibling();		
		}
	}
	return TRUE;
}

