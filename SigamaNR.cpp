/*
*SPDX-FileContributor:  SigamaNR implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "SigamaNR.h"
#include "NoiseReductionDlg.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
#define K6 "k6"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

SigamaNR *g_pSigamaNR;
extern CNoiseReductionDlg *g_pNoiseReduction; //NR_TAB_SEL_NR
extern CFrmConnect *g_CFrmConnect;

/////////////////////////////////////////////////////////////////////////////
// SigamaNR dialog


SigamaNR::SigamaNR(CWnd* pParent /*=NULL*/)
	: CDialog(SigamaNR::IDD, pParent)
{
	//{{AFX_DATA_INIT(SigamaNR)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	int i, j;
	
	g_pSigamaNR = (SigamaNR *)this;
	m_bSigamaNRSync = FALSE;
	InitialMapSrcIndex(m_byNRSrcIndex);
	m_nNRMapSrcSel = MAP_SRC_DTV_SD;
	m_nNRMapIdxSel = m_byNRSrcIndex[m_nNRMapSrcSel];

	for(i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_nOperate[i] = 0;
		m_nSigamaNRMode[i] = 0;
		for(j = 0; j < STRENGTH_MAX; j++)
		{
			m_nRegionData[j][i].bTemporal = 1;
			m_nRegionData[j][i].bVMotScale = 2;
		}
		m_nRegionData[STRENGTH_WEAK][i].bVarScale = 2;
		m_nRegionData[STRENGTH_NORMAL][i].bVarScale = 8;
		m_nRegionData[STRENGTH_STRONG][i].bVarScale = 10;
		m_nRegionData[STRENGTH_WEAK][i].bGain= 4;
		m_nRegionData[STRENGTH_NORMAL][i].bGain= 5;
		m_nRegionData[STRENGTH_STRONG][i].bGain= 6;
		m_nRegionData[STRENGTH_WEAK][i].bVRefScale = 4;
		m_nRegionData[STRENGTH_NORMAL][i].bVRefScale = 4;
		m_nRegionData[STRENGTH_STRONG][i].bVRefScale = 2;
		//complexity level
		m_nComplexityLevel[i].bLowTH = 0xa;
		m_nComplexityLevel[i].bMiddleTH = 0x3c;
		m_nComplexityLevel[i].bHighTH = 0xff;
		m_nAdaptiveStaticTH[i].bComplexScale = 7;
		//adaptive static th
		m_nAdaptiveStaticTH[i].bWeak = 0xff;
		m_nAdaptiveStaticTH[i].bNormal = 0xff;
		m_nAdaptiveStaticTH[i].bStrong = 0xff;
		m_nAdaptiveStaticTH[i].bLowNoiseTH = 0xa;
		m_nAdaptiveStaticTH[i].bStaticTH = 0x5;
		m_nAdaptiveStaticTH[i].bDetailTH = 0x64;
		m_nAdaptiveStaticTH[i].bVarScale = 8;
		m_nAdaptiveStaticTH[i].bDetailScale = 10;

		//post-tnr gain
		m_nPostTNRGain[i].bWeak = 4;
		m_nPostTNRGain[i].bNormal = 4;
		m_nPostTNRGain[i].bStrong = 2;

		//variance upper bound
		m_nVarianceUpperBound[i].bWeak[0] = 0xffff;
		m_nVarianceUpperBound[i].bWeak[1] = 0xffff;
		m_nVarianceUpperBound[i].bNormal[0] = 0xffff;
		m_nVarianceUpperBound[i].bNormal[1] = 0xffff;
		m_nVarianceUpperBound[i].bStrong[0] = 0xffff;
		m_nVarianceUpperBound[i].bStrong[1] = 0xffff;

		//base and bound
		m_nSigamaNRBase[i] = 0x19;
		m_nSigamaNRBound[i] = 0x6e;

		m_nVariance_TH[0][i] = 2;
		m_nVariance_TH[1][i] = 5;
		m_nVariance_TH[2][i] = 8;
		m_nVariance_TH[3][i] = 11;
		m_nVariance_TH[4][i] = 14;
		m_nVariance_TH[5][i] = 17;
		m_nVariance_TH[6][i] = 20;

		m_nMotion_TH[0][i] = 5;
		m_nMotion_TH[1][i] = 25;
		m_nMotion_TH[2][i] = 50;
		m_nMotion_TH[3][i] = 100;
		m_nMotion_TH[4][i] = 150;
		m_nMotion_TH[5][i] = 200;
		m_nMotion_TH[6][i] = 250;

		//advanced setting
		m_nSigamaNRMiscCtl[i] = 0;
		
	}
	
}


void SigamaNR::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SigamaNR)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SigamaNR, CDialog)
	//{{AFX_MSG_MAP(SigamaNR)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnBtnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_CURRENT, OnBtnApplyCurrent)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_SIGMANR_ImportValue, OnBTNSIGMAImportValue)
	ON_BN_CLICKED(IDC_BTN_SIGMANR_ExportValue, OnBTNSIGMAExportValue)
	ON_BN_CLICKED(IDC_BUTTON_WRITEXML, OnWriteXml)
	ON_BN_CLICKED(IDC_BUTTON_READXML, OnReadXml)
	ON_BN_CLICKED(IDC_BTN_SIGMANR_ExportValue, OnBTNSIGMAExportValue)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BTB_SIGAMA_NR_SET_INDEX, OnSigamaNrSetIndex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SigamaNR message handlers

void SigamaNR::ApplyToIndex(int srcIdx, int typeIdx)
{
	
	int i;
	BYTE *bOperateSet, *bOperateSetSrc;
	BYTE *bSigamaModeSet, *bSigamaModeSetSrc;
	BYTE *SigamaNRBaseset, *SigamaNRBasesetsrc;
	BYTE *SigamaNRBoundset, *SigamaNRBoundsetsrc;
	BYTE *Variance_THset, *Variance_THsetsrc;
	BYTE *Motion_THset, *Motion_THsetsrc;
	SigamaNR_Region_Data *SigamaNR_Region_DataSet_weak, *SigamaNR_Region_DataSetSrc_weak;
	SigamaNR_Region_Data *SigamaNR_Region_DataSet_normal, *SigamaNR_Region_DataSetSrc_normal;
	SigamaNR_Region_Data *SigamaNR_Region_DataSet_strong, *SigamaNR_Region_DataSetSrc_strong;
	SigamaNR_Adaptive_Static_TH_Data *SigamaNR_Adaptive_Static_TH_Data_set, *SigamaNR_Adaptive_Static_TH_Data_setsrc;
	SigamaNR_Variance_Upper_Bound_Data *SigamaNR_Variance_Upper_Bound_Data_set, *SigamaNR_Variance_Upper_Bound_Data_setsrc;
	SigamaNR_Complexity_level_Data *ComplexityLevelset, *ComplexityLevelsetsrc;
	SigamaNR_Post_TNR_Gain_Data *PostTNRGainset, *PostTNRGainsetsrc;

	bOperateSetSrc = &m_nOperate[m_nNRMapIdxSel];
	bSigamaModeSetSrc = &m_nSigamaNRMode[m_nNRMapIdxSel];
	SigamaNR_Region_DataSetSrc_weak = &m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel];
	SigamaNR_Region_DataSetSrc_normal = &m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel];
	SigamaNR_Region_DataSetSrc_strong = &m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel];
	SigamaNR_Adaptive_Static_TH_Data_setsrc = &m_nAdaptiveStaticTH[m_nNRMapIdxSel];
	SigamaNR_Variance_Upper_Bound_Data_setsrc = &m_nVarianceUpperBound[m_nNRMapIdxSel];
	ComplexityLevelsetsrc = &m_nComplexityLevel[m_nNRMapIdxSel];
	PostTNRGainsetsrc = &m_nPostTNRGain[m_nNRMapIdxSel];
	SigamaNRBasesetsrc = &m_nSigamaNRBase[m_nNRMapIdxSel];
	SigamaNRBoundsetsrc = &m_nSigamaNRBound[m_nNRMapIdxSel];
	Variance_THsetsrc = &m_nVariance_TH[0][m_nNRMapIdxSel];
	Motion_THsetsrc = &m_nMotion_TH[0][m_nNRMapIdxSel];
	
	if (srcIdx == ID_ALL)
	{
		for (i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
		{
			bOperateSet = &m_nOperate[i];
			bSigamaModeSet = &m_nSigamaNRMode[i];
			SigamaNR_Region_DataSet_weak = &m_nRegionData[STRENGTH_WEAK][i];
			SigamaNR_Region_DataSet_normal = &m_nRegionData[STRENGTH_NORMAL][i];
			SigamaNR_Region_DataSet_strong = &m_nRegionData[STRENGTH_STRONG][i];
			SigamaNR_Adaptive_Static_TH_Data_set = &m_nAdaptiveStaticTH[i];
			SigamaNR_Variance_Upper_Bound_Data_set = &m_nVarianceUpperBound[i];
			ComplexityLevelset = &m_nComplexityLevel[i];
			PostTNRGainset = &m_nPostTNRGain[i];
			SigamaNRBaseset = &m_nSigamaNRBase[i];
			SigamaNRBoundset = &m_nSigamaNRBound[i];
			Variance_THset = &m_nVariance_TH[0][i];
			Motion_THset = &m_nMotion_TH[0][i];
			
			memcpy(bOperateSet, bOperateSetSrc, sizeof(BYTE));
			memcpy(bSigamaModeSet, bSigamaModeSetSrc, sizeof(BYTE));
			memcpy(SigamaNR_Region_DataSet_weak, SigamaNR_Region_DataSetSrc_weak, sizeof(SigamaNR_Region_Data));
			memcpy(SigamaNR_Region_DataSet_normal, SigamaNR_Region_DataSetSrc_normal, sizeof(SigamaNR_Region_Data));
			memcpy(SigamaNR_Region_DataSet_strong, SigamaNR_Region_DataSetSrc_strong, sizeof(SigamaNR_Region_Data));
			memcpy(SigamaNR_Adaptive_Static_TH_Data_set, SigamaNR_Adaptive_Static_TH_Data_setsrc, sizeof(SigamaNR_Adaptive_Static_TH_Data));
			memcpy(SigamaNR_Variance_Upper_Bound_Data_set, SigamaNR_Variance_Upper_Bound_Data_setsrc, sizeof(SigamaNR_Variance_Upper_Bound_Data));
			memcpy(ComplexityLevelset, ComplexityLevelsetsrc, sizeof(SigamaNR_Complexity_level_Data));
			memcpy(PostTNRGainset, PostTNRGainsetsrc, sizeof(SigamaNR_Post_TNR_Gain_Data));
			memcpy(Variance_THset, Variance_THsetsrc, sizeof(BYTE)*9);
			memcpy(Motion_THset, Motion_THsetsrc, sizeof(BYTE)*9);
		}
	}
	else
	{
		bOperateSet = &m_nOperate[srcIdx];
		bSigamaModeSet = &m_nSigamaNRMode[srcIdx];
		SigamaNR_Region_DataSet_weak = &m_nRegionData[STRENGTH_WEAK][srcIdx];
		SigamaNR_Region_DataSet_normal = &m_nRegionData[STRENGTH_NORMAL][srcIdx];
		SigamaNR_Region_DataSet_strong = &m_nRegionData[STRENGTH_STRONG][srcIdx];
		SigamaNR_Adaptive_Static_TH_Data_set = &m_nAdaptiveStaticTH[srcIdx];
		SigamaNR_Variance_Upper_Bound_Data_set = &m_nVarianceUpperBound[srcIdx];
		ComplexityLevelset = &m_nComplexityLevel[srcIdx];
		PostTNRGainset = &m_nPostTNRGain[srcIdx];
		SigamaNRBaseset = &m_nSigamaNRBase[srcIdx];
		SigamaNRBoundset = &m_nSigamaNRBound[srcIdx];
		Variance_THset = &m_nVariance_TH[0][srcIdx];
		Motion_THset = &m_nMotion_TH[0][srcIdx];
		memcpy(bOperateSet, bOperateSetSrc, sizeof(BYTE));
		memcpy(bSigamaModeSet, bSigamaModeSetSrc, sizeof(BYTE));
		memcpy(SigamaNR_Region_DataSet_weak, SigamaNR_Region_DataSetSrc_weak, sizeof(SigamaNR_Region_Data));
		memcpy(SigamaNR_Region_DataSet_normal, SigamaNR_Region_DataSetSrc_normal, sizeof(SigamaNR_Region_Data));
		memcpy(SigamaNR_Region_DataSet_strong, SigamaNR_Region_DataSetSrc_strong, sizeof(SigamaNR_Region_Data));
		memcpy(SigamaNR_Adaptive_Static_TH_Data_set, SigamaNR_Adaptive_Static_TH_Data_setsrc, sizeof(SigamaNR_Adaptive_Static_TH_Data));
		memcpy(SigamaNR_Variance_Upper_Bound_Data_set, SigamaNR_Variance_Upper_Bound_Data_setsrc, sizeof(SigamaNR_Variance_Upper_Bound_Data));
		memcpy(ComplexityLevelset, ComplexityLevelsetsrc, sizeof(SigamaNR_Complexity_level_Data));
		memcpy(PostTNRGainset, PostTNRGainsetsrc, sizeof(SigamaNR_Post_TNR_Gain_Data));
		memcpy(Variance_THset, Variance_THsetsrc, sizeof(BYTE)*9);
		memcpy(Motion_THset, Motion_THsetsrc, sizeof(BYTE)*9);
	}
	
	//if (typeIdx != ID_ALL) break;
	
	SetDlgItem();
	
}

void SigamaNR::OnBtnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	ApplyToIndex(ID_ALL, ID_ALL);
}

