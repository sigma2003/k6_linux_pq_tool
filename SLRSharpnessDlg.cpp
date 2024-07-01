/*
*SPDX-FileContributor:  CSLRSharpnessDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PreDCTI.h"
#include "PostDCTI.h"
#include "PreDLTI.h"
#include "PostDLTI.h"
#include "Post2DSharpness.h"
#include "PEAK_LTI.h"
#include "PEAK_LTI_CB.h"
#include "PEAK_LTI_CR.h"
#include "ProgressDlg.h"
#include "DSSharpnessDlg.h"
#include "SharpnessDlg.h"
#include "SLRSharpnessDlg.h"
#include "PeakingDlg.h"
#include "HSharpnessDlg.h"
#include "DPYTopSharpnessDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int nSharpness_Strength=1;//0:weak,1:middle,2strong
PREDCTI *gPreDCTI; //OK-0310
POSTDCTI *gPostDCTI;
PREDLTI *gPreDLTI;
POSTDLTI *gPostDLTI;
POST2DSHARPNESS *gPost2DSharp;
PEAK_LTI *gPeakLTI;
PEAK_LTI_CB *gPeakLTICb;
PEAK_LTI_CR *gPeakLTICr;

extern CProgressDlg *g_pProgressDlg;
extern CFrmConnect* g_CFrmConnect;
extern CDSSharpnessDlg *g_pDSSharpness;
extern CSharpnessDlg *g_pSharpness;
CSLRSharpnessDlg *g_pSLRSharpness;
extern CPeakingDlg *g_pPeaking;
extern CHSharpnessDlg *g_pHSharpness;
extern CDPYTopSharpnessDlg *gDpyTop;
/////////////////////////////////////////////////////////////////////////////
// SLRSHARPNESS dialog

CSLRSharpnessDlg::CSLRSharpnessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSLRSharpnessDlg::IDD, pParent)
{
	//{{AFX_DATA_INITSLRSHARPNESS)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pSLRSharpness = (CSLRSharpnessDlg *)this;

	InitialMapSrcIndex(m_bySLPSrcIndex);
	m_nSLPMapSrcSel = MAP_SRC_DTV_SD;
	m_nSLPMapIdxSel = m_bySLPSrcIndex[m_nSLPMapSrcSel];

    m_pDlgSLRSharpness[0] = new PREDCTI;
    m_pDlgSLRSharpness[1] = new POSTDCTI;
    m_pDlgSLRSharpness[2] = new PREDLTI;
    m_pDlgSLRSharpness[3] = new POSTDLTI;
    m_pDlgSLRSharpness[4] = new POST2DSHARPNESS;
    m_pDlgSLRSharpness[5] = new PEAK_LTI;
    m_pDlgSLRSharpness[6] = new PEAK_LTI_CB;
    m_pDlgSLRSharpness[7] = new PEAK_LTI_CR;
    m_nCurTab = 0;
	
    int i;
	for(i=0;i<MAP_SRCINDEX_MAX_NUM;i++)
	{
		gPreDCTI->m_PRE_DCTI_DATA[i][0].nGain_0=0;
		gPreDCTI->m_PRE_DCTI_DATA[i][0].nGain_1=0;
		gPreDCTI->m_PRE_DCTI_DATA[i][0].nGain_2=0;
		gPreDCTI->m_PRE_DCTI_DATA[i][0].nTh0=0;	
		gPreDCTI->m_PRE_DCTI_DATA[i][0].nTh1=0;	
		gPreDCTI->m_PRE_DCTI_DATA[i][2].nGain_0=255;
		gPreDCTI->m_PRE_DCTI_DATA[i][2].nGain_1=255;
		gPreDCTI->m_PRE_DCTI_DATA[i][2].nGain_2=255;
		
		gPostDCTI->m_gPostDCTI[i][0].nGain_0=0;
		gPostDCTI->m_gPostDCTI[i][0].nGain_1=0;
		gPostDCTI->m_gPostDCTI[i][0].nGain_2=0;
		gPostDCTI->m_gPostDCTI[i][0].nTh0=0;	
		gPostDCTI->m_gPostDCTI[i][0].nTh1=0;	
		gPostDCTI->m_gPostDCTI[i][2].nGain_0=255;
		gPostDCTI->m_gPostDCTI[i][2].nGain_1=255;
		gPostDCTI->m_gPostDCTI[i][2].nGain_2=255;

		gPreDLTI->m_PRE_DLTI_DATA[i][0].nGain_0=0;
		gPreDLTI->m_PRE_DLTI_DATA[i][0].nGain_1=0;
		gPreDLTI->m_PRE_DLTI_DATA[i][0].nGain_2=0;
		gPreDLTI->m_PRE_DLTI_DATA[i][0].nTh0=0;	
		gPreDLTI->m_PRE_DLTI_DATA[i][0].nTh1=0;	
		gPreDLTI->m_PRE_DLTI_DATA[i][2].nGain_0=255;
		gPreDLTI->m_PRE_DLTI_DATA[i][2].nGain_1=255;
		gPreDLTI->m_PRE_DLTI_DATA[i][2].nGain_2=255;

	}
}


void CSLRSharpnessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SLRSHARPNESS)
	DDX_Control(pDX, IDC_TAB_SLRSHARPNESS, m_SLRSharpness);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSLRSharpnessDlg, CDialog)
	//{{AFX_MSG_MAP(SLRSHARPNESS)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_SLRSHARPNESS, OnSelchangeTabSLRSharpness)
	ON_BN_CLICKED(IDC_BTN_SET_INDEX, OnSetIndex)
	ON_BN_CLICKED(IDC_BTN_SLRSHARPNESS_ImportValue, OnBTNSLRSHARPNESSImportValue)
	ON_BN_CLICKED(IDC_BTN_SLRSHARPNESS_ExportValue, OnBTNSLRSHARPNESSExportValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SLRSHARPNESS message handlers



/**
 * @brief 
 *
 *  add "new sharpness" entry for chip 8506
 *
 * @param 
 * @return 
*/
BOOL CSLRSharpnessDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_SLRSHARPNESS_SRC);
	memcpy(m_bySLPSrcIndex,gPreDCTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	InitialComboMapSrc(pComboSrc, gPreDCTI->m_bySrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nSLPMapSrcSel);
	pComboSrc->SetFont(g_pProgressDlg->GetFont());

	CComboBox* pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_EDIT_SLRSHARPNESS_SRC_INDEX);
	InitialComboMapSrc(pComboSrcIndex, m_bySLPSrcIndex, TRUE);
	pComboSrcIndex->SetCurSel(m_nSLPMapIdxSel);
	SetDlgItemInt(IDC_EDIT_SLRSHARPNESS_SRC_INDEX, m_bySLPSrcIndex[m_nSLPMapSrcSel]);

    CDialog::OnInitDialog();
	
   // char szDlgName[tabNum][32] = { "Pre-DCTI", "Post-DCTI", "Pre-DLTI", "Post-DLTI", "Post-2D sharpness", "Peak-Lti Y", "Peak-Lti Cb", "Peak-Lti Cr"};
	char szDlgName[TABNUM][32] = { "Pre-DCTI", "Post-DCTI", "Pre-DLTI", "Post-DLTI", "Post-2D sharpness", "Peak-Lti Y"};


    for (int i = 0; i < TABNUM; i++)
    {
        m_SLRSharpness.InsertItem(i, szDlgName[i]);
    }
    m_SLRSharpness.SetCurSel(m_nCurTab);
    CreateSubWindow(m_nCurTab);

    return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSLRSharpnessDlg::CreateSubWindow(int nTabIndex)
{
	//int nDlgID[8] = { IDD_DIALOG_PREDCTI, IDD_DIALOG_POSTDCTI, IDD_DIALOG_PREDLTI, IDD_DIALOG_POSTDLTI, IDD_DIALOG_POST2DSHARPNESS, IDD_DIALOG_SLR_SHARPNESS_SUB7, IDD_DIALOG_SLR_SHARPNESS_PEAK_LTI_CB, IDD_DIALOG_SLR_SHARPNESS_PEAK_LTI_CR};
	int nDlgID[TABNUM] = { IDD_DIALOG_PREDCTI, IDD_DIALOG_POSTDCTI, IDD_DIALOG_PREDLTI, IDD_DIALOG_POSTDLTI, IDD_DIALOG_POST2DSHARPNESS, IDD_DIALOG_SLR_SHARPNESS_SUB7};

	CRect rect;
	GetDlgItem(IDC_TAB_SLRSHARPNESS)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_SLRSharpness.AdjustRect(FALSE, &rect);
	
	m_pDlgSLRSharpness[nTabIndex]->Create(nDlgID[nTabIndex], this);
  	m_pDlgSLRSharpness[nTabIndex]->MoveWindow(&rect, FALSE);
 	m_pDlgSLRSharpness[nTabIndex]->EnableWindow(TRUE);
	m_pDlgSLRSharpness[nTabIndex]->ShowWindow(SW_SHOW);

}
void CSLRSharpnessDlg::OnSelchangeTabSLRSharpness(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (m_SLRSharpness.GetCurSel() == m_nCurTab)
		return;

	m_pDlgSLRSharpness[m_nCurTab]->ShowWindow(SW_HIDE);
	m_pDlgSLRSharpness[m_nCurTab]->DestroyWindow();
	m_nCurTab = m_SLRSharpness.GetCurSel();
	switch (m_nCurTab)
	{
	case 0:
		memcpy(m_bySLPSrcIndex,gPreDCTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 1:
		memcpy(m_bySLPSrcIndex,gPostDCTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 2:
		memcpy(m_bySLPSrcIndex,gPreDLTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 3:
		memcpy(m_bySLPSrcIndex,gPostDLTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 4:
		memcpy(m_bySLPSrcIndex,gPost2DSharp->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 5:
		memcpy(m_bySLPSrcIndex,gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 6:
		memcpy(m_bySLPSrcIndex,gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 7:
		memcpy(m_bySLPSrcIndex,gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array,MAP_SRC_NUM*sizeof(BYTE));
		break;
	default:
		break;
	}
	CreateSubWindow(m_nCurTab);	
	*pResult = 0;
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_SLRSHARPNESS_SRC);
	InitialComboMapSrc(pComboSrc, m_bySLPSrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nSLPMapSrcSel);
}

void CSLRSharpnessDlg::OnSetIndex()
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_SLRSHARPNESS_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_SLRSHARPNESS_SRC_INDEX);
	
	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~5 tables!! retry again.");
		return;
	}
	switch (m_nCurTab)
	{
	case 0:
		gPreDCTI->m_bySrcIndex[m_nSLPMapSrcSel] = nIndex;
		break;
	case 1:
		gPostDCTI->m_bySrcIndex[m_nSLPMapSrcSel] = nIndex;
		break;
	case 2:
		gPreDLTI->m_bySrcIndex[m_nSLPMapSrcSel] = nIndex;
		break;
	case 3:
		gPostDLTI->m_bySrcIndex[m_nSLPMapSrcSel] = nIndex;
		break;
	case 4:
		gPost2DSharp->m_bySrcIndex[m_nSLPMapSrcSel] = nIndex;
		break;
	case 5:
		gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[m_nSLPMapSrcSel] = nIndex;
		break;
	case 6:
		gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[m_nSLPMapSrcSel] = nIndex;
		break;
	case 7:
		gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[m_nSLPMapSrcSel] = nIndex;
		break;
	default:
		break;
	}
	m_bySLPSrcIndex[m_nSLPMapSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySLPSrcIndex, TRUE);
	pCombo->SetCurSel(m_nSLPMapSrcSel);
}

BOOL CSLRSharpnessDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_SLRSHARPNESS_SRC)
		{
			m_nSLPMapSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_SLRSHARPNESS_SRC_INDEX, m_bySLPSrcIndex[m_nSLPMapSrcSel]);
			m_nSLPMapIdxSel = m_bySLPSrcIndex[m_nSLPMapSrcSel];
		}
		break;
	default:
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

CString CSLRSharpnessDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CSLRSharpnessDlg::OnBTNSLRSHARPNESSImportValue() 
{   
	char xmlPath[MAX_PATH] = "";
	if (g_CFrmConnect->m_bTvConnect) {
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
			strcpy(xmlPath, GetXmlPath());
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				//获取当前PC的配置
				char g_szXmldic[MAX_PATH];
				GetExeFilePath(g_szXmldic, "", MAX_PATH);
				_tcscat(g_szXmldic, _T("\\template"));
				CString g_strXmldic(g_szXmldic);
				system("adb pull /mnt/vendor/enhance " + g_strXmldic);

				//检测文件是否存在
				strcpy(xmlPath, g_szXmldic);
				_tcscat(xmlPath, _T("\\enhance\\Sharpness.xml"));
				if (FILE* file = fopen(xmlPath, "r")) {
					fclose(file);
				}
				else {
					AfxMessageBox("Get TV Sharpness XML Failed!");
					return;
				}
			}
			break;
		}
	}
	else {
		strcpy(xmlPath, GetXmlPath());
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //加载xml文件
        AfxMessageBox(_T("Import Sharpness Parameter Fail!"));
		return;
    }
	
	//root
	xml_node root = doc.child("root");

	//enhance
	xml_node enhance = root.first_child();
	sharpnessVersion.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	sharpnessVersion.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node mode_node = root.child("mode");
	xml_node source_node;
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		source_node = mode_node.find_child_by_attribute("source","Name",g_szMapSrc[srcidx]);

		xml_node paramnode = source_node.first_child();//ds_sharpness
		g_pDSSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();//dpy_sharpness
		g_pSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();//hor_sharpness
		g_pHSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDLTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPost2DSharp->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pPeaking->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_CB_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_CR_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());
	}
	
	xml_node tab_node = mode_node.next_sibling();
	for(int tabidx = 0; tabidx<MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		//for memc
		xml_node memc_node;
		for (int i = 0; i < 2; i++) {
			if (i == 0) {
				memc_node = tab_node.find_child_by_attribute("type", "Name", "Non_Memc");
				g_pHSharpness->ImportXml(memc_node, tabidx);			 //hor_sharpness
				g_pPeaking->ImportXml(memc_node, tabidx);              //peaking_filter
				gDpyTop->ImportXml(memc_node, tabidx);			//dpy_top
			}
			else {
				memc_node = tab_node.find_child_by_attribute("type", "Name", "Memc");
			}
			//暂时只有ds读取memc
			g_pDSSharpness->ImportXml(memc_node, tabidx, i);          //ds_sharpness
			g_pSharpness->ImportXml(memc_node, tabidx, i);           //dpy_sharpness
			g_pSLRSharpness->ImportXml(memc_node, tabidx, i);		 //slr_sharpness
		}
		tab_node = tab_node.next_sibling();
	}

 	if(m_nCurTab == 0) 
	{
		gPreDCTI->UpdateDataToUI(); //K8
		memcpy(m_bySLPSrcIndex,gPreDCTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
 	else if(m_nCurTab == 1) 
	{
		gPostDCTI->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPostDCTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
 	else if(m_nCurTab == 2)
	{
		gPreDLTI->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPreDLTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
 	else if(m_nCurTab == 3)
	{	
		gPostDLTI->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPostDLTI->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
 	else if(m_nCurTab == 4)
	{
		gPost2DSharp->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPost2DSharp->m_bySrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
 	else if(m_nCurTab == 5)
	{
		gPeakLTI->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array,MAP_SRC_NUM*sizeof(BYTE));
	}
 	else if(m_nCurTab == 6)
	{
		gPeakLTICb->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array,MAP_SRC_NUM*sizeof(BYTE));
	}
    else if(m_nCurTab == 7)
	{
		gPeakLTICr->UpdateDataToUI();
		memcpy(m_bySLPSrcIndex,gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array,MAP_SRC_NUM*sizeof(BYTE));
	}
	CComboBox* pComboSrc = (CComboBox*)GetDlgItem(IDC_COMBO_SLRSHARPNESS_SRC);
	InitialComboMapSrc(pComboSrc, m_bySLPSrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nSLPMapIdxSel);	

	CComboBox* pComboSrcIndex = (CComboBox*)GetDlgItem(IDC_EDIT_SLRSHARPNESS_SRC_INDEX);
	InitialComboMapSrc(pComboSrcIndex, m_bySLPSrcIndex, TRUE);
	pComboSrcIndex->SetCurSel(m_nSLPMapIdxSel);
	SetDlgItemInt(IDC_EDIT_SLRSHARPNESS_SRC_INDEX, m_bySLPSrcIndex[m_nSLPMapSrcSel]);

	AfxMessageBox(_T("Import Sharpness Parameter Successed!"));
}

void CSLRSharpnessDlg::OnBTNSLRSHARPNESSExportValue() 
{

	CFileDialog dlg(FALSE, _T("xml"), _T("Sharpness.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
        	AfxMessageBox(_T("Export Sharpness Parameter Fail!"));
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
	enhance0.append_attribute("major_version") = sharpnessVersion.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";
	xml_node source_node,param_node;

	for(int srcidx = 0; srcidx< MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.append_child("source");
		source_node.append_attribute("Name") = g_szMapSrc[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "ds_sharpness";
		param_node.append_attribute("DecValue") = g_pDSSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness";
		param_node.append_attribute("DecValue") = g_pSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "hor_sharpness";
		param_node.append_attribute("DecValue") = g_pHSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "pre_dcti";
		param_node.append_attribute("DecValue") = gPreDCTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "pre_dlti";
		param_node.append_attribute("DecValue") = gPreDLTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "post_dcti";
		param_node.append_attribute("DecValue") = gPostDCTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "post_dlti";
		param_node.append_attribute("DecValue") = gPostDLTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "sharpness_2d";
		param_node.append_attribute("DecValue") = gPost2DSharp->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti";
		param_node.append_attribute("DecValue") = gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti_cb";
		param_node.append_attribute("DecValue") = gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti_cr";
		param_node.append_attribute("DecValue") = gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_filter";
		param_node.append_attribute("DecValue") = g_pPeaking->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top_cb";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_CB_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top_cr";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_CR_Src_to_Table_Map_array[srcidx];
	}
	xml_node tab_node;
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();
		//for memc
		xml_node memc_node;
		for (int i = 0; i < 2; i++) {
			if (i == 0) {
				memc_node = tab_node.append_child("type");//no_memec
				memc_node.append_attribute("Name") = "Non_Memc";
			}
			else {
				memc_node = tab_node.append_child("type");//memec
				memc_node.append_attribute("Name") = "Memc";
			}
			g_pDSSharpness->ExportXml(memc_node, tabidx, i);          //ds_sharpness
			g_pSharpness->ExportXml(memc_node, tabidx, i);            //dpy_sharpness
			g_pHSharpness->ExportXml(memc_node, tabidx);           //Hor_sharpness
			g_pSLRSharpness->ExportXml(memc_node, tabidx, i);         //slR_sharpness
			g_pPeaking->ExportXml(memc_node, tabidx);              //dpy_peaking
			gDpyTop->ExportXml(memc_node, tabidx);              //dpy_top
		}
	}

	//Save Xml file
	AfxMessageBox(_T("Export Sharpness Parameter Successed!"));
    doc.save_file(dlg.GetPathName());
}

void CSLRSharpnessDlg::ExportXml(xml_node tab_node, int tabidx, bool bmemc)
{ 
	gPreDCTI->ExportXml(tab_node, tabidx);
	gPreDLTI->ExportXml(tab_node, tabidx);
	gPostDCTI->ExportXml(tab_node, tabidx);
	gPostDLTI->ExportXml(tab_node, tabidx);
 	gPost2DSharp->ExportXml(tab_node, tabidx, bmemc);
   	gPeakLTI->ExportXml(tab_node, tabidx);
   	gPeakLTICb->ExportXml(tab_node, tabidx);
  	gPeakLTICr->ExportXml(tab_node, tabidx);
}

void CSLRSharpnessDlg::ImportXml(xml_node tab_node, int tabidx, bool bmemc)
{

	gPreDCTI->ImportXml(tab_node, tabidx);
 	gPreDLTI->ImportXml(tab_node, tabidx);
 	gPostDCTI->ImportXml(tab_node, tabidx);
 	gPostDLTI->ImportXml(tab_node, tabidx);
	gPost2DSharp->ImportXml(tab_node, tabidx, bmemc);
    gPeakLTI->ImportXml(tab_node, tabidx);
    gPeakLTICb->ImportXml(tab_node, tabidx);
   	gPeakLTICr->ImportXml(tab_node, tabidx);
}


