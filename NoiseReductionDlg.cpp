/*
*SPDX-FileContributor:  NR implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseReductionDlg.h"
#include "ProgressDlg.h"
#include "SigamaNR.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern SigamaNR *g_pSigamaNR;
CNoiseReductionDlg *g_pNoiseReduction;
CNoiseReductionNewSub2Dlg *g_pNRSub2;
CNoiseReductionNewSub3Dlg *g_pNRSub3;
CNoiseReductionNewSub2Dlg* g_pNRSub5;
NoiseMeterDlg* g_pNoiseMeter;
CMnrDlg* g_pMnrdlg;
BOOL bSupportSNR;
extern CProgressDlg* g_pProgressDlg;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionDlg dialog


CNoiseReductionDlg::CNoiseReductionDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNoiseReductionDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNoiseReductionDlg)
	//}}AFX_DATA_INIT
	g_pNoiseReduction = (CNoiseReductionDlg *)this;
	bSupportSNR = FALSE;

	m_bNRSync = FALSE;
	InitialMapSrcIndex(m_byNRSrcIndex);
	m_nNRMapSrcSel = MAP_SRC_DTV_SD;
	m_nNRMapIdxSel = m_byNRSrcIndex[m_nNRMapSrcSel];
	m_nNRMapIdxSel = 0;
	InitialValue();
}


void CNoiseReductionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNoiseReductionDlg)
	DDX_Control(pDX, IDC_TAB_NR_NEW, m_ctrlTabNRNew);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CNoiseReductionDlg, CDialog)
	//{{AFX_MSG_MAP(CNoiseReductionDlg)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BUTTON_NR_READXML, OnReadXml)
	ON_BN_CLICKED(IDC_BUTTON_NR_WRITEXML, OnWriteXml)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_APPLY_CURRENT, OnApplyCurrent)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_NR_NEW, OnSelchangeTabNrNew)
	ON_BN_CLICKED(IDC_BTB_SET_INDEX, OnSetIndex)
	ON_BN_CLICKED(IDC_RESUME_NRADJUST, OnResumeNradjust)
	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, OnBTNNRImportValue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, OnBTNNRExportValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionDlg message handlers

void CNoiseReductionDlg::ChangeTabSel(int nIndex)
{
	BOOL bSub1 = FALSE, bSub2[TNR_TAB_NUM] = {FALSE}, bSub3[SNR_TAB_NUM] = {FALSE}, bSub4 = FALSE,bSub_Mnr = FALSE;
	int i;

	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_ctrlTabNRNew.GetCurSel();
	else
		m_ctrlTabNRNew.SetCurSel(nIndex);

	m_nNRTabSel = nIndex;
	g_pNRSub2 = NULL;
	g_pNRSub3 = NULL;
	switch(nIndex)
	{
	case NR_TAB_SEL_NR:
		bSub1 = TRUE;
		break;
	case NR_TAB_SEL_TNR:
	case NR_TAB_SEL_TNR_SNR:
	case NR_TAB_SEL_TNRC:
	case NR_TAB_SEL_TNRZ:
	case NR_TAB_SEL_TNRZC:
		bSub2[nIndex-NR_TAB_SEL_TNR] = TRUE;
		g_pNRSub2 = &m_dlgNRSub2[nIndex-NR_TAB_SEL_TNR];
		break;
	case NR_TAB_SEL_SNR1:
	case NR_TAB_SEL_SNR2:
		if (bSupportSNR)
		{
			bSub3[nIndex-NR_TAB_SEL_SNR1] = TRUE;
			g_pNRSub3 = &m_dlgNRSub3[nIndex-NR_TAB_SEL_SNR1];
		}
		break;
	case NR_TAB_SEL_NM:
		bSub4 = TRUE;
		break;
	case NR_TAB_SEL_MNR:
        bSub_Mnr = TRUE;
		break;
	default:
		break;
	}
	SetDlgItem();
	m_dlgNRSub1.EnableWindow(bSub1);
	m_dlgNRSub1.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);
	for (i=0; i<TNR_TAB_NUM; i++)
	{
		m_dlgNRSub2[i].EnableWindow(bSub2[i]);
		m_dlgNRSub2[i].ShowWindow(bSub2[i] ? SW_SHOW : SW_HIDE);
	}
	for (i=0; i<SNR_TAB_NUM && bSupportSNR; i++)
	{
		m_dlgNRSub3[i].EnableWindow(bSub3[i]);
		m_dlgNRSub3[i].ShowWindow(bSub3[i] ? SW_SHOW : SW_HIDE);
	}
	m_dlgNoiseMeter.EnableWindow(bSub4);
	m_dlgNoiseMeter.ShowWindow(bSub4 ? SW_SHOW : SW_HIDE);

	m_dlgMnr.EnableWindow(bSub_Mnr);
	m_dlgMnr.ShowWindow(bSub_Mnr ? SW_SHOW : SW_HIDE);
}

void CNoiseReductionDlg::CreateSubDlg()
{
	TCHAR szSubName[NR_TAB_SEL_NUM][10] = {"NR", "TNR", "TNR-SNR", "TNRC", "TNRZ", "TNRZC", "SNR1", "SNR2","NM","MNR"};
	CRect rect;
	int i = 0, num = bSupportSNR ? NR_TAB_SEL_NUM : NR_TAB_SEL_NUM-2;

	if(g_tooltype==TYPE_BASIC)
		num=1;
	else if(bSupportSNR)
		num=NR_TAB_SEL_NUM;
	else
		num=NR_TAB_SEL_NUM-2;

	for (i=0; i<num; i++)
	{
		m_ctrlTabNRNew.InsertItem(i, szSubName[i]);
	}
	m_ctrlTabNRNew.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabNRNew.AdjustRect(FALSE, &rect);

	m_dlgNRSub1.Create(IDD_DIALOG_NR_NEW_SUB1, this);
	m_dlgNRSub1.MoveWindow(&rect, FALSE);

	for (i=0; i<TNR_TAB_NUM; i++)
	{
		m_dlgNRSub2[i].Create(IDD_DIALOG_NR_NEW_SUB2, this);
		m_dlgNRSub2[i].MoveWindow(&rect, FALSE);
	}
	for (i=0; i<SNR_TAB_NUM && bSupportSNR; i++)
	{
		m_dlgNRSub3[i].Create(IDD_DIALOG_NR_NEW_SUB3, this);
		m_dlgNRSub3[i].MoveWindow(&rect, FALSE);
	}

	m_dlgNoiseMeter.Create(IDD_DIALOG_NR_NEW_SUB4,this);
	m_dlgNoiseMeter.MoveWindow(&rect, FALSE);

	m_dlgMnr.Create(IDD_DIALOG_MNR, this);
	m_dlgMnr.MoveWindow(&rect, FALSE);
	SetDlgItem();
}

void CNoiseReductionDlg::GetValue()
{
	int NRTabSelTemp = m_nNRTabSel;
	int i;

	m_dlgNRSub1.GetValue();

	for (i=0; i<TNR_TAB_NUM; i++)
	{
		m_nNRTabSel = i+NR_TAB_SEL_TNR;
		m_dlgNRSub2[i].GetValue();
	}
	for (i=0; i<SNR_TAB_NUM && bSupportSNR; i++)
	{
		m_nNRTabSel = i+NR_TAB_SEL_SNR1;
		m_dlgNRSub3[i].GetValue();
	}
	m_nNRTabSel = NRTabSelTemp;
	m_dlgNoiseMeter.GetValue();
	m_dlgMnr.GetValue();
}

void CNoiseReductionDlg::InitialValue()
{
	int NRTabSelTemp = m_nNRTabSel;
	int i;

	for (i=0; i<TNR_TAB_NUM; i++)
	{
		m_nNRTabSel = i+NR_TAB_SEL_TNR;
		m_dlgNRSub2[i].InitialValue();
	}
	for (i=0; i<SNR_TAB_NUM; i++)
	{
		m_nNRTabSel = i+NR_TAB_SEL_SNR1;
		m_dlgNRSub3[i].InitialValue();
	}
	m_nNRTabSel = NRTabSelTemp;
}

void CNoiseReductionDlg::SetValue()
{
	int NRTabSelTemp = m_nNRTabSel;
	int i;

	m_dlgNRSub1.SetValue(ID_ALL, 0);

	for (i=0; i<TNR_TAB_NUM; i++)
	{
		m_nNRTabSel = i+NR_TAB_SEL_TNR;
		m_dlgNRSub2[i].SetValue(ID_ALL, 0);
	}
	for (i=0; i<SNR_TAB_NUM && bSupportSNR; i++)
	{
		m_nNRTabSel = i+NR_TAB_SEL_SNR1;
		m_dlgNRSub3[i].SetValue(ID_ALL, 0);
	}
	m_nNRTabSel = NRTabSelTemp;
	m_dlgNoiseMeter.SetValue();
	m_dlgMnr.SetValue();
}

void CNoiseReductionDlg::SetDlgItem()
{
	if (m_nNRTabSel == 0)
	{
		m_dlgNRSub1.OnInitNRModeCombox();
		m_dlgNRSub1.m_pDlgNR[m_dlgNRSub1.m_nNRTabSel].SetDlgItem();
		m_dlgNRSub1.m_pDlgNRMpeg[m_dlgNRSub1.m_nMpegNRTabSel].SetDlgItem();
	}
	else if (g_pNRSub2)
	{
		for (int i = NR_TAB_WEAK; i < NR_TAB_NUM; i++) {
			TNR_SET* pTNRSet = &g_pNRSub2->m_pDlgTNR[i].m_TNRSet[g_pNRSub2->m_pDlgTNR[i].GetActiveMapIdx()];
			g_pNRSub2->CalcValue(pTNRSet);
		}
		g_pNRSub2->SetDlgItem();
		g_pNRSub2->m_pDlgTNR[g_pNRSub2->m_nTNRTabSel].SetDlgItem(ID_ALL);
		Invalidate();
	}
	else if (g_pNRSub3)
	{
		for(int i=NR_TAB_WEAK; i<NR_TAB_NUM; i++)
		{
			SNR_SET *pSNRSetLuma = &g_pNRSub3->m_pDlgSNR[i].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
			SNR_SET *pSNRSetChroma = &g_pNRSub3->m_pDlgSNR[i].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
			g_pNRSub3->CalcValue(pSNRSetLuma);
			g_pNRSub3->CalcValue(pSNRSetChroma);
		}
		g_pNRSub3->SetDlgItem();
		g_pNRSub3->m_pDlgSNR[g_pNRSub3->m_nSNRTabSel].SetDlgItem(ID_ALL);
		Invalidate();
	}
	m_dlgNoiseMeter.m_ctrlCombox.SetCurSel(0);
	m_dlgNoiseMeter.SetXmlData();
	m_dlgMnr.UpdateUI();
}

BOOL CNoiseReductionDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC_INDEX);

	CDialog::OnInitDialog();

	bSupportSNR = TRUE;
	m_nNRTabSel = 0;
	
	InitialComboMapSrcIndex(pComboSrcIndex, m_byNRSrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nNRMapIdxSel);
	InitialComboMapSrc(pComboSrc, m_byNRSrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nNRMapSrcSel);
	SetDlgItemInt(IDC_EDIT_NR_SRC_INDEX, m_byNRSrcIndex[m_nNRMapSrcSel]);

	pComboSrc->SetFont(g_pProgressDlg->GetFont());
	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bNRSync);

	CreateSubDlg();
	ChangeTabSel(m_nNRTabSel);
	SetDlgItem();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CNoiseReductionDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC_INDEX);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_NR_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nNRMapIdxSel == nSel) break;
			m_nNRMapIdxSel = nSel;
			SetDlgItem();
			m_dlgMnr.OnCbnSelchangeComboNrSrcIndex();
		    if (g_CFrmConnect->m_bTvConnect && m_bNRSync) SetValue();
		}
		else if (nCtrlID == IDC_COMBO_NR_SRC)
		{
			m_nNRMapSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_NR_SRC_INDEX, m_byNRSrcIndex[m_nNRMapSrcSel]);
			m_nNRMapIdxSel = m_byNRSrcIndex[m_nNRMapSrcSel];
		}
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_CHECK_SYNC)
		{
			m_bNRSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck() ? TRUE : FALSE;
			if (g_CFrmConnect->m_bTvConnect && m_bNRSync) SetValue();
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_NR_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_byNRSrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nNRMapIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_NR_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_byNRSrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNoiseReductionDlg::PreTranslateMessage(MSG* pMsg) 
{
	return CDialog::PreTranslateMessage(pMsg);
}

void CNoiseReductionDlg::OnSetValue() 
{
	/*
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}*/

	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	for (i=0; i<NR_TAB_NUM; i++)
	{
		SubMenu.AppendMenu(MF_STRING, 100+i, g_szStrength[i]);
	}
	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100)
	{
		m_dlgNRSub1.TabNrCtrl(nSelection-100, FALSE);
		m_dlgNRSub1.TabNrMpegCtrl(nSelection-100, FALSE);

		for (i=0; i<TNR_TAB_NUM; i++)
		{
			m_dlgNRSub2[i].TabTnrCtrl(nSelection-100, FALSE);
		}
		for (i=0; i<SNR_TAB_NUM && bSupportSNR; i++)
		{
			m_dlgNRSub3[i].TabSnrCtrl(nSelection-100, FALSE);
		}
		m_dlgNoiseMeter.setLevel(nSelection - 100);
		SetValue();
	}
}