void SigamaNR::OnBtnApplyCurrent() 
{
	// TODO: Add your control notification handler code here
	
}

void SigamaNR::OnBtnApplyTo() 
{
	// TODO: Add your control notification handler code here
	
}

BOOL SigamaNR::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szBuf[32];
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_SIGAMA_NR_SRC_INDEX);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		
		if (nCtrlID == IDC_COMBO_SIGAMA_NR_SRC_INDEX )
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nNRMapIdxSel == nSel) break;
			m_nNRMapIdxSel = nSel;
			SetDlgItem();
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync) SetValue(0, nCtrlID);
		}
		else if (nCtrlID == IDC_COMBO_SIGAMA_NR_SRC)
		{
			m_nNRMapSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_SRC_INDEX, m_byNRSrcIndex[m_nNRMapSrcSel]);
			m_nNRMapIdxSel = m_byNRSrcIndex[m_nNRMapSrcSel];
		}
		else if (nCtrlID == IDC_COMBO_SIGAMA_NR_OPERATE)
		{			
			m_nOperate[m_nNRMapIdxSel] = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync) SetValue(0, nCtrlID);
		}
		else if (nCtrlID == IDC_COMBO_SIGMA_NR_MODE)
		{			
			m_nSigamaNRMode[m_nNRMapIdxSel] = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync) SetValue(0, nCtrlID);
		}
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_CHECK_SIGAMANR_SYNC)
		{
			m_bSigamaNRSync = ((CButton*)GetDlgItem(IDC_CHECK_SIGAMANR_SYNC))->GetCheck() ? TRUE : FALSE;
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync) SetValue(0, nCtrlID);
		}
		else if (nCtrlID == IDC_CHECK_WEAK_REGION_TEPORAL)
		{
			g_pSigamaNR->m_nRegionData[0][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = ((CButton*)GetDlgItem(IDC_CHECK_WEAK_REGION_TEPORAL))->GetCheck() ? TRUE : FALSE;
		}
		else if (nCtrlID == IDC_CHECK_NORMAL_REGION_TEPORAL)
		{
			g_pSigamaNR->m_nRegionData[1][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = ((CButton*)GetDlgItem(IDC_CHECK_NORMAL_REGION_TEPORAL))->GetCheck() ? TRUE : FALSE;
		}
		else if (nCtrlID == IDC_CHECK_STRONG_REGION_TEPORAL)
		{
			g_pSigamaNR->m_nRegionData[2][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = ((CButton*)GetDlgItem(IDC_CHECK_STRONG_REGION_TEPORAL))->GetCheck() ? TRUE : FALSE;
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_SIGAMA_NR_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_byNRSrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nNRMapIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_SIGAMA_NR_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_byNRSrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	case EN_CHANGE:	
		switch(nCtrlID)
		{
			case IDC_EDIT1_SIGMANR_MISC_CTL:
				GetDlgItemText(IDC_EDIT1_SIGMANR_MISC_CTL, szBuf, 32);
				 m_nSigamaNRMiscCtl[g_pSigamaNR->m_nNRMapIdxSel] = _tcstoul(szBuf, 0,16);
				LIMIT_RANGE(m_nSigamaNRMiscCtl[g_pSigamaNR->m_nNRMapIdxSel], 0, 63);
				if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync) SetValue(0, nCtrlID);
				break;
		}
		break;
		/*
		
		switch(nCtrlID)
		{
			case IDC_EDIT_WEAK_REGION_VAR_SCALE:
				m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = GetDlgItemInt(IDC_EDIT_WEAK_REGION_VAR_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 15);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_VAR_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
				break;
			case IDC_EDIT_WEAK_REGION_GAIN:
				m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain = GetDlgItemInt(IDC_EDIT_WEAK_REGION_GAIN);
				LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_GAIN))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain);
				break;
			case IDC_EDIT_WEAK_REGION_V_MOT_SCALE:
				m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = GetDlgItemInt(IDC_EDIT_WEAK_REGION_V_MOT_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_V_MOT_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
				break;
			case IDC_EDIT_WEAK_REGION_V_REF_SCALE:
				m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = GetDlgItemInt(IDC_EDIT_WEAK_REGION_V_REF_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_V_REF_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);
				break;

			case IDC_EDIT_NORMAL_REGION_VAR_SCALE:
				m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = GetDlgItemInt(IDC_EDIT_NORMAL_REGION_VAR_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 15);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_VAR_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
				break;
			case IDC_EDIT_NORMAL_REGION_GAIN:
				m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain = GetDlgItemInt(IDC_EDIT_NORMAL_REGION_GAIN);
				LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_GAIN))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain);
				break;
			case IDC_EDIT_NORMAL_REGION_V_MOT_SCALE:
				m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = GetDlgItemInt(IDC_EDIT_NORMAL_REGION_V_MOT_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_V_MOT_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
				break;
			case IDC_EDIT_NORMAL_REGION_V_REF_SCALE:
				m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = GetDlgItemInt(IDC_EDIT_NORMAL_REGION_V_REF_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_V_REF_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);
				break;	

			case IDC_EDIT_STRONG_REGION_VAR_SCALE:
				m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = GetDlgItemInt(IDC_EDIT_STRONG_REGION_VAR_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 15);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_VAR_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
				break;
			case IDC_EDIT_STRONG_REGION_GAIN:
				m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain = GetDlgItemInt(IDC_EDIT_STRONG_REGION_GAIN);
				LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_GAIN))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain);
				break;
			case IDC_EDIT_STRONG_REGION_V_MOT_SCALE:
				m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = GetDlgItemInt(IDC_EDIT_STRONG_REGION_V_MOT_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_V_MOT_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
				break;
			case IDC_EDIT_STRONG_REGION_V_REF_SCALE:
				m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = GetDlgItemInt(IDC_EDIT_STRONG_REGION_V_REF_SCALE);
				LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_V_REF_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);
				break;

			case IDC_EDIT_COMPLEXITY_LEVEL_LOW_TH:
				m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH = GetDlgItemInt(IDC_EDIT_COMPLEXITY_LEVEL_LOW_TH);
				LIMIT_RANGE(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_LOW_TH))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH);
				break;
			case IDC_EDIT_COMPLEXITY_LEVEL_MIDDLE_TH:
				m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH = GetDlgItemInt(IDC_EDIT_COMPLEXITY_LEVEL_MIDDLE_TH);
				LIMIT_RANGE(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_MIDDLE_TH))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH);
				break;
			case IDC_EDIT_COMPLEXITY_LEVEL_HIGH_TH:
				m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH = GetDlgItemInt(IDC_EDIT_COMPLEXITY_LEVEL_HIGH_TH);
				LIMIT_RANGE(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_HIGH_TH))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH);
				break;

			case IDC_EDIT_ADAPTIVE_STATIC_TH_WEAK:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_WEAK);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_WEAK))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_NORMAL:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_NORMAL);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_NORMAL))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_STRONG:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_STRONG);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STRONG))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_LOW_NOISE_TH:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_LOW_NOISE_TH);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_STATIC_TH:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_STATIC_TH);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STATIC_TH))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_TH:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_TH);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH, 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_TH))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_COMPLEX_SCALE:
				m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_COMPLEX_SCALE);
				LIMIT_RANGE(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale, 0, 15);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_COMPLEX_SCALE))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_VAR_SCALE:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_VAR_SCALE);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 15);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_VAR_SCALE))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
				break;
			case IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_SCALE:
				m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale = GetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_SCALE);
				LIMIT_RANGE(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale, 0, 15);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_SCALE))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale);
				break;
			case IDC_EDIT_POST_TNR_GAIN_WEAK:
				m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak = GetDlgItemInt(IDC_EDIT_POST_TNR_GAIN_WEAK);
				LIMIT_RANGE(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_WEAK))->SetScrollPos(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
				break;
			case IDC_EDIT_POST_TNR_GAIN_NORMAL:
				m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal = GetDlgItemInt(IDC_EDIT_POST_TNR_GAIN_NORMAL);
				LIMIT_RANGE(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_NORMAL))->SetScrollPos(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
				break;
			case IDC_EDIT_POST_TNR_GAIN_STRONG:
				m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong = GetDlgItemInt(IDC_EDIT_POST_TNR_GAIN_STRONG);
				LIMIT_RANGE(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong, 0, 8);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_STRONG))->SetScrollPos(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
				break;
			case IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_1:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0] = GetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_1);
				LIMIT_RANGE(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0], 0, 0xffff);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_1))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0]);
				break;
			case IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_2:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1] = GetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_2);
				LIMIT_RANGE(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1], 0, 0xffff);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_2))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1]);
				break;	
			case IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_1:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0] = GetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_1);
				LIMIT_RANGE(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0], 0, 0xffffffff);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_1))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0]);
				break;
			case IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_2:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1] = GetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_2);
				LIMIT_RANGE(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1], 0, 0xffffffff);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_2))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1]);
				break;	
			case IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_1:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0] = GetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_1);
				LIMIT_RANGE(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0], 0, 0xffffffff);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_1))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0]);
				break;
			case IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_2:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1] = GetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_2);
				LIMIT_RANGE(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1], 0, 0xffffffff);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_2))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1]);
				break;	
			case IDC_EDIT_VARIANCE_TH_MOTION_TH_BASE:
				m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_VARIANCE_TH_MOTION_TH_BASE);
				LIMIT_RANGE(m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel], 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BASE))->SetScrollPos(m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel]);
				break;	
			case IDC_EDIT_VARIANCE_TH_MOTION_TH_BOUND:
				m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_VARIANCE_TH_MOTION_TH_BOUND);
				LIMIT_RANGE(m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel], 0, 255);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BOUND))->SetScrollPos(m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel]);
				break;	
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_0:
				m_nVariance_TH[0][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_0);
				LIMIT_RANGE(m_nVariance_TH[0][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			break;
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_1:
				m_nVariance_TH[1][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_1);
				LIMIT_RANGE(m_nVariance_TH[1][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			break;
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_2:
				m_nVariance_TH[2][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_2);
				LIMIT_RANGE(m_nVariance_TH[2][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			break;
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_3:
				m_nVariance_TH[3][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_3);
				LIMIT_RANGE(m_nVariance_TH[3][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			break;
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_4:
				m_nVariance_TH[4][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_4);
				LIMIT_RANGE(m_nVariance_TH[4][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			break;
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_5:
				m_nVariance_TH[5][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_5);
				LIMIT_RANGE(m_nVariance_TH[5][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			break;
			case IDC_EDIT_SIGAMA_NR_VARIANCE_TH_6:
				m_nVariance_TH[6][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_6);
				LIMIT_RANGE(m_nVariance_TH[6][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_0:
				m_nMotion_TH[0][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_0);
				LIMIT_RANGE(m_nMotion_TH[0][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_1:
				m_nMotion_TH[1][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_1);
				LIMIT_RANGE(m_nMotion_TH[1][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_2:
				m_nMotion_TH[2][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_2);
				LIMIT_RANGE(m_nMotion_TH[2][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_3:
				m_nMotion_TH[3][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_3);
				LIMIT_RANGE(m_nMotion_TH[3][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_4:
				m_nMotion_TH[4][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_4);
				LIMIT_RANGE(m_nMotion_TH[4][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_5:
				m_nMotion_TH[5][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_5);
				LIMIT_RANGE(m_nMotion_TH[5][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;
			case IDC_EDIT_SIGAMA_NR_MOTION_6:
				m_nMotion_TH[6][m_nNRMapIdxSel] = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_6);
				LIMIT_RANGE(m_nMotion_TH[6][m_nNRMapIdxSel], 0, 255);
				OnPaint();
				break;	
		}*/
		break;
	default:
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void SigamaNR::OnSetValue() 
{
	if (g_bThreadRunning) return;

 	if (!g_CFrmConnect->m_bTvConnect)
 	{
 		AfxMessageBox("Please connect TV first.");
 		return;
	}

	SetValue(ID_ALL,0);
}
void SigamaNR::SetValue(int nID, int nItem)
{
	m_SigmaNrReg.nr_para.operate = m_nOperate[m_nNRMapIdxSel];
	m_SigmaNrReg.nr_para.mode = m_nSigamaNRMode[m_nNRMapIdxSel];
	m_SigmaNrReg.nr_para.misc_ctrl = m_nSigamaNRMiscCtl[m_nNRMapIdxSel];
	for(int modeidx = 0; modeidx < 3;modeidx++)
	{
		m_SigmaNrReg.mode[modeidx].bTemporal = m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bTemporal;
		m_SigmaNrReg.mode[modeidx].bVarScale = m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bVarScale;
		m_SigmaNrReg.mode[modeidx].bFilGain = m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bGain;
		m_SigmaNrReg.mode[modeidx].bVMotScale = m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale;
		m_SigmaNrReg.mode[modeidx].bVRefScale = m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale;
		if(modeidx == 0) m_SigmaNrReg.mode[modeidx].bPostGain = m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak;
		else if(modeidx == 1) m_SigmaNrReg.mode[modeidx].bPostGain = m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal;
		else if(modeidx == 2) m_SigmaNrReg.mode[modeidx].bPostGain = m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong;
	}
	memcpy(&m_SigmaNrReg.complexity_level,&m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel],sizeof(SigamaNR_Complexity_level_Data));
	memcpy(&m_SigmaNrReg.adaptive_static,&m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel],sizeof(SigamaNR_Adaptive_Static_TH_Data));
	memcpy(&m_SigmaNrReg.upper_bound,&m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel],sizeof(SigamaNR_Variance_Upper_Bound_Data));
	m_SigmaNrReg.variance_th.base = m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.bound = m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_0 =  m_nVariance_TH[0][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_1 =  m_nVariance_TH[1][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_2 =  m_nVariance_TH[2][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_3 =  m_nVariance_TH[3][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_4 =  m_nVariance_TH[4][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_5 =  m_nVariance_TH[5][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.variance_th_6 =  m_nVariance_TH[6][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_0 =  m_nMotion_TH[0][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_1 =  m_nMotion_TH[1][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_2 =  m_nMotion_TH[2][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_3 =  m_nMotion_TH[3][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_4 =  m_nMotion_TH[4][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_5 =  m_nMotion_TH[5][m_nNRMapIdxSel];
	m_SigmaNrReg.variance_th.motion_th_6 =  m_nMotion_TH[6][m_nNRMapIdxSel];
	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_SigmaNR, BSL_CMD_WRITE_TUNING_MODULE, &m_SigmaNrReg, sizeof(SigmaNR_Reg));
	if (!bRet)
	{
		AfxMessageBox("Write SigmaNR Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write SigmaNR Parameter Successed");
	}
}
/*
void SigamaNR::SetValue(int nID, int nItem)
{
	if (nItem == IDC_COMBO_SIGAMA_NR_OPERATE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_OPERATE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_OPERATE_ADDRESS)&0xfc)+m_nOperate[m_nNRMapIdxSel]);
	}

	if (nItem == IDC_COMBO_SIGMA_NR_MODE || nID == ID_ALL)
	{
		if(m_nSigamaNRMode[m_nNRMapIdxSel] < 5)
		{
			g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_OPERATE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_OPERATE_ADDRESS)&0x0f)+(m_nSigamaNRMode[m_nNRMapIdxSel]<<4));
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_OPERATE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_OPERATE_ADDRESS)&0x0f)+((m_nSigamaNRMode[m_nNRMapIdxSel]+1)<<4));
		}
	}

	//weak region
	if (nItem == IDC_CHECK_WEAK_REGION_TEPORAL || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_WEAK_REGION_TEMPORAL_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_WEAK_REGION_TEMPORAL_ADDRESS)&0xfe)+m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bTemporal);
	}
	if (nItem == IDC_SCROLLBAR_WEAK_REGION_VAR_SCALE || nItem ==  IDC_EDIT_WEAK_REGION_VAR_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS)&0xf0)+m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	}
	if (nItem == IDC_SCROLLBAR_WEAK_REGION_GAIN || nItem ==  IDC_EDIT_WEAK_REGION_GAIN || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS)&0x0f)+(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain <<4));
	}
	if (nItem == IDC_SCROLLBAR_WEAK_REGION_V_MOT_SCALE || nItem ==  IDC_EDIT_WEAK_REGION_V_MOT_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS)&0xf0)+m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	}
	if (nItem == IDC_EDIT_WEAK_REGION_V_REF_SCALE || nItem ==  IDC_EDIT_WEAK_REGION_V_REF_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS)&0x0f)+(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale<<4));
	}

	//normal region
	if (nItem == IDC_CHECK_NORMAL_REGION_TEPORAL || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_NORMAL_REGION_TEMPORAL_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_NORMAL_REGION_TEMPORAL_ADDRESS)&0xfe)+m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bTemporal);
	}
	if (nItem == IDC_SCROLLBAR_NORMAL_REGION_VAR_SCALE || nItem ==  IDC_EDIT_NORMAL_REGION_VAR_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS)&0xf0)+m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	}
	if (nItem == IDC_SCROLLBAR_NORMAL_REGION_GAIN || nItem ==  IDC_EDIT_NORMAL_REGION_GAIN || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS)&0x0f)+(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain <<4));
	}
	if (nItem == IDC_SCROLLBAR_NORMAL_REGION_V_MOT_SCALE || nItem ==  IDC_EDIT_NORMAL_REGION_V_MOT_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS)&0xf0)+m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	}
	if (nItem == IDC_EDIT_NORMAL_REGION_V_REF_SCALE || nItem ==  IDC_EDIT_NORMAL_REGION_V_REF_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS)&0x0f)+(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale<<4));
	}

	//strong region
	if (nItem == IDC_CHECK_STRONG_REGION_TEPORAL || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_STRONG_REGION_TEMPORAL_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_STRONG_REGION_TEMPORAL_ADDRESS)&0xfe)+m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bTemporal);
	}
	if (nItem == IDC_SCROLLBAR_STRONG_REGION_VAR_SCALE || nItem ==  IDC_EDIT_STRONG_REGION_VAR_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS,(g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS)&0xf0)+m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	}
	if (nItem == IDC_SCROLLBAR_STRONG_REGION_GAIN || nItem ==  IDC_EDIT_STRONG_REGION_GAIN || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS)&0x0f)+(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain <<4));
	}
	if (nItem == IDC_SCROLLBAR_STRONG_REGION_V_MOT_SCALE || nItem ==  IDC_EDIT_STRONG_REGION_V_MOT_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS)&0xf0)+m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	}
	if (nItem == IDC_SCROLLBAR_STRONG_REGION_V_REF_SCALE || nItem ==  IDC_EDIT_STRONG_REGION_V_REF_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS)&0x0f)+(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale<<4));
	}

	//complexity level
	if (nItem == IDC_SCROLLBAR_COMPLEXITY_LEVEL_LOW_TH || nItem == IDC_EDIT_COMPLEXITY_LEVEL_LOW_TH || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_COMPLEXITY_LEVEL_LOW_TH_ADDRESS, m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH);
	}
	if (nItem == IDC_SCROLLBAR_COMPLEXITY_LEVEL_MIDDLE_TH || nItem == IDC_EDIT_COMPLEXITY_LEVEL_MIDDLE_TH || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_COMPLEXITY_LEVEL_MIDDLE_TH_ADDRESS, m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH);
	}
	if (nItem == IDC_SCROLLBAR_COMPLEXITY_LEVEL_HIGH_TH || nItem == IDC_EDIT_COMPLEXITY_LEVEL_HIGH_TH || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_COMPLEXITY_LEVEL_HIGH_TH_ADDRESS, m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH);
	}

	//adaptive static th
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_WEAK || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_WEAK || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_WEAK_ADDRESS, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_NORMAL || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_NORMAL || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_NORMAL_ADDRESS, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STRONG || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_STRONG || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_STRONG_ADDRESS, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_LOW_NOISE_TH || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH_ADDRESS, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STATIC_TH || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_STATIC_TH || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_STATIC_TH_ADDRESS, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_TH || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_TH || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_TH_ADDRESS, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_COMPLEX_SCALE || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_COMPLEX_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS)&0xf0)+m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale);
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_VAR_SCALE || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_VAR_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS)&0x0f)+(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale<<4));
	}
	if (nItem == IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_SCALE || nItem == IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_SCALE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_SCALE_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_SCALE_ADDRESS)&0xf0)+m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale);
	}

	//post-tnr gain
	if (nItem == IDC_SCROLLBAR_POST_TNR_GAIN_WEAK || nItem == IDC_EDIT_POST_TNR_GAIN_WEAK || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_POST_TNR_GAIN_WEAK_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_POST_TNR_GAIN_WEAK_ADDRESS)&0xf0)+m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
	}
	if (nItem == IDC_SCROLLBAR_POST_TNR_GAIN_NORMAL || nItem == IDC_EDIT_POST_TNR_GAIN_NORMAL || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_POST_TNR_GAIN_NORMAL_ADDRESS,  (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_POST_TNR_GAIN_NORMAL_ADDRESS)&0xf0)+m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
	}
	if (nItem == IDC_SCROLLBAR_POST_TNR_GAIN_STRONG || nItem == IDC_EDIT_POST_TNR_GAIN_STRONG || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_POST_TNR_GAIN_STRONG_ADDRESS,  (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_POST_TNR_GAIN_STRONG_ADDRESS)&0xf0)+m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
	}

	//variance upper bound
	if (nItem == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_1 || nItem == IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS, (g_CFrmConnect->ReadRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS)&0xffff0000)+m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0]);
	}
	if (nItem == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_2 || nItem == IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS, (g_CFrmConnect->ReadRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS)&0x0000ffff)+(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1]<<16));
	}

	if (nItem == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_1 || nItem == IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS, (g_CFrmConnect->ReadRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS)&0xffff0000)+m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0]);
	}
	if (nItem == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_2 || nItem == IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS,(g_CFrmConnect->ReadRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS)&0x0000ffff)+(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1]<<16));
	}

	if (nItem == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_1 || nItem == IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_STRONG_ADDRESS, (g_CFrmConnect->ReadRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS)&0xffff0000)+m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0]);
	}
	if (nItem == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_2 || nItem == IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_STRONG_ADDRESS, (g_CFrmConnect->ReadRegByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS)&0x0000ffff)+(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1]<<16));
	}

	//base & bound
	if (nItem == IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BASE || nItem == IDC_EDIT_VARIANCE_TH_MOTION_TH_BASE || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_MOTION_TH_BASE_ADDRESS, m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel]);
	}
	if (nItem == IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BOUND || nItem == IDC_EDIT_VARIANCE_TH_MOTION_TH_BOUND || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_MOTION_TH_BOUND_ADDRESS, m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel]);
	}

	//variance th &  motion th
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_0 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_1_ADDRESS, m_nVariance_TH[0][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_2_ADDRESS, m_nVariance_TH[1][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_3_ADDRESS, m_nVariance_TH[2][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_3 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_4_ADDRESS, m_nVariance_TH[3][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_4 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_5_ADDRESS, m_nVariance_TH[4][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_5 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_6_ADDRESS, m_nVariance_TH[5][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_VARIANCE_TH_6 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_VARIANCE_TH_7_ADDRESS, m_nVariance_TH[6][m_nNRMapIdxSel]);
	}

	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_0 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_1_ADDRESS, m_nMotion_TH[0][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_2_ADDRESS, m_nMotion_TH[1][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_3_ADDRESS, m_nMotion_TH[2][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_3 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_4_ADDRESS, m_nMotion_TH[3][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_4 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_5_ADDRESS, m_nMotion_TH[4][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_5 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_6_ADDRESS, m_nMotion_TH[5][m_nNRMapIdxSel]);
	}
	if (nItem == IDC_EDIT_SIGAMA_NR_MOTION_6 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MOTION_TH_7_ADDRESS, m_nMotion_TH[6][m_nNRMapIdxSel]);
	}

	if (nItem == IDC_EDIT1_SIGMANR_MISC_CTL || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SIGAMA_NR_MISC_CTL_ADDRESS, (g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MISC_CTL_ADDRESS)&0xc0) + m_nSigamaNRMiscCtl[m_nNRMapIdxSel]);
	}
}
*/

void SigamaNR::OnGetValue() 
{
	if (g_bThreadRunning) return;
	CMemDCEx MemDC_IDC_FRAME_SIGAMA_NR(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));

 	if (!g_CFrmConnect->m_bTvConnect)
 	{
 		AfxMessageBox("Please connect TV first.");
 		return;
 	}
	GetValue();
	SetDlgItem();

	DrawBG(MemDC_IDC_FRAME_SIGAMA_NR);
	DrawFG(MemDC_IDC_FRAME_SIGAMA_NR);
}

void SigamaNR::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_SigmaNR, BSL_CMD_READ_TUNING_MODULE, &m_SigmaNrReg, sizeof(SigmaNR_Reg));
	if (nRet != sizeof(SigmaNR_Reg))
	{
		AfxMessageBox("Read SigamaNR parameter Failed!");
		return;
	}
	else
	{
		AfxMessageBox("Read SigamaNR parameter Successed!");
	}
	m_nOperate[m_nNRMapIdxSel] = m_SigmaNrReg.nr_para.operate;
	m_nSigamaNRMode[m_nNRMapIdxSel] = m_SigmaNrReg.nr_para.mode;
	m_nSigamaNRMiscCtl[m_nNRMapIdxSel] = m_SigmaNrReg.nr_para.misc_ctrl;
	for(int modeidx = 0; modeidx < 3;modeidx++)
	{
		m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = m_SigmaNrReg.mode[modeidx].bTemporal;
		m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = m_SigmaNrReg.mode[modeidx].bVarScale;
		m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bGain = m_SigmaNrReg.mode[modeidx].bFilGain;
		m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = m_SigmaNrReg.mode[modeidx].bVMotScale;
		m_nRegionData[modeidx][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = m_SigmaNrReg.mode[modeidx].bVRefScale;
		if(modeidx == 0) m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak = m_SigmaNrReg.mode[modeidx].bPostGain;
		else if(modeidx == 1) m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal = m_SigmaNrReg.mode[modeidx].bPostGain;
		else if(modeidx == 2) m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong = m_SigmaNrReg.mode[modeidx].bPostGain;
	}
	memcpy(&m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel],&m_SigmaNrReg.complexity_level,sizeof(SigamaNR_Complexity_level_Data));
	memcpy(&m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel],&m_SigmaNrReg.adaptive_static,sizeof(SigamaNR_Adaptive_Static_TH_Data));
	memcpy(&m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel],&m_SigmaNrReg.upper_bound,sizeof(SigamaNR_Variance_Upper_Bound_Data));
	m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.base;
	m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.bound;
	m_nVariance_TH[0][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_0;
	m_nVariance_TH[1][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_1;
	m_nVariance_TH[2][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_2;
	m_nVariance_TH[3][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_3;
	m_nVariance_TH[4][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_4;
	m_nVariance_TH[5][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_5;
	m_nVariance_TH[6][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.variance_th_6;
	m_nMotion_TH[0][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_0;
	m_nMotion_TH[1][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_1;
	m_nMotion_TH[2][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_2;
	m_nMotion_TH[3][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_3;
	m_nMotion_TH[4][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_4;
	m_nMotion_TH[5][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_5;
	m_nMotion_TH[6][m_nNRMapIdxSel] = m_SigmaNrReg.variance_th.motion_th_6;
}

/*
void SigamaNR::GetValue()
{
	m_nOperate[g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_OPERATE_ADDRESS, 0, 1);

	if((g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_OPERATE_ADDRESS, 4, 7)>>4) != 0)
	{
		if((g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_OPERATE_ADDRESS, 4, 7)>>4) <= 5)
		{
			m_nSigamaNRMode[g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_OPERATE_ADDRESS, 4, 7)>>4;
		}
		else
		{
			m_nSigamaNRMode[g_pSigamaNR->m_nNRMapIdxSel] = (g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_OPERATE_ADDRESS, 4, 7)>>4) - 1;
		}
	}

	//weak region
	m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_WEAK_REGION_TEMPORAL_ADDRESS, 0, 0);
	m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS, 0, 3);
	m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS, 4, 7)>>4;
	m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS, 0, 3);
	m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS, 4, 7)>>4;

	//normal region
	m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_NORMAL_REGION_TEMPORAL_ADDRESS, 0, 0);
	m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS, 0, 3);
	m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS, 4, 7)>>4;
	m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS, 0, 3);
	m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS, 4, 7)>>4;

	//strong region
	m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bTemporal = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_STRONG_REGION_TEMPORAL_ADDRESS, 0, 0);
	m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS, 0, 3);
	m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS, 4, 7)>>4;
	m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS, 0, 3);
	m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS, 4, 7)>>4;

	//Complexity level
	m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_COMPLEXITY_LEVEL_LOW_TH_ADDRESS);	
	m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_COMPLEXITY_LEVEL_MIDDLE_TH_ADDRESS);
	m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_COMPLEXITY_LEVEL_HIGH_TH_ADDRESS);
	m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS, 0, 3);

	//Adaptive Static TH
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_WEAK_ADDRESS);	
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_NORMAL_ADDRESS);
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_STRONG_ADDRESS);
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH_ADDRESS);
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_STATIC_TH_ADDRESS);
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_TH_ADDRESS);
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS, 4, 7)>>4;
	m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_SCALE_ADDRESS) & 0x0f;

	//Post_TNR Gain
	m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_POST_TNR_GAIN_WEAK_ADDRESS, 0, 3);	
	m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_POST_TNR_GAIN_NORMAL_ADDRESS, 0, 3);
	m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_POST_TNR_GAIN_STRONG_ADDRESS, 0, 3);

	//variance upper bound
	m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS, 0, 15);	
	m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS, 16, 31)>>16;
	m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS, 0, 15);
	m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS, 16, 31)>>16;
	m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_STRONG_ADDRESS, 0, 15);
	m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1] = g_CFrmConnect->ReadMaskByAddr(SIGAMA_NR_VARIANCE_UPPER_BOUND_STRONG_ADDRESS, 16, 31)>>16;
	m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_MOTION_TH_BASE_ADDRESS);
	m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_MOTION_TH_BOUND_ADDRESS);

	//Variance TH
	m_nVariance_TH[0][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_1_ADDRESS);
	m_nVariance_TH[1][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_2_ADDRESS);
	m_nVariance_TH[2][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_3_ADDRESS);
	m_nVariance_TH[3][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_4_ADDRESS);
	m_nVariance_TH[4][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_5_ADDRESS);
	m_nVariance_TH[5][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_6_ADDRESS);
	m_nVariance_TH[6][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_VARIANCE_TH_7_ADDRESS);

	//Motion TH
	m_nMotion_TH[0][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_1_ADDRESS);
	m_nMotion_TH[1][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_2_ADDRESS);
	m_nMotion_TH[2][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_3_ADDRESS);
	m_nMotion_TH[3][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_4_ADDRESS);
	m_nMotion_TH[4][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_5_ADDRESS);
	m_nMotion_TH[5][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_6_ADDRESS);
	m_nMotion_TH[6][g_pSigamaNR->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MOTION_TH_7_ADDRESS);

	//advanced setting
	m_nSigamaNRMiscCtl[m_nNRMapIdxSel] = g_CFrmConnect->ReadByteByAddr(SIGAMA_NR_MISC_CTL_ADDRESS)&0x3f;
}
*/
void SigamaNR::SetDlgItem()
{
	char szText[32];
	((CComboBox*)GetDlgItem(IDC_COMBO_SIGAMA_NR_OPERATE))->SetCurSel(m_nOperate[m_nNRMapIdxSel]);

	//weak region
	((CButton*)GetDlgItem(IDC_CHECK_WEAK_REGION_TEPORAL))->SetCheck(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bTemporal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_VAR_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	SetDlgItemInt(IDC_EDIT_WEAK_REGION_VAR_SCALE, m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_GAIN))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain);
	SetDlgItemInt(IDC_EDIT_WEAK_REGION_GAIN, m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_V_MOT_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	SetDlgItemInt(IDC_EDIT_WEAK_REGION_V_MOT_SCALE, m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_V_REF_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);
	SetDlgItemInt(IDC_EDIT_WEAK_REGION_V_REF_SCALE, m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);

	//normal region
	((CButton*)GetDlgItem(IDC_CHECK_NORMAL_REGION_TEPORAL))->SetCheck(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bTemporal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_VAR_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	SetDlgItemInt(IDC_EDIT_NORMAL_REGION_VAR_SCALE, m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_GAIN))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain);
	SetDlgItemInt(IDC_EDIT_NORMAL_REGION_GAIN, m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_V_MOT_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	SetDlgItemInt(IDC_EDIT_NORMAL_REGION_V_MOT_SCALE, m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_V_REF_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);
	SetDlgItemInt(IDC_EDIT_NORMAL_REGION_V_REF_SCALE, m_nRegionData[STRENGTH_NORMAL][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);

	//strong region
	((CButton*)GetDlgItem(IDC_CHECK_STRONG_REGION_TEPORAL))->SetCheck(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bTemporal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_VAR_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	SetDlgItemInt(IDC_EDIT_STRONG_REGION_VAR_SCALE, m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_GAIN))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain);
	SetDlgItemInt(IDC_EDIT_STRONG_REGION_GAIN, m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_V_MOT_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	SetDlgItemInt(IDC_EDIT_STRONG_REGION_V_MOT_SCALE, m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVMotScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_V_REF_SCALE))->SetScrollPos(m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);
	SetDlgItemInt(IDC_EDIT_STRONG_REGION_V_REF_SCALE, m_nRegionData[STRENGTH_STRONG][g_pSigamaNR->m_nNRMapIdxSel].bVRefScale);

	//complexity level
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_LOW_TH))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH);
	SetDlgItemInt(IDC_EDIT_COMPLEXITY_LEVEL_LOW_TH, m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bLowTH);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_MIDDLE_TH))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH);
	SetDlgItemInt(IDC_EDIT_COMPLEXITY_LEVEL_MIDDLE_TH, m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bMiddleTH);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_HIGH_TH))->SetScrollPos(m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH);
	SetDlgItemInt(IDC_EDIT_COMPLEXITY_LEVEL_HIGH_TH, m_nComplexityLevel[g_pSigamaNR->m_nNRMapIdxSel].bHighTH);

	//adaptive static th
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_WEAK))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_WEAK, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_NORMAL))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_NORMAL, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STRONG))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_STRONG, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_LOW_NOISE_TH, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bLowNoiseTH);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STATIC_TH))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_STATIC_TH, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bStaticTH);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_TH))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_TH, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailTH);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_COMPLEX_SCALE))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_COMPLEX_SCALE, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bComplexScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_VAR_SCALE))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_VAR_SCALE, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bVarScale);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_SCALE))->SetScrollPos(m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale);
	SetDlgItemInt(IDC_EDIT_ADAPTIVE_STATIC_TH_DETAIL_SCALE, m_nAdaptiveStaticTH[g_pSigamaNR->m_nNRMapIdxSel].bDetailScale);

	//post-tnr gain
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_WEAK))->SetScrollPos(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
	SetDlgItemInt(IDC_EDIT_POST_TNR_GAIN_WEAK, m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bWeak);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_NORMAL))->SetScrollPos(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
	SetDlgItemInt(IDC_EDIT_POST_TNR_GAIN_NORMAL, m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bNormal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_STRONG))->SetScrollPos(m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong);
	SetDlgItemInt(IDC_EDIT_POST_TNR_GAIN_STRONG, m_nPostTNRGain[g_pSigamaNR->m_nNRMapIdxSel].bStrong);

	//variance upper bound
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_1))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_1, m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_2))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_WEAK_2, m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_1))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_1, m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_2))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_NORMAL_2, m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_1))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_1, m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_2))->SetScrollPos(m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_UPPER_BOUND_STRONG_2, m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1]);

	//base & bound
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BASE))->SetScrollPos(m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_TH_MOTION_TH_BASE, m_nSigamaNRBase[g_pSigamaNR->m_nNRMapIdxSel]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BOUND))->SetScrollPos(m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_VARIANCE_TH_MOTION_TH_BOUND, m_nSigamaNRBound[g_pSigamaNR->m_nNRMapIdxSel]);

	//motion th & variance th
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_0, m_nVariance_TH[0][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_0, m_nMotion_TH[0][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_1, m_nVariance_TH[1][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_1, m_nMotion_TH[1][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_2, m_nVariance_TH[2][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_2, m_nMotion_TH[2][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_3, m_nVariance_TH[3][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_3, m_nMotion_TH[3][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_4, m_nVariance_TH[4][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_4, m_nMotion_TH[4][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_5, m_nVariance_TH[5][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_5, m_nMotion_TH[5][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_6, m_nVariance_TH[6][m_nNRMapIdxSel]);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_6, m_nMotion_TH[6][m_nNRMapIdxSel]);

	//advanced setting
	sprintf_s(szText, "%.2x", m_nSigamaNRMiscCtl[m_nNRMapIdxSel]);
	SetDlgItemText(IDC_EDIT1_SIGMANR_MISC_CTL, szText);

}

void SigamaNR::InitSigamaNRComboBox()
{
	CComboBox* pCombo_operate = (CComboBox*)GetDlgItem(IDC_COMBO_SIGAMA_NR_OPERATE);
	CComboBox *pCombo_mode = (CComboBox*)GetDlgItem(IDC_COMBO_SIGMA_NR_MODE);
	
	pCombo_operate->ResetContent();
	pCombo_operate->InsertString(0,"OFF");
	pCombo_operate->InsertString(1,"Enable");
	pCombo_operate->InsertString(2,"Debug");
	pCombo_operate->SetCurSel(m_nOperate[m_nNRMapIdxSel]);

	pCombo_mode->ResetContent();
	pCombo_mode->InsertString(0,"Normal");
	pCombo_mode->InsertString(1,"Force weak");
	pCombo_mode->InsertString(2,"Force median");
	pCombo_mode->InsertString(3,"Force strong");
	pCombo_mode->InsertString(4,"Strength level");
	pCombo_mode->InsertString(5,"Complexity level");
	pCombo_mode->InsertString(6,"Detail det");
	pCombo_mode->InsertString(7,"Motion det");
	pCombo_mode->InsertString(8,"Static det");
	pCombo_mode->InsertString(9,"Adaptive Static det");
	pCombo_mode->InsertString(10,"NR region");
	pCombo_mode->InsertString(11,"High noise");
	pCombo_mode->InsertString(12,"Force TNR");
	pCombo_mode->InsertString(13,"Reference data");
	pCombo_mode->InsertString(14,"Current data");
	pCombo_mode->SetCurSel(m_nSigamaNRMode[m_nNRMapIdxSel]);
}

BOOL SigamaNR::OnInitDialog() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_SIGAMA_NR_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_SIGAMA_NR_SRC_INDEX);
	GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH)->GetWindowRect(&m_rectSigama_NR);
	this->ScreenToClient(&m_rectSigama_NR);

	
	m_nPtSel=0;
	InitialComboMapSrc(pCombo, m_byNRSrcIndex, TRUE);
	pCombo->SetCurSel(m_nNRMapSrcSel);

	InitialComboMapSrcIndex(pComboSrcIndex, m_byNRSrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nNRMapIdxSel);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_SRC_INDEX, m_byNRSrcIndex[m_nNRMapSrcSel]);
	m_bMouseDownSigamaNR = FALSE;
	InitSigamaNRComboBox();
	//weak region
	((CButton*)GetDlgItem(IDC_CHECK_WEAK_REGION_TEPORAL))->SetCheck(m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bTemporal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_V_MOT_SCALE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WEAK_REGION_V_REF_SCALE))->SetScrollRange(0, 8, TRUE);

	//normal region
	((CButton*)GetDlgItem(IDC_CHECK_NORMAL_REGION_TEPORAL))->SetCheck(m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bTemporal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_V_MOT_SCALE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NORMAL_REGION_V_REF_SCALE))->SetScrollRange(0, 8, TRUE);

	//strong region
	((CButton*)GetDlgItem(IDC_CHECK_STRONG_REGION_TEPORAL))->SetCheck(m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bTemporal);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_V_MOT_SCALE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRONG_REGION_V_REF_SCALE))->SetScrollRange(0, 8, TRUE);

	//complexity level
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_LOW_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_MIDDLE_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_HIGH_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMPLEXITY_LEVEL_HIGH_TH))->SetScrollRange(0, 255, TRUE);

	//adaptive static th
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_WEAK))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_NORMAL))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STRONG))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STATIC_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_COMPLEX_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_SCALE))->SetScrollRange(0, 15, TRUE);

	//post-tnr gain
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_WEAK))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_NORMAL))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_TNR_GAIN_STRONG))->SetScrollRange(0, 8, TRUE);

	//variance upper bound
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_1))->SetScrollRange(0, 65535	, TRUE);  //4294967295
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_2))->SetScrollRange(0, 65535	, TRUE);  //4294967295
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_1))->SetScrollRange(0, 65535, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_2))->SetScrollRange(0, 65535, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_1))->SetScrollRange(0, 65535, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_2))->SetScrollRange(0, 65535, TRUE);

	//base & bound
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BASE))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BOUND))->SetScrollRange(0, 255, TRUE);

	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL SigamaNR::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}

void SigamaNR::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
			
				if(pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_1 || pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_2 ||
					pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_1 || pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_2 ||
					pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_1 || pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_2 )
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
	switch(pScrollBar->GetDlgCtrlID())
	{
		case IDC_SCROLLBAR_WEAK_REGION_VAR_SCALE:
				m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bVarScale = iPos;
				LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bVarScale, 0, 15);
			break;
		case IDC_SCROLLBAR_WEAK_REGION_GAIN:
				m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bGain = iPos;
				LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bGain, 0, 8);
			break;
		case IDC_SCROLLBAR_WEAK_REGION_V_MOT_SCALE:
				 m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bVMotScale = iPos;
				 LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bVMotScale, 0, 8);
			break;
		case IDC_SCROLLBAR_WEAK_REGION_V_REF_SCALE:
				 m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bVRefScale = iPos;
				 LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][m_nNRMapIdxSel].bVRefScale, 0, 8);
			break;
		case IDC_SCROLLBAR_NORMAL_REGION_VAR_SCALE:
				m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bVarScale = iPos;
				LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bVarScale, 0, 15);
			break;
		case IDC_SCROLLBAR_NORMAL_REGION_GAIN:
				m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bGain = iPos;
				LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bGain, 0, 8);
			break;
		case IDC_SCROLLBAR_NORMAL_REGION_V_MOT_SCALE:
				 m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bVMotScale = iPos;
				 LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bVMotScale, 0, 8);
			break;
		case IDC_SCROLLBAR_NORMAL_REGION_V_REF_SCALE:
				 m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bVRefScale = iPos;
				 LIMIT_RANGE(m_nRegionData[STRENGTH_NORMAL][m_nNRMapIdxSel].bVRefScale, 0, 8);
			break;	
		case IDC_SCROLLBAR_STRONG_REGION_VAR_SCALE:
				m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bVarScale = iPos;
				LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bVarScale, 0, 15);
			break;
		case IDC_SCROLLBAR_STRONG_REGION_GAIN:
				m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bGain = iPos;
				LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bGain, 0, 8);
			break;
		case IDC_SCROLLBAR_STRONG_REGION_V_MOT_SCALE:
				 m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bVMotScale = iPos;
				 LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bVMotScale, 0, 8);
			break;
		case IDC_SCROLLBAR_STRONG_REGION_V_REF_SCALE:
				 m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bVRefScale = iPos;
				 LIMIT_RANGE(m_nRegionData[STRENGTH_STRONG][m_nNRMapIdxSel].bVRefScale, 0, 8);
			break;
		case IDC_SCROLLBAR_COMPLEXITY_LEVEL_LOW_TH:
				m_nComplexityLevel[m_nNRMapIdxSel].bLowTH = iPos;
				LIMIT_RANGE(m_nComplexityLevel[m_nNRMapIdxSel].bLowTH , 0, 255);
			break;
		case IDC_SCROLLBAR_COMPLEXITY_LEVEL_MIDDLE_TH:
				m_nComplexityLevel[m_nNRMapIdxSel].bMiddleTH = iPos;
				LIMIT_RANGE(m_nComplexityLevel[m_nNRMapIdxSel].bMiddleTH, 0, 255);
			break;
		case IDC_SCROLLBAR_COMPLEXITY_LEVEL_HIGH_TH:
				m_nComplexityLevel[m_nNRMapIdxSel].bHighTH = iPos;
				LIMIT_RANGE(m_nComplexityLevel[m_nNRMapIdxSel].bHighTH, 0, 255);
			break;	
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_WEAK:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bWeak = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bWeak, 0, 255);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_NORMAL:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bNormal = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bNormal, 0, 255);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STRONG:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bStrong = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bStrong, 0, 255);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bLowNoiseTH = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bLowNoiseTH, 0, 255);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_STATIC_TH:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bStaticTH = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bStaticTH, 0, 255);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_TH:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bDetailTH = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bDetailTH, 0, 255);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_COMPLEX_SCALE:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bComplexScale = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bComplexScale, 0, 15);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_VAR_SCALE:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bVarScale = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bVarScale, 0, 15);
			break;
		case IDC_SCROLLBAR_ADAPTIVE_STATIC_TH_DETAIL_SCALE:
				m_nAdaptiveStaticTH[m_nNRMapIdxSel].bDetailScale = iPos;
				LIMIT_RANGE(m_nAdaptiveStaticTH[m_nNRMapIdxSel].bDetailScale, 0, 15);
			break;
		case IDC_SCROLLBAR_POST_TNR_GAIN_WEAK:
				m_nPostTNRGain[m_nNRMapIdxSel].bWeak = iPos;
				LIMIT_RANGE(m_nPostTNRGain[m_nNRMapIdxSel].bWeak, 0, 8);
			break;
		case IDC_SCROLLBAR_POST_TNR_GAIN_NORMAL:
				m_nPostTNRGain[m_nNRMapIdxSel].bNormal = iPos;
				LIMIT_RANGE(m_nPostTNRGain[m_nNRMapIdxSel].bNormal, 0, 8);
			break;	
		case IDC_SCROLLBAR_POST_TNR_GAIN_STRONG:
				m_nPostTNRGain[m_nNRMapIdxSel].bStrong = iPos;
				LIMIT_RANGE(m_nPostTNRGain[m_nNRMapIdxSel].bStrong, 0, 8);
			break;	
		case IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_1:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[0] = iPos;
			//	LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 65535);
			break;
		case IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_WEAK_2:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bWeak[1] = iPos;
			//	LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 65535);
			break;
		case IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_1:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[0] = iPos;
			//	LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 65535);
			break;
		case IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_NORMAL_2:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bNormal[1] = iPos;
			//	LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 65535);
			break;	
		case IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_1:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[0] = iPos;
			//	LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 65535);
			break;
		case IDC_SCROLLBAR_VARIANCE_UPPER_BOUND_STRONG_2:
				m_nVarianceUpperBound[g_pSigamaNR->m_nNRMapIdxSel].bStrong[1] = iPos;
			//	LIMIT_RANGE(m_nRegionData[STRENGTH_WEAK][g_pSigamaNR->m_nNRMapIdxSel].bVarScale, 0, 65535);
			break;	
		case IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BASE:
				m_nSigamaNRBase[m_nNRMapIdxSel] = iPos;
				LIMIT_RANGE(m_nSigamaNRBase[m_nNRMapIdxSel], 0, 255);
			break;
		case IDC_SCROLLBAR_VARIANCE_TH_MOTION_TH_BOUND:
				m_nSigamaNRBound[m_nNRMapIdxSel] = iPos;
				LIMIT_RANGE(m_nSigamaNRBound[m_nNRMapIdxSel], 0, 255);
			break;
		default:
			break;	
	}

	SetDlgItem();
	//if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync) SetValue(0, pScrollBar->GetDlgCtrlID());
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void SigamaNR::DrawBG(CMemDCEx &MemDC_IDC_FRAME_SIGAMA_NR)
{
	MemDC_IDC_FRAME_SIGAMA_NR.SetBkMode(TRANSPARENT);//(TRANSPARENT);
//	MemDC_IDC_FRAME_PRE_DCTI.SetBkColor(RGB(100,100,100));	
	MemDC_IDC_FRAME_SIGAMA_NR.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC_IDC_FRAME_SIGAMA_NR.SetCoord(-20, -20, 280, 280);
	MemDC_IDC_FRAME_SIGAMA_NR.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y

	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(250, -20), MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(265, 10));
	MemDC_IDC_FRAME_SIGAMA_NR.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	
	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(-13, 255-16), MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(10, 255+16));
	MemDC_IDC_FRAME_SIGAMA_NR.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));


}