void CNoiseReductionDlg::OnGetValue() 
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

void CNoiseReductionDlg::ApplyToIndex(int srcIdx, int typeIdx)
{
	int i;

	m_dlgNRSub1.SetApplyTo(srcIdx, typeIdx);

	for (i=0; i<TNR_TAB_NUM; i++)
	{
		m_dlgNRSub2[i].SetApplyTo(srcIdx, typeIdx);
	}
	for (i=0; i<SNR_TAB_NUM && bSupportSNR; i++)
	{
		m_dlgNRSub3[i].SetApplyTo(srcIdx, typeIdx);
	}
	SetDlgItem();
}

void CNoiseReductionDlg::OnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	ApplyToIndex(ID_ALL, ID_ALL);
}

void CNoiseReductionDlg::OnApplyTo() 
{
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	InitialCMenuMapSrc(&SubMenu, m_byNRSrcIndex, 100);

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100 && nSelection <= (100+MAP_SRCINDEX_MAX_NUM))
	{
		int nIndex = nSelection-100;
		if (nIndex == MAP_SRCINDEX_MAX_NUM)
		{
			ApplyToIndex(ID_ALL, ID_ALL);
		}
		else
		{
			ApplyToIndex(nIndex, ID_ALL);
		}
	}
}

void CNoiseReductionDlg::OnApplyCurrent() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	for (i=0; i<NR_TAB_NUM-1; i++)
	{
		SubMenu.AppendMenu(MF_STRING, 100+i, g_szStrength[i]);
	}
	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100)
	{
		ApplyToIndex(m_nNRMapIdxSel, nSelection-100);
	}
}

void CNoiseReductionDlg::OnSelchangeTabNrNew(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC);
	ChangeTabSel(m_ctrlTabNRNew.GetCurSel());
	switch (m_nNRTabSel)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
		memcpy(m_byNRSrcIndex,m_dlgNRSub1.m_byNRSrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 6:
		memcpy(m_byNRSrcIndex,m_dlgNRSub3[0].m_byNRSrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;
	case 7:
		memcpy(m_byNRSrcIndex,m_dlgNRSub3[1].m_byNRSrcIndex,MAP_SRC_NUM*sizeof(BYTE));
		break;

	default:
		break;
	}
	InitialComboMapSrc(pComboSrc, m_byNRSrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nNRMapSrcSel);
	SetDlgItem();
	*pResult = 0;
}

void CNoiseReductionDlg::OnSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC);
	//CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC_INDEX);
	int nIndex = GetDlgItemInt(IDC_EDIT_NR_SRC_INDEX);
	int tnrIdx;
	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	switch(m_nNRTabSel)
	{
		case 0://NR
		case 1:
		case 2:
		case 3:
		case 4:
		case 5://TNRZC
		case 6://SNR1
		case 7://SNR2
			m_dlgNRSub1.m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
			for(tnrIdx = 0; tnrIdx <TNR_TAB_NUM; tnrIdx++)
			{
				m_dlgNRSub2[tnrIdx].m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
			}
			m_dlgNRSub3[0].m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
			m_dlgNRSub3[1].m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
			break;
		case 8:
			m_dlgNoiseMeter.m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
			break;
		case 9:
			m_dlgMnr.m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
			break;
	}
	m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_byNRSrcIndex, TRUE);
	pCombo->SetCurSel(m_nNRMapSrcSel);

}


void CNoiseReductionDlg::OnResumeNradjust() 
{
	unsigned char ucStopNRAdjust;
	ucStopNRAdjust = FALSE;
	
	//add code of WriteNRAdjustCtlCmd(&ucStopNRAdjust);	
}

void CNoiseReductionDlg::ResetComboMapSrc()
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_NR_SRC);
	InitialComboMapSrc(pCombo, m_byNRSrcIndex, TRUE);
	pCombo->SetCurSel(m_nNRMapSrcSel);
	SetDlgItemInt(IDC_EDIT_NR_SRC_INDEX, m_byNRSrcIndex[m_nNRMapSrcSel]);
}