void SigamaNR::DrawFG(CMemDCEx &MemDC_IDC_FRAME_SIGAMA_NR)
{
	int i;
	char szText_Y[100];
	
	for (i = 0; i <7; i++)
	{
		MemDC_IDC_FRAME_SIGAMA_NR.EllipseValueEx(m_nVariance_TH[i][m_nNRMapIdxSel], m_nMotion_TH[i][m_nNRMapIdxSel], 1, CONST_COLOR_W, CONST_COLOR_W, 4);

		if(i==0)
		{
			MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(0, 0, m_nVariance_TH[i][m_nNRMapIdxSel], m_nMotion_TH[i][m_nNRMapIdxSel], PS_SOLID, 2, RGB(0,120,120));
		}

		if(i) 
		{
			MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(m_nVariance_TH[i-1][m_nNRMapIdxSel], m_nMotion_TH[i-1][m_nNRMapIdxSel], m_nVariance_TH[i][m_nNRMapIdxSel], m_nMotion_TH[i][m_nNRMapIdxSel], PS_SOLID, 2, RGB(0,120,120));
		}

		switch(i)
		{
			case 0:
				sprintf_s(szText, "6c0f");
				sprintf_s(szText_Y, "6c16");
				break;
			case 1:
				sprintf_s(szText, "6c10");
				sprintf_s(szText_Y, "6c17");
				break;
			case 2:
				sprintf_s(szText, "6c11");
				sprintf_s(szText_Y, "6c18");
				break;
			case 3:
				sprintf_s(szText, "6c12");
				sprintf_s(szText_Y, "6c19");
				break;
			case 4:
				sprintf_s(szText, "6c13");
				sprintf_s(szText_Y, "6c1a");
				break;
			case 5:
				sprintf_s(szText, "6c14");
				sprintf_s(szText_Y, "6c1b");
				break;
			case 6:
				sprintf_s(szText, "6c15");
				sprintf_s(szText_Y, "6c1c");
				MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(m_nVariance_TH[i][m_nNRMapIdxSel], m_nMotion_TH[i][m_nNRMapIdxSel], 280, m_nMotion_TH[i][m_nNRMapIdxSel], PS_SOLID, 2, RGB(0,120,120));
				break;
		}
			rectText.SetRect(MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(-8 +m_nVariance_TH[i][m_nNRMapIdxSel], -8), MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(10 +m_nVariance_TH[i][m_nNRMapIdxSel], 10));
			MemDC_IDC_FRAME_SIGAMA_NR.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf_s(szText, "%d",m_nVariance_TH[i][m_nNRMapIdxSel]);

			rectText.SetRect(MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(-8, m_nMotion_TH[i][m_nNRMapIdxSel]-8), MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(10, m_nMotion_TH[i][m_nNRMapIdxSel]+10));
			MemDC_IDC_FRAME_SIGAMA_NR.DrawColorText(szText_Y,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf_s(szText_Y, "%d",m_nMotion_TH[i][m_nNRMapIdxSel]);
			//rectText.SetRect(MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(((i+1)*31), -8+m_nVariance_TH[i][m_nNRMapIdxSel]), MemDC_IDC_FRAME_SIGAMA_NR.ValueToPoint(((i+1)*31+1), 10+m_nVariance_TH[i][m_nNRMapIdxSel]));
			//MemDC_IDC_FRAME_SIGAMA_NR.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

			//MemDC_IDC_FRAME_SIGAMA_NR.DrawValueColorLine(aPREDCTIx[i], 0, aPREDCTIx[i], aPREDCTIy[i], PS_DOT, 1, RGB(96,96,96));//店絬c_th0	(x0,0)-(x0,y0)
	}//~for
}


void SigamaNR::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CMemDCEx MemDC_IDC_FRAME_SIGAMA_NR(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));
	DrawBG(MemDC_IDC_FRAME_SIGAMA_NR);
	DrawFG(MemDC_IDC_FRAME_SIGAMA_NR);
}