void CNoiseReductionDlg::OnBTNNRImportValue() 
{   
	BOOL bRet = FALSE;
	if (g_CFrmConnect->m_bTvConnect) {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);
		bRet = ImportXml(nSelection);
	}
	else
	{
		bRet = ImportXml();
	}

    if (bRet)
	{
		SetDlgItem();
		ResetComboMapSrc();
	    AfxMessageBox(_T("Import NR Parameter Successed!"));
	}
    else
	{
	    AfxMessageBox(_T("Import NR Parameter Failed!"));  
	}
}

void CNoiseReductionDlg::OnBTNNRExportValue() 
{
	m_dlgMnr.GetUIData();
	BOOL bRet = ExportXml();
   
	if (bRet)
	{
	   AfxMessageBox(_T("Export NR Parameter Successed!"));
	}
	else
	{
	   AfxMessageBox(_T("Export NR Parameter Failed!"));  
    }
}

BOOL CNoiseReductionDlg::ExportXml()
{

	CFileDialog dlg(FALSE, _T("xml"), _T("NR.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("NR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

	if (IDOK != dlg.DoModal())
	{
		return FALSE;
	}
	m_dlgNoiseMeter.GetUIData();
	m_dlgMnr.GetUIData();
	//xml	
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");


	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_nrdata.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";
	xml_node source_node, param_node;

	for (int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.append_child("source");
		source_node.append_attribute("Name") = g_szMapSrc[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "nr";
		param_node.append_attribute("DecValue") = m_dlgNRSub1.m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnr";
		param_node.append_attribute("DecValue") = m_dlgNRSub2[0].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnr_snr";
		param_node.append_attribute("DecValue") = m_dlgNRSub2[1].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnrc";
		param_node.append_attribute("DecValue") = m_dlgNRSub2[2].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnrz";
		param_node.append_attribute("DecValue") = m_dlgNRSub2[3].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnrzc";
		param_node.append_attribute("DecValue") = m_dlgNRSub2[4].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "snr1";
		param_node.append_attribute("DecValue") = m_dlgNRSub3[0].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "snr2";
		param_node.append_attribute("DecValue") = m_dlgNRSub3[1].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "sigma_nr";
		param_node.append_attribute("DecValue") = g_pSigamaNR->m_byNRSrcIndex[srcidx];


		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "mnr";
		param_node.append_attribute("DecValue") = m_dlgMnr.m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "nm";
		param_node.append_attribute("DecValue") = m_dlgNoiseMeter.m_byNRSrcIndex[srcidx];
	}

	xml_node tab_node;
	for (int tabidx = 0; tabidx < MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();

		//nr
		xml_node nr = tab_node.append_child("mode");
		nr.append_attribute("Name") = "nr";

		for (int modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node config = nr.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node luma_tnr_strength = config.append_child("param");
			luma_tnr_strength.append_attribute("Name") = "luma_tnr_strength";
			luma_tnr_strength.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S;

			xml_node chroma_tnr_strength = config.append_child("param");
			chroma_tnr_strength.append_attribute("Name") = "chroma_tnr_strength";
			chroma_tnr_strength.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S;

			xml_node luma_snr_strength = config.append_child("param");
			luma_snr_strength.append_attribute("Name") = "luma_snr_strength";
			luma_snr_strength.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H;

			xml_node chroma_snr_strength = config.append_child("param");
			chroma_snr_strength.append_attribute("Name") = "chroma_snr_strength";
			chroma_snr_strength.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S;

			xml_node block_nr_coring = config.append_child("param");
			block_nr_coring.append_attribute("Name") = "block_nr_coring";
			block_nr_coring.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C;

			xml_node block_nr_strength = config.append_child("param");
			block_nr_strength.append_attribute("Name") = "block_nr_strength";
			block_nr_strength.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S;

			xml_node mosquito_nr_coring = config.append_child("param");
			mosquito_nr_coring.append_attribute("Name") = "mosquito_nr_coring";
			mosquito_nr_coring.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C;

			xml_node mosquito_nr_strength = config.append_child("param");
			mosquito_nr_strength.append_attribute("Name") = "mosquito_nr_strength";
			mosquito_nr_strength.append_attribute("DecValue") = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S;

		}

		//tnr tnr_snr tnrc tnrz tnrzc
		for (int tnridx = 0; tnridx < 5; tnridx++)
		{
			xml_node tnritem = tab_node.append_child("mode");
			tnritem.append_attribute("Name") = tnrlist[tnridx].c_str();

			xml_node config = tnritem.append_child("config");
			config.append_attribute("mode") = "all";

			xml_node tnr_map_en = config.append_child("param");
			tnr_map_en.append_attribute("Name") = tnrlistEn[tnridx].c_str();
			tnr_map_en.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx];

			for (INT modeidx = 0; modeidx < 3; modeidx++)
			{
				xml_node config = tnritem.append_child("config");
				config.append_attribute("mode") = strengthlist[modeidx].c_str();

				xml_node th_0 = config.append_child("param");
				th_0.append_attribute("Name") = "th_0";
				th_0.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0];

				xml_node th_1 = config.append_child("param");
				th_1.append_attribute("Name") = "th_1";
				th_1.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1];

				xml_node th_2 = config.append_child("param");
				th_2.append_attribute("Name") = "th_2";
				th_2.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2];

				xml_node th_3 = config.append_child("param");
				th_3.append_attribute("Name") = "th_3";
				th_3.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3];

				xml_node th_4 = config.append_child("param");
				th_4.append_attribute("Name") = "th_4";
				th_4.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4];

				xml_node slp_0 = config.append_child("param");
				slp_0.append_attribute("Name") = "slp_0";
				slp_0.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0];

				xml_node slp_1 = config.append_child("param");
				slp_1.append_attribute("Name") = "slp_1";
				slp_1.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1];

				xml_node slp_2 = config.append_child("param");
				slp_2.append_attribute("Name") = "slp_2";
				slp_2.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2];

				xml_node slp_3 = config.append_child("param");
				slp_3.append_attribute("Name") = "slp_3";
				slp_3.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3];

				xml_node slp_4 = config.append_child("param");
				slp_4.append_attribute("Name") = "slp_4";
				slp_4.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4];

				xml_node slp_5 = config.append_child("param");
				slp_5.append_attribute("Name") = "slp_5";
				slp_5.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5];

				xml_node fac_0 = config.append_child("param");
				fac_0.append_attribute("Name") = "fac_0";
				fac_0.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0];

				xml_node fac_1 = config.append_child("param");
				fac_1.append_attribute("Name") = "fac_1";
				fac_1.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1];

				xml_node fac_2 = config.append_child("param");
				fac_2.append_attribute("Name") = "fac_2";
				fac_2.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2];

				xml_node fac_3 = config.append_child("param");
				fac_3.append_attribute("Name") = "fac_3";
				fac_3.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3];

				xml_node fac_4 = config.append_child("param");
				fac_4.append_attribute("Name") = "fac_4";
				fac_4.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4];

				xml_node fac_5 = config.append_child("param");
				fac_5.append_attribute("Name") = "fac_5";
				fac_5.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5];

				xml_node alpha_init = config.append_child("param");
				alpha_init.append_attribute("Name") = "alpha_init";
				alpha_init.append_attribute("DecValue") = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].alpha_init;
			}
		}

		//snr1 snr2
		for (int snridx = 0; snridx < 2; snridx++)
		{

			xml_node snritem = tab_node.append_child("mode");
			snritem.append_attribute("Name") = snrlist[snridx].c_str();

			xml_node config = snritem.append_child("config");
			config.append_attribute("mode") = "all";

			xml_node snr_bypass = config.append_child("param");
			snr_bypass.append_attribute("Name") = "snr_bypass";

			if (snridx == 0) snr_bypass.append_attribute("DecValue") = m_dlgNRSub3[0].m_bSNR1ByPass[tabidx];
			if (snridx == 1) snr_bypass.append_attribute("DecValue") = m_dlgNRSub3[1].m_bSNR2ByPass[tabidx];

			for (INT modeidx = 0; modeidx < 3; modeidx++)
			{
				xml_node config = snritem.append_child("config");
				config.append_attribute("mode") = strengthlist[modeidx].c_str();

				for (int typeidx = 0; typeidx < 2; typeidx++)
				{
					xml_node channel = config.append_child("channel");
					channel.append_attribute("type") = (typeidx == 0) ? "luma" : "chroma";

					xml_node snr_sel = channel.append_child("param");
					snr_sel.append_attribute("Name") = "snr_sel";
					snr_sel.append_attribute("DecValue") = (typeidx == 0) ? m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel : m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel;

					xml_node chk_middle_pxl = channel.append_child("param");
					chk_middle_pxl.append_attribute("Name") = "chk_middle_pxl";
					chk_middle_pxl.append_attribute("DecValue") = (typeidx == 0) ? m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl : m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl;

					xml_node th_1 = channel.append_child("param");
					th_1.append_attribute("Name") = "th_1";
					th_1.append_attribute("DecValue") = (typeidx == 0) ? m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0] : m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0];

					xml_node gain_1 = channel.append_child("param");
					gain_1.append_attribute("Name") = "gain_1";
					gain_1.append_attribute("DecValue") = (typeidx == 0) ? m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0] : m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0];

					xml_node gain_2 = channel.append_child("param");
					gain_2.append_attribute("Name") = "gain_2";
					gain_2.append_attribute("DecValue") = (typeidx == 0) ? m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1] : m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1];

					xml_node slope = channel.append_child("param");
					slope.append_attribute("Name") = "slope";
					slope.append_attribute("DecValue") = (typeidx == 0) ? m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope : m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope;
				}
			}
		}

		//sigmanr
		xml_node sigmanr = tab_node.append_child("mode");
		sigmanr.append_attribute("Name") = "sigma_nr";

		xml_node config = sigmanr.append_child("config");
		config.append_attribute("mode") = "all";

		xml_node operate = config.append_child("param");
		operate.append_attribute("Name") = "operate";
		operate.append_attribute("DecValue") = g_pSigamaNR->m_nOperate[tabidx];

		xml_node mode = config.append_child("param");
		mode.append_attribute("Name") = "mode";
		mode.append_attribute("DecValue") = g_pSigamaNR->m_nSigamaNRMode[tabidx];

		xml_node MiscCtl = config.append_child("param");
		MiscCtl.append_attribute("Name") = "misc_ctrl";
		MiscCtl.append_attribute("DecValue") = g_pSigamaNR->m_nSigamaNRMiscCtl[tabidx];

		//Region
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node config = sigmanr.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node temporal = config.append_child("param");
			temporal.append_attribute("Name") = "temporal";
			temporal.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bTemporal;

			xml_node var_scale = config.append_child("param");
			var_scale.append_attribute("Name") = "var_scale";
			var_scale.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVarScale;

			xml_node fil_gain = config.append_child("param");
			fil_gain.append_attribute("Name") = "fil_gain";
			fil_gain.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bGain;

			xml_node v_mot_scale = config.append_child("param");
			v_mot_scale.append_attribute("Name") = "v_mot_scale";
			v_mot_scale.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVMotScale;

			xml_node v_ref_scale = config.append_child("param");
			v_ref_scale.append_attribute("Name") = "v_ref_scale";
			v_ref_scale.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVRefScale;

			xml_node post_gain = config.append_child("param");
			post_gain.append_attribute("Name") = "post_gain";
			if (modeidx == 0) post_gain.append_attribute("DecValue") = g_pSigamaNR->m_nPostTNRGain[tabidx].bWeak;
			else if (modeidx == 1) post_gain.append_attribute("DecValue") = g_pSigamaNR->m_nPostTNRGain[tabidx].bNormal;
			else if (modeidx == 2) post_gain.append_attribute("DecValue") = g_pSigamaNR->m_nPostTNRGain[tabidx].bStrong;
		}

		//complexity_level
		xml_node complexity_level = sigmanr.append_child("config");
		complexity_level.append_attribute("mode") = "complexity_level";

		xml_node low_th = complexity_level.append_child("param");
		low_th.append_attribute("Name") = "low_th";
		low_th.append_attribute("DecValue") = g_pSigamaNR->m_nComplexityLevel[tabidx].bLowTH;

		xml_node middle_th = complexity_level.append_child("param");
		middle_th.append_attribute("Name") = "middle_th";
		middle_th.append_attribute("DecValue") = g_pSigamaNR->m_nComplexityLevel[tabidx].bMiddleTH;

		xml_node high_th = complexity_level.append_child("param");
		high_th.append_attribute("Name") = "high_th";
		high_th.append_attribute("DecValue") = g_pSigamaNR->m_nComplexityLevel[tabidx].bHighTH;

		//adaptive_static_th
		xml_node adaptive_static_th = sigmanr.append_child("config");
		adaptive_static_th.append_attribute("mode") = "adaptive_static_th";

		xml_node adaptive_static_th_weak = adaptive_static_th.append_child("param");
		adaptive_static_th_weak.append_attribute("Name") = "adaptive_static_th_weak";
		adaptive_static_th_weak.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bWeak;

		xml_node adaptive_static_th_normal = adaptive_static_th.append_child("param");
		adaptive_static_th_normal.append_attribute("Name") = "adaptive_static_th_normal";
		adaptive_static_th_normal.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bNormal;

		xml_node adaptive_static_th_strong = adaptive_static_th.append_child("param");
		adaptive_static_th_strong.append_attribute("Name") = "adaptive_static_th_strong";
		adaptive_static_th_strong.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStrong;

		xml_node low_noise_th = adaptive_static_th.append_child("param");
		low_noise_th.append_attribute("Name") = "low_noise_th";
		low_noise_th.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bLowNoiseTH;

		xml_node static_th = adaptive_static_th.append_child("param");
		static_th.append_attribute("Name") = "adaptive_static_th";
		static_th.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStaticTH;

		xml_node detail_th = adaptive_static_th.append_child("param");
		detail_th.append_attribute("Name") = "detail_th";
		detail_th.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailTH;

		xml_node var_scale = adaptive_static_th.append_child("param");
		var_scale.append_attribute("Name") = "var_scale";
		var_scale.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bVarScale;

		xml_node detail_scale = adaptive_static_th.append_child("param");
		detail_scale.append_attribute("Name") = "detail_scale";
		detail_scale.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailScale;

		xml_node complex_scale = adaptive_static_th.append_child("param");
		complex_scale.append_attribute("Name") = "complex_scale";
		complex_scale.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bComplexScale;

		//variance_upper_bound
		xml_node variance_upper_bound = sigmanr.append_child("config");
		variance_upper_bound.append_attribute("mode") = "variance_upper_bound";

		xml_node weak_1 = variance_upper_bound.append_child("param");
		weak_1.append_attribute("Name") = "weak_1";
		weak_1.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[0];

		xml_node weak_2 = variance_upper_bound.append_child("param");
		weak_2.append_attribute("Name") = "weak_2";
		weak_2.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[1];

		xml_node normal_1 = variance_upper_bound.append_child("param");
		normal_1.append_attribute("Name") = "normal_1";
		normal_1.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[0];

		xml_node normal_2 = variance_upper_bound.append_child("param");
		normal_2.append_attribute("Name") = "normal_2";
		normal_2.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[1];

		xml_node strong_1 = variance_upper_bound.append_child("param");
		strong_1.append_attribute("Name") = "strong_1";
		strong_1.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[0];

		xml_node strong_2 = variance_upper_bound.append_child("param");
		strong_2.append_attribute("Name") = "strong_2";
		strong_2.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[1];

		//variance_th
		xml_node variance_th = sigmanr.append_child("config");
		variance_th.append_attribute("mode") = "variance_th";

		xml_node base = variance_th.append_child("param");
		base.append_attribute("Name") = "base";
		base.append_attribute("DecValue") = g_pSigamaNR->m_nSigamaNRBase[tabidx];

		xml_node bound = variance_th.append_child("param");
		bound.append_attribute("Name") = "bound";
		bound.append_attribute("DecValue") = g_pSigamaNR->m_nSigamaNRBound[tabidx];

		xml_node variance_th_0 = variance_th.append_child("param");
		variance_th_0.append_attribute("Name") = "variance_th_0";
		variance_th_0.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[0][tabidx];

		xml_node variance_th_1 = variance_th.append_child("param");
		variance_th_1.append_attribute("Name") = "variance_th_1";
		variance_th_1.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[1][tabidx];

		xml_node variance_th_2 = variance_th.append_child("param");
		variance_th_2.append_attribute("Name") = "variance_th_2";
		variance_th_2.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[2][tabidx];

		xml_node variance_th_3 = variance_th.append_child("param");
		variance_th_3.append_attribute("Name") = "variance_th_3";
		variance_th_3.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[3][tabidx];

		xml_node variance_th_4 = variance_th.append_child("param");
		variance_th_4.append_attribute("Name") = "variance_th_4";
		variance_th_4.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[4][tabidx];

		xml_node variance_th_5 = variance_th.append_child("param");
		variance_th_5.append_attribute("Name") = "variance_th_5";
		variance_th_5.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[5][tabidx];

		xml_node variance_th_6 = variance_th.append_child("param");
		variance_th_6.append_attribute("Name") = "variance_th_6";
		variance_th_6.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[6][tabidx];

		xml_node motion_th_0 = variance_th.append_child("param");
		motion_th_0.append_attribute("Name") = "motion_th_0";
		motion_th_0.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[0][tabidx];

		xml_node motion_th_1 = variance_th.append_child("param");
		motion_th_1.append_attribute("Name") = "motion_th_1";
		motion_th_1.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[1][tabidx];

		xml_node motion_th_2 = variance_th.append_child("param");
		motion_th_2.append_attribute("Name") = "motion_th_2";
		motion_th_2.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[2][tabidx];

		xml_node motion_th_3 = variance_th.append_child("param");
		motion_th_3.append_attribute("Name") = "motion_th_3";
		motion_th_3.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[3][tabidx];

		xml_node motion_th_4 = variance_th.append_child("param");
		motion_th_4.append_attribute("Name") = "motion_th_4";
		motion_th_4.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[4][tabidx];

		xml_node motion_th_5 = variance_th.append_child("param");
		motion_th_5.append_attribute("Name") = "motion_th_5";
		motion_th_5.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[5][tabidx];

		xml_node motion_th_6 = variance_th.append_child("param");
		motion_th_6.append_attribute("Name") = "motion_th_6";
		motion_th_6.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[6][tabidx];

		auto addParam = [&](pugi::xml_node& parent, const char* name, int value) {
			pugi::xml_node p = parent.append_child("param");
			p.append_attribute("name") = name;
			p.append_attribute("DecValue") = value;
			};
		xml_node mnr = tab_node.append_child("mode");
		mnr.append_attribute("Name") = "mnr";


		pugi::xml_node configall = mnr.append_child("config");
		configall.append_attribute("mode") = "all";

		// --- 1. Para Data ---
		pugi::xml_node dataPara = configall.append_child("data");
		dataPara.append_attribute("type") = "para";


		addParam(dataPara, "mnr_en", m_dlgMnr.m_structMNRXml[tabidx].mnr_en);
		addParam(dataPara, "mnr_demo_en", m_dlgMnr.m_structMNRXml[tabidx].demo_en);
		addParam(dataPara, "mnr_demo_mode", m_dlgMnr.m_structMNRXml[tabidx].demo_mode);
		addParam(dataPara, "debug_mode_en", m_dlgMnr.m_structMNRXml[tabidx].debug_mode_en);
		addParam(dataPara, "debug_mode", m_dlgMnr.m_structMNRXml[tabidx].debug_mode);
		addParam(dataPara, "dm_ls_str", m_dlgMnr.m_structMNRXml[tabidx].ls_str);
		addParam(dataPara, "dm_exmt_range", m_dlgMnr.m_structMNRXml[tabidx].exmt_range);
		addParam(dataPara, "dm_det_range", m_dlgMnr.m_structMNRXml[tabidx].det_range);
		addParam(dataPara, "dm_flt_out_lmt", m_dlgMnr.m_structMNRXml[tabidx].flt_out_lmt);
		addParam(dataPara, "mnr_demo_pos", m_dlgMnr.m_structMNRXml[tabidx].demo_pos);
		addParam(dataPara, "dm_ls_grad_ratio", m_dlgMnr.m_structMNRXml[tabidx].ls_grad_ratio);
		addParam(dataPara, "dm_grad_s_gain", m_dlgMnr.m_structMNRXml[tabidx].grad_s.gain);
		addParam(dataPara, "dm_grad_s_core", m_dlgMnr.m_structMNRXml[tabidx].grad_s.core);
		addParam(dataPara, "dm_grad_l_gain", m_dlgMnr.m_structMNRXml[tabidx].grad_l.gain);
		addParam(dataPara, "dm_grad_l_core", m_dlgMnr.m_structMNRXml[tabidx].grad_l.core);
		// --- 2. Curve Data ---
		pugi::xml_node dataCurve = configall.append_child("data");
		dataCurve.append_attribute("type") = "curve";

		// SG
		addParam(dataCurve, "dm_sg_gain", m_dlgMnr.m_structMNRXml[tabidx].sg.gain);
		addParam(dataCurve, "dm_sg_core", m_dlgMnr.m_structMNRXml[tabidx].sg.core);

		// SG2IDX - 使用 sprintf_s 替代 CStringA
		char buf[64];
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_sg2idx_map_x_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_sg2idx_map_k_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_sg2idx_map_y_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_y[i]);
		}
		addParam(dataCurve, "dm_sg2idx_map_min", m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_min);
		addParam(dataCurve, "dm_sg2idx_map_max", m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_max);

		// LG
		addParam(dataCurve, "dm_lg_gain", m_dlgMnr.m_structMNRXml[tabidx].lg.gain);
		addParam(dataCurve, "dm_lg_core", m_dlgMnr.m_structMNRXml[tabidx].lg.core);

		// LG2IDX
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_lg2idx_map_x_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_lg2idx_map_k_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_lg2idx_map_y_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_y[i]);
		}
		addParam(dataCurve, "dm_lg2idx_map_min", m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_min);
		addParam(dataCurve, "dm_lg2idx_map_max", m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_max);

		// GRAD2WT
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_grad2wt_map_x_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_grad2wt_map_k_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_grad2wt_map_y_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_y[i]);
		}
		addParam(dataCurve, "dm_grad2wt_map_min", m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_min);
		addParam(dataCurve, "dm_grad2wt_map_max", m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_max);

		// DIR_STR
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_dir_str_map_x_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_dir_str_map_k_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_dir_str_map_y_%d", i);
			addParam(dataCurve, buf, m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_y[i]);
		}
		addParam(dataCurve, "dm_dir_str_map_min", m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_min);
		addParam(dataCurve, "dm_dir_str_map_max", m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_max);

		// --- 3. LR Data ---
		pugi::xml_node dataLR = configall.append_child("data");
		dataLR.append_attribute("type") = "lr";

		addParam(dataLR, "dm_lr_en", m_dlgMnr.m_structMNRXml[tabidx].lr_en);
		addParam(dataLR, "dm_lr_grad_core", m_dlgMnr.m_structMNRXml[tabidx].lr_grad_core);
		addParam(dataLR, "dm_lr_sml_min0", m_dlgMnr.m_structMNRXml[tabidx].lr_sml_min0);
		addParam(dataLR, "dm_lr_sml_min1", m_dlgMnr.m_structMNRXml[tabidx].lr_sml_min1);
		addParam(dataLR, "dm_lr_sml_max0", m_dlgMnr.m_structMNRXml[tabidx].lr_sml_max0);
		addParam(dataLR, "dm_lr_grad_x_gain", m_dlgMnr.m_structMNRXml[tabidx].lr_grad_x_gain);
		addParam(dataLR, "dm_lr_grad_y_gain", m_dlgMnr.m_structMNRXml[tabidx].lr_grad_y_gain);
		addParam(dataLR, "dm_lr_dstb_thd0", m_dlgMnr.m_structMNRXml[tabidx].lr_dstb_thd0);
		addParam(dataLR, "dm_lr_dstb_thd1", m_dlgMnr.m_structMNRXml[tabidx].lr_dstb_thd1);
		addParam(dataLR, "dm_lr_dstb_thd2", m_dlgMnr.m_structMNRXml[tabidx].lr_dstb_thd2);
		addParam(dataLR, "dm_lr_grad_thd0", m_dlgMnr.m_structMNRXml[tabidx].lr_grad_thd0);
		addParam(dataLR, "dm_lr_grad_thd1", m_dlgMnr.m_structMNRXml[tabidx].lr_grad_thd1);
		addParam(dataLR, "dm_lr_grad_thd2", m_dlgMnr.m_structMNRXml[tabidx].lr_grad_thd2);

		for (int i = 0; i < 8; i++) {
			sprintf_s(buf, "dm_lr_map_lut_%d", i);

			addParam(dataLR, buf, m_dlgMnr.m_structMNRXml[tabidx].lr_map_lut[i]);
		}

		// --- 4. Line Para Data ---
		pugi::xml_node dataLine = configall.append_child("data");
		dataLine.append_attribute("type") = "line_para";

		addParam(dataLine, "dm_detail_ptt_en", m_dlgMnr.m_structMNRXml[tabidx].detail_ptt_en);
		addParam(dataLine, "dm_detail_type", m_dlgMnr.m_structMNRXml[tabidx].detail_type);
		addParam(dataLine, "dm_hline_cnt", m_dlgMnr.m_structMNRXml[tabidx].hline_cnt);
		addParam(dataLine, "dm_hline_grad_thd", m_dlgMnr.m_structMNRXml[tabidx].hline_grad_thd);
		addParam(dataLine, "dm_hline_pxl_thd", m_dlgMnr.m_structMNRXml[tabidx].hline_pxl_thd);
		addParam(dataLine, "dm_vline_cnt", m_dlgMnr.m_structMNRXml[tabidx].vline_cnt);
		// 注意：ImportXml 中似乎漏掉了 vline_cnt1 的解析，如果导入也没读，导出可以不写，或者为了完整性加上
		addParam(dataLine, "dm_vline_cnt1", m_dlgMnr.m_structMNRXml[tabidx].vline_cnt1);
		addParam(dataLine, "dm_vline_grad_min", m_dlgMnr.m_structMNRXml[tabidx].vline_grad_min);
		addParam(dataLine, "dm_vline_grad_max", m_dlgMnr.m_structMNRXml[tabidx].vline_grad_max);
		addParam(dataLine, "dm_vline_pxl_thd", m_dlgMnr.m_structMNRXml[tabidx].vline_pxl_thd);
		addParam(dataLine, "dm_vline_hit_thd", m_dlgMnr.m_structMNRXml[tabidx].vline_hit_thd);
		addParam(dataLine, "dm_vline_pxl_low_thd", m_dlgMnr.m_structMNRXml[tabidx].vline_pxl_low_thd);
		addParam(dataLine, "dm_vline_pxl_high_thd", m_dlgMnr.m_structMNRXml[tabidx].vline_pxl_high_thd);
		addParam(dataLine, "dm_vline_cnt_thd", m_dlgMnr.m_structMNRXml[tabidx].vline_cnt_thd);

		// --- 5. Winstr Data ---
		pugi::xml_node dataWinstr = configall.append_child("data");
		dataWinstr.append_attribute("type") = "winstr";

		for (int row = 0; row < 4; row++) {
			for (int col = 0; col < 8; col++) {
				sprintf_s(buf, "dm_winstr_map_lut_%d_%d", row, col);
				addParam(dataWinstr, buf, m_dlgMnr.m_structMNRXml[tabidx].winstr_map_lut[row][col]);
			}
		}

		// --- 6. Chroma Para Data ---
		pugi::xml_node dataChroma = configall.append_child("data");
		dataChroma.append_attribute("type") = "chroma_para";

		addParam(dataChroma, "dm_uv_update_en", m_dlgMnr.m_structMNRXml[tabidx].uv_update_en);

		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_cb%d_stt_idx", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].cb_stt_idx);

			sprintf_s(buf, "dm_cb%d_end_idx", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].cb_end_idx);

			sprintf_s(buf, "dm_cr%d_stt_idx", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].cr_stt_idx);

			sprintf_s(buf, "dm_cr%d_end_idx", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].cr_end_idx);

			sprintf_s(buf, "dm_uv%d_bld_str", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].uv_bld_str);

			sprintf_s(buf, "dm_uv%d_ls_en", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].uv_ls_en);

			sprintf_s(buf, "dm_uv%d_lr_en", i);
			addParam(dataChroma, buf, m_dlgMnr.m_structMNRXml[tabidx].para[i].uv_lr_en);

		}
		pugi::xml_node config_weak = mnr.append_child("config");
		config_weak.append_attribute("mode") = "weak";
		addParam(config_weak, "dm_str", m_dlgMnr.m_nDm_str_weak[tabidx]);


		pugi::xml_node config_mid = mnr.append_child("config");
		config_mid.append_attribute("mode") = "medium";
		addParam(config_mid, "dm_str", m_dlgMnr.m_structMNRXml[tabidx].strength);

		pugi::xml_node config_strong = mnr.append_child("config");
		config_strong.append_attribute("mode") = "strong";
		addParam(config_strong, "dm_str", m_dlgMnr.m_nDm_str_strong[tabidx]);

		xml_node noise_meter = tab_node.append_child("mode");
		noise_meter.append_attribute("Name") = "nm";
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node config = noise_meter.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node enable = config.append_child("param");
			enable.append_attribute("name") = "nm_en";
			enable.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].enable;

			xml_node ctr_mode = config.append_child("param");
			ctr_mode.append_attribute("name") = "nm_ctrl_mode";
			ctr_mode.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].enable;

			xml_node mt_gain = config.append_child("param");
			mt_gain.append_attribute("name") = "nm_mean_mt_gain";
			mt_gain.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].meat_mt_gain;

			xml_node raw_gain = config.append_child("param");
			raw_gain.append_attribute("name") = "nm_raw_mt_gain";
			raw_gain.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].raw_mt_gain;

			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("nm_noise_gain_%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[i];
			}

			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("nm_cur_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[i];
			}

			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("nm_ref_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[i];
			}

			xml_node v_nm_pxl_num_prop = config.append_child("param");
			v_nm_pxl_num_prop.append_attribute("name") = "v_nm_pxl_num_prop";
			v_nm_pxl_num_prop.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_pxl_num_prop;
			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("v_nm_cur_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[i];
			}
			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("v_nm_ref_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[i];
			}
			xml_node v_nm_less_contst_core = config.append_child("param");
			v_nm_less_contst_core.append_attribute("name") = "v_nm_less_contst_core";
			v_nm_less_contst_core.append_attribute("DecValue") = m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_less_const_core;
		}


		
	}
	
	
    //Save Xml file
    doc.save_file(dlg.GetPathName());	

    return true;
}