void SigamaNR::SelectPt_Sigama_NR(CPoint point)
{
	
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	
	int i;
	for (i = 0; i < 7; i++)
	{
		if (abs(m_nVariance_TH[i][m_nNRMapIdxSel] -dpoint.x)<dTolerance && abs(m_nMotion_TH[i][m_nNRMapIdxSel]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDownSigamaNR = TRUE;
			break;
		}
	}
}

void SigamaNR::MovePoint(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);

	if (m_bMouseDownSigamaNR)
	{	
		m_nVariance_TH[m_nPtSel][m_nNRMapIdxSel] = max(0, min(ROUND(dpoint.x), 255));
		m_nMotion_TH[m_nPtSel][m_nNRMapIdxSel] = max(0, min(ROUND(dpoint.y), 255));	
		CMemDCEx MemDC_IDC_FRAME_SIGAMA_NR(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));
		DrawBG(MemDC_IDC_FRAME_SIGAMA_NR);
		DrawFG(MemDC_IDC_FRAME_SIGAMA_NR);

		if(m_nPtSel == 0)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_0, m_nVariance_TH[0][m_nNRMapIdxSel]);			
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_0, m_nMotion_TH[0][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_0);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_0);
			}
		}
		else if(m_nPtSel == 1)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_1, m_nVariance_TH[1][m_nNRMapIdxSel]);
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_1, m_nMotion_TH[1][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_1);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_1);
			}
		}
		else if(m_nPtSel == 2)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_2, m_nVariance_TH[2][m_nNRMapIdxSel]);
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_2, m_nMotion_TH[2][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_2);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_2);
			}
		}
		else if(m_nPtSel == 3)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_3, m_nVariance_TH[3][m_nNRMapIdxSel]);
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_3, m_nMotion_TH[3][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_3);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_3);
			}
		}
		else if(m_nPtSel == 4)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_4, m_nVariance_TH[4][m_nNRMapIdxSel]);
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_4, m_nMotion_TH[4][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_4);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_4);
			}
		}
		else if(m_nPtSel == 5)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_5, m_nVariance_TH[5][m_nNRMapIdxSel]);
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_5, m_nMotion_TH[5][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_5);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_5);
			}
		}
		else if(m_nPtSel == 6)
		{
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_VARIANCE_TH_6, m_nVariance_TH[6][m_nNRMapIdxSel]);
			SetDlgItemInt(IDC_EDIT_SIGAMA_NR_MOTION_6, m_nMotion_TH[6][m_nNRMapIdxSel]);
			if (g_CFrmConnect->m_bTvConnect && m_bSigamaNRSync)
			{
				SetValue(0, IDC_EDIT_SIGAMA_NR_VARIANCE_TH_6);
				SetValue(0, IDC_EDIT_SIGAMA_NR_MOTION_6);
			}
		}
	}
}

void SigamaNR::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectSigama_NR.PtInRect(point))
		MovePoint(point);	
	
	CDialog::OnMouseMove(nFlags, point);
}

void SigamaNR::OnLButtonDown(UINT nFlags, CPoint point) 
{
	 if (m_rectSigama_NR.PtInRect(point))
		SelectPt_Sigama_NR(point);
	 
	CDialog::OnLButtonDown(nFlags, point);
}

void SigamaNR::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDownSigamaNR = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void SigamaNR::OnSigamaNrSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_SIGAMA_NR_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_SIGAMA_NR_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~5 tables!! retry again.");
		return;
	}
	
	m_byNRSrcIndex[m_nNRMapSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_byNRSrcIndex, TRUE);
	pCombo->SetCurSel(m_nNRMapSrcSel);
}

void SigamaNR::ResetComboMapSrc()
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_SIGAMA_NR_SRC);
	InitialComboMapSrc(pCombo, m_byNRSrcIndex, TRUE);
	pCombo->SetCurSel(m_nNRMapSrcSel);
	SetDlgItemInt(IDC_EDIT_SIGAMA_NR_SRC_INDEX, m_byNRSrcIndex[m_nNRMapSrcSel]);
}

void SigamaNR::OnBTNSIGMAImportValue() 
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
		CMemDCEx MemDC_IDC_FRAME_SIGAMA_NR(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));
		DrawBG(MemDC_IDC_FRAME_SIGAMA_NR);
		DrawFG(MemDC_IDC_FRAME_SIGAMA_NR);
		ResetComboMapSrc();
	    AfxMessageBox(_T("Import NR Parameter Successed!"));
	}
    else
	{
	    AfxMessageBox(_T("Import NR Parameter Failed!"));  
	}
}