CString CNoiseReductionDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("NR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

BOOL CNoiseReductionDlg::ImportXml(int nSelection)
{
	char xmlPath[MAX_PATH] = "";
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
			/*system("adb root");
			system("adb pull /mnt/vendor/enhance " + g_strXmldic);
#ifdef K6
			system("adb pull /mnt/vendor/prodnv/enhance/NR.xml " + g_strXmldic);
#endif // K6
*/

			//检测文件是否存在
			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\NR.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV NR XML Failed!");
				return false;
			}
		}
		break;
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //加载xml文件
        return false;
    }

	//root
	xml_node root = doc.child("root");
	m_dlgMnr.ImportXml(xmlPath);// 获取MNR参数
	m_dlgMnr.UpdateUI();
	m_dlgMnr.OnCbnSelchangeComboCurveType();
	xml_node source_node;

	xml_node enhance = root.first_child();
	m_nrdata.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_nrdata.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node input_mapping_table_node = root.child("mode");
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.find_child_by_attribute("source","Name",g_szMapSrc[srcidx]);

		xml_node paramnode = source_node.first_child();//nr
		m_dlgNRSub1.m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{
			paramnode = paramnode.next_sibling();
			m_dlgNRSub2[tnridx].m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());
		}

		paramnode = paramnode.next_sibling();
		m_dlgNRSub3[0].m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SNR1

		paramnode = paramnode.next_sibling();
		m_dlgNRSub3[1].m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SNR2

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SigamaNR

		paramnode = paramnode.next_sibling();
		m_dlgNoiseMeter.m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SNR2

		paramnode = paramnode.next_sibling();
		m_dlgMnr.m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//Mnr

	}

	xml_node tab;
	
	for (int tabidx = 0; tabidx < MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		xml_node tab = root.find_child_by_attribute("table", "Name", tablist[tabidx].c_str());

		//nr
		xml_node nritem = tab.first_child();

		xml_node config = nritem.first_child();
		for (int modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node paramnode = config.first_child();
			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S = atoi(paramnode.attribute("DecValue").value());//luma_tnr_strength

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S = atoi(paramnode.attribute("DecValue").value());//chroma_tnr_strength

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H = atoi(paramnode.attribute("DecValue").value());//luma_snr_strength

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S = atoi(paramnode.attribute("DecValue").value());//chroma_snr_strength

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C = atoi(paramnode.attribute("DecValue").value());//block_nr_coring

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S = atoi(paramnode.attribute("DecValue").value());//block_nr_strength

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C = atoi(paramnode.attribute("DecValue").value());//mosquito_nr_coring

			paramnode = paramnode.next_sibling();
			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S = atoi(paramnode.attribute("DecValue").value());//mosquito_nr_strength

			if (modeidx <= 1) config = config.next_sibling();
		}

		//tnr tnr_snr tnrc tnrz tnrzc

		for (int tnridx = 0; tnridx < 5; tnridx++)
		{
			xml_node tnritem = tab.find_child_by_attribute("mode", "Name", tnrlist[tnridx].c_str());

			xml_node config = tnritem.first_child();

			xml_node paramnode = config.child("param");
			m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx] = atoi(paramnode.attribute("DecValue").value());//tnrxxx_map_en

			for (int modeidx = 0; modeidx < 3; modeidx++)
			{
				config = config.next_sibling();

				paramnode = config.first_child();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0] = atoi(paramnode.attribute("DecValue").value());//th_0

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4] = atoi(paramnode.attribute("DecValue").value());//th_4

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1] = atoi(paramnode.attribute("DecValue").value());//slp_1

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0] = atoi(paramnode.attribute("DecValue").value());//fac_0

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].alpha_init = atoi(paramnode.attribute("DecValue").value());
			}
		}

		//snr1 snr2

		for (int snridx = 0; snridx < 2; snridx++)
		{
			xml_node snritem = tab.find_child_by_attribute("mode", "Name", snrlist[snridx].c_str());

			xml_node config = snritem.first_child();

			xml_node paramnode = config.child("param");

			if (snridx == 0) m_dlgNRSub3[0].m_bSNR1ByPass[tabidx] = atoi(paramnode.attribute("snr_bypass").value());
			if (snridx == 1) m_dlgNRSub3[1].m_bSNR2ByPass[tabidx] = atoi(paramnode.attribute("snr_bypass").value());


			for (int modeidx = 0; modeidx < 3; modeidx++)
			{
				config = config.next_sibling();

				//luma
				xml_node channel = config.first_child();

				paramnode = channel.first_child();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl = atoi(paramnode.attribute("DecValue").value());//chk_middle_pxl

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0] = atoi(paramnode.attribute("DecValue").value());//th_1

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0] = atoi(paramnode.attribute("DecValue").value());//gain_1

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope = atoi(paramnode.attribute("DecValue").value());//slope


				//chroma
				channel = channel.next_sibling();

				paramnode = channel.first_child();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel = atoi(paramnode.attribute("DecValue").value());//snr_sel

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl = atoi(paramnode.attribute("DecValue").value());//chk_middle_pxl

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0] = atoi(paramnode.attribute("DecValue").value());//th_1

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0] = atoi(paramnode.attribute("DecValue").value());//gain_1

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope = atoi(paramnode.attribute("DecValue").value());//slope
			}


		}

		//SigmaNr
		xml_node sigmanr = tab.find_child_by_attribute("mode", "Name", "sigma_nr");

		config = sigmanr.first_child();

		xml_node paramnode = config.first_child();
		g_pSigamaNR->m_nOperate[tabidx] = atoi(paramnode.attribute("DecValue").value());//operate

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nSigamaNRMode[tabidx] = atoi(paramnode.attribute("DecValue").value());//mode

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nSigamaNRMiscCtl[tabidx] = atoi(paramnode.attribute("DecValue").value());//misc_ctrl

		//region
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			config = config.next_sibling();  //region

			paramnode = config.first_child();
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bTemporal = atoi(paramnode.attribute("DecValue").value());//temporal

			paramnode = paramnode.next_sibling();
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVarScale = atoi(paramnode.attribute("DecValue").value());//var_scale

			paramnode = paramnode.next_sibling();
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bGain = atoi(paramnode.attribute("DecValue").value());//fil_gain

			paramnode = paramnode.next_sibling();
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVMotScale = atoi(paramnode.attribute("DecValue").value());//v_mot_scale

			paramnode = paramnode.next_sibling();
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVRefScale = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			if (modeidx == 0) g_pSigamaNR->m_nPostTNRGain[tabidx].bWeak = atoi(paramnode.attribute("DecValue").value());
			else if (modeidx == 1) g_pSigamaNR->m_nPostTNRGain[tabidx].bNormal = atoi(paramnode.attribute("DecValue").value());
			else if (modeidx == 2) g_pSigamaNR->m_nPostTNRGain[tabidx].bStrong = atoi(paramnode.attribute("DecValue").value());
		}

		//complexity_level
		xml_node complexity_level = config.next_sibling();  //complexity_level

		paramnode = complexity_level.first_child();
		g_pSigamaNR->m_nComplexityLevel[tabidx].bLowTH = atoi(paramnode.attribute("DecValue").value());//low_th

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nComplexityLevel[tabidx].bMiddleTH = atoi(paramnode.attribute("DecValue").value());//middle_th

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nComplexityLevel[tabidx].bHighTH = atoi(paramnode.attribute("DecValue").value());//high_th

		//adaptive_static_th
		xml_node adaptive_static_th = complexity_level.next_sibling();  //adaptive_static_th

		paramnode = adaptive_static_th.first_child();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bWeak = atoi(paramnode.attribute("DecValue").value());//adaptive_static_th_weak

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bNormal = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStrong = atoi(paramnode.attribute("DecValue").value());//adaptive_static_th_strong

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bLowNoiseTH = atoi(paramnode.attribute("DecValue").value());//low_noise_th

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStaticTH = atoi(paramnode.attribute("DecValue").value());//adaptive_static_th

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailTH = atoi(paramnode.attribute("DecValue").value());//detail_th

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bVarScale = atoi(paramnode.attribute("DecValue").value());//var_scale

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailScale = atoi(paramnode.attribute("DecValue").value());//detail_scale

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bComplexScale = atoi(paramnode.attribute("DecValue").value());//complex_scale

		//variance_upper_bound
		xml_node variance_upper_bound = adaptive_static_th.next_sibling();  //variance_upper_bound

		paramnode = variance_upper_bound.first_child();
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[0] = atoi(paramnode.attribute("DecValue").value());//weak_1

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[1] = atoi(paramnode.attribute("DecValue").value());//weak_2

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[0] = atoi(paramnode.attribute("DecValue").value());//normal_1

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[1] = atoi(paramnode.attribute("DecValue").value());//normal_2

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[0] = atoi(paramnode.attribute("DecValue").value());//strong_1

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[1] = atoi(paramnode.attribute("DecValue").value());//strong_2

		//variance_th
		xml_node variance_th = variance_upper_bound.next_sibling();  //variance_th

		paramnode = variance_th.first_child();
		g_pSigamaNR->m_nSigamaNRBase[tabidx] = atoi(paramnode.attribute("DecValue").value());//base

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nSigamaNRBound[tabidx] = atoi(paramnode.attribute("DecValue").value());//bound

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[0][tabidx] = atoi(paramnode.attribute("DecValue").value());//variance_th_0

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[1][tabidx] = atoi(paramnode.attribute("DecValue").value());//variance_th_1

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[2][tabidx] = atoi(paramnode.attribute("DecValue").value());//variance_th_2

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[3][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[4][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[5][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nVariance_TH[6][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[0][tabidx] = atoi(paramnode.attribute("DecValue").value());//motion_th_0

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[1][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[2][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[3][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[4][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[5][tabidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_nMotion_TH[6][tabidx] = atoi(paramnode.attribute("DecValue").value());//motion_th_6



		xml_node noise_meter_node = tab.find_child_by_attribute("mode", "Name", "nm");
		config = noise_meter_node.first_child();
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{


			paramnode = config.first_child();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].enable = atoi(paramnode.attribute("DecValue").value());//nm_en

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ctrl_mode = atoi(paramnode.attribute("DecValue").value());//nm_ctrl_mode

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].meat_mt_gain = atoi(paramnode.attribute("DecValue").value());//meat_mt_gain

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].raw_mt_gain = atoi(paramnode.attribute("DecValue").value());//raw_mt_gain

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[0] = atoi(paramnode.attribute("DecValue").value());//noise_gain

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[5] = atoi(paramnode.attribute("DecValue").value());


			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());


			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_pxl_num_prop = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());
		
			paramnode = paramnode.next_sibling();
			m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_less_const_core = atoi(paramnode.attribute("DecValue").value());
			config = config.next_sibling();
}
	}


	if(m_nNRTabSel < 6) 
	{
		memcpy(m_byNRSrcIndex,m_dlgNRSub1.m_byNRSrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
	else if(m_nNRTabSel == 6) 
	{

		memcpy(m_byNRSrcIndex,m_dlgNRSub3[0].m_byNRSrcIndex,MAP_SRC_NUM*sizeof(BYTE));
	}
	else if (m_nNRTabSel == 8)
	{

		memcpy(m_byNRSrcIndex, m_dlgMnr.m_byNRSrcIndex, MAP_SRC_NUM * sizeof(BYTE));
	}
	else
		memcpy(m_byNRSrcIndex,m_dlgNRSub3[1].m_byNRSrcIndex,MAP_SRC_NUM*sizeof(BYTE));


	return TRUE;
}

void CNoiseReductionDlg::OnWriteXml() 
{
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		m_nrdata.input_mapping[srcidx][0] = m_dlgNRSub1.m_byNRSrcIndex[srcidx];
		for(int tnridx = 0; tnridx < 5; tnridx++)
		{
			m_nrdata.input_mapping[srcidx][tnridx+1] = m_dlgNRSub2[tnridx].m_byNRSrcIndex[srcidx];
		}
		m_nrdata.input_mapping[srcidx][6] = m_dlgNRSub3[0].m_byNRSrcIndex[srcidx];
		m_nrdata.input_mapping[srcidx][7] = m_dlgNRSub3[1].m_byNRSrcIndex[srcidx];
		m_nrdata.input_mapping[srcidx][8]= g_pSigamaNR->m_byNRSrcIndex[srcidx];
	}

	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		
		for(int modeidx=0; modeidx < 3; modeidx++)
		{
			
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][0] = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][1] = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][2] = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][3] = m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][4] = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][5] = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][6] = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][7] = m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S;
		}

		//tnr tnr_snr tnrc tnrz tnrzc

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{

			m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_map_en = m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx]; 

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][0] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][1] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][2] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][3] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][4] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][5] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][6] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][7] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][8] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][9] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][10] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5];
				
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][11] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][12] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][13] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][14] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][15] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][16] = m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5];		
			}
		}

		//snr1 snr2

		for(int snridx = 0; snridx < 2; snridx++)
		{
			if(snridx == 0) m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass = m_dlgNRSub3[0].m_bSNR1ByPass[tabidx];
			if(snridx == 1) m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass = m_dlgNRSub3[1].m_bSNR1ByPass[tabidx];


			for(int modeidx = 0; modeidx < 3; modeidx++)
			{  

				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][0] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][1] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][2] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][3] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][4] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][5] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope;


				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][0] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][1] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][2] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][3] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][4] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][5] = m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope;
			}
		}

		//SigmaNr
		m_nrdata.nr_table[tabidx].Sigma_nr.all[0] = g_pSigamaNR->m_nOperate[tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.all[1] = g_pSigamaNR->m_nSigamaNRMode[tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.all[2] = g_pSigamaNR->m_nSigamaNRMiscCtl[tabidx];

		//region
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][0] = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bTemporal;
			m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][1] = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVarScale;
			m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][2] = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bGain;
			m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][3] = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVMotScale;
			m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][4] = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVRefScale;

			if(modeidx == 0) m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][5] = g_pSigamaNR->m_nPostTNRGain[tabidx].bWeak;
			else if(modeidx == 1) m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][5] = g_pSigamaNR->m_nPostTNRGain[tabidx].bNormal;
			else if(modeidx == 2) m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][5] = g_pSigamaNR->m_nPostTNRGain[tabidx].bStrong;
		}

		//complexity_level
		m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[0] = g_pSigamaNR->m_nComplexityLevel[tabidx].bLowTH;
		m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[1] = g_pSigamaNR->m_nComplexityLevel[tabidx].bMiddleTH;
		m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[2] = g_pSigamaNR->m_nComplexityLevel[tabidx].bHighTH;
		m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[3] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bComplexScale;

		//adaptive_static_th
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[0] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bWeak;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[1] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bNormal;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[2] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStrong;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[3] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bLowNoiseTH;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[4] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStaticTH;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[5] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailTH;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[6] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bVarScale;
		m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[7] = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailScale;

		//variance_upper_bound
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[0] = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[0];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[1] = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[1];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[2] = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[0];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[3] = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[1];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[4] = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[0];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[5] = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[1];

		//variance_th
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[0] = g_pSigamaNR->m_nSigamaNRBase[tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[1] = g_pSigamaNR->m_nSigamaNRBound[tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[2] = g_pSigamaNR->m_nVariance_TH[0][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[3] = g_pSigamaNR->m_nVariance_TH[1][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[4] = g_pSigamaNR->m_nVariance_TH[2][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[5] = g_pSigamaNR->m_nVariance_TH[3][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[6] = g_pSigamaNR->m_nVariance_TH[4][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[7] = g_pSigamaNR->m_nVariance_TH[5][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[8] = g_pSigamaNR->m_nVariance_TH[6][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[9] = g_pSigamaNR->m_nMotion_TH[0][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[10] = g_pSigamaNR->m_nMotion_TH[1][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[11] = g_pSigamaNR->m_nMotion_TH[2][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[12] = g_pSigamaNR->m_nMotion_TH[3][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[13] = g_pSigamaNR->m_nMotion_TH[4][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[14] = g_pSigamaNR->m_nMotion_TH[5][tabidx];
		m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[15] = g_pSigamaNR->m_nMotion_TH[6][tabidx];
	}

	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->WriteTuningModule(E_NR, BSL_CMD_WRITE_TUNING_MODULE_XML, &(m_nrdata), sizeof(nr_common));
		if (nRet != sizeof(nr_common))
		{
			AfxMessageBox("Write NR XML Failed!");
		}
	}
}

void CNoiseReductionDlg::OnReadXml() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->ReadTuningModule(E_NR, BSL_CMD_READ_TUNING_MODULE_XML, &(m_nrdata), sizeof(nr_common));
		if (nRet != sizeof(dcc_common))
		{
			AfxMessageBox("Read NR XML Failed!");
			return;
		}
	}
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		m_dlgNRSub1.m_byNRSrcIndex[srcidx] = m_nrdata.input_mapping[srcidx][0];
		for(int tnridx = 0; tnridx < 5; tnridx++)
		{
			m_dlgNRSub2[tnridx].m_byNRSrcIndex[srcidx] = m_nrdata.input_mapping[srcidx][tnridx+1];
		}
		m_dlgNRSub3[0].m_byNRSrcIndex[srcidx] = m_nrdata.input_mapping[srcidx][6];
		m_dlgNRSub3[1].m_byNRSrcIndex[srcidx] = m_nrdata.input_mapping[srcidx][7];
		g_pSigamaNR->m_byNRSrcIndex[srcidx] = m_nrdata.input_mapping[srcidx][8];
	}
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		for(int modeidx=0; modeidx < 3; modeidx++)
		{

			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][0];

			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][1];

			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H = m_nrdata.nr_table[tabidx].nr_mode[modeidx][2];

			m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][3];

			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C = m_nrdata.nr_table[tabidx].nr_mode[modeidx][4];

			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][5];

			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C = m_nrdata.nr_table[tabidx].nr_mode[modeidx][6];

			m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][7];
		}

		//tnr tnr_snr tnrc tnrz tnrzc

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{
			m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_map_en; 

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][0];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][1];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][2];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][3];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][4];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][5];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][6];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][7];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][8];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][9];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][10];

				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][11];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][12];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][13];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][14];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][15];
				m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][16];		
			}
		}

		//snr1 snr2

		for(int snridx = 0; snridx < 2; snridx++)
		{
			if(snridx == 0) m_dlgNRSub3[0].m_bSNR1ByPass[tabidx] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass;
			if(snridx == 1) m_dlgNRSub3[1].m_bSNR1ByPass[tabidx] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass;

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{  
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][0];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][1];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][2];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][3];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][4];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][5];


				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][0];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl =m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][1];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0] =m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][2];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][3];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][4];
				m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][5];
			}
		}

		//SigmaNr
		g_pSigamaNR->m_nOperate[tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.all[0];
		g_pSigamaNR->m_nSigamaNRMode[tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.all[1];
		g_pSigamaNR->m_nSigamaNRMiscCtl[tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.all[2];

		//region
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bTemporal = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][0];
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVarScale = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][1];
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bGain = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][2];
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVMotScale = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][3];
			g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVRefScale = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][4];

			if(modeidx == 0) g_pSigamaNR->m_nPostTNRGain[tabidx].bWeak = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][5];
			else if(modeidx == 1) g_pSigamaNR->m_nPostTNRGain[tabidx].bNormal = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][5];
			else if(modeidx == 2) g_pSigamaNR->m_nPostTNRGain[tabidx].bStrong = m_nrdata.nr_table[tabidx].Sigma_nr.weak[modeidx][5];
		}

		//complexity_level
		g_pSigamaNR->m_nComplexityLevel[tabidx].bLowTH = m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[0];
		g_pSigamaNR->m_nComplexityLevel[tabidx].bMiddleTH = m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[1];
		g_pSigamaNR->m_nComplexityLevel[tabidx].bHighTH = m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[2];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bComplexScale = m_nrdata.nr_table[tabidx].Sigma_nr.complexity_level[3];

		//adaptive_static_th
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bWeak = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[0];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bNormal = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[1];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStrong = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[2];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bLowNoiseTH = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[3];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStaticTH = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[4];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailTH = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[5];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bVarScale = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[6];
		g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailScale = m_nrdata.nr_table[tabidx].Sigma_nr.adaptive_static_th[7];

		//variance_upper_bound
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[0] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[0];
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[1] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[1];
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[0] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[2];
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[1] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[3];
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[0] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[4];
		g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[1] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_upper_bound[5];

		//variance_th
		g_pSigamaNR->m_nSigamaNRBase[tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[0];
		g_pSigamaNR->m_nSigamaNRBound[tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[1];
		g_pSigamaNR->m_nVariance_TH[0][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[2];
		g_pSigamaNR->m_nVariance_TH[1][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[3];
		g_pSigamaNR->m_nVariance_TH[2][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[4];
		g_pSigamaNR->m_nVariance_TH[3][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[5];
		g_pSigamaNR->m_nVariance_TH[4][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[6];
		g_pSigamaNR->m_nVariance_TH[5][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[7];
		g_pSigamaNR->m_nVariance_TH[6][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[8];
		g_pSigamaNR->m_nMotion_TH[0][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[9];
		g_pSigamaNR->m_nMotion_TH[1][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[10];
		g_pSigamaNR->m_nMotion_TH[2][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[11];
		g_pSigamaNR->m_nMotion_TH[3][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[12];
		g_pSigamaNR->m_nMotion_TH[4][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[13];
		g_pSigamaNR->m_nMotion_TH[5][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[14];
		g_pSigamaNR->m_nMotion_TH[6][tabidx] = m_nrdata.nr_table[tabidx].Sigma_nr.variance_th[15];
	}
	
	SetDlgItem();
	ResetComboMapSrc();
}