void SigamaNR::OnBTNSIGMAExportValue() 
{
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

BOOL SigamaNR::ExportXml()
{

	CFileDialog dlg(FALSE, _T("xml"), _T("NR.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("NR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
    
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
	enhance0.append_attribute("major_version") = m_nrdata.nMajorVersion;;

	xml_node enhance1= root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node= root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";
	xml_node source_node,param_node;

	for(int srcidx = 0; srcidx< MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.append_child("source");
		source_node.append_attribute("Name") = g_szMapSrc[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "nr";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnr";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[0].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnr_snr";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[1].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnrc";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[2].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnrz";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[3].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "tnrzc";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[4].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "snr1";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub3[0].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "snr2";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub3[1].m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "sigma_nr";
		param_node.append_attribute("DecValue") = g_pSigamaNR->m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "mnr";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgMnr.m_byNRSrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "nm";
		param_node.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_byNRSrcIndex[srcidx];

	}

	xml_node tab_node;
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();

		//nr
		xml_node nr= tab_node.append_child("mode");
		nr.append_attribute("Name") = "nr";

		for(int modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node config= nr.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node luma_tnr_strength = config.append_child("param");
			luma_tnr_strength.append_attribute("Name") = "luma_tnr_strength";
			luma_tnr_strength.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S;

			xml_node chroma_tnr_strength = config.append_child("param");
			chroma_tnr_strength.append_attribute("Name") = "chroma_tnr_strength";
			chroma_tnr_strength.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S;

			xml_node luma_snr_strength = config.append_child("param");
			luma_snr_strength.append_attribute("Name") = "luma_snr_strength";
			luma_snr_strength.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H;

			xml_node chroma_snr_strength = config.append_child("param");
			chroma_snr_strength.append_attribute("Name") = "chroma_snr_strength";
			chroma_snr_strength.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S;

			xml_node block_nr_coring = config.append_child("param");
			block_nr_coring.append_attribute("Name") = "block_nr_coring";
			block_nr_coring.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C;

			xml_node block_nr_strength = config.append_child("param");
			block_nr_strength.append_attribute("Name") = "block_nr_strength";
			block_nr_strength.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S;

			xml_node mosquito_nr_coring = config.append_child("param");
			mosquito_nr_coring.append_attribute("Name") = "mosquito_nr_coring";
			mosquito_nr_coring.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C;

			xml_node mosquito_nr_strength = config.append_child("param");
			mosquito_nr_strength.append_attribute("Name") = "mosquito_nr_strength";
			mosquito_nr_strength.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S;

		}

		//tnr tnr_snr tnrc tnrz tnrzc
		for(int tnridx = 0; tnridx< 5; tnridx++)
		{
			xml_node tnritem = tab_node.append_child("mode");
			tnritem.append_attribute("Name") = tnrlist[tnridx].c_str();

			xml_node config = tnritem.append_child("config");
			config.append_attribute("mode") = "all";

			xml_node tnr_map_en = config.append_child("param");
			tnr_map_en.append_attribute("Name") =  tnrlistEn[tnridx].c_str();
			tnr_map_en.append_attribute("DecValue") =  g_pNoiseReduction->m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx];

			for(INT modeidx = 0; modeidx < 3; modeidx++)
			{
				xml_node config= tnritem.append_child("config");
				config.append_attribute("mode") = strengthlist[modeidx].c_str();

				xml_node th_0= config.append_child("param");
				th_0.append_attribute("Name") = "th_0";
				th_0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0];

				xml_node th_1= config.append_child("param");
				th_1.append_attribute("Name") = "th_1";
				th_1.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1];

				xml_node th_2= config.append_child("param");
				th_2.append_attribute("Name") = "th_2"; 
				th_2.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2];

				xml_node th_3= config.append_child("param");
				th_3.append_attribute("Name") = "th_3";
				th_3.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3];

				xml_node th_4= config.append_child("param");
				th_4.append_attribute("Name") = "th_4";
				th_4.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4];

				xml_node slp_0= config.append_child("param");
				slp_0.append_attribute("Name") = "slp_0";
				slp_0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0];

				xml_node slp_1= config.append_child("param");
				slp_1.append_attribute("Name") = "slp_1";
				slp_1.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1];

				xml_node slp_2= config.append_child("param");
				slp_2.append_attribute("Name") = "slp_2";
				slp_2.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2];

				xml_node slp_3= config.append_child("param");
				slp_3.append_attribute("Name") = "slp_3";
				slp_3.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3];

				xml_node slp_4= config.append_child("param");
				slp_4.append_attribute("Name") = "slp_4";
				slp_4.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4];

				xml_node slp_5= config.append_child("param");
				slp_5.append_attribute("Name") = "slp_5";
				slp_5.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5];

				xml_node fac_0= config.append_child("param");
				fac_0.append_attribute("Name") = "fac_0";
				fac_0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0];

				xml_node fac_1= config.append_child("param");
				fac_1.append_attribute("Name") = "fac_1";
				fac_1.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1];

				xml_node fac_2= config.append_child("param");
				fac_2.append_attribute("Name") = "fac_2";
				fac_2.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2];

				xml_node fac_3= config.append_child("param");
				fac_3.append_attribute("Name") = "fac_3";
				fac_3.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3];

				xml_node fac_4= config.append_child("param");
				fac_4.append_attribute("Name") = "fac_4";
				fac_4.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4];

				xml_node fac_5= config.append_child("param");
				fac_5.append_attribute("Name") = "fac_5";
				fac_5.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5];
			}
		}

		//snr1 snr2
		for(int snridx = 0; snridx < 2; snridx++)
		{

			xml_node snritem = tab_node.append_child("mode");
			snritem.append_attribute("Name")=snrlist[snridx].c_str();

			xml_node config = snritem.append_child("config");
			config.append_attribute("mode") = "all";

			xml_node snr_bypass = config.append_child("param");
			snr_bypass.append_attribute("Name") = "snr_bypass";

			if(snridx == 0) snr_bypass.append_attribute("DecValue") =  g_pNoiseReduction->m_dlgNRSub3[0].m_bSNR1ByPass[tabidx];
			if(snridx == 1) snr_bypass.append_attribute("DecValue") =  g_pNoiseReduction->m_dlgNRSub3[1].m_bSNR2ByPass[tabidx];

			for(INT modeidx = 0; modeidx < 3; modeidx++)
			{
				xml_node config= snritem.append_child("config");
				config.append_attribute("mode") = strengthlist[modeidx].c_str();

				for (int typeidx = 0;  typeidx < 2; typeidx++)
				{
					xml_node channel= config.append_child("channel");
					channel.append_attribute("type") = (typeidx == 0) ? "luma" : "chroma";

					xml_node snr_sel= channel.append_child("param");
					snr_sel.append_attribute("Name") = "snr_sel";
					snr_sel.append_attribute("DecValue") = (typeidx == 0) ? g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel : g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel;

					xml_node chk_middle_pxl= channel.append_child("param");
					chk_middle_pxl.append_attribute("Name") = "chk_middle_pxl";
					chk_middle_pxl.append_attribute("DecValue") = (typeidx == 0) ? g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl : g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl;

					xml_node th_1= channel.append_child("param");
					th_1.append_attribute("Name") = "th_1";
					th_1.append_attribute("DecValue") = (typeidx == 0) ? g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0] : g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0];

					xml_node gain_1= channel.append_child("param");
					gain_1.append_attribute("Name") = "gain_1";
					gain_1.append_attribute("DecValue") = (typeidx == 0) ? g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0] : g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0] ;

					xml_node gain_2= channel.append_child("param");
					gain_2.append_attribute("Name") = "gain_2";
					gain_2.append_attribute("DecValue") = (typeidx == 0) ? g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1] : g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1];

					xml_node slope= channel.append_child("param");
					slope.append_attribute("Name") = "slope";
					slope.append_attribute("DecValue") = (typeidx == 0) ? g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope : g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope;		
				}
			}
		}

		//sigmanr
		xml_node sigmanr = tab_node.append_child("mode");
		sigmanr.append_attribute("Name") = "sigma_nr";

		xml_node config = sigmanr.append_child("config");
		config.append_attribute("mode") = "all";

		xml_node operate = config.append_child("param");
		operate.append_attribute("Name") =  "operate";
		operate.append_attribute("DecValue") =  g_pSigamaNR->m_nOperate[tabidx];

		xml_node mode = config.append_child("param");
		mode.append_attribute("Name") =  "mode";
		mode.append_attribute("DecValue") =  g_pSigamaNR->m_nSigamaNRMode[tabidx];

		xml_node MiscCtl = config.append_child("param");
		MiscCtl.append_attribute("Name") =  "misc_ctrl";
		MiscCtl.append_attribute("DecValue") =  g_pSigamaNR->m_nSigamaNRMiscCtl[tabidx];

		//Region
		for(INT modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node config= sigmanr.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node temporal= config.append_child("param");
			temporal.append_attribute("Name") = "temporal";
			temporal.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bTemporal;

			xml_node var_scale= config.append_child("param");
			var_scale.append_attribute("Name") = "var_scale";
			var_scale.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVarScale;

			xml_node fil_gain= config.append_child("param");
			fil_gain.append_attribute("Name") = "fil_gain";
			fil_gain.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bGain;

			xml_node v_mot_scale= config.append_child("param");
			v_mot_scale.append_attribute("Name") = "v_mot_scale";
			v_mot_scale.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVMotScale;

			xml_node v_ref_scale= config.append_child("param");
			v_ref_scale.append_attribute("Name") = "v_ref_scale";
			v_ref_scale.append_attribute("DecValue") = g_pSigamaNR->m_nRegionData[modeidx][tabidx].bVRefScale;

			xml_node post_gain= config.append_child("param");
			post_gain.append_attribute("Name") = "post_gain";
			if(modeidx == 0) post_gain.append_attribute("DecValue") = g_pSigamaNR->m_nPostTNRGain[tabidx].bWeak;
			else if(modeidx == 1) post_gain.append_attribute("DecValue") = g_pSigamaNR->m_nPostTNRGain[tabidx].bNormal;
			else if(modeidx == 2) post_gain.append_attribute("DecValue") = g_pSigamaNR->m_nPostTNRGain[tabidx].bStrong;
		}

		//complexity_level
		xml_node complexity_level= sigmanr.append_child("config");
		complexity_level.append_attribute("mode") = "complexity_level";

		xml_node low_th= complexity_level.append_child("param");
		low_th.append_attribute("Name") = "low_th";
		low_th.append_attribute("DecValue") = g_pSigamaNR->m_nComplexityLevel[tabidx].bLowTH;

		xml_node middle_th= complexity_level.append_child("param");
		middle_th.append_attribute("Name") = "middle_th";
		middle_th.append_attribute("DecValue") = g_pSigamaNR->m_nComplexityLevel[tabidx].bMiddleTH;

		xml_node high_th= complexity_level.append_child("param");
		high_th.append_attribute("Name") = "high_th";
		high_th.append_attribute("DecValue") = g_pSigamaNR->m_nComplexityLevel[tabidx].bHighTH;

		//adaptive_static_th
		xml_node adaptive_static_th= sigmanr.append_child("config");
		adaptive_static_th.append_attribute("mode") = "adaptive_static_th";

		xml_node adaptive_static_th_weak= adaptive_static_th.append_child("param");
		adaptive_static_th_weak.append_attribute("Name") = "adaptive_static_th_weak";
		adaptive_static_th_weak.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bWeak;

		xml_node adaptive_static_th_normal= adaptive_static_th.append_child("param");
		adaptive_static_th_normal.append_attribute("Name") = "adaptive_static_th_normal";
		adaptive_static_th_normal.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bNormal;

		xml_node adaptive_static_th_strong= adaptive_static_th.append_child("param");
		adaptive_static_th_strong.append_attribute("Name") = "adaptive_static_th_strong";
		adaptive_static_th_strong.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStrong;

		xml_node low_noise_th= adaptive_static_th.append_child("param");
		low_noise_th.append_attribute("Name") = "low_noise_th";
		low_noise_th.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bLowNoiseTH;

		xml_node static_th= adaptive_static_th.append_child("param");
		static_th.append_attribute("Name") = "adaptive_static_th";
		static_th.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bStaticTH;

		xml_node detail_th= adaptive_static_th.append_child("param");
		detail_th.append_attribute("Name") = "detail_th";
		detail_th.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailTH;

		xml_node var_scale= adaptive_static_th.append_child("param");
		var_scale.append_attribute("Name") = "var_scale";
		var_scale.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bVarScale;

		xml_node detail_scale= adaptive_static_th.append_child("param");
		detail_scale.append_attribute("Name") = "detail_scale";
		detail_scale.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bDetailScale;

		xml_node complex_scale= adaptive_static_th.append_child("param");
		complex_scale.append_attribute("Name") = "complex_scale";
		complex_scale.append_attribute("DecValue") = g_pSigamaNR->m_nAdaptiveStaticTH[tabidx].bComplexScale;

		//variance_upper_bound
		xml_node variance_upper_bound= sigmanr.append_child("config");
		variance_upper_bound.append_attribute("mode") = "variance_upper_bound";

		xml_node weak_1= variance_upper_bound.append_child("param");
		weak_1.append_attribute("Name") = "weak_1";
		weak_1.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[0];

		xml_node weak_2= variance_upper_bound.append_child("param");
		weak_2.append_attribute("Name") = "weak_2";
		weak_2.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bWeak[1];

		xml_node normal_1= variance_upper_bound.append_child("param");
		normal_1.append_attribute("Name") = "normal_1";
		normal_1.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[0];

		xml_node normal_2= variance_upper_bound.append_child("param");
		normal_2.append_attribute("Name") = "normal_2";
		normal_2.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bNormal[1];

		xml_node strong_1= variance_upper_bound.append_child("param");
		strong_1.append_attribute("Name") = "strong_1";
		strong_1.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[0];

		xml_node strong_2= variance_upper_bound.append_child("param");
		strong_2.append_attribute("Name") = "strong_2";
		strong_2.append_attribute("DecValue") = g_pSigamaNR->m_nVarianceUpperBound[tabidx].bStrong[1];

		//variance_th
		xml_node variance_th= sigmanr.append_child("config");
		variance_th.append_attribute("mode") = "variance_th";

		xml_node base= variance_th.append_child("param");
		base.append_attribute("Name") = "base";
		base.append_attribute("DecValue") = g_pSigamaNR->m_nSigamaNRBase[tabidx];

		xml_node bound= variance_th.append_child("param");
		bound.append_attribute("Name") = "bound";
		bound.append_attribute("DecValue") = g_pSigamaNR->m_nSigamaNRBound[tabidx];

		xml_node variance_th_0= variance_th.append_child("param");
		variance_th_0.append_attribute("Name") = "variance_th_0";
		variance_th_0.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[0][tabidx];

		xml_node variance_th_1= variance_th.append_child("param");
		variance_th_1.append_attribute("Name") = "variance_th_1";
		variance_th_1.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[1][tabidx];

		xml_node variance_th_2= variance_th.append_child("param");
		variance_th_2.append_attribute("Name") = "variance_th_2";
		variance_th_2.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[2][tabidx];

		xml_node variance_th_3= variance_th.append_child("param");
		variance_th_3.append_attribute("Name") = "variance_th_3";
		variance_th_3.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[3][tabidx];

		xml_node variance_th_4= variance_th.append_child("param");
		variance_th_4.append_attribute("Name") = "variance_th_4";
		variance_th_4.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[4][tabidx];

		xml_node variance_th_5= variance_th.append_child("param");
		variance_th_5.append_attribute("Name") = "variance_th_5";
		variance_th_5.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[5][tabidx];

		xml_node variance_th_6= variance_th.append_child("param");
		variance_th_6.append_attribute("Name") = "variance_th_6";
		variance_th_6.append_attribute("DecValue") = g_pSigamaNR->m_nVariance_TH[6][tabidx];

		xml_node motion_th_0= variance_th.append_child("param");
		motion_th_0.append_attribute("Name") = "motion_th_0";
		motion_th_0.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[0][tabidx];

		xml_node motion_th_1= variance_th.append_child("param");
		motion_th_1.append_attribute("Name") = "motion_th_1";
		motion_th_1.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[1][tabidx];

		xml_node motion_th_2= variance_th.append_child("param");
		motion_th_2.append_attribute("Name") = "motion_th_2";
		motion_th_2.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[2][tabidx];

		xml_node motion_th_3= variance_th.append_child("param");
		motion_th_3.append_attribute("Name") = "motion_th_3";
		motion_th_3.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[3][tabidx];

		xml_node motion_th_4= variance_th.append_child("param");
		motion_th_4.append_attribute("Name") = "motion_th_4";
		motion_th_4.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[4][tabidx];

		xml_node motion_th_5= variance_th.append_child("param");
		motion_th_5.append_attribute("Name") = "motion_th_5";
		motion_th_5.append_attribute("DecValue") = g_pSigamaNR->m_nMotion_TH[5][tabidx];

		xml_node motion_th_6= variance_th.append_child("param");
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


		addParam(dataPara, "dm_mnr_en", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].mnr_en);
		addParam(dataPara, "mnr_demo_en", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].demo_en);
		addParam(dataPara, "mnr_demo_mode", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].demo_mode);
		addParam(dataPara, "debug_mode", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].debug_mode);
		addParam(dataPara, "debug_mode_en", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].debug_mode_en);
		addParam(dataPara, "dm_ls_str", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].ls_str);
		addParam(dataPara, "dm_exmt_range", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].exmt_range);
		addParam(dataPara, "dm_det_range", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].det_range);
		addParam(dataPara, "dm_flt_out_lmt", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].flt_out_lmt);
		addParam(dataPara, "mnr_demo_pos", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].demo_pos);
		addParam(dataPara, "dm_ls_grad_ratio", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].ls_grad_ratio);
		addParam(dataPara, "dm_grad_s_gain", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad_s.gain);
		addParam(dataPara, "dm_grad_s_core", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad_s.core);
		addParam(dataPara, "dm_grad_l_gain", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad_l.gain);
		addParam(dataPara, "dm_grad_l_core", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad_l.core);
		// --- 2. Curve Data ---
		pugi::xml_node dataCurve = configall.append_child("data");
		dataCurve.append_attribute("type") = "curve";

		// SG
		addParam(dataCurve, "dm_sg_gain", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg.gain);
		addParam(dataCurve, "dm_sg_core", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg.core);

		// SG2IDX - 使用 sprintf_s 替代 CStringA
		char buf[64];
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_sg2idx_map_x_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_sg2idx_map_k_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_sg2idx_map_y_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_y[i]);
		}
		addParam(dataCurve, "dm_sg2idx_map_min", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_min);
		addParam(dataCurve, "dm_sg2idx_map_max", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].sg2idx.map_max);

		// LG
		addParam(dataCurve, "dm_lg_gain", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg.gain);
		addParam(dataCurve, "dm_lg_core", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg.core);

		// LG2IDX
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_lg2idx_map_x_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_lg2idx_map_k_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_lg2idx_map_y_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_y[i]);
		}
		addParam(dataCurve, "dm_lg2idx_map_min", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_min);
		addParam(dataCurve, "dm_lg2idx_map_max", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lg2idx.map_max);

		// GRAD2WT
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_grad2wt_map_x_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_grad2wt_map_k_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_grad2wt_map_y_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_y[i]);
		}
		addParam(dataCurve, "dm_grad2wt_map_min", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_min);
		addParam(dataCurve, "dm_grad2wt_map_max", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].grad2wt.map_max);

		// DIR_STR
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_dir_str_map_x_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_x[i]);
		}
		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_dir_str_map_k_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_k[i]);
		}
		for (int i = 0; i < 5; i++) {
			sprintf_s(buf, "dm_dir_str_map_y_%d", i);
			addParam(dataCurve, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_y[i]);
		}
		addParam(dataCurve, "dm_dir_str_map_min", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_min);
		addParam(dataCurve, "dm_dir_str_map_max", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].dir_str.map_max);

		// --- 3. LR Data ---
		pugi::xml_node dataLR = configall.append_child("data");
		dataLR.append_attribute("type") = "lr";

		addParam(dataLR, "dm_lr_en", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_en);
		addParam(dataLR, "dm_lr_grad_core", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_grad_core);
		addParam(dataLR, "dm_lr_sml_min0", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_sml_min0);
		addParam(dataLR, "dm_lr_sml_min1", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_sml_min1);
		addParam(dataLR, "dm_lr_sml_max0", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_sml_max0);
		addParam(dataLR, "dm_lr_grad_x_gain", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_grad_x_gain);
		addParam(dataLR, "dm_lr_grad_y_gain", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_grad_y_gain);
		addParam(dataLR, "dm_lr_dstb_thd0", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_dstb_thd0);
		addParam(dataLR, "dm_lr_dstb_thd1", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_dstb_thd1);
		addParam(dataLR, "dm_lr_dstb_thd2", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_dstb_thd2);
		addParam(dataLR, "dm_lr_grad_thd0", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_grad_thd0);
		addParam(dataLR, "dm_lr_grad_thd1", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_grad_thd1);
		addParam(dataLR, "dm_lr_grad_thd2", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_grad_thd2);

		for (int i = 0; i < 8; i++) {
			sprintf_s(buf, "dm_lr_map_lut_%d", i);

			addParam(dataLR, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].lr_map_lut[i]);
		}

		// --- 4. Line Para Data ---
		pugi::xml_node dataLine = configall.append_child("data");
		dataLine.append_attribute("type") = "line_para";

		addParam(dataLine, "dm_detail_ptt_en", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].detail_ptt_en);
		addParam(dataLine, "dm_detail_type", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].detail_type);
		addParam(dataLine, "dm_hline_cnt", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].hline_cnt);
		addParam(dataLine, "dm_hline_grad_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].hline_grad_thd);
		addParam(dataLine, "dm_hline_pxl_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].hline_pxl_thd);
		addParam(dataLine, "dm_vline_cnt", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_cnt);
		// 注意：ImportXml 中似乎漏掉了 vline_cnt1 的解析，如果导入也没读，导出可以不写，或者为了完整性加上
		addParam(dataLine, "dm_vline_cnt1", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_cnt1);
		addParam(dataLine, "dm_vline_grad_min", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_grad_min);
		addParam(dataLine, "dm_vline_grad_max", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_grad_max);
		addParam(dataLine, "dm_vline_pxl_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_pxl_thd);
		addParam(dataLine, "dm_vline_hit_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_hit_thd);
		addParam(dataLine, "dm_vline_pxl_low_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_pxl_low_thd);
		addParam(dataLine, "dm_vline_pxl_high_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_pxl_high_thd);
		addParam(dataLine, "dm_vline_cnt_thd", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].vline_cnt_thd);

		// --- 5. Winstr Data ---
		pugi::xml_node dataWinstr = configall.append_child("data");
		dataWinstr.append_attribute("type") = "winstr";

		for (int row = 0; row < 4; row++) {
			for (int col = 0; col < 8; col++) {
				sprintf_s(buf, "dm_winstr_map_lut_%d_%d", row, col);
				addParam(dataWinstr, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].winstr_map_lut[row][col]);
			}
		}

		// --- 6. Chroma Para Data ---
		pugi::xml_node dataChroma = configall.append_child("data");
		dataChroma.append_attribute("type") = "chroma_para";

		addParam(dataChroma, "dm_uv_update_en", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].uv_update_en);

		for (int i = 0; i < 4; i++) {
			sprintf_s(buf, "dm_cb%d_stt_idx", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].cb_stt_idx);

			sprintf_s(buf, "dm_cb%d_end_idx", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].cb_end_idx);

			sprintf_s(buf, "dm_cr%d_stt_idx", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].cr_stt_idx);

			sprintf_s(buf, "dm_cr%d_end_idx", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].cr_end_idx);

			sprintf_s(buf, "dm_uv%d_bld_str", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].uv_bld_str);

			sprintf_s(buf, "dm_uv%d_ls_en", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].uv_ls_en);

			sprintf_s(buf, "dm_uv%d_lr_en", i);
			addParam(dataChroma, buf, g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].para[i].uv_lr_en);

		}
		pugi::xml_node config_weak = mnr.append_child("config");
		config_weak.append_attribute("mode") = "weak";
		addParam(config_weak, "dm_str", g_pNoiseReduction->m_dlgMnr.m_nDm_str_weak[tabidx]);


		pugi::xml_node config_mid = mnr.append_child("config");
		config_mid.append_attribute("mode") = "medium";
		addParam(config_mid, "dm_str", g_pNoiseReduction->m_dlgMnr.m_structMNRXml[tabidx].strength);

		pugi::xml_node config_strong = mnr.append_child("config");
		config_strong.append_attribute("mode") = "strong";
		addParam(config_strong, "dm_str", g_pNoiseReduction->m_dlgMnr.m_nDm_str_strong[tabidx]);

		xml_node noise_meter = tab_node.append_child("mode");
		noise_meter.append_attribute("Name") = "nm";
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			xml_node config = noise_meter.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node enable = config.append_child("param");
			enable.append_attribute("name") = "nm_en";
			enable.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].enable;

			xml_node ctr_mode = config.append_child("param");
			ctr_mode.append_attribute("name") = "nm_ctrl_mode";
			ctr_mode.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].enable;

			xml_node mt_gain = config.append_child("param");
			mt_gain.append_attribute("name") = "nm_mean_mt_gain";
			mt_gain.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].meat_mt_gain;

			xml_node raw_gain = config.append_child("param");
			raw_gain.append_attribute("name") = "nm_raw_mt_gain";
			raw_gain.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].raw_mt_gain;

			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("nm_noise_gain_%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[i];
			}

			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("nm_cur_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[i];
			}

			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("nm_ref_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[i];
			}

			xml_node v_nm_pxl_num_prop = config.append_child("param");
			v_nm_pxl_num_prop.append_attribute("name") = "v_nm_pxl_num_prop";
			v_nm_pxl_num_prop.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_pxl_num_prop;
			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("v_nm_cur_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[i];
			}
			for (int i = 0;i < 6;i++) {
				CString str = "";
				str.Format("v_nm_ref_flat_thd%d", i);
				xml_node nm_noise_gain0 = config.append_child("param");
				nm_noise_gain0.append_attribute("name") = str;
				nm_noise_gain0.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[i];
			}
			xml_node v_nm_less_contst_core = config.append_child("param");
			v_nm_less_contst_core.append_attribute("name") = "v_nm_less_contst_core";
			v_nm_less_contst_core.append_attribute("DecValue") = g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_less_const_core;
		}
	}
	//Save Xml file
	doc.save_file(dlg.GetPathName());	
	return true;

}

CString SigamaNR::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("NR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

BOOL SigamaNR::ImportXml(int nSelection)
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
			system("adb pull /mnt/vendor/enhance " + g_strXmldic);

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
	g_pNoiseReduction->m_dlgMnr.ImportXml(xmlPath);// 获取MNR参数
	xml_node enhance = root.first_child();
	m_nrdata.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_nrdata.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	xml_node source_node;
	//input_mapping_table
	xml_node input_mapping_table_node = root.child("mode");
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.find_child_by_attribute("source","Name",g_szMapSrc[srcidx]);

		xml_node paramnode = source_node.first_child();//nr
		g_pNoiseReduction->m_dlgNRSub1.m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{
			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub2[tnridx].m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());
		}

		paramnode = paramnode.next_sibling();
		g_pNoiseReduction->m_dlgNRSub3[0].m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SNR1

		paramnode = paramnode.next_sibling();
		g_pNoiseReduction->m_dlgNRSub3[1].m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SNR2

		paramnode = paramnode.next_sibling();
		g_pSigamaNR->m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//SigamaNR

		paramnode = paramnode.next_sibling();
		g_pNoiseReduction->m_dlgMnr.m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//MNR

		paramnode = paramnode.next_sibling();
		g_pNoiseReduction->m_dlgNoiseMeter.m_byNRSrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());//NM

	}

	xml_node tab;

	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		xml_node tab = root.find_child_by_attribute("table","Name",tablist[tabidx].c_str());

		//nr
		xml_node nritem = tab.first_child();

		xml_node config = nritem.first_child();
		for(int modeidx=0; modeidx < 3; modeidx++)
		{
			xml_node paramnode = config.first_child();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S = atoi(paramnode.attribute("DecValue").value());//luma_tnr_strength

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C = atoi(paramnode.attribute("DecValue").value());//chroma_snr_strength

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S = atoi(paramnode.attribute("DecValue").value());//mosquito_nr_strength

			if(modeidx <=1 ) config = config.next_sibling();
		}

		//tnr tnr_snr tnrc tnrz tnrzc

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{
			xml_node tnritem = tab.find_child_by_attribute("mode","Name",tnrlist[tnridx].c_str());

			xml_node config = tnritem.first_child();

			xml_node paramnode = config.child("param");
			g_pNoiseReduction->m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx] = atoi(paramnode.attribute("DecValue").value());//tnrxxx_map_en

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{
				config = config.next_sibling();

				paramnode = config.first_child();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0] = atoi(paramnode.attribute("DecValue").value());//th_0

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4] = atoi(paramnode.attribute("DecValue").value());//th_4

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1] = atoi(paramnode.attribute("DecValue").value());//slp_1

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0] = atoi(paramnode.attribute("DecValue").value());//fac_0

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5] = atoi(paramnode.attribute("DecValue").value());
			}
		}

		//snr1 snr2

		for(int snridx = 0; snridx < 2; snridx++)
		{
			xml_node snritem = tab.find_child_by_attribute("mode","Name",snrlist[snridx].c_str());

			xml_node config = snritem.first_child();

			xml_node paramnode = config.child("param");

			if(snridx == 0) g_pNoiseReduction->m_dlgNRSub3[0].m_bSNR1ByPass[tabidx] = atoi(paramnode.attribute("snr_bypass").value());
			if(snridx == 1) g_pNoiseReduction->m_dlgNRSub3[1].m_bSNR2ByPass[tabidx] = atoi(paramnode.attribute("snr_bypass").value());


			for(int modeidx = 0; modeidx < 3; modeidx++)
			{ 
				config = config.next_sibling();

				//luma
				xml_node channel = config.first_child(); 

				paramnode = channel.first_child();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl = atoi(paramnode.attribute("DecValue").value());//chk_middle_pxl

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0] = atoi(paramnode.attribute("DecValue").value());//th_1

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0] = atoi(paramnode.attribute("DecValue").value());//gain_1

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope = atoi(paramnode.attribute("DecValue").value());//slope


				//chroma
				channel = channel.next_sibling(); 

				paramnode = channel.first_child();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel = atoi(paramnode.attribute("DecValue").value());//snr_sel

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl = atoi(paramnode.attribute("DecValue").value());//chk_middle_pxl

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0] = atoi(paramnode.attribute("DecValue").value());//th_1

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0] = atoi(paramnode.attribute("DecValue").value());//gain_1

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1] = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope = atoi(paramnode.attribute("DecValue").value());//slope
			}


		}

		//SigmaNr
		xml_node sigmanr = tab.find_child_by_attribute("mode","Name","sigma_nr");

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
			if(modeidx == 0) g_pSigamaNR->m_nPostTNRGain[tabidx].bWeak = atoi(paramnode.attribute("DecValue").value());
			else if(modeidx == 1) g_pSigamaNR->m_nPostTNRGain[tabidx].bNormal = atoi(paramnode.attribute("DecValue").value());
			else if(modeidx == 2) g_pSigamaNR->m_nPostTNRGain[tabidx].bStrong = atoi(paramnode.attribute("DecValue").value());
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
#ifdef K6
		xml_node noise_meter_node = tab.find_child_by_attribute("mode", "Name", "nm");
		config = noise_meter_node.first_child();
		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			config = config.next_sibling();

			paramnode = config.first_child();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].enable = atoi(paramnode.attribute("DecValue").value());//nm_en

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ctrl_mode = atoi(paramnode.attribute("DecValue").value());//nm_ctrl_mode

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].meat_mt_gain = atoi(paramnode.attribute("DecValue").value());//meat_mt_gain

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].raw_mt_gain = atoi(paramnode.attribute("DecValue").value());//raw_mt_gain

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[0] = atoi(paramnode.attribute("DecValue").value());//noise_gain

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].noise_gain[5] = atoi(paramnode.attribute("DecValue").value());


			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].cur_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());


			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].ref_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_pxl_num_prop = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_cur_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[0] = atoi(paramnode.attribute("DecValue").value());//v_ref_scale

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[1] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[2] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[3] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[4] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_ref_flat_thd[5] = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			g_pNoiseReduction->m_dlgNoiseMeter.m_strNmConfigXml[modeidx][tabidx].v_less_const_core = atoi(paramnode.attribute("DecValue").value());
		}
#endif
	}	


	return TRUE;
}


void SigamaNR::OnWriteXml() 
{
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{

		for(int modeidx=0; modeidx < 3; modeidx++)
		{
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][0] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][1] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][2] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][3] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][4] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][5] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][6] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C;
			m_nrdata.nr_table[tabidx].nr_mode[modeidx][7] = g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S;
		}

		//tnr tnr_snr tnrc tnrz tnrzc

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{

			m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_map_en = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx]; 

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][0] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][1] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][2] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][3] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][4] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][5] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][6] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][7] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][8] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][9] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][10] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5];

				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][11] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][12] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][13] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][14] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][15] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4];
				m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][16] = g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5];		
			}
		}

		//snr1 snr2

		for(int snridx = 0; snridx < 2; snridx++)
		{
			if(snridx == 0) m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass = g_pNoiseReduction->m_dlgNRSub3[0].m_bSNR1ByPass[tabidx];
			if(snridx == 1) m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass = g_pNoiseReduction->m_dlgNRSub3[1].m_bSNR1ByPass[tabidx];


			for(int modeidx = 0; modeidx < 3; modeidx++)
			{  

				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][0] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][1] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][2] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][3] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][4] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][5] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope;


				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][0] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][1] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl;
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][2] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][3] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][4] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1];
				m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][5] = g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope;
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
		INT nRet = g_CFrmConnect->m_pfWriteTuningModule(E_NR, BSL_CMD_WRITE_TUNING_MODULE_XML, &(m_nrdata), sizeof(nr_common));
		if (nRet != sizeof(nr_common))
		{
			AfxMessageBox("Write NR XML Failed!");
		}
	}
}

void SigamaNR::OnReadXml() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_NR, BSL_CMD_READ_TUNING_MODULE_XML, &(m_nrdata), sizeof(nr_common));
		if (nRet != sizeof(dcc_common))
		{
			AfxMessageBox("Read NR XML Failed!");
			return;
		}
	}

	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{

		for(int modeidx=0; modeidx < 3; modeidx++)
		{

			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_L_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][0];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nTNR_C_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][1];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_L_S_H = m_nrdata.nr_table[tabidx].nr_mode[modeidx][2];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNR[modeidx].m_NRSet[tabidx].nSNR_C_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][3];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_C = m_nrdata.nr_table[tabidx].nr_mode[modeidx][4];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nB_NR_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][5];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_C = m_nrdata.nr_table[tabidx].nr_mode[modeidx][6];
			g_pNoiseReduction->m_dlgNRSub1.m_pDlgNRMpeg[modeidx].m_MpegNRSet[tabidx].nM_NR_S = m_nrdata.nr_table[tabidx].nr_mode[modeidx][7];
		}

		//tnr tnr_snr tnrc tnrz tnrzc

		for(int tnridx = 0; tnridx < 5; tnridx++)
		{

			g_pNoiseReduction->m_dlgNRSub2[tnridx].m_bTNRMapEnable[tabidx] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_map_en; 

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[0] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][0];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[1] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][1];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[2] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][2];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[3] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][3];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_thr[4] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][4];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[0] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][5];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[1] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][6];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[2] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][7];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[3] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][8];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[4] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][9];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_slp[5] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][10];

				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[0] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][11];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[1] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][12];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[2] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][13];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[3] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][14];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[4] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][15];
				g_pNoiseReduction->m_dlgNRSub2[tnridx].m_pDlgTNR[modeidx].m_TNRSet[tabidx].tnr_map_fac[5] = m_nrdata.nr_table[tabidx].Tnr_mode[tnridx].tnr_cfg[modeidx][16];		
			}
		}

		//snr1 snr2

		for(int snridx = 0; snridx < 2; snridx++)
		{
			if(snridx == 0) g_pNoiseReduction->m_dlgNRSub3[0].m_bSNR1ByPass[tabidx] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass;
			if(snridx == 1) g_pNoiseReduction->m_dlgNRSub3[1].m_bSNR1ByPass[tabidx] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].snr_bypass;

			for(int modeidx = 0; modeidx < 3; modeidx++)
			{  
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_sel = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][0];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_chk_middle_pxl = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][1];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_th[0] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][2];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[0] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][3];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_gain[1] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][4];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Luma[tabidx].snr_slope = m_nrdata.nr_table[tabidx].Snr_mode[snridx].luma_cfg[modeidx][5];

				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_sel = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][0];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_chk_middle_pxl =m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][1];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_th[0] =m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][2];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[0] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][3];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_gain[1] = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][4];
				g_pNoiseReduction->m_dlgNRSub3[snridx].m_pDlgSNR[modeidx].m_SNRSet_Chroma[tabidx].snr_slope = m_nrdata.nr_table[tabidx].Snr_mode[snridx].chroma_cfg[modeidx][5];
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
	CMemDCEx MemDC_IDC_FRAME_SIGAMA_NR(GetDlgItem(IDC_FRAME_SIGAMA_NR_VARIANCE_TH_MOTION_TH));
	DrawBG(MemDC_IDC_FRAME_SIGAMA_NR);
	DrawFG(MemDC_IDC_FRAME_SIGAMA_NR);
	ResetComboMapSrc();
}