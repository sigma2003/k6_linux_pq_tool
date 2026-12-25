// VideoDecoderDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderScript.h"
#include "VideoDecoderDlg.h"
#include "VideoDecoderDefaultVal.h"
#include "res\CVD2_Reg_365.h"
#include "ConvertCore.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
CVideoDecoderDlg *g_pVideoDecoder;

//TCHAR szSVDTimingName[CVD2_END_TIME_IN + COMMON + CURRENT_GET][32] = {"AV-NTSC","AV-NTSC443","AV-PALIBGDK","AV-PAL60","AV-SECAM","TV-NTSC","TV-PALIBGDK","TV-SECAM","AV-PALM", "TV-PALM", "AV-PALN", "TV-PALN", "SV-PALN","CurrentGet (for Debug)"};
TCHAR szSVDTimingName[CVD2_END_TIME_IN + COMMON + CURRENT_GET][32]{ "AV-NTSCM", "AV-NTSC443", "AV-PALIBGDK", "AV-PALM", "AV-PALN", "AV-PAL60", "AV-SECAM", "TV-NTSCM", "TV-PALIBGDK", "TV-PALM", "TV-PALN", "TV-SECAM","Common","CurrentGet (for Debug)" };
extern int g_stSVDNotchValue[16];
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderDlg dialog

CVideoDecoderDlg::CVideoDecoderDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pVideoDecoder = (CVideoDecoderDlg *)this;

	m_strPassword = _T("");
	m_bSVDSync = FALSE;
	m_nIDTiming = 0;
	memset(m_nTabSelReal, 0, sizeof(m_nTabSelReal));
	memset(m_nTabSelIndex, 0, sizeof(m_nTabSelIndex));
	memset(m_bSyncScript, 1, sizeof(m_bSyncScript));
	memset(m_bSvdScriptDirty, 0, sizeof(m_bSvdScriptDirty));
	m_bInitializingUI = FALSE;
	InitialSVDValue();
}


void CVideoDecoderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderDlg)
	DDX_Control(pDX, IDC_COMBO_SOURCE, m_cmbSource);
	DDX_Control(pDX, IDC_TAB_TIMING, m_ctrlTab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderDlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderDlg)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_TIMING, OnSelchangeTabTiming)
	ON_BN_CLICKED(IDC_BTN_SVD_SET, OnSvdSet)
	ON_BN_CLICKED(IDC_BTN_SVD_GET, OnSvdGet)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET, OnReset)
	ON_BN_CLICKED(IDC_BTN_ADV_SCRIPT, OnAdvScript)
	ON_BN_CLICKED(IDC_BTN_SAVE_DEF_FILE, OnSaveDefFile)
	ON_BN_CLICKED(IDC_BTN_LOAD_DEF_FILE, OnLoadDefFile)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderDlg message handlers

BOOL CVideoDecoderDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	if(g_tooltype==TYPE_BASIC)
		m_bDlgShow = FALSE;
	else
		m_bDlgShow = TRUE;
	InitSrcComboBox();
	((CComboBox*)GetDlgItem(IDC_COMBO_SOURCE))->SetCurSel(m_nIDTiming);

	CreateSubDlg();
	ChangeTabSel(TAB_SEL_AUTO);
	((CButton*)GetDlgItem(IDC_CHECK_SVD_SYNC))->SetCheck(m_bSVDSync);

	// Auto-load PQ_Table.h as CVD2 initial values (falls back to hardcoded defaults if file missing)
	LoadInitialPQTable();

	UpdateAllUI();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
/*
BYTE CVideoDecoderDlg::GetCurTiming()
{
	DEBUG_MODE *pDebugMode = &m_svdBase.timing[m_nIDTiming].debugMode;

	if (m_nIDTiming == CVD2_AV_PQ_NTSC443 || m_nIDTiming == CVD2_AV_PQ_PAL60 || 
		(m_nIDTiming == CVD2_END_TIME_IN+CURRENT_GET && (pDebugMode->debug_color_sys == COLOR_SYS_NTSC443 || pDebugMode->debug_color_sys == COLOR_SYS_PAL60)))
	{
		return TIMING_N443PAL60;
	}
	else if (m_nIDTiming == CVD2_AV_PQ_SECAM || m_nIDTiming == CVD2_TV_PQ_SECAM || m_nIDTiming == SECAM_SV_IN || 
		(m_nIDTiming == CVD2_END_TIME_IN+CURRENT_GET && pDebugMode->debug_color_sys == COLOR_SYS_SECAM))
	{
		return TIMING_SECAM;
	}
	return TIMING_NTSCPAL;
}*/
BYTE CVideoDecoderDlg::GetCurTiming()
{
	DEBUG_MODE* pDebugMode = &m_svdBase.timing[m_nIDTiming].debugMode;

	// ??????? NTSC443 ?? PAL60 ?????AV????
	if (m_nIDTiming == CVD2_AV_PQ_NTSC443 || m_nIDTiming == CVD2_AV_PQ_PAL60 ||
		(m_nIDTiming == CVD2_END_TIME_IN + CURRENT_GET && (pDebugMode->debug_color_sys == COLOR_SYS_NTSC443 || pDebugMode->debug_color_sys == COLOR_SYS_PAL60)))
	{
		return TIMING_N443PAL60;
	}
	// ??????? SECAM ?????AV/TV/SV????
	else if (m_nIDTiming == CVD2_AV_PQ_SECAM || m_nIDTiming == CVD2_TV_PQ_SECAM ||
		(m_nIDTiming == CVD2_END_TIME_IN + CURRENT_GET && pDebugMode->debug_color_sys == COLOR_SYS_SECAM))
	{
		return TIMING_SECAM;
	}
	// ???? NTSC/PAL ???
	return TIMING_NTSCPAL;
}
void CVideoDecoderDlg::InsertSubDlg()
{
	TCHAR szSubName1[VD_TAB_NORMAL_SEL_NUM][32] = {"Image Enhancement", "Edge Linear Modification", "Comb Filter Modification", "Color Sharp", "Debug Mode+Dering filter"};//NTSCPAL
	TCHAR szSubName2[VD_TAB_N443PAL60_SEL_NUM][32] = {"Image Enhancement", "Edge Linear Modification", "Comb Filter Modification", "Color Sharp", "Debug Mode+Dering filter"};//N443PAL60
	TCHAR szSubName3[VD_TAB_SECAM_SEL_NUM][32] = {"SECAM", "Color Sharp", "Debug Mode+Dering filter"};//SECAM
	BYTE timing = GetCurTiming();
	int i = 0;

	m_ctrlTab.DeleteAllItems();

	if (timing == TIMING_SECAM)
	{
		for (i=0; i<VD_TAB_SECAM_SEL_NUM; i++)
		{
			if(g_tooltype==TYPE_BASIC && i==2)
				continue;
			m_ctrlTab.InsertItem(i, szSubName3[i]);
		}
		if (m_bDlgShow)
		{
			m_ctrlTab.InsertItem(i, "Adv Adjust");
		}
		m_ctrlTab.InsertItem(i+1, "Luma Adjust");
		m_ctrlTab.InsertItem(i+2, "Chroma Enhance");
		m_ctrlTab.InsertItem(i+3, "DEMESH");
		m_ctrlTab.InsertItem(i+4, "Histogram");
		
	}
	else
	{
		if (timing == TIMING_N443PAL60)
		{
			for (i=0; i<VD_TAB_N443PAL60_SEL_NUM; i++)
			{
				if(g_tooltype==TYPE_BASIC && (i==4)) // disable Debug Mode+Dering filter in TYPE_BASIC
					continue;
				m_ctrlTab.InsertItem(i, szSubName2[i]);
			}
			if (m_bDlgShow)
			{
				m_ctrlTab.InsertItem(i, "MISC-I");
				m_ctrlTab.InsertItem(i+1, "Adv Adjust");
			}
			m_ctrlTab.InsertItem(i+2, "Luma Adjust");
			m_ctrlTab.InsertItem(i+3, "Chroma Enhance");
			m_ctrlTab.InsertItem(i+4, "DEMESH");
			m_ctrlTab.InsertItem(i+5, "Histogram");
		}
		else
		{
			for (i=0; i<VD_TAB_NORMAL_SEL_NUM; i++)
			{
				if(g_tooltype==TYPE_BASIC && (i==2 || i==4))
					continue;
				m_ctrlTab.InsertItem(i, szSubName1[i]);
			}
			if (m_bDlgShow)
			{
				m_ctrlTab.InsertItem(i, "MISC-I");
				m_ctrlTab.InsertItem(i+1, "Adv Adjust");
			}
			m_ctrlTab.InsertItem(i+2, "Luma Adjust");
			m_ctrlTab.InsertItem(i+3, "Chroma Enhance");
			m_ctrlTab.InsertItem(i+4, "MISC-II");
			m_ctrlTab.InsertItem(i+5, "DEMESH");
			m_ctrlTab.InsertItem(i+6, "SAD Weight");
			m_ctrlTab.InsertItem(i+7, "Histogram");
		}
		
	}
	Invalidate();
}

void CVideoDecoderDlg::CreateSubDlg()
{
	CRect rect;

	InsertSubDlg();

	GetDlgItem(IDC_TAB_TIMING)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTab.AdjustRect(FALSE, &rect);
	m_dlgSub1.Create(IDD_DIALOG_VD_NEW_SUB1, this);
	m_dlgSub1.MoveWindow(&rect, FALSE);
	m_dlgSub2.Create(IDD_DIALOG_VD_NEW_SUB2, this);
	m_dlgSub2.MoveWindow(&rect, FALSE);
	m_dlgSub3.Create(IDD_DIALOG_VD_NEW_SUB3, this);
	m_dlgSub3.MoveWindow(&rect, FALSE);
	m_dlgSub4.Create(IDD_DIALOG_VD_NEW_SUB4, this);
	m_dlgSub4.MoveWindow(&rect, FALSE);
	m_dlgSub5.Create(IDD_DIALOG_VD_NEW_SUB5, this);
	m_dlgSub5.MoveWindow(&rect, FALSE);
	//m_dlgSub6.Create(IDD_DIALOG_VD_NEW_SUB6, this);
	//m_dlgSub6.MoveWindow(&rect, FALSE);
	m_dlgSub7.Create(IDD_DIALOG_VD_NEW_SUB7, this);
	m_dlgSub7.MoveWindow(&rect, FALSE);
	m_dlgSub8.Create(IDD_DIALOG_VD_NEW_SUB8, this);
	m_dlgSub8.MoveWindow(&rect, FALSE);
	m_dlgSub9.Create(IDD_DIALOG_VD_NEW_SUB9, this);
	m_dlgSub9.MoveWindow(&rect, FALSE);
	m_dlgVDLumaAdjust.Create(IDD_DIALOG_VD_Luma_Adjust, this);
	m_dlgVDLumaAdjust.MoveWindow(&rect, FALSE);
	m_dlgVDChromaEnhance.Create(IDD_DIALOG_VD_Chroma_Enhance, this);
	m_dlgVDChromaEnhance.MoveWindow(&rect, FALSE);
	m_dlgVDMISC.Create(IDD_DIALOG_VD_MISC, this);
	m_dlgVDMISC.MoveWindow(&rect, FALSE);
	m_dlgVDDeMesh.Create(IDD_DIALOG_VD_DeMesh, this);
	m_dlgVDDeMesh.MoveWindow(&rect, FALSE);
	m_dlgVDSADWeight.Create(IDD_DIALOG_VD_SAD_WEIGHT, this);
	m_dlgVDSADWeight.MoveWindow(&rect, FALSE);
	m_dlgVDHistogram.Create(IDD_DIALOG_VD_HISTOGRAM, this);
	m_dlgVDHistogram.MoveWindow(&rect, FALSE);
	
}

BOOL CVideoDecoderDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_CHECK_SVD_SYNC)
		{
			m_bSVDSync = ((CButton*)GetDlgItem(IDC_CHECK_SVD_SYNC))->GetCheck()?TRUE:FALSE;
			if (g_CFrmConnect->m_bTvConnect && m_bSVDSync) SetSVDValue();
			UpdateAllUI();
		}
		break;
	case EN_CHANGE:
		break;
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_SOURCE)
		{
			m_nIDTiming = ((CComboBox*)GetDlgItem(IDC_COMBO_SOURCE))->GetCurSel();
			ResetSVDTestValue(m_nIDTiming);
			InsertSubDlg();
			ChangeTabSel(TAB_SEL_AUTO);
			UpdateAllUI();
			if (g_CFrmConnect->m_bTvConnect && m_bSVDSync) SetSVDValue();
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CVideoDecoderDlg::InitSrcComboBox()
{
	int i;
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_SOURCE);

	for (i = 0; i < CVD2_END_TIME_IN+COMMON+CURRENT_GET; i++)
	{
		pCombo->AddString(szSVDTimingName[i]);
	}
}

void CVideoDecoderDlg::ResetSVDTestValue(int timing)
{
	SVD_TIMING *psvdTiming = &m_svdBase.timing[timing];
	COMB_FILTER_ADJUST *pFilterAdj = &psvdTiming->filterAdjust;
	DEBUG_MODE *pDebugMode = &psvdTiming->debugMode;

	pDebugMode->debug_color_sys = GetColorSys();

	pFilterAdj->test_enter_dyst_option = TEST_ENTER_NORMAL;
	pDebugMode->debug_mode_option = DEBUG_FORMAL;
	memset(pDebugMode->debug_mode_adjust_value, 0, sizeof(pDebugMode->debug_mode_adjust_value));
	pDebugMode->debug_dyst_whole_balance = 0;
	pDebugMode->debug_st_noise_reduce = 0;
	pDebugMode->debug_misc_env_variation = 0;
}
void CVideoDecoderDlg::ResetSVDValue(int timing)
{
	SVD_TIMING* psvdTiming = &m_svdBase.timing[timing];

	if (timing == CVD2_AV_PQ_NTSC443)  // N443
	{
		memcpy(psvdTiming, &N443_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PALIBGDK || timing == CVD2_TV_PQ_PALIBGDK)  // PAL I/B/G/D/K
	{
		memcpy(psvdTiming, &PAL_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PAL60)  // PAL60
	{
		memcpy(psvdTiming, &PAL60_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_SECAM || timing == CVD2_TV_PQ_SECAM)  // SECAM (???SV??)
	{
		memcpy(psvdTiming, &SECAM_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PALM || timing == CVD2_TV_PQ_PALM)  // PAL M (???SV??)
	{
		memcpy(psvdTiming, &PAL_M_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PALN || timing == CVD2_TV_PQ_PALN)  // PAL N (???SV??)
	{
		memcpy(psvdTiming, &PAL_N_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else  // NTSCM & COMMON & CURRENT_GET
	{
		memcpy(psvdTiming, &NTSC_SVD_TIMING, sizeof(SVD_TIMING));
	}

	if (timing == CVD2_TV_PQ_NTSCM || timing == CVD2_TV_PQ_PALIBGDK)
	{
		psvdTiming->advAdjust.uv_interval_enable = TRUE;
	}

	ResetSVDTestValue(timing);
}
/*
void CVideoDecoderDlg::ResetSVDValue(int timing)
{
	SVD_TIMING *psvdTiming = &m_svdBase.timing[timing];

	if (timing == CVD2_AV_PQ_NTSC443)//N443
	{
		memcpy(psvdTiming, &N443_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PALIBGDK || timing == CVD2_TV_PQ_PALIBGDK || timing == PAL_IBGHD_SV_IN)//PAL
	{
		memcpy(psvdTiming, &PAL_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PAL60)//PAL60
	{
		memcpy(psvdTiming, &PAL60_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_SECAM || timing == CVD2_TV_PQ_SECAM || timing == SECAM_SV_IN)//SECAM
	{
		memcpy(psvdTiming, &SECAM_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PALM || timing == CVD2_TV_PQ_PALM || timing == PAL_M_SV_IN)//PAL
	{
		memcpy(psvdTiming, &PAL_M_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else if (timing == CVD2_AV_PQ_PALN || timing == CVD2_TV_PQ_PALM || timing == PAL_N_SV_IN)//PAL
	{
		memcpy(psvdTiming, &PAL_N_SVD_TIMING, sizeof(SVD_TIMING));
	}
	else//NTSC & COMMON & CURRENT_GET
	{
		memcpy(psvdTiming, &NTSC_SVD_TIMING, sizeof(SVD_TIMING));
	}
	
	if (timing == CVD2_TV_PQ_PALM || timing == CVD2_TV_PQ_PALIBGDK)
	{
		psvdTiming->advAdjust.uv_interval_enable = TRUE;
	}

	ResetSVDTestValue(timing);
}
*/
void CVideoDecoderDlg::InitialSVDValue()
{
	for (int i=0; i<CVD2_END_TIME_IN+COMMON+CURRENT_GET; i++)
	{
		ResetSVDValue(i);
	}
}

void CVideoDecoderDlg::UpdateAllUI()
{
	m_bInitializingUI = TRUE;
	BOOL bSyncTemp = m_bSVDSync;
	m_bSVDSync = FALSE;
	m_dlgSub5.UpdateUI();
	m_dlgSub1.UpdateUI();
	m_dlgSub2.UpdateUI();
	m_dlgSub3.UpdateUI();
	m_dlgSub4.UpdateUI();
	//m_dlgSub6.UpdateUI();
	m_dlgSub7.UpdateUI();
	m_dlgSub8.UpdateUI();
	m_dlgSub9.UpdateUI();
	m_dlgVDLumaAdjust.UpdateUI(0, ID_ALL);
	m_dlgVDChromaEnhance.UpdateUI(0, ID_ALL);
	m_dlgVDMISC.UpdateUI(0, ID_ALL);
	m_dlgVDDeMesh.UpdateUI();
	m_dlgVDSADWeight.UpdateUI();
	m_dlgVDHistogram.UpdateUI();

	m_bSVDSync = bSyncTemp;
	m_bInitializingUI = FALSE;
}

void CVideoDecoderDlg::WriteSVDValue(BYTE colorSys)
{
	m_bInitializingUI = TRUE;
	int nCurSel = m_cmbSource.GetCurSel();
	int i;

	//SECAM
	if (colorSys == COLOR_SYS_SECAM)
	{
		m_dlgSub7.SetValue(0, ITEM_ALL);
	}//~SECAM
	else
	{
		//N443PAL60
		/*  remove by henry's request 20170321
		if (m_nIDTiming == CVD2_AV_PQ_NTSC443 || m_nIDTiming == CVD2_AV_PQ_PAL60)
		{
			m_dlgSub6.SetValue(0, ITEM_ALL);
		}
		*/
		//~N443PAL60
		m_dlgSub1.SetValue(0, ITEM_ALL);
		m_dlgSub2.SetValue(0, ITEM_ALL);
		m_dlgSub3.SetValue(0, ITEM_ALL);
		m_dlgSub4.SetValue(0, ITEM_ALL);
	}
	
	if(colorSys != COLOR_SYS_SECAM && colorSys != COLOR_SYS_NTSC443 && colorSys != COLOR_SYS_PAL60)
	{
		m_dlgVDSADWeight.SetValue(0, ITEM_ALL);
		m_dlgVDMISC.SetValue(0, ITEM_ALL);
	}
	
	//Common
	
	m_dlgSub5.SetValue(0, ITEM_ALL);
	m_dlgSub8.SetValue(0, ITEM_ALL);
	m_dlgSub9.SetValue(0, ITEM_ALL);
	m_dlgVDLumaAdjust.SetValue(0, ITEM_ALL);
	m_dlgVDChromaEnhance.SetValue(0, ITEM_ALL);
	m_dlgVDDeMesh.SetValue(0, ITEM_ALL);
	

	if (m_bSyncScript[nCurSel])
	{
		DWORD dwAddr;
		UINT nRangeL, nRangeH;
		LPSVD_SCRIPT_UNIT psvdScriptUnit;
		int nCount = m_svdScript[nCurSel].GetSize();
		for (i=0; i<nCount; i++)
		{
			psvdScriptUnit = (LPSVD_SCRIPT_UNIT)&m_svdScript[nCurSel][i];
			dwAddr = 0x28b10000+*((WORD*)psvdScriptUnit->byAddress);
			nRangeL = psvdScriptUnit->byRange&0xf;
			nRangeH = psvdScriptUnit->byRange>>4;
			g_CFrmConnect->WriteMaskByAddr(dwAddr, nRangeL, nRangeH, psvdScriptUnit->byValue);
		}
	}
	//~Common
	m_bInitializingUI = FALSE;
}

void CVideoDecoderDlg::SetSVDValue()
{
	BYTE colorSys = GetColorSys();

	g_CFrmConnect->BeginRegCount();
	WriteSVDValue(colorSys);
	g_CFrmConnect->BeginRegProgress(_T("Writing CVD2 settings..."));
	WriteSVDValue(colorSys);
	g_CFrmConnect->EndRegProgress();
}

void CVideoDecoderDlg::ReadSVDValue()
{
	m_nIDTiming = CVD2_END_TIME_IN+CURRENT_GET;
	m_cmbSource.SetCurSel(m_nIDTiming); // Set to current page
	int nCurSel = m_cmbSource.GetCurSel();
	SVD_TIMING *psvdTiming = &m_svdBase.timing[nCurSel];
	BYTE ringValue[RING_LINEAR_ITEM] = {0};
	BYTE marginBlack[MARGIN_LINEAR_ITEM] = {0};
	BYTE marginWhite[MARGIN_LINEAR_ITEM] = {0};
	int i;
	IMAGE_ENHANCE *pImageEnhance = &psvdTiming->imageEnhance;
	ADV_ADJUST *pAdvAdj = &psvdTiming->advAdjust;
	COLOR_SHARP *pColorSharp = &psvdTiming->colorSharp;
	LUMA_ADJUST *pLumaadjust = &psvdTiming->lumaadjust;
	CHROMA_ENHANCE  *pChromaEnhance = &psvdTiming->ChromaEnhance;
	MISC_CONTROL_EXT *pMiscControlExt = &psvdTiming->MiscControlExt;
	DEMESH  *pDeMesh= &psvdTiming->DeMesh;
	DEBUG_MODE *pDebugMode = &psvdTiming->debugMode;
	SAD_WEIGHT_PLAN *pSADWeight = &psvdTiming->SADWeightPlan;
	BYTE b2D_Dot_Supress_Mode_Mode;
	BYTE colorSys = GetColorSys();
	BYTE b1ff_bit3_temp, b1ff_bit7_temp, b_4af_temp, b_4bb_temp;

	//SECAM
	if (colorSys == COLOR_SYS_SECAM)
	{
		SECAM_ADJUST *pSECAMAdj = &psvdTiming->SECAMAdjust;
		pSECAMAdj->filter1_value = g_CFrmConnect->ReadByteMaskByAddr(SECAM_FILTER1_ADDR, 0, 7);
		pSECAMAdj->filter2_value = g_CFrmConnect->ReadByteMaskByAddr(SECAM_FILTER2_ADDR, 0, 7);
		pSECAMAdj->filter3_value = g_CFrmConnect->ReadByteMaskByAddr(SECAM_FILTER3_ADDR, 0, 7);
		pSECAMAdj->net_detail_var = g_CFrmConnect->ReadByteMaskByAddr(SECAM_NET_DETAIL_VAR_ADDR, 4, 5)>>4;
		pSECAMAdj->mid_colorbar_ring_reduce_value = g_CFrmConnect->ReadByteMaskByAddr(SECAM_MID_COLBAR_RING_REDUCE_ADDR, 0, 1);
		pSECAMAdj->mid_colorbar_black_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(SECAM_MID_COLBAR_BLACK_RING_REDUCE_ADDR, 0, 3);
		pSECAMAdj->mid_colorbar_white_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(SECAM_MID_COLBAR_WHITE_RING_REDUCE_ADDR, 4, 7)>>4;
		pSECAMAdj->mid_normal_ring_reduce_value = g_CFrmConnect->ReadByteMaskByAddr(SECAM_MID_NORMAL_RING_REDUCE_ADDR, 6, 7)>>6;
		pSECAMAdj->mid_normal_black_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(SECAM_MID_NORMAL_BLACK_RING_REDUCE_ADDR, 0, 3);
		pSECAMAdj->mid_normal_white_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(SECAM_MID_NORMAL_WHITE_RING_REDUCE_ADDR, 4, 7)>>4;
		pSECAMAdj->bSECAM_Virtical_Filter_En = g_CFrmConnect->ReadByteMaskByAddr(MISC_SECAM_VIRTICAL_FILTER_ADDR, 0, 0);
		pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH = g_CFrmConnect->ReadByteMaskByAddr(MISC_SECAM_VIRTICAL_FILTER_FIELD_DIFF_THADDR, 0, 7);
		pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH = g_CFrmConnect->ReadByteMaskByAddr(MISC_SECAM_VIRTICAL_FILTER_FRAME_DIFF_THADDR, 0, 7);
	}//~SECAM
	else
	{
		pImageEnhance->mid_ring_reduce_value = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_MID_RING_REDUCE_ADDR, 0, 1);
		pImageEnhance->mid_black_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_MID_BLACK_RING_REDUCE_ADDR, 0, 3);
		pImageEnhance->mid_white_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_MID_WHITE_RING_REDUCE_ADDR, 4, 7)>>4;
		pImageEnhance->black_st_enhance = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_BLACK_ST_ENHANCE_ADDR, 0, 3);
		pImageEnhance->white_st_enhance = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_WHITE_ST_ENHANCE_ADDR, 4, 7)>>4;
		pImageEnhance->black_dy_enhance = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_BLACK_DY_ENHANCE_ADDR, 0, 3);
		pImageEnhance->white_dy_enhance = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_WHITE_DY_ENHANCE_ADDR, 4, 7)>>4;
		for(i=0; i<RING_LINEAR_ITEM; i++)
		{
			ringValue[i] = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_RING_LINEAR_ADDR+i, 0, 7);
		}
		CheckRingLinearCase(m_nIDTiming, ringValue);

		MARGIN_LINEAR *pMarginLinear = &psvdTiming->marginLinear;
		for(i=0; i<MARGIN_LINEAR_ITEM; i++)
		{
			marginBlack[i] = g_CFrmConnect->ReadByteMaskByAddr(MARGIN_LINEAR_BLACK_EDGE_ADDR+i, 0, 7);
			marginWhite[i] = g_CFrmConnect->ReadByteMaskByAddr(MARGIN_LINEAR_WHITE_EDGE_ADDR+i, 0, 7);
		}
		CheckMarginLinearCase(m_nIDTiming, marginBlack, marginWhite);

		COMB_FILTER_ADJUST *pFilterAdj = &psvdTiming->filterAdjust;
		pFilterAdj->dyst_balance_whole = g_CFrmConnect->ReadByteMaskByAddr(FILTER_DYST_BALANCE_WHOLE_ADDR, 0, 4);
		pFilterAdj->dyst_balance_local = g_CFrmConnect->ReadByteMaskByAddr(FILTER_DYST_BALANCE_LOCAL_ADDR, 0, 7);
		pFilterAdj->dyst_balance_dy_threshold = g_CFrmConnect->ReadByteMaskByAddr(FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR1, 0, 7);
		pFilterAdj->dyst_balance_dy_weighted = g_CFrmConnect->ReadByteMaskByAddr(FILTER_DYST_BALANCE_DY_WEIGHTED_ADDR, 0, 6);
		pFilterAdj->dyst_balance_color = g_CFrmConnect->ReadByteMaskByAddr(FILTER_DYST_BALANCE_COLOR_ADDR, 0, 6);
		pFilterAdj->net_reduce_freq_detect = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NET_REDUCE_FREQ_DETECT_ADDR1, 0, 7);
		pFilterAdj->net_reduce_point_circular = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR1, 0, 6);
		pFilterAdj->net_reduce_dc_variation = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NET_REDUCE_DC_VARIATION_ADDR, 0, 6);
		pFilterAdj->net_reduce_color_less = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NET_REDUCE_COLOR_LESS_ADDR, 0, 6);
		pFilterAdj->non3d_comb_filter_horizontal = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR1, 0, 6);
		pFilterAdj->non3d_comb_filter_vertical = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR1, 0, 6);
		pFilterAdj->non3d_sig_vertical_bright = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NON3D_SIG_VERTICAL_BRIGHT_ADDR, 0, 7);
		pFilterAdj->non3d_sig_vertical_color_thick = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NON3D_SIG_VERTICAL_COLOR_THICK_ADDR, 0, 7);
		pFilterAdj->non3d_sig_vertical_color_var = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NON3D_SIG_VERTICAL_COLOR_VAR_ADDR, 0, 5);
		pFilterAdj->non3d_sig_horizontal_detail = g_CFrmConnect->ReadByteMaskByAddr(FILTER_NON3D_SIG_HORIZONTAL_DETAIL_ADDR, 0, 7);
		pFilterAdj->test_enter_dyst_option = g_CFrmConnect->ReadByteMaskByAddr(FILTER_TEST_ENTER_DYST_ADDR2, 4, 5)>>4;	
		pFilterAdj->Post_Modification_En_1D = g_CFrmConnect->ReadByteMaskByAddr(FILTER_POST_MODIFICATION_EN_1D_ADDR, 4, 4)>>4;
		pFilterAdj->Post_Modification_En_2D = g_CFrmConnect->ReadByteMaskByAddr(FILTER_POST_MODIFICATION_EN_2D_ADDR, 0, 0);
		pFilterAdj->Post_Modification_Ver_Luma_Change = g_CFrmConnect->ReadByteMaskByAddr(FILTER_POST_MODIFICATION_VER_LUMA_CHANGE_ADDR, 0, 7);
		pFilterAdj->Post_Modification_Ver_Chroma_Saturation = g_CFrmConnect->ReadByteMaskByAddr(FILTER_POST_MODIFICATION_VER_CHROMA_SATURATION_ADDR, 0, 7);
		pFilterAdj->Post_Modification_Ver_Chroma_Change = g_CFrmConnect->ReadByteMaskByAddr(FILTER_POST_MODIFICATION_VER_CHROMA_CHANGE_ADDR, 0, 7);
		pFilterAdj->Post_Modification_Hor_Luma_Detail = g_CFrmConnect->ReadByteMaskByAddr(FILTER_POST_MODIFICATION_HOR_LUMA_DETAIL_ADDR, 0, 7);

		MISC_CONTROL *pMiscCtrl = &psvdTiming->miscControl;
		pMiscCtrl->edge_detect_std = g_CFrmConnect->ReadByteMaskByAddr(MISC_EDGE_DETECT_STD_ADDR, 0, 7);
		pMiscCtrl->edge_detect_coef = g_CFrmConnect->ReadByteMaskByAddr(MISC_EDGE_DETECT_COEF_ADDR, 0, 4);
		pMiscCtrl->plane_detect_std = g_CFrmConnect->ReadByteMaskByAddr(MISC_PLANE_DETECT_STD_ADDR, 0, 7);
		pMiscCtrl->plane_detect_coef = g_CFrmConnect->ReadByteMaskByAddr(MISC_PLANE_DETECT_COEF_ADDR, 0, 4);
		pMiscCtrl->env_variation_std = g_CFrmConnect->ReadByteMaskByAddr(MISC_ENV_VARIATION_STD_ADDR, 0, 6);
		pMiscCtrl->env_variation_coef = g_CFrmConnect->ReadByteMaskByAddr(MISC_ENV_VARIATION_COEF_ADDR, 0, 4);
		pMiscCtrl->dy_compensation_if = g_CFrmConnect->ReadByteMaskByAddr(MISC_DY_COMPENSATION_IF_ADDR1, 0, 3);
		pMiscCtrl->dy_compensation_fsc = g_CFrmConnect->ReadByteMaskByAddr(MISC_DY_COMPENSATION_FSC_ADDR1, 4, 7)>>4;
		pMiscCtrl->dy_compensation_simularity = g_CFrmConnect->ReadByteMaskByAddr(MISC_DY_COMPENSATION_SIMULARITY_ADDR, 0, 4);
		pMiscCtrl->st_low_freq_down = g_CFrmConnect->ReadByteMaskByAddr(MISC_ST_LOW_FREQ_DOWN_ADDR, 0, 7);
		pMiscCtrl->st_low_freq_up = g_CFrmConnect->ReadByteMaskByAddr(MISC_ST_LOW_FREQ_UP_ADDR, 0, 7);
		pMiscCtrl->st_whole_freq_down = g_CFrmConnect->ReadByteMaskByAddr(MISC_ST_WHOLE_FREQ_DOWN_ADDR, 0, 7);
		pMiscCtrl->st_whole_freq_up = g_CFrmConnect->ReadByteMaskByAddr(MISC_ST_WHOLE_FREQ_UP_ADDR, 0, 7);
		pMiscCtrl->bFalse_Color_Reduction_Mode = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_MODE_ADDR, 0, 2);
		pMiscCtrl->bFalse_Color_Reduction_Luma_TH = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_LUMA_TH_ADDR, 0, 7);
		pMiscCtrl->bFalse_Color_Reduction_Chroma_TH = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_CHROMA_TH_ADDR, 0, 7);
		pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR, 4, 7)>>4;
		pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR, 0, 3);
		if(g_nChipID >= CHIP_ID_8506)
		{
			b_4af_temp = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, 0, 7);
			pMiscCtrl->bFalse_Color_Reduction_Cb_Gain = (b_4af_temp & 0x70)>>4;
			pMiscCtrl->bFalse_Color_Reduction_Cr_Gain = (b_4af_temp & 0x07);
			if((b_4af_temp&0x88) == 0x88) // blend mode = 4af[7] & 4af[3]
			{
				pMiscCtrl->bFalse_Color_Blend_Mode = 1;
			}
			else
			{
				pMiscCtrl->bFalse_Color_Blend_Mode = 0;
			}
		}
		else
		{
			pMiscCtrl->bFalse_Color_Reduction_Cb_Gain = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, 4, 7)>>4;
			pMiscCtrl->bFalse_Color_Reduction_Cr_Gain = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, 0, 3);
		}
		
		pMiscCtrl->bFalse_Color_Reduction_Mot_DLY = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_MOT_DLY_ADDR, 0, 7);
		pMiscCtrl->bFalse_Color_Coner_Diff_TH = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_CONER_DIFF_TH_ADDR, 0, 7);
		pMiscCtrl->bFalse_Color_Hor_C_TH = g_CFrmConnect->ReadByteMaskByAddr(MISC_FALSE_COLOR_REDUCTION_CONER_HOR_C_TH_ADDR, 0, 7);
	}

	//Common
	pImageEnhance->low_ring_reduce_value = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_LOW_RING_REDUCE_ADDR, 0, 1);
	pImageEnhance->low_black_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_LOW_BLACK_RING_REDUCE_ADDR, 0, 3);
	pImageEnhance->low_white_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_LOW_WHITE_RING_REDUCE_ADDR, 4, 7)>>4;
	pImageEnhance->high_ring_reduce_value = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_HIGH_RING_REDUCE_ADDR, 2, 3)>>2;
	pImageEnhance->high_black_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_HIGH_BLACK_RING_REDUCE_ADDR, 0, 3);
	pImageEnhance->high_white_ring_reduce = g_CFrmConnect->ReadByteMaskByAddr(IMAGE_HIGH_WHITE_RING_REDUCE_ADDR, 4, 7)>>4;

	//adv adjust
	pAdvAdj->non3d_comb_color_low_bound = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_BOUND_ADDR, 0, 7);
	pAdvAdj->non3d_comb_color_low = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_ADDR, 0, 7);
	pAdvAdj->non3d_comb_color_low_thick_normal = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR, 0, 1);
	pAdvAdj->non3d_comb_color_low_thick_nstd = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR, 6, 7)>>6;
	pAdvAdj->non3d_comb_color_mid = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_MID_ADDR, 0, 7);
	pAdvAdj->non3d_comb_color_mid_thick_normal = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR, 0, 1);
	pAdvAdj->non3d_comb_color_mid_thick_nstd = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR, 6, 7)>>6;
	pAdvAdj->non3d_comb_color_high_bound = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_BOUND_ADDR, 0, 7);
	pAdvAdj->non3d_comb_color_high = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_ADDR, 0, 7);
	pAdvAdj->non3d_comb_color_high_thick_normal = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR, 0, 1);
	pAdvAdj->non3d_comb_color_high_thick_nstd = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR, 6, 7)>>6;
	pAdvAdj->non3d_comb_color_less = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_LESS_ADDR, 0, 7);
	pAdvAdj->non3d_comb_color_normal = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NON3D_COMB_COLOR_NORMAL_ADDR, 0, 7);
      if(g_nChipID >= CHIP_ID_8503E)
      {
            pAdvAdj->sw_st_noise_small = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_SMALL_NEW_ADDR, 0, 7);
            pAdvAdj->sw_st_noise_mid = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_MID_NEW_ADDR, 0, 7);
            pAdvAdj->sw_st_noise_big = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_BIG_NEW_ADDR, 0, 7);
            pAdvAdj->sw_st_noise_strong = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_STRONG_NEW_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_small = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_SMALL_NEW_ADDR, 0, 6);
            pAdvAdj->sw_color_noise_mid = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_MID_NEW_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_big = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_BIG_NEW_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_strong = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_STRONG_NEW_ADDR, 0, 7);             
      }
      else
      {
            pAdvAdj->sw_st_noise_small = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_SMALL_ADDR, 0, 7);
            pAdvAdj->sw_st_noise_mid = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_MID_ADDR, 0, 7);
            pAdvAdj->sw_st_noise_big = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_BIG_ADDR, 0, 7);
            pAdvAdj->sw_st_noise_strong = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_ST_NOISE_STRONG_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_small = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_SMALL_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_mid = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_MID_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_big = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_BIG_ADDR, 0, 7);
            pAdvAdj->sw_color_noise_strong = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLOR_NOISE_STRONG_ADDR, 0, 7);             
      }
	
	pAdvAdj->dc3d_normal_color_threshold = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_DC3D_NORMAL_COLOR_THRESHOLD_ADDR, 0, 7);
	pAdvAdj->dc3d_colorless_threshold = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_DC3D_COLORLESS_THRESHOLD_ADDR, 0, 7);
	pAdvAdj->dc3d_color_conti_edge = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_DC3D_COLOR_CONTI_EDGE_ADDR, 0, 7);
	pAdvAdj->dc3d_color_low_freq = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_DC3D_COLOR_LOW_FREQ_ADDR, 0, 6);
	pAdvAdj->dc3d_color_high_freq = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_DC3D_COLOR_HIGH_FREQ_ADDR, 0, 6);
	pAdvAdj->dc3d_color_freq_enable = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_DC3D_COLOR_FREQ_ENABLE_ADDR, 7, 7)>>7;
	pAdvAdj->sw_colorful_adj = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SW_COLORFUL_ADJ_ADDR, 0, 7);
	pAdvAdj->uv_interval_enable = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_UV_INTERVAL_ENABLE_ADDR, 7, 7)>>7;
	pAdvAdj->reduce_wrong_color_enable = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_REDUCE_WRONG_COLOR_ENABLE_ADDR, 6, 6)>>6;
	pAdvAdj->secam_color_average_amplitude = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SECAM_COLOR_AVERAGE_AMPLITUDE_ADDR, 0, 7);
	pAdvAdj->secam_color_immediate_amplitude = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SECAM_COLOR_IMMEDIATE_AMPLITUDE_ADDR, 0, 7);
	pAdvAdj->secam_color_dy_average_amplitude = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SECAM_COLOR_DY_AVERAGE_AMPLITUDE_ADDR, 0, 3);
	pAdvAdj->secam_color_dy_immediate_amplitude = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE_ADDR, 4, 7)>>4;
	pAdvAdj->false_color_compen_enable = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_FALSE_COLOR_COMPEN_ENABLE_ADDR, 7, 7)>>7;
	pAdvAdj->false_color_compen_intensity = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_FALSE_COLOR_COMPEN_INTENSITY_ADDR, 0, 3);
	pAdvAdj->ntsc_motion_static_lack_color = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_MOTION_STATIC_LACK_COLOR_ADDR, 0, 4);
	pAdvAdj->ntsc_motion_static_normal = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_MOTION_STATIC_NORMAL_ADDR, 0, 4);
	pAdvAdj->ntsc_lack_color_chroma_change = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_LACK_COLOR_CHROMA_CHANGE_ADDR, 0, 6);
	pAdvAdj->ntsc_lack_color_flat_counter = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_LACK_COLOR_FLAT_COUNTER_ADDR, 0, 3);
	pAdvAdj->ntsc_lack_color_flat_th = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_LACK_COLOR_FLAT_TH_ADDR, 0, 7);
	pAdvAdj->ntsc_normal_chroma_change = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_NORMAL_CHROMA_CHANGE_ADDR, 0, 6);
	pAdvAdj->ntsc_normal_flat_counter = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_NORMAL_FLAT_COUNTER_ADDR, 0, 3);
	pAdvAdj->ntsc_normal_flat_th = g_CFrmConnect->ReadByteMaskByAddr(ADVADJ_NTSC_NORMAL_FLAT_TH_ADDR, 0, 7);

	//color sharp
	pColorSharp->color_cb_first = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CB_FIRST_ADDR, 4, 6)>>4;
	pColorSharp->color_cr_first = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CR_FIRST_ADDR, 4, 6)>>4;
	pColorSharp->color_cb_second = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CB_SECOND_ADDR1, 0, 7);
	pColorSharp->color_cr_second = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CR_SECOND_ADDR1, 0, 7);
	pColorSharp->color_cb_third_value[0] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CBCR_THIRD_ADDR, 4, 4)>>4;
	pColorSharp->color_cb_third_value[1] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CBCR_THIRD_ADDR, 0, 1);
	pColorSharp->color_cr_third_value[0] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CBCR_THIRD_ADDR, 5, 5)>>5;
	pColorSharp->color_cr_third_value[1] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CBCR_THIRD_ADDR, 2, 3)>>2;
	pColorSharp->uvdelay_cb_slope = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_SLOPE_ADDR, 2, 3)>>2;
	pColorSharp->uvdelay_cr_slope = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_SLOPE_ADDR, 0, 1);
	//pColorSharp->uvdelay_cb_interval = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 4, 6)>>4;
	//pColorSharp->uvdelay_cr_interval = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 0, 2);
	pColorSharp->color_cb_sig_width = g_CFrmConnect->ReadByteMaskByAddr(COLOR_SIG_CB_WIDTH_ADDR1, 0, 3);
	pColorSharp->color_cr_sig_width = g_CFrmConnect->ReadByteMaskByAddr(COLOR_SIG_CR_WIDTH_ADDR1, 0, 3);
	CheckColorSharp(m_nIDTiming);
	pColorSharp->uvdelay_scene_cross_cb_G2M = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 4, 6)>>4;
	pColorSharp->uvdelay_scene_cross_cb_M2G = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR, 4, 6)>>4;
	pColorSharp->uvdelay_scene_cross_cb_Y2C = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR, 4, 6)>>4;
	pColorSharp->uvdelay_scene_cross_cb_C2Y = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR, 4, 6)>>4;
	pColorSharp->uvdelay_scene_cross_cb_R2B = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR, 4, 6)>>4;
	pColorSharp->uvdelay_scene_cross_cb_B2R = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR, 4, 6)>>4;
	pColorSharp->uvdelay_scene_cross_cr_G2M = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 0, 2);
	pColorSharp->uvdelay_scene_cross_cr_M2G = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR, 0, 2);
	pColorSharp->uvdelay_scene_cross_cr_Y2C = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR, 0, 2);
	pColorSharp->uvdelay_scene_cross_cr_C2Y = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR, 0, 2);
	pColorSharp->uvdelay_scene_cross_cr_R2B = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR, 0, 2);
	pColorSharp->uvdelay_scene_cross_cr_B2R = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR, 0, 2);
	b1ff_bit3_temp = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 3, 3)>>3;
	b1ff_bit7_temp = g_CFrmConnect->ReadByteMaskByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 7, 7)>>7;
	
	if(b1ff_bit3_temp == 0 && b1ff_bit7_temp == 0)
	{
		pColorSharp->uvdelay_dbg_pixel_delay = 0;	
	}
	else if(b1ff_bit3_temp == 1 && b1ff_bit7_temp == 0)
	{
		pColorSharp->uvdelay_dbg_pixel_delay = 1;	
	}
	else if(b1ff_bit3_temp == 0 && b1ff_bit7_temp == 1)
	{
		pColorSharp->uvdelay_dbg_pixel_delay = 2;	
	}
	else if(b1ff_bit3_temp ==1 && b1ff_bit7_temp == 1)
	{
		pColorSharp->uvdelay_dbg_pixel_delay = 3;	
	}
	pColorSharp->color_low_saturation_scene = g_CFrmConnect->ReadByteMaskByAddr(COLOR_LOW_SATURATION_SCENE_ADDR, 0, 7);
	pColorSharp->byp_bw_length = g_CFrmConnect->ReadByteMaskByAddr(COLOR_BYP_BW_ADDR, 0, 1);
	pColorSharp->bByp_BW_en = g_CFrmConnect->ReadByteMaskByAddr(COLOR_BYP_BW_ADDR, 3, 3)>>3;
	pColorSharp->bAxis_SW_en = g_CFrmConnect->ReadByteMaskByAddr(COLOR_BYP_BW_ADDR, 2, 2)>>2;
	
	b_4bb_temp = g_CFrmConnect->ReadByteMaskByAddr(CBCR_DELAY_STAGE_2_MODE_ADDR, 0, 7);
	if(b_4bb_temp == 0xb)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 1;
	}
	else if(b_4bb_temp == 0x10)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 2;
	}
	else if(b_4bb_temp == 0xf)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 3;
	}
	else if(b_4bb_temp == 0xe)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 4;
	}
	else if(b_4bb_temp == 0x13)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 5;
	}
	else if(b_4bb_temp == 0x12)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 6;
	}
	else if(b_4bb_temp == 0x11)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 7;
	}
      else if(b_4bb_temp == 0x1)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 8;
	}
      else if(b_4bb_temp == 0x2)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 9;
	}
      else if(b_4bb_temp == 0x3)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 10;
	}
      else if(b_4bb_temp == 0x4)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 11;
	}
      else if(b_4bb_temp == 0x6)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 12;
	}
      else if(b_4bb_temp == 0x7)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 13;
	}
      else if(b_4bb_temp == 0x8)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 14;
	}
      else if(b_4bb_temp == 0x9)
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 15;
	}
	else
	{
		pColorSharp->CbCr_Delay_Satge_2_Mode = 0;
	}	

	pColorSharp->CbCr_Delay_Satge_2_Enable = g_CFrmConnect->ReadByteMaskByAddr(CBCR_DELAY_STAGE_2_ENABLE_ADDR, 0, 5);
	pColorSharp->CbCr_Delay_Satge_2_Color_Range = g_CFrmConnect->ReadByteMaskByAddr(CBCR_DELAY_STAGE_2_COLOR_RANGE_ADDR, 0, 7);
	pColorSharp->CbCr_Delay_Satge_2_Threshold = g_CFrmConnect->ReadByteMaskByAddr(CBCR_DELAY_STAGE_2_THRESHOLD_ADDR, 0, 6);

	//Luma Adjust
	pLumaadjust->Color_Saturation_21C_Status =  g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_COLOR_SATURATION_ADDR, 0, 7);
	pLumaadjust->Noise_Level_23E_Status =  g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_NOISE_LEVEL_23E_STATUS_ADDR, 0, 7);
	pLumaadjust->Color_Saturation_TH_1 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_COLOR_SATURATION_TH_1_ADDR, 0, 7);
	pLumaadjust->Color_Saturation_TH_2 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_COLOR_SATURATION_TH_2_ADDR, 0, 7);
	pLumaadjust->Noise_Level_TH = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_NOISE_LEVEL_TH_ADDR, 0, 5);
	pLumaadjust->Trend_Mode = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MODE_ADDR, 0, 3);
	pLumaadjust->Trend_LowSat_1D = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_LOWSAT_ADDR, 0, 3);
	pLumaadjust->Trend_LowSat_2D = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_LOWSAT_ADDR, 4, 7)>>4;
	pLumaadjust->Trend_MidSat_1D = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MIDSAT_ADDR, 0, 3);
	pLumaadjust->Trend_MidSat_2D = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MIDSAT_ADDR, 4, 7)>>4;
	pLumaadjust->Trend_HighSat_1D = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_HIGHSAT_ADDR, 0, 3);
	pLumaadjust->Trend_HighSat_2D = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_HIGHSAT_ADDR, 4, 7)>>4;	
	pLumaadjust->EdgeModify_Strength_H = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_EDGEMODIFY_ADDR, 6, 7)>>6;
	pLumaadjust->EdgeModify_Strength_V = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_EDGEMODIFY_ADDR, 4, 5)>>4;
	pLumaadjust->EdgeModify_Sensitive = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_EDGEMODIFY_ADDR, 0, 3);
	pLumaadjust->b3DComp_LowSat_H = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR, 0, 3);
	pLumaadjust->b3DComp_LowSat_V = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR, 4, 7)>>4;
	pLumaadjust->b3DComp_MidSat_H = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR, 0, 3);
	pLumaadjust->b3DComp_MidSat_V = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR, 4, 7)>>4;
	pLumaadjust->b3DComp_HighSat_H = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR, 0, 3);	
	pLumaadjust->b3DComp_HighSat_V = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR, 4, 7)>>4;
	pLumaadjust->H_Col_Edge_Normal_Hi = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_NORMAL_HI_ADDR, 0, 7);	
	pLumaadjust->H_Col_Edge_Normal_Lo = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_NORMAL_LO_ADDR, 0, 7);	
	pLumaadjust->H_Col_Edge_Noisy_Hi = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_NOISY_HI_ADDR, 0, 7);	
	pLumaadjust->H_Col_Edge_Noisy_Lo = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_NOISY_LO_ADDR, 0, 7);	
	pLumaadjust->H_Col_Edge_R1R4_Pdiff = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R1R4_ADDR, 0, 7);	
	pLumaadjust->V_Col_Ramp_Pdiff = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_VER_COL_RAMP_DET_P_DIFF_ADDR, 0, 7);	
	pLumaadjust->V_Col_Ramp_Ldiff = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_VER_COL_RAMP_DET_L_DIFF_ADDR, 0, 7);	
	pLumaadjust->V_Col_Ramp_Sat = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_VER_COL_RAMP_DET_SAT_ADDR, 0, 7);	
	pLumaadjust->b1D_Comp_Cdiff = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_C_DIFF_ADDR, 0, 7);	
	pLumaadjust->b1D_Comp_LowSat = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_LOWSAT_ADDR, 0, 7);
	pLumaadjust->b1D_Comp_MidSat = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_MIDSAT_ADDR, 0, 7);	
	pLumaadjust->b1D_Comp_HighSat = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_HIGHSAT_ADDR, 0, 7);	
	pLumaadjust->b1D_Comp_Chroma = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_CHROMA_ADDR, 0, 7);	
	pLumaadjust->EdgeModifyEn = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_EDGEMODIFY_EN_ADDR, 6, 6)>>6;	
	pLumaadjust->b3DCompensate_En_C = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_3D_COMPENSATE_EN_ADDR, 1, 1)>>1;
	pLumaadjust->H_Col_Edge_R1 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 0, 0);	
	pLumaadjust->H_Col_Edge_R2 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 1, 1)>>1;	
	pLumaadjust->H_Col_Edge_R3 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 2, 2)>>2;	
	pLumaadjust->H_Col_Edge_R4 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 3, 3)>>3;	
	pLumaadjust->H_Col_Edge_R5 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 4, 4)>>4;	
	pLumaadjust->H_Col_Edge_R6 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 5, 5)>>5;	
	pLumaadjust->H_Col_Edge_R7 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 6, 6)>>6;	
	pLumaadjust->H_Col_Edge_R8 = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, 7, 7)>>7;	
	pLumaadjust->b1D_Compensate_En = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_ADDR, 0, 0);	
	pLumaadjust->b1D_Compensate_PhaseCheck = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_ADDR, 2, 2)>>2;	
	pLumaadjust->b1D_Compensate_High_Saturation = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_ADDR, 3, 3)>>3;	
	pLumaadjust->b1D_Compensate_Advance_1D_judge = g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_1D_COMPENSATE_ADDR, 1, 1)>>1;
	
	if(g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_DEBUG_ADDR, 3, 7)>>3 == 0x15) // 0x28b10251
	{
		pLumaadjust->Trend_Debug = 1;
		pDeMesh->Comb_DeMesh_DC_En = 1;
		if(g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MODE_ADDR, 3, 7) == 0x9)
		{
			pLumaadjust->EdgeModify_Debug = 1;
		}
		else
		{
			pLumaadjust->EdgeModify_Debug = 0;
		}

		if(g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MODE_ADDR, 3, 7) == 0x7)
		{
			pLumaadjust->H_Col_Edge_Debug = 1;
		}
		else
		{
			pLumaadjust->H_Col_Edge_Debug = 0;
		}
		if(g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MODE_ADDR, 3, 7) == 0x8)
		{
			pLumaadjust->b1D_Compensate_Debug = 1;
		}

		if(g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_DEBUG_1_ADDR, 0, 3) == 0x4)// 0x28b10501
		{
			pDeMesh->Comb_DeMesh_HFY_Debug = 1;
		}
		else
		{
			pDeMesh->Comb_DeMesh_HFY_Debug = 0;
		}
		
		
		
	}
	else
	{
		pLumaadjust->Trend_Debug = 0;
		pLumaadjust->EdgeModify_Debug = 0;
		pLumaadjust->H_Col_Edge_Debug = 0;
		pLumaadjust->b1D_Compensate_Debug = 0;
		pDeMesh->Comb_DeMesh_DC_En = 0;
	}

	if((g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_TREND_MODE_ADDR, 0, 3) == 0x6)  && (g_CFrmConnect->ReadByteByAddr(LUMAADJ_EDGEMODIFY_EN_ADDR) == 0xeb) && ((g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_VER_COL_RAMP_DET_DEBUG_ADDR, 5, 5)>>5) == 0x1))
	{
		pLumaadjust->V_Col_Ramp_Debug = 1;
	}
	else
	{
		pLumaadjust->V_Col_Ramp_Debug = 0;
	}
	

	//Chroma Enhance 
	if((g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_1_ADDR,3,7) == 0xa8 && (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_2_ADDR,0,3)) == 0xe))
	{
		pChromaEnhance->False_Color_Eliminate_Debug = 1;
	}
	else
	{
		pChromaEnhance->False_Color_Eliminate_Debug = 0;
	}
	pChromaEnhance->False_Color_Eliminate_Th_1 = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_TH_1_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Th_2 = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_TH_2_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_LOW_SAT_S_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_LOW_SAT_T_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_MID_SAT_S_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_MID_SAT_T_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_HIGH_SAT_S_ADDR, 0, 7); 
	pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_HIGH_SAT_T_ADDR, 0, 7); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_En = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ENABLE_ADDR, 4, 4)>>4; 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Mode2 = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_MISC_ADDR, 0, 3); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_0 = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR, 0, 0); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_1 = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR, 1, 1)>>1; 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H_ADDR, 0, 7); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V_ADDR, 0, 7); 
	if(g_nChipID >= CHIP_ID_8503)
	{	
		pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI_ADDR, 0, 5); 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC_ADDR, 0, 3); 
	}
	else
	{
		pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI_ADDR, 0, 7); 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC_ADDR, 0, 7); 
	}
	pChromaEnhance->Adaptive_Chroma_Sharpness_Width = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_WIDTH_ADDR, 0, 3); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[0] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_1_ADDR, 0, 7); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[1] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_2_ADDR, 0, 7); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[2] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_3_ADDR, 0, 7); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[3] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_4_ADDR, 0, 7); 
	pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[4] = 0xff;
	if(g_nChipID >= CHIP_ID_8503)
	{
		
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR,0,2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR,4,6))>>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR,0,2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR, 4, 6)) >>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR, 0, 2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR, 4, 6)) >>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR, 0, 2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR, 4, 6)) >>4;
	}
	else
	{
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] = g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR)&0x07; 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR)&0x38)>>3; 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] = ((g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR)&0xc0)>>6) + ((g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR)&0xc0)>>6) ; 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR)&0x0e)>>1;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR)&0x70)>>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] = (((g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR)&0x80)>>7)<<2) + (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR)&0x03);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR)&0x1c)>>2;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR)&0xe0)>>5;
	}
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[4] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CR_FIRST_ADDR,0,2);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[9] = 7;
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[0] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_1_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[1] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_2_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[2] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_3_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[3] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_4_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[4] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CR_SECOND_ADDR2, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[5] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_5_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[6] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_6_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[7] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_7_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[8] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_8_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[9] = 0xff;
	if(g_nChipID >= CHIP_ID_8503)
	{
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR,0,2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR,4,6))>>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR, 0, 2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR, 4, 6)) >>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR, 0, 2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR, 4, 6)) >>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR, 0, 2);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] = (g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR, 4, 6)) >>4;
	}
	else
	{
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] = g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_1_ADDR)&0x07; 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_1_ADDR)&0x38)>>3; 
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] = ((g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_1_ADDR)&0xc0)>>6) +((g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR)&0xc0)>>6);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR)&0x0e)>>1;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR)&0x70)>>4;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] = (((g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR)>>7)<<2) + g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR)&0x03);
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR)&0x1c)>>2;
		pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] = (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR)&0xe0)>>5;
	}
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[4] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CB_FIRST_ADDR,0,2);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[9] = 7;
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[0] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_1_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[1] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_2_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[2] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_3_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[3] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_4_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[4] = g_CFrmConnect->ReadByteMaskByAddr(COLOR_CB_SECOND_ADDR2, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[5] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_5_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[6] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_6_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[7] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_7_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[8] = g_CFrmConnect->ReadByteMaskByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_8_ADDR, 0, 7);
	pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[9] = 0xff;

	//MISC Ext
	/*
	if(g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_PSEUDO_LB_MODE_ADDR, 0, 1) == 0)
	{
		pMiscControlExt->Pseudo_LB_Mode = 3; //Single
	}
	else
	{
		pMiscControlExt->Pseudo_LB_Mode = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_PSEUDO_LB_MODE_ADDR, 0, 1) -1;
	}
	
	pMiscControlExt->Pseudo_LB_Sol = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_PSEUDO_LB_SOL_ADDR, 0, 7);
	*/
	if(g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_DEBUG_ADDR, 0, 3) == 0xc && g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_DEBUG2_ADDR, 3, 7) == 0x15)
	{
		pMiscControlExt->b2D_Dot_Supress_Mode_Range_Debug = 1;
	}
	else
	{
		pMiscControlExt->b2D_Dot_Supress_Mode_Range_Debug = 0;
	}
	
	pMiscControlExt->b2D_Dot_Supress_Mode_Range_DC = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR, 0, 3);
	pMiscControlExt->b2D_Dot_Supress_Mode_Range_Sat = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_SAT_ADDR, 0, 7);
	pMiscControlExt->b2D_Dot_Supress_Mode_Range_En = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_EN_ADDR, 5, 5)>>5;

	b2D_Dot_Supress_Mode_Mode = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR, 4, 7)>>4;
	if(b2D_Dot_Supress_Mode_Mode == 0xf)
	{
		pMiscControlExt->b2D_Dot_Supress_Mode_Mode = 8; //Force mode
	}
	else if(b2D_Dot_Supress_Mode_Mode < 5)
	{
		pMiscControlExt->b2D_Dot_Supress_Mode_Mode = b2D_Dot_Supress_Mode_Mode;
	}
	else
	{
		pMiscControlExt->b2D_Dot_Supress_Mode_Mode = b2D_Dot_Supress_Mode_Mode - 5;
	}

	pMiscControlExt->Noise_Level_Th_1 = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH1_ADDR, 0, 7);
	pMiscControlExt->Noise_Level_Th_2 = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH2_ADDR, 0, 7);
	pMiscControlExt->Noise_Level_Th_3 = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH3_ADDR, 0, 7);

    if(g_nChipID == CHIP_ID_8506)
    {
        pMiscControlExt->Black_Flag_Setting_Low_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_LOW_THRESHOLD_ADDR, 0, 7);
        pMiscControlExt->Black_Flag_Setting_Middle_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD_ADDR, 0, 7);
        pMiscControlExt->Black_Flag_Setting_Big_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_BIG_THRESHOLD_ADDR, 0, 7);
        pMiscControlExt->Black_Flag_Setting_Huge_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_BLACK_FLAG_SETTING_HUGE_THRESHOLD_ADDR, 0, 7);
          
        pMiscControlExt->Frame_Cycle_Th_1 = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH1_ADDR, 0, 7);
        pMiscControlExt->Frame_Cycle_Th_2 = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH2_ADDR, 0, 7);
        pMiscControlExt->Frame_Cycle_Th_3 = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH3_ADDR, 0, 7);
        pMiscControlExt->Frame_Cycle_Setting_Low_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_LOW_THRESHOLD_ADDR, 0, 6);
        pMiscControlExt->Frame_Cycle_Setting_Middle_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD_ADDR, 0, 7);
        pMiscControlExt->Frame_Cycle_Setting_Big_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_BIG_THRESHOLD_ADDR, 0, 7);
        pMiscControlExt->Frame_Cycle_Setting_Huge_Threshold = g_CFrmConnect->ReadByteMaskByAddr(MISCEXT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD_ADDR, 0, 7);
    }
	//DeMesh
	if(g_nChipID >= CHIP_ID_8503)
	{
		pDeMesh->DeMesh_Strength_Pre = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_PRE_VER2_ADDR, 0, 6);
		pDeMesh->DeMesh_Strength_Pre_En = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_PRE_VER2_ADDR, 7, 7)>>7;
		pDeMesh->DeMesh_Strength_Post = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_POST_VER2_ADDR, 0, 6);
		pDeMesh->DeMesh_Strength_Post_En = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_POST_VER2_ADDR, 0, 7)>>7;	
	}
	else
	{
		pDeMesh->DeMesh_Strength_Pre = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_PRE_ADDR, 0, 6);
		pDeMesh->DeMesh_Strength_Pre_En = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_PRE_ADDR, 7, 7)>>7;
		pDeMesh->DeMesh_Strength_Post = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_POST_ADDR, 0, 6);
		pDeMesh->DeMesh_Strength_Post_En = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_POST_ADDR, 0, 7)>>7;	
	}

	if(g_nChipID >= CHIP_ID_8506)
	{
		pDeMesh->Comb_DeMesh_21C_Status =  g_CFrmConnect->ReadByteMaskByAddr(LUMAADJ_COLOR_SATURATION_ADDR, 0, 7);
		
		pDeMesh->DeMesh_Strength_Flag_Mode = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_FLAG_MODE_ADDR, 7, 7)>>7;
		pDeMesh->DeMesh_Strength_Motion = g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_MOTION_ADDR, 0, 6);
		pDeMesh->DeMesh_Strength_Pipe_Delay =  g_CFrmConnect->ReadByteMaskByAddr(DEMESH_STRENGTH_PIPE_DELAY_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_HFY_Mode  = g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MODE_ADDR, 0, 1);
		pDeMesh->Comb_DeMesh_DC_En  = g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MODE_ADDR, 2, 2)>>2;


		pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_LOW_SAT_1D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MID_SAT_1D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_HIGH_SAT_1D_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_LOW_SAT_2D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MID_SAT_2D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_HIGH_SAT_2D_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_LOW_SAT_3D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MID_SAT_3D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_HIGH_SAT_3D_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MID_SAT_CHROMA_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_LOW_SAT_GAIN_ADDR, 0, 3);
		pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_MID_SAT_GAIN_ADDR, 0, 3);
		pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_HFY_HIGH_SAT_GAIN_ADDR, 0, 3);

		pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_LOW_SAT_1D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_MID_SAT_1D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_HIGH_SAT_1D_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_LOW_SAT_2D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_MID_SAT_2D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_HIGH_SAT_2D_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_LOW_SAT_3D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_MID_SAT_3D_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_HIGH_SAT_3D_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_LOW_SAT_CHROMA_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_MID_SAT_CHROMA_TH_ADDR, 0, 7);
		pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH_ADDR, 0, 7);

		pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_LOW_SAT_GAIN_ADDR, 4, 7) >> 4;
		pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_MID_SAT_GAIN_ADDR, 4, 7) >> 4;
		pDeMesh->Comb_DeMesh_DC_High_Sat_Gain =  g_CFrmConnect->ReadByteMaskByAddr(COMB_DEMESH_DC_HIGH_SAT_GAIN_ADDR, 4, 7) >> 4;
	}

	//debug
	pDebugMode->debug_mode_adjust_value[0] = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_MARK_MODE_ADDR1, 3, 7)>>3;
	pDebugMode->debug_mode_adjust_value[1] = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_MARK_MODE_ADDR2, 4, 4)>>4;
	pDebugMode->debug_mode_adjust_value[2] = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_MARK_MODE_ADDR3, 6, 7)>>6;
	pDebugMode->debug_dyst_whole_balance = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_DYST_BALANCE_WHOLE_ADDR, 5, 7)>>5;
	pDebugMode->debug_st_noise_reduce = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_ST_NOISE_REDUCE_ADDR, 4, 7)>>4;
	pDebugMode->debug_misc_env_variation = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_MISC_ENV_VARIATION_ADDR, 0, 4);

	//Dering filter
	pDebugMode->Dering_Filter_Var_Scale = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_VAR_SCALE, 0, 3);
	pDebugMode->Dering_Filter_Var_Gain_W = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_GAIN_W, 0, 3);
	pDebugMode->Dering_Filter_Var_Gain_B = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_GAIN_B, 0, 3);
	pDebugMode->Dering_Filter_Var_Gain_M = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_GAIN_M, 0, 3);    
	pDebugMode->Dering_Filter_Filter_Gain_W = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_GAIN_W, 4, 7)>>4;
	pDebugMode->Dering_Filter_Filter_Gain_B = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_GAIN_B, 4, 7)>>4;
	pDebugMode->Dering_Filter_Filter_Gain_M= g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_GAIN_M, 4, 7)>>4;    
	pDebugMode->Dering_Filter_C_Diff_TH = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_C_DIFF_TH, 0, 7);
      pDebugMode->Dering_Filter_C_Diff_TH_Lo = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_C_DIFF_TH_LO, 0, 7);
	pDebugMode->Dering_Filter_Var_TH_EN = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_VAR_TH_EN, 0, 7);
	pDebugMode->Dering_Filter_Var_TH_IIR = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_VAR_TH_IIR, 0, 7);
	pDebugMode->Dering_Filter_Mot_DLY = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_MOT_DLY, 0, 7);
	pDebugMode->Dering_Filter_B_M_TH = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_B_W_TH, 0, 3);
      pDebugMode->Dering_Filter_M_W_TH = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_B_W_TH, 4, 7)>>4;
	pDebugMode->Dering_Filter_Diff_TH_S = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_DIFF_TH_S, 0, 7);
	pDebugMode->Dering_Filter_Diff_TH_L = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_DIFF_TH_L, 0, 7);
	pDebugMode->Dering_Filter_Force_All = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_MISC_ADDR, 3, 3)>>3;
	pDebugMode->Dering_Filter_Highlight = g_CFrmConnect->ReadByteMaskByAddr(DERING_FILTER_MISC_ADDR, 2, 2)>>2;

	//SAD Weight
	pSADWeight->bSADWeightEn = g_CFrmConnect->ReadByteMaskByAddr(SAD_WEIGHT_EN_ADDR, 7, 7)>>7;
	for(i=0; i<SAD_WEIGHT_VARIANCE_ITEM; i++)
	{
		ringValue[i] = g_CFrmConnect->ReadByteMaskByAddr(SAD_WEIGHT_ADDR+i, 0, 7);
	}
	CheckSADWeightCase(m_nIDTiming, ringValue);
	
	//if (m_bSyncScript[nCurSel])
	{
		DWORD dwAddr;
		UINT nRangeL, nRangeH;
		LPSVD_SCRIPT_UNIT psvdScriptUnit;
		int nCount = m_svdScript[nCurSel].GetSize();
		for (i=0; i<nCount; i++)
		{
			psvdScriptUnit = (LPSVD_SCRIPT_UNIT)&m_svdScript[nCurSel][i];
			dwAddr = 0x28b10000+*((WORD*)psvdScriptUnit->byAddress);
			nRangeL = psvdScriptUnit->byRange&0xf;
			nRangeH = psvdScriptUnit->byRange>>4;
			psvdScriptUnit->byValue = (BYTE)(g_CFrmConnect->ReadByteMaskByAddr(dwAddr, nRangeL, nRangeH) >> nRangeL);
		}
	}
	//~Common
}

int CVideoDecoderDlg::DetectLPFSel(BOOL bLPFOptionEn, unsigned char h1, unsigned char h2, unsigned char h3, unsigned char h4)
{
	unsigned char ucLPF[8][5] = {{1,8,8,10,12}, {1,7,12,0,26}, {1,6,9,12,13}, {1,3,9,13,14}, {1,4,8,12,16}, {1,1,7,15,18}, {0,1,7,15,18}, {1,1,5,15,22}};

	if (bLPFOptionEn)
	{
		int i;
		for (i = 0; i < 8; i++)
		{
			if (ucLPF[i][1] == h1 && ucLPF[i][2] == h2 && ucLPF[i][3] == h3 && ucLPF[i][4] == h4) return i;
		}
	}
	else return 6;

//	AfxMessageBox("Error!! Can not find match LPF selection!!", MB_ICONERROR);
	return 6;
}

void CVideoDecoderDlg::GetSVDValue()
{
	g_CFrmConnect->BeginRegCount();
	ReadSVDValue();
	g_CFrmConnect->BeginRegProgress(_T("Reading CVD2 settings..."));
	ReadSVDValue();
	g_CFrmConnect->EndRegProgress();
}

//Need Modify

/*
20170321, by Henry's request:
1. SECAM AV/TV/SV, N443 AV/TV/SV, PAL60 AV/TV/SV ???? SADWeight ,  MISC-II ????
2. N443 AV/TV/SV, PAL60 AV/TV/SV???? Comb filter Modification ????
*/

void CVideoDecoderDlg::ChangeTabSel(int nIndex)
{
	BOOL bSub1 = FALSE, bSub2 = FALSE, bSub3 = FALSE, bSub4 = FALSE, bSub5 = FALSE, bSub6 = FALSE, bSub7 = FALSE, bSub8 = FALSE, bSub9 = FALSE, bLumaAdjust = FALSE, bChromaEnhance = FALSE, bMISC = FALSE, bDeMesh = FALSE, bSADWeight = FALSE, bHistogram = FALSE;
	BYTE timing = GetCurTiming();
	int tabSelReal;

	if (TAB_SEL_AUTO == nIndex)
	{
		
		tabSelReal = m_nTabSelReal[timing];
		m_ctrlTab.SetCurSel(m_nTabSelIndex[timing]);

		if(timing == TIMING_SECAM && m_nTabSelIndex[timing]==0)
			tabSelReal = VD_TAB_SEL_SECAM;
		else if(timing ==TIMING_N443PAL60 && m_nTabSelIndex[timing]==0)
		{
			tabSelReal = VD_TAB_SEL_N443_PAL60;
		}
	}
	else
	{
		m_ctrlTab.SetCurSel(nIndex);
		m_nTabSelIndex[timing] = tabSelReal = nIndex;
		if (timing == TIMING_SECAM)
		{
			tabSelReal = (nIndex == 0) ? VD_TAB_SEL_SECAM : ((nIndex == 1) ? VD_TAB_SEL_COLOR_SHARP : VD_TAB_SEL_DEBUG_MODE);
			if (m_bDlgShow && m_ctrlTab.GetItemCount()-5 == nIndex)
				tabSelReal = VD_TAB_SEL_ADV_SETUP;
			else if (m_ctrlTab.GetItemCount()-4 == nIndex)
				tabSelReal = VD_TAB_SEL_LUMA_ADJUST;
			else if (m_ctrlTab.GetItemCount()-3 == nIndex)
				tabSelReal = VD_TAB_SEL_CHROMA_ENHANCE;
			else if (m_ctrlTab.GetItemCount()-2 == nIndex)
				tabSelReal = VD_TAB_SEL_DEMESH;
			else if (m_ctrlTab.GetItemCount()-1 == nIndex)
				tabSelReal = VD_TAB_SEL_HISTOGRAM;
		}
		else
		{
			if (timing == TIMING_N443PAL60)
			{
				
				tabSelReal = (nIndex == 0) ? VD_TAB_SEL_IMAGE_ENHANCE : nIndex;
			//	if(tabSelReal == VD_TAB_SEL_FILTER_ADJUST)
				//	tabSelReal = VD_TAB_SEL_COLOR_SHARP;

				//if(g_tooltype==TYPE_BASIC && nIndex==3)
					//tabSelReal = VD_TAB_SEL_COLOR_SHARP;

				if (m_bDlgShow)
				{
					if (m_ctrlTab.GetItemCount()-7 == nIndex)
						tabSelReal = VD_TAB_SEL_DEBUG_MODE;
					if (m_ctrlTab.GetItemCount()-6 == nIndex)
						tabSelReal = VD_TAB_SEL_MISC_CONTROL;
					else if (m_ctrlTab.GetItemCount()-5 == nIndex)
						tabSelReal = VD_TAB_SEL_ADV_SETUP;
					else if (m_ctrlTab.GetItemCount()-4 == nIndex)
						tabSelReal = VD_TAB_SEL_LUMA_ADJUST;
					else if (m_ctrlTab.GetItemCount()-3 == nIndex)
						tabSelReal = VD_TAB_SEL_CHROMA_ENHANCE;
					 else if (m_ctrlTab.GetItemCount()-2 == nIndex)
						tabSelReal = VD_TAB_SEL_DEMESH;
					 else if (m_ctrlTab.GetItemCount()-1 == nIndex)
						tabSelReal = VD_TAB_SEL_HISTOGRAM;
				}
				else
				{
					 if (m_ctrlTab.GetItemCount()-4 == nIndex)
						tabSelReal = VD_TAB_SEL_LUMA_ADJUST;
					 else if (m_ctrlTab.GetItemCount()-3 == nIndex)
						tabSelReal = VD_TAB_SEL_CHROMA_ENHANCE;
					 else if (m_ctrlTab.GetItemCount()-2 == nIndex)
						tabSelReal = VD_TAB_SEL_DEMESH;
					 else if (m_ctrlTab.GetItemCount()-1 == nIndex)
						tabSelReal = VD_TAB_SEL_HISTOGRAM;
				}
			}
			else
			{
				if(g_tooltype==TYPE_BASIC && nIndex==2)
					tabSelReal = VD_TAB_SEL_COLOR_SHARP;
				if (m_bDlgShow)
				{
						
					if (m_ctrlTab.GetItemCount()-8 == nIndex)
						tabSelReal = VD_TAB_SEL_MISC_CONTROL;
					else if (m_ctrlTab.GetItemCount()-7 == nIndex)
						tabSelReal = VD_TAB_SEL_ADV_SETUP;
					else if (m_ctrlTab.GetItemCount()-6 == nIndex)
						tabSelReal = VD_TAB_SEL_LUMA_ADJUST;
					else if (m_ctrlTab.GetItemCount()-5 == nIndex)
						tabSelReal = VD_TAB_SEL_CHROMA_ENHANCE;
		 			else if (m_ctrlTab.GetItemCount()-4 == nIndex)
						tabSelReal = VD_TAB_SEL_MISC;
					else if (m_ctrlTab.GetItemCount()-3 == nIndex)
						tabSelReal = VD_TAB_SEL_DEMESH;
					else if (m_ctrlTab.GetItemCount()-2 == nIndex)
						tabSelReal = VD_TAB_SEL_SAD_WEIGHT;
					else if (m_ctrlTab.GetItemCount()-1 == nIndex)
						tabSelReal = VD_TAB_SEL_HISTOGRAM;
				}
				else
				{
					 if (m_ctrlTab.GetItemCount()-6 == nIndex)
						tabSelReal = VD_TAB_SEL_LUMA_ADJUST;
					 else if (m_ctrlTab.GetItemCount()-5 == nIndex)
						tabSelReal = VD_TAB_SEL_CHROMA_ENHANCE;
	 				 else if (m_ctrlTab.GetItemCount()-4 == nIndex)
						tabSelReal = VD_TAB_SEL_MISC;
					 else if (m_ctrlTab.GetItemCount()-3 == nIndex)
						tabSelReal = VD_TAB_SEL_DEMESH;
					 else if (m_ctrlTab.GetItemCount()-2 == nIndex)
						tabSelReal = VD_TAB_SEL_SAD_WEIGHT;
					 else if (m_ctrlTab.GetItemCount()-1 == nIndex)
						tabSelReal = VD_TAB_SEL_HISTOGRAM;
				}
				
			   }
		}
		m_nTabSelReal[timing] = tabSelReal;
	}
	
	switch(tabSelReal)
	{
	case VD_TAB_SEL_IMAGE_ENHANCE:
		bSub1 = TRUE;
		break;
	case VD_TAB_SEL_MARGIN_LINEAR:
		bSub2 = TRUE;
		break;
	case VD_TAB_SEL_FILTER_ADJUST:
		bSub3 = TRUE;
		break;
	case VD_TAB_SEL_MISC_CONTROL:
		bSub4 = TRUE;
		break;
	case VD_TAB_SEL_DEBUG_MODE:
		bSub5 = TRUE;
		break;
	case VD_TAB_SEL_N443_PAL60:
		bSub1 = TRUE;
		break;
	case VD_TAB_SEL_SECAM:
		bSub7 = TRUE;
		break;
	case VD_TAB_SEL_ADV_SETUP:
		bSub8 = TRUE;
		break;
	case VD_TAB_SEL_COLOR_SHARP:
		bSub9 = TRUE;
		break;
	case VD_TAB_SEL_LUMA_ADJUST: //9
		bLumaAdjust = TRUE;
		break;	
	case VD_TAB_SEL_CHROMA_ENHANCE: // 10
		bChromaEnhance = TRUE;
		break;
	case VD_TAB_SEL_MISC: // 11
		bMISC = TRUE;
		break;
	case VD_TAB_SEL_DEMESH: // 12
		bDeMesh = TRUE;
		break;	
	case VD_TAB_SEL_SAD_WEIGHT: // 13
		bSADWeight = TRUE;
		break;
	case VD_TAB_SEL_HISTOGRAM: // 14
		bHistogram = TRUE;
		break;
	}
	m_dlgSub1.EnableWindow(bSub1);
	m_dlgSub1.ShowWindow(bSub1?SW_SHOW:SW_HIDE);
	m_dlgSub2.EnableWindow(bSub2);
	m_dlgSub2.ShowWindow(bSub2?SW_SHOW:SW_HIDE);
	m_dlgSub3.EnableWindow(bSub3);
	m_dlgSub3.ShowWindow(bSub3?SW_SHOW:SW_HIDE);
	m_dlgSub4.EnableWindow(bSub4);
	m_dlgSub4.ShowWindow(bSub4?SW_SHOW:SW_HIDE);
	m_dlgSub5.EnableWindow(bSub5);
	m_dlgSub5.ShowWindow(bSub5?SW_SHOW:SW_HIDE);
	//m_dlgSub6.EnableWindow(bSub6);
	//m_dlgSub6.ShowWindow(bSub6?SW_SHOW:SW_HIDE);
	m_dlgSub7.EnableWindow(bSub7);
	m_dlgSub7.ShowWindow(bSub7?SW_SHOW:SW_HIDE);
	m_dlgSub8.EnableWindow(bSub8);
	m_dlgSub8.ShowWindow(bSub8?SW_SHOW:SW_HIDE);
	m_dlgSub9.EnableWindow(bSub9);
	m_dlgSub9.ShowWindow(bSub9?SW_SHOW:SW_HIDE);
	m_dlgVDLumaAdjust.EnableWindow(bLumaAdjust);
	m_dlgVDLumaAdjust.ShowWindow(bLumaAdjust?SW_SHOW:SW_HIDE);
	m_dlgVDChromaEnhance.EnableWindow(bChromaEnhance);
	m_dlgVDChromaEnhance.ShowWindow(bChromaEnhance?SW_SHOW:SW_HIDE);
	m_dlgVDMISC.EnableWindow(bMISC);
	m_dlgVDMISC.ShowWindow(bMISC?SW_SHOW:SW_HIDE);
	m_dlgVDDeMesh.EnableWindow(bDeMesh);
	m_dlgVDDeMesh.ShowWindow(bDeMesh?SW_SHOW:SW_HIDE);
	m_dlgVDSADWeight.EnableWindow(bSADWeight);
	m_dlgVDSADWeight.ShowWindow(bSADWeight?SW_SHOW:SW_HIDE);
	m_dlgVDHistogram.EnableWindow(bHistogram);
	m_dlgVDHistogram.ShowWindow(bHistogram?SW_SHOW:SW_HIDE);

    GetDlgItem(IDC_BTN_ADV_SCRIPT)->ShowWindow(FALSE);
}

void CVideoDecoderDlg::OnSvdSet() 
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		SetSVDValue();
		UpdateAllUI();
	}
	else
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
}

void CVideoDecoderDlg::OnSvdGet() 
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		GetSVDValue();
		//ResetSVDTestValue(m_nIDTiming);
		InsertSubDlg();
		ChangeTabSel(TAB_SEL_AUTO);
		UpdateAllUI();
	}
	else
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
}

BOOL CVideoDecoderDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (IsSHIFTpressed())
		{
			if (pMsg->wParam >= _T('A') && pMsg->wParam <= _T('Z'))
				m_strPassword += (TCHAR)pMsg->wParam;
			if (m_strPassword == _T("SHOW") && !m_bDlgShow)
			{
				m_bDlgShow = TRUE;
				m_strPassword = _T("");
				m_dlgSub3.OpenHideItem();
				if (GetCurTiming() == TIMING_SECAM)
				{
					m_ctrlTab.InsertItem(m_ctrlTab.GetItemCount(), "Adv Adjust");
				}
				else
				{
					m_ctrlTab.InsertItem(m_ctrlTab.GetItemCount(), "MISC");
					m_ctrlTab.InsertItem(m_ctrlTab.GetItemCount()+1, "Adv Adjust");
				}
			}
			if (m_strPassword == _T("SHOW"))
			{
				m_dlgVDLumaAdjust.OpenHideItem();
				m_dlgVDChromaEnhance.OpenHideItem();
			}
		}
		else if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}
	else if(pMsg->message == WM_KEYUP)
	{
		/*if (!IsSHIFTpressed())
			m_strPassword = _T("");*/
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CVideoDecoderDlg::OnSelchangeTabTiming(NMHDR* pNMHDR, LRESULT* pResult) 
{
	ChangeTabSel(m_ctrlTab.GetCurSel());
	*pResult = 0;
}

void CVideoDecoderDlg::OnApplyAll() 
{
	int nCurSel = m_cmbSource.GetCurSel();
	for (int i = 0; i < CVD2_END_TIME_IN; i++)
	{
		memcpy(&m_svdBase.timing[i], &m_svdBase.timing[nCurSel], sizeof(SVD_TIMING));
	}
	UpdateAllUI();
	
}

void CVideoDecoderDlg::OnApplyTo() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();
	
	for (i = 0; i < CVD2_END_TIME_IN; i++)
	{
		SubMenu.AppendMenu(MF_STRING, 100+i, szSVDTimingName[i]);
	}
	
	POINT curPos;
	::GetCursorPos(&curPos);
	
	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
	
	if (nSelection >= 100)
	{
		int nCurSel = m_cmbSource.GetCurSel();
		memcpy(&m_svdBase.timing[nSelection-100], &m_svdBase.timing[nCurSel], sizeof(SVD_TIMING));
		UpdateAllUI();
             memcpy(&g_pVideoDecoder->m_svdBase.timing[nSelection-100], &g_pVideoDecoder->m_svdBase.timing[nCurSel], sizeof(SVD_TIMING));
	}
}

void CVideoDecoderDlg::OnReset() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();
	
	for (i = 0; i < CVD2_END_TIME_IN; i++)
	{
		SubMenu.AppendMenu(MF_STRING, 100+i, szSVDTimingName[i]);
	}
	SubMenu.AppendMenu(MF_SEPARATOR);
	SubMenu.AppendMenu(MF_STRING, 50, "Current Timing");
	

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100)
	{
		int nTemp = m_nIDTiming;
		m_nIDTiming = nSelection-100;
		ResetDefault(nTemp == m_nIDTiming?TRUE:FALSE);
		m_nIDTiming = nTemp;
	}
	else if (nSelection == 50)
	{
		ResetDefault();
	}
}

void CVideoDecoderDlg::OnAdvScript() 
{
	CVideoDecoderScript dlg;
	
	if (dlg.DoModal() == IDOK)
	{
		
	}
}

void CVideoDecoderDlg::ResetDefault(BOOL bRedraw/*=TRUE*/)
{
	ResetSVDValue(m_nIDTiming);
	if (bRedraw)
	{
		if (g_CFrmConnect->m_bTvConnect && m_bSVDSync) SetSVDValue();
		UpdateAllUI();
	}
}
BOOL CVideoDecoderDlg::SaveDefFileOld(LPCTSTR lpStrFilePath)
{
	FILE* fp;

	fp = fopen(lpStrFilePath, "wb");
	if (NULL != fp)
	{
		int i, j;
		IMAGE_ENHANCE* pImageEnhance;
		MARGIN_LINEAR* pMarginLinear;
		COMB_FILTER_ADJUST* pFilterAdj;
		MISC_CONTROL* pMiscCtrl;
		SECAM_ADJUST* pSECAMAdj;
		ADV_ADJUST* pAdvAdj;
		COLOR_SHARP* pColorSharp;
		LUMA_ADJUST* pLumaadjust;
		CHROMA_ENHANCE* pChromaEnhance;
		MISC_CONTROL_EXT* pMiscControlExt;
		DEMESH* pDeMesh;
		DEBUG_MODE* pDebugMode;
		SAD_WEIGHT_PLAN* pSADWeight;
		TCHAR szAppSrc[CVD2_END_TIME_IN][64] = {
			"pq_av_ntscm",      // CVD2_AV_PQ_NTSCM
			"pq_av_n443",   // CVD2_AV_PQ_NTSC443
			"pq_av_pal",       // CVD2_AV_PQ_PALIBGDK
			"pq_av_palm",      // CVD2_AV_PQ_PALM
			"pq_av_paln",      // CVD2_AV_PQ_PALN
			"pq_av_pal60",     // CVD2_AV_PQ_PAL60
			"pq_av_secam",     // CVD2_AV_PQ_SECAM
			"pq_atv_ntscm",      // CVD2_TV_PQ_NTSCM
			"pq_atv_pal",       // CVD2_TV_PQ_PALIBGDK
			"pq_atv_palm",      // CVD2_TV_PQ_PALM
			"pq_atv_paln",      // CVD2_TV_PQ_PALN
			"pq_atv_secam"      // CVD2_TV_PQ_SECAM
			};

		fprintf(fp, "// PQ tables\n// Foramt = [Value (8 Bits)] + [Address of CVD2 (16 Bits)] + [Start Bit (2 Bits)] + [End Bit (2 Bits)]\n\n");

		for (i = 0; i < CVD2_END_TIME_IN; i++)
		{
			pImageEnhance = &m_svdBase.timing[i].imageEnhance;
			pAdvAdj = &m_svdBase.timing[i].advAdjust;
			pColorSharp = &m_svdBase.timing[i].colorSharp;
			pLumaadjust = &m_svdBase.timing[i].lumaadjust;
			pChromaEnhance = &m_svdBase.timing[i].ChromaEnhance;
			pMiscControlExt = &m_svdBase.timing[i].MiscControlExt;
			pDeMesh = &m_svdBase.timing[i].DeMesh;
			pDebugMode = &m_svdBase.timing[i].debugMode;
			pSADWeight = &m_svdBase.timing[i].SADWeightPlan;

			fprintf(fp, "DWORD %s[] = {\n", szAppSrc[i]);

			if (m_bSvdScriptDirty[i])
			{
				m_svdScript[i].RemoveAll();
				m_bSvdScriptDirty[i] = FALSE;
			}

			if (m_svdScript[i].GetSize() > 0)
			{
				// Write all entries in original order (preserved from LoadDefFileOld)
				for (j = 0; j < m_svdScript[i].GetSize(); j++)
				{
					fprintf(fp, _T("\t0x%08x,\n"), m_svdScript[i][j]);
				}
			}
			else
			{
				// No original data, fall back to struct field writing

			if (i == CVD2_AV_PQ_SECAM || i == CVD2_TV_PQ_SECAM )
			{
				pSECAMAdj = &m_svdBase.timing[i].SECAMAdjust;
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_filter1 + (pSECAMAdj->filter1_value << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_filter2 + (pSECAMAdj->filter2_value << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_filter3 + (pSECAMAdj->filter3_value << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_net_detail_var + (pSECAMAdj->net_detail_var << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_mid_colbar_ring_reduce + (pSECAMAdj->mid_colorbar_ring_reduce_value << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_mid_colbar_black_ring_reduce + (pSECAMAdj->mid_colorbar_black_ring_reduce << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_mid_colbar_white_ring_reduce + (pSECAMAdj->mid_colorbar_white_ring_reduce << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_mid_normal_ring_reduce + (pSECAMAdj->mid_normal_ring_reduce_value << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_mid_normal_black_ring_reduce + (pSECAMAdj->mid_normal_black_ring_reduce << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_secam_mid_normal_white_ring_reduce + (pSECAMAdj->mid_normal_white_ring_reduce << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_secam_virtical_filter_en + (pSECAMAdj->bSECAM_Virtical_Filter_En << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_secam_virtical_filter_field_diff_th + (pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_secam_virtical_filter_frame_diff_th + (pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH << 24));
			}//~SECAM
			else
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_mid_ring_reduce + (pImageEnhance->mid_ring_reduce_value << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_mid_black_ring_reduce + (pImageEnhance->mid_black_ring_reduce << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_mid_white_ring_reduce + (pImageEnhance->mid_white_ring_reduce << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_black_st_enhance + (pImageEnhance->black_st_enhance << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_white_st_enhance + (pImageEnhance->white_st_enhance << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_black_dy_enhance + (pImageEnhance->black_dy_enhance << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_image_white_dy_enhance + (pImageEnhance->white_dy_enhance << 24));
				for (j = 0; j < RING_LINEAR_ITEM; j++)
				{
					fprintf(fp, _T("\t0x%08x,\n"), SVD_image_ring_linear0 + (j << 8) + (pImageEnhance->ring_linear_value[pImageEnhance->ring_linear_case == 5 ? 1 : 0][j] << 24));
				}

				pMarginLinear = &m_svdBase.timing[i].marginLinear;
				for (j = 0; j < MARGIN_LINEAR_ITEM; j++)
				{
					fprintf(fp, _T("\t0x%08x,\n"), SVD_margin_linear_black_edge0 + (j << 8) + (pMarginLinear->black_edge_value[pMarginLinear->black_edge_case == 5 ? 1 : 0][j] << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_margin_linear_white_edge0 + (j << 8) + (pMarginLinear->white_edge_value[pMarginLinear->white_edge_case == 5 ? 1 : 0][j] << 24));
				}

				pFilterAdj = &m_svdBase.timing[i].filterAdjust;
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_dyst_balance_whole + (pFilterAdj->dyst_balance_whole << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_dyst_balance_local + (pFilterAdj->dyst_balance_local << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_dyst_balance_dy_threshold1 + (pFilterAdj->dyst_balance_dy_threshold << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_dyst_balance_dy_threshold2 + (pFilterAdj->dyst_balance_dy_threshold << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_dyst_balance_dy_weighted + (pFilterAdj->dyst_balance_dy_weighted << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_dyst_balance_color + (pFilterAdj->dyst_balance_color << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_net_reduce_freq_detect1 + (pFilterAdj->net_reduce_freq_detect << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_net_reduce_freq_detect2 + (((pFilterAdj->net_reduce_freq_detect == 0) ? 0 : 1) << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_net_reduce_point_circular1 + (pFilterAdj->net_reduce_point_circular << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_net_reduce_point_circular2 + (pFilterAdj->net_reduce_point_circular << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_net_reduce_dc_variation + (pFilterAdj->net_reduce_dc_variation << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_net_reduce_color_less + (pFilterAdj->net_reduce_color_less << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_comb_filter_horizontal1 + (pFilterAdj->non3d_comb_filter_horizontal << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_comb_filter_horizontal2 + ((64 - pFilterAdj->non3d_comb_filter_horizontal * 2) << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_comb_filter_vertical1 + (pFilterAdj->non3d_comb_filter_vertical << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_comb_filter_vertical2 + ((64 - pFilterAdj->non3d_comb_filter_vertical * 2) << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_sig_vertical_bright + (pFilterAdj->non3d_sig_vertical_bright << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_sig_vertical_color_thick + (pFilterAdj->non3d_sig_vertical_color_thick << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_sig_vertical_color_var + (pFilterAdj->non3d_sig_vertical_color_var << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_non3d_sig_horizontal_detail + (pFilterAdj->non3d_sig_horizontal_detail << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_Post_Modification_En_1D + (pFilterAdj->Post_Modification_En_1D << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_Post_Modification_En_2D + (pFilterAdj->Post_Modification_En_2D << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_Post_Modification_Luma_change + (pFilterAdj->Post_Modification_Ver_Luma_Change << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_Post_Modification_Chroma_Saturation + (pFilterAdj->Post_Modification_Ver_Chroma_Saturation << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_Post_Modification_Chroma_Change + (pFilterAdj->Post_Modification_Ver_Chroma_Change << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_filter_Post_Modification_Luma_Detail + (pFilterAdj->Post_Modification_Hor_Luma_Detail << 24));

				pMiscCtrl = &m_svdBase.timing[i].miscControl;
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_edge_detect_std + (pMiscCtrl->edge_detect_std << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_edge_detect_coef + (pMiscCtrl->edge_detect_coef << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_plane_detect_std + (pMiscCtrl->plane_detect_std << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_plane_detect_coef + (pMiscCtrl->plane_detect_coef << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_env_variation_std + (pMiscCtrl->env_variation_std << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_env_variation_coef + (pMiscCtrl->env_variation_coef << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_if1 + (pMiscCtrl->dy_compensation_if << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_if2 + (pMiscCtrl->dy_compensation_if << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_if3 + (pMiscCtrl->dy_compensation_if << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_if4 + ((16 - pMiscCtrl->dy_compensation_if) << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_fsc1 + (pMiscCtrl->dy_compensation_fsc << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_fsc2 + ((16 - pMiscCtrl->dy_compensation_fsc) << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_fsc3 + (pMiscCtrl->dy_compensation_fsc << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_fsc4 + ((16 - pMiscCtrl->dy_compensation_fsc) << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_dy_compensation_simularity + (pMiscCtrl->dy_compensation_simularity << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_st_low_freq_down + (pMiscCtrl->st_low_freq_down << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_st_low_freq_up + (pMiscCtrl->st_low_freq_up << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_st_whole_freq_down + (pMiscCtrl->st_whole_freq_down << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_st_whole_freq_up + (pMiscCtrl->st_whole_freq_up << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_mode + (pMiscCtrl->bFalse_Color_Reduction_Mode << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_luma_th + (pMiscCtrl->bFalse_Color_Reduction_Luma_TH << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_chroma_th + (pMiscCtrl->bFalse_Color_Reduction_Chroma_TH << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_l_var_scale + (pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_c_var_scale + (pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale << 24));
				if (g_nChipID >= CHIP_ID_8506)
				{
					fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_cb_gain_new + (pMiscCtrl->bFalse_Color_Reduction_Cb_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_cr_gain_new + (pMiscCtrl->bFalse_Color_Reduction_Cr_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_blend_mode_1 + (pMiscCtrl->bFalse_Color_Blend_Mode << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_blend_mode_2 + (pMiscCtrl->bFalse_Color_Blend_Mode << 24));
				}
				else
				{
					fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_cb_gain + (pMiscCtrl->bFalse_Color_Reduction_Cb_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_cr_gain + (pMiscCtrl->bFalse_Color_Reduction_Cr_Gain << 24));
				}

				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_mot_dly + (pMiscCtrl->bFalse_Color_Reduction_Mot_DLY << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_coner_diff_th + (pMiscCtrl->bFalse_Color_Coner_Diff_TH << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_misc_false_color_reduction_hor_c_th + (pMiscCtrl->bFalse_Color_Hor_C_TH << 24));
			}

			//Common
			fprintf(fp, _T("\t0x%08x,\n"), SVD_image_low_ring_reduce + (pImageEnhance->low_ring_reduce_value << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_image_low_black_ring_reduce + (pImageEnhance->low_black_ring_reduce << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_image_low_white_ring_reduce + (pImageEnhance->low_white_ring_reduce << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_image_high_ring_reduce + (pImageEnhance->high_ring_reduce_value << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_image_high_black_ring_reduce + (pImageEnhance->high_black_ring_reduce << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_image_high_white_ring_reduce + (pImageEnhance->high_white_ring_reduce << 24));

			//adv adjust
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_low_bound + (pAdvAdj->non3d_comb_color_low_bound << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_low + (pAdvAdj->non3d_comb_color_low << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_low_thick_normal + (pAdvAdj->non3d_comb_color_low_thick_normal << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_low_thick_nstd + (pAdvAdj->non3d_comb_color_low_thick_nstd << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_mid + (pAdvAdj->non3d_comb_color_mid << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_mid_thick_normal + (pAdvAdj->non3d_comb_color_mid_thick_normal << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_mid_thick_nstd + (pAdvAdj->non3d_comb_color_mid_thick_nstd << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_high_bound + (pAdvAdj->non3d_comb_color_high_bound << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_high + (pAdvAdj->non3d_comb_color_high << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_high_thick_normal + (pAdvAdj->non3d_comb_color_high_thick_normal << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_high_thick_nstd + (pAdvAdj->non3d_comb_color_high_thick_nstd << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_less + (pAdvAdj->non3d_comb_color_less << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_non3d_comb_color_normal + (pAdvAdj->non3d_comb_color_normal << 24));
			if (g_nChipID >= CHIP_ID_8503E)
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_small_new + (pAdvAdj->sw_st_noise_small << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_mid_new + (pAdvAdj->sw_st_noise_mid << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_big_new + (pAdvAdj->sw_st_noise_big << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_strong_new + (pAdvAdj->sw_st_noise_strong << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_small_new + (pAdvAdj->sw_color_noise_small << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_mid_new + (pAdvAdj->sw_color_noise_mid << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_big_new + (pAdvAdj->sw_color_noise_big << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_strong_new + (pAdvAdj->sw_color_noise_strong << 24));
                    }
                    else
                    {
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_small + (pAdvAdj->sw_st_noise_small << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_mid + (pAdvAdj->sw_st_noise_mid << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_big + (pAdvAdj->sw_st_noise_big << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_st_noise_strong + (pAdvAdj->sw_st_noise_strong << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_small + (pAdvAdj->sw_color_noise_small << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_mid + (pAdvAdj->sw_color_noise_mid << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_big + (pAdvAdj->sw_color_noise_big << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_color_noise_strong + (pAdvAdj->sw_color_noise_strong << 24));
			}

			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_dc3d_normal_color_threshold + (pAdvAdj->dc3d_normal_color_threshold << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_dc3d_colorless_threshold + (pAdvAdj->dc3d_colorless_threshold << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_dc3d_color_conti_edge + (pAdvAdj->dc3d_color_conti_edge << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_dc3d_color_low_freq + (pAdvAdj->dc3d_color_low_freq << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_dc3d_color_high_freq + (pAdvAdj->dc3d_color_high_freq << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_dc3d_color_freq_enable + (pAdvAdj->dc3d_color_freq_enable << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_sw_colorful_adj + (pAdvAdj->sw_colorful_adj << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_uv_interval_enable + (pAdvAdj->uv_interval_enable << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_reduce_wrong_color_enable + (pAdvAdj->reduce_wrong_color_enable << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_secam_color_average_amplitude + (pAdvAdj->secam_color_average_amplitude << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_secam_color_immediate_amplitude + (pAdvAdj->secam_color_immediate_amplitude << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_secam_color_dy_average_amplitude + (pAdvAdj->secam_color_dy_average_amplitude << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_secam_color_dy_immediate_amplitude + (pAdvAdj->secam_color_dy_immediate_amplitude << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_false_color_compen_enable + (pAdvAdj->false_color_compen_enable << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_false_color_compen_intensity + (pAdvAdj->false_color_compen_intensity << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_motion_static_lack_color + (pAdvAdj->ntsc_motion_static_lack_color << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_motion_static_normal + (pAdvAdj->ntsc_motion_static_normal << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_lack_color_chroma_change + (pAdvAdj->ntsc_lack_color_chroma_change << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_lack_color_flat_counter + (pAdvAdj->ntsc_lack_color_flat_counter << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_lack_color_flat_th + (pAdvAdj->ntsc_lack_color_flat_th << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_normal_chroma_change + (pAdvAdj->ntsc_normal_chroma_change << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_normal_flat_counter + (pAdvAdj->ntsc_normal_flat_counter << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_advadj_ntsc_normal_flat_th + (pAdvAdj->ntsc_normal_flat_th << 24));

			//color sharp
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_first1 + (pColorSharp->color_cb_first << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_first1 + (pColorSharp->color_cr_first << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_second1 + (pColorSharp->color_cb_second << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_second1 + (pColorSharp->color_cr_second << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_third1 + (pColorSharp->color_cb_third_value[0] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_third2 + (pColorSharp->color_cb_third_value[1] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_third1 + (pColorSharp->color_cr_third_value[0] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_third2 + (pColorSharp->color_cr_third_value[1] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_cb_slope + (pColorSharp->uvdelay_cb_slope << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_cr_slope + (pColorSharp->uvdelay_cr_slope << 24));
			//fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_cb_interval+(pColorSharp->uvdelay_cb_interval<<24));
			//fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_cr_interval+(pColorSharp->uvdelay_cr_interval<<24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_sig_width1 + (pColorSharp->color_cb_sig_width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_sig_width2 + (pColorSharp->color_cb_sig_width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cb_sig_width3 + (pColorSharp->color_cb_sig_width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_sig_width1 + (pColorSharp->color_cr_sig_width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_sig_width2 + (pColorSharp->color_cr_sig_width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_cr_sig_width3 + (pColorSharp->color_cr_sig_width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_cb_interval + (pColorSharp->uvdelay_scene_cross_cb_G2M << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cb_M2G + (pColorSharp->uvdelay_scene_cross_cb_M2G << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cb_Y2C + (pColorSharp->uvdelay_scene_cross_cb_Y2C << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cb_C2Y + (pColorSharp->uvdelay_scene_cross_cb_C2Y << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cb_R2B + (pColorSharp->uvdelay_scene_cross_cb_R2B << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cb_B2R + (pColorSharp->uvdelay_scene_cross_cb_B2R << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_cr_interval + (pColorSharp->uvdelay_scene_cross_cr_G2M << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cr_M2G + (pColorSharp->uvdelay_scene_cross_cr_M2G << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cr_Y2C + (pColorSharp->uvdelay_scene_cross_cr_Y2C << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cr_C2Y + (pColorSharp->uvdelay_scene_cross_cr_C2Y << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cr_R2B + (pColorSharp->uvdelay_scene_cross_cr_R2B << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_scene_cross_cr_B2R + (pColorSharp->uvdelay_scene_cross_cr_B2R << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_dbg_pixel_delay_1 + (((pColorSharp->uvdelay_dbg_pixel_delay == 1 || pColorSharp->uvdelay_dbg_pixel_delay == 3) ? 1 : 0) << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_uvdelay_dbg_pixel_delay_2 + (((pColorSharp->uvdelay_dbg_pixel_delay == 2 || pColorSharp->uvdelay_dbg_pixel_delay == 3) ? 1 : 0) << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_low_saturation_scene + (pColorSharp->color_low_saturation_scene << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_byp_bw_length + (pColorSharp->byp_bw_length << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_byPass_bw_en + (pColorSharp->bByp_BW_en << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_color_Axis_bw_en + (pColorSharp->bAxis_SW_en << 24));
			if (g_nChipID >= CHIP_ID_8506)
			{
				BYTE temp;
				if (pColorSharp->CbCr_Delay_Satge_2_Mode == 1)
				{
					temp = 0xb;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 2)
				{
					temp = 0x10;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 3)
				{
					temp = 0xf;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 4)
				{
					temp = 0xe;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 5)
				{
					temp = 0x13;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 6)
				{
					temp = 0x12;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 7)
				{
					temp = 0x11;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 8)
			      {
					temp = 0x1;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 9)
			      {
					temp = 0x2;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 10)
			      {
					temp = 0x3;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 11)
			      {
					temp = 0x4;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 12)
			      {
					temp = 0x6;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 13)
			      {
					temp = 0x7;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 14)
			      {
					temp = 0x8;
				}
				else if (pColorSharp->CbCr_Delay_Satge_2_Mode == 15)
			      {
					temp = 0x9;
				}
				else
				{
					temp = 0;
				}	
				
				fprintf(fp, _T("\t0x%08x,\n"), SVD_CbCr_Delay_Stage_2_Mode + (temp << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_CbCr_Delay_Stage_2_Enable + (pColorSharp->CbCr_Delay_Satge_2_Enable << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_CbCr_Delay_Stage_2_Color_Range + (pColorSharp->CbCr_Delay_Satge_2_Color_Range << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_CbCr_Delay_Stage_2_Threshold + (pColorSharp->CbCr_Delay_Satge_2_Threshold << 24));
			}

			//Luma Adjust
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Color_Saturation_TH_1 + (pLumaadjust->Color_Saturation_TH_1 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Color_Saturation_TH_2 + (pLumaadjust->Color_Saturation_TH_2 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Noise_Level_TH + (pLumaadjust->Noise_Level_TH << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_Mode + (pLumaadjust->Trend_Mode << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_LowSat_1D + (pLumaadjust->Trend_LowSat_1D << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_LowSat_2D + (pLumaadjust->Trend_LowSat_2D << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_MidSat_1D + (pLumaadjust->Trend_MidSat_1D << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_MidSat_2D + (pLumaadjust->Trend_MidSat_2D << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_HighSat_1D + (pLumaadjust->Trend_HighSat_1D << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Trend_HighSat_2D + (pLumaadjust->Trend_HighSat_2D << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Edge_Modify_Strength_H + (pLumaadjust->EdgeModify_Strength_H << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Edge_Modify_Strength_V + (pLumaadjust->EdgeModify_Strength_V << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Edge_Modify_Sensitive + (pLumaadjust->EdgeModify_Sensitive << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_LowSat_H + (pLumaadjust->b3DComp_LowSat_H << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_LowSat_V + (pLumaadjust->b3DComp_LowSat_V << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_MidSat_H + (pLumaadjust->b3DComp_MidSat_H << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_MidSat_V + (pLumaadjust->b3DComp_MidSat_V << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_HighSat_H + (pLumaadjust->b3DComp_HighSat_H << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_HighSat_V + (pLumaadjust->b3DComp_HighSat_V << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_Normal_Hi + (pLumaadjust->H_Col_Edge_Normal_Hi << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_Normal_Lo + (pLumaadjust->H_Col_Edge_Normal_Lo << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_Noisy_Hi + (pLumaadjust->H_Col_Edge_Noisy_Hi << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_Noisy_Lo + (pLumaadjust->H_Col_Edge_Noisy_Lo << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R1R4_Pdiff + (pLumaadjust->H_Col_Edge_R1R4_Pdiff << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_V_Col_Ramp_Pdiff + (pLumaadjust->V_Col_Ramp_Pdiff << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_V_Col_Ramp_Ldiff + (pLumaadjust->V_Col_Ramp_Ldiff << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_V_Col_Ramp_Sat + (pLumaadjust->V_Col_Ramp_Sat << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Comp_Cdiff + (pLumaadjust->b1D_Comp_Cdiff << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Comp_LowSat + (pLumaadjust->b1D_Comp_LowSat << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Comp_MidSat + (pLumaadjust->b1D_Comp_MidSat << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Comp_HighSat + (pLumaadjust->b1D_Comp_HighSat << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Comp_Chroma + (pLumaadjust->b1D_Comp_Chroma << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_Edge_Modify_En + (pLumaadjust->EdgeModifyEn << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_3D_Compensate_En_C + (pLumaadjust->b3DCompensate_En_C << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R1 + (pLumaadjust->H_Col_Edge_R1 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R2 + (pLumaadjust->H_Col_Edge_R2 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R3 + (pLumaadjust->H_Col_Edge_R3 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R4 + (pLumaadjust->H_Col_Edge_R4 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R5 + (pLumaadjust->H_Col_Edge_R5 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R6 + (pLumaadjust->H_Col_Edge_R6 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R7 + (pLumaadjust->H_Col_Edge_R7 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_H_Col_Edge_R8 + (pLumaadjust->H_Col_Edge_R8 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Compensate_En + (pLumaadjust->b1D_Compensate_En << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Compensate_PhaseCheck + (pLumaadjust->b1D_Compensate_PhaseCheck << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Compensate_High_Saturation + (pLumaadjust->b1D_Compensate_High_Saturation << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Luma_Adjust_1D_Compensate_Advance_1D_Judge + (pLumaadjust->b1D_Compensate_Advance_1D_judge << 24));
			
			//Chroma Enhance
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_Th_1 + (pChromaEnhance->False_Color_Eliminate_Th_1 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_Th_2 + (pChromaEnhance->False_Color_Eliminate_Th_2 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_Low_Sat_S + (pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_Low_Sat_T + (pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_Mid_Sat_S + (pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_Mid_Sat_T + (pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_High_Sat_S + (pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_False_Color_Eliminate_High_Sat_T + (pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_En + (pChromaEnhance->Adaptive_Chroma_Sharpness_En << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Swap + (pChromaEnhance->Adaptive_Chroma_Sharpness_Swap << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Mode2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Mode2 << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Range_H + (pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Range_V + (pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V << 24));
			if (g_nChipID >= CHIP_ID_8503)
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Pri_new + (pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Sec_new + (pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec << 24));
			}
			else
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Pri + (pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Sec + (pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec << 24));
			}
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Width + (pChromaEnhance->Adaptive_Chroma_Sharpness_Width << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_1 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[0] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[1] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_3 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[2] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_4 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[3] << 24));
			if (g_nChipID >= CHIP_ID_8503)
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_0_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_1_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_2_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_3_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_5_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_6_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_7_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_8_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] << 24));
			}
			else
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_1 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] << 24) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1] << 27) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] & 0x3) << 30));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_2 + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] & 0x4) << 24) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3] << 25) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5] << 28) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] & 0x4) << 31));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_3 + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] & 0x3) << 24) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7] << 26) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] << 29));
			}
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_4 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[4] << 24));


			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_1 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[0] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[1] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_3 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[2] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_4 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[3] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_5 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[4] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_6 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[5] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_7 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[6] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_8 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[7] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_9 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[8] << 24));
			if (g_nChipID >= CHIP_ID_8503)
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_0_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_1_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_2_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_3_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_5_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_6_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_7_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7] << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_8_Ver2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] << 24));
			}
			else
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_1 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] << 24) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1] << 27) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] & 0x3) << 30));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_2 + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] & 0x4) << 24) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3] << 25) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5] << 28) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] & 0x4) << 31));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_3 + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] & 0x3) << 24) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7] << 26) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] << 29));
			}
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_4 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[4] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_1 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[0] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_2 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[1] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_3 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[2] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_4 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[3] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_5 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[4] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_6 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[5] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_7 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[6] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_8 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[7] << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_9 + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[8] << 24));
			
			//MISC Ext
			/*
			fprintf(fp, _T("\t0x%08x,\n"), SVD_MISC_Ext_Pseudo_LB_Mode+(pMiscControlExt->Pseudo_LB_Mode<<24));		
			fprintf(fp, _T("\t0x%08x,\n"), SVD_MISC_Ext_Pseudo_LB_Sol+(pMiscControlExt->Pseudo_LB_Sol<<24));	
			*/
			fprintf(fp, _T("\t0x%08x,\n"), SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Range_DC + (pMiscControlExt->b2D_Dot_Supress_Mode_Range_DC << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Range_Sat + (pMiscControlExt->b2D_Dot_Supress_Mode_Range_Sat << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Range_En + (pMiscControlExt->b2D_Dot_Supress_Mode_Range_En << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Mode + (pMiscControlExt->b2D_Dot_Supress_Mode_Mode << 24));
			
			//DeMesh
			if (g_nChipID >= CHIP_ID_8503)
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Pre_Ver2 + (pDeMesh->DeMesh_Strength_Pre << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Pre_En_Ver2 + (pDeMesh->DeMesh_Strength_Pre_En << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Post_Ver2 + (pDeMesh->DeMesh_Strength_Post << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Post_En_Ver2 + (pDeMesh->DeMesh_Strength_Post_En << 24));

				if (g_nChipID >= CHIP_ID_8506)
				{
					fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Motion + (pDeMesh->DeMesh_Strength_Motion << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Flag_Mode + (pDeMesh->DeMesh_Strength_Flag_Mode << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Pipe_Delay + (pDeMesh->DeMesh_Strength_Pipe_Delay << 24));

					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_Th1 + (pDeMesh->Comb_DeMesh_TH_1 << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_Th2 + (pDeMesh->Comb_DeMesh_TH_2 << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Low_Sat_1D_Th + (pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Mid_Sat_1D_Th + (pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_High_Sat_1D_Th + (pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Low_Sat_2D_Th + (pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Mid_Sat_2D_Th + (pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_High_Sat_2D_Th + (pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Low_Sat_3D_Th + (pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Mid_Sat_3D_Th + (pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_High_Sat_3D_Th + (pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Low_Sat_Chroma_Th + (pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Mid_Sat_Chroma_Th + (pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_High_Sat_Chroma_Th + (pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Low_Sat_Gain + (pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_Mid_Sat_Gain + (pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_HFY_High_Sat_Gain + (pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain << 24));

					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Low_Sat_1D_Th + (pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Mid_Sat_1D_Th + (pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_High_Sat_1D_Th + (pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Low_Sat_2D_Th + (pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Mid_Sat_2D_Th + (pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_High_Sat_2D_Th + (pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Low_Sat_3D_Th + (pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Mid_Sat_3D_Th + (pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_High_Sat_3D_Th + (pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Low_Sat_Chroma_Th + (pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Mid_Sat_Chroma_Th + (pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_High_Sat_Chroma_Th + (pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Low_Sat_Gain + (pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_Mid_Sat_Gain + (pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_Comb_DeMesh_DC_High_Sat_Gain + (pDeMesh->Comb_DeMesh_DC_High_Sat_Gain << 24));
				}

				if (g_nChipID >= CHIP_ID_8503E)
				{
					fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Pre_Color_Threshold + (pDeMesh->DeMesh_Strength_Pre_Color_Threshold << 24));
					fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Post_Color_Threshold + (pDeMesh->DeMesh_Strength_Post_Color_Threshold << 24));
				}
			}
			else
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Pre + (pDeMesh->DeMesh_Strength_Pre << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Pre_En + (pDeMesh->DeMesh_Strength_Pre_En << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Post + (pDeMesh->DeMesh_Strength_Post << 24));
				fprintf(fp, _T("\t0x%08x,\n"), SVD_DeMesh_Strength_Post_En + (pDeMesh->DeMesh_Strength_Post_En << 24));
			}
			

			//Dering Filter
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Scale + (pDebugMode->Dering_Filter_Var_Scale << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Gain_W + (pDebugMode->Dering_Filter_Var_Gain_W << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Gain_B + (pDebugMode->Dering_Filter_Var_Gain_B << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Gain_M + (pDebugMode->Dering_Filter_Var_Gain_M << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Filter_Gain_W + (pDebugMode->Dering_Filter_Filter_Gain_W << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Filter_Gain_B + (pDebugMode->Dering_Filter_Filter_Gain_B << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Filter_Gain_M + (pDebugMode->Dering_Filter_Filter_Gain_M << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_C_Diff_TH + (pDebugMode->Dering_Filter_C_Diff_TH << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_C_Diff_TH_LO + (pDebugMode->Dering_Filter_C_Diff_TH_Lo << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Var_TH_EN + (pDebugMode->Dering_Filter_Var_TH_EN << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Var_TH_IIR + (pDebugMode->Dering_Filter_Var_TH_IIR << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Mot_DLY + (pDebugMode->Dering_Filter_Mot_DLY << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_B_M_TH + (pDebugMode->Dering_Filter_B_M_TH << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_M_W_TH + (pDebugMode->Dering_Filter_M_W_TH << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Diff_TH_S + (pDebugMode->Dering_Filter_Diff_TH_S << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_VAR_Diff_TH_L + (pDebugMode->Dering_Filter_Diff_TH_L << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_FORCE_ALL + (pDebugMode->Dering_Filter_Force_All << 24));
			fprintf(fp, _T("\t0x%08x,\n"), SVD_Dering_Filter_HIGHLIGHT + (pDebugMode->Dering_Filter_Highlight << 24));

			//SAD Weight
			fprintf(fp, _T("\t0x%08x,\n"), SVD_SAD_WEIGHT_ENABLE + (pSADWeight->bSADWeightEn << 24));
			for (j = 0; j < SAD_WEIGHT_VARIANCE_ITEM; j++)
			{
				fprintf(fp, _T("\t0x%08x,\n"), SVD_SAD_WEIGHT_VARIANCE_0 + (j << 8) + (pSADWeight->bSADWeightValue[pSADWeight->bSADWeightPlanCase == 4 ? 1 : 0][j] << 24));
			}

			} // end else (no original data, fall back to struct field writing)

			//~Common
			fprintf(fp, "\t};\n\n");
		}
		fclose(fp);
		return TRUE;
	}
	return FALSE;
}

BOOL CVideoDecoderDlg::LoadDefFileOld(LPCTSTR lpStrFilePath)
{
	FILE* fp;
	
	fp = fopen(lpStrFilePath, "r");
	if (NULL != fp)
	{
		int i;
		int nIndex = -1;
		TCHAR szStr[1024] = _T("");
		UINT nValue;
		UINT nDefine;
		BYTE ucValue, ringIndex = 0, blackIndex = 0, whiteIndex = 0;
		IMAGE_ENHANCE* pImageEnhance;
		MARGIN_LINEAR* pMarginLinear;
		COMB_FILTER_ADJUST* pFilterAdj;
		MISC_CONTROL* pMiscCtrl;
		SECAM_ADJUST* pSECAMAdj;
		ADV_ADJUST* pAdvAdj;
		COLOR_SHARP* pColorSharp;
		LUMA_ADJUST* pLumaadjust;
		CHROMA_ENHANCE* pChromaEnhance;
		MISC_CONTROL_EXT* pMiscControlExt;
		DEMESH* pDeMesh;
		DEBUG_MODE* pDebugMode;
		BYTE ringValue[RING_LINEAR_ITEM] = { 0 };
		BYTE marginBlack[MARGIN_LINEAR_ITEM] = { 0 };
		BYTE marginWhite[MARGIN_LINEAR_ITEM] = { 0 };
		BOOL bstringmatch = FALSE;

		for (i = 0; i < CVD2_END_TIME_IN; i++)
			m_svdScript[i].RemoveAll();

		while (feof(fp) == 0)
		{
			fgets(szStr, 1024, fp);
			if (strstr(szStr, "0x") != 0)
			{
				nValue = _tcstoul(szStr, 0, 16);
				ucValue = nValue >> 24;
				nDefine = nValue & 0xffffff;
				bstringmatch = FALSE;

				//image enhance
				if (SVD_image_low_ring_reduce == nDefine)
				{
					pImageEnhance->low_ring_reduce_value = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_image_low_black_ring_reduce == nDefine)
				{
					pImageEnhance->low_black_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_image_low_white_ring_reduce == nDefine)
				{
					pImageEnhance->low_white_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_mid_ring_reduce == nDefine)
				{
					pImageEnhance->mid_ring_reduce_value = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_image_mid_black_ring_reduce == nDefine)
				{
					pImageEnhance->mid_black_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_mid_white_ring_reduce == nDefine)
				{
					pImageEnhance->mid_white_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_high_ring_reduce == nDefine)
				{
					pImageEnhance->high_ring_reduce_value = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_high_black_ring_reduce == nDefine)
				{
					pImageEnhance->high_black_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_high_white_ring_reduce == nDefine)
				{
					pImageEnhance->high_white_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_black_st_enhance == nDefine)
				{
					pImageEnhance->black_st_enhance = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_white_st_enhance == nDefine)
				{
					pImageEnhance->white_st_enhance = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_black_dy_enhance == nDefine)
				{
					pImageEnhance->black_dy_enhance = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_white_dy_enhance == nDefine)
				{
					pImageEnhance->white_dy_enhance = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_image_ring_linear0 + (ringIndex << 8) == nDefine)
				{
					ringValue[ringIndex] = ucValue;
					ringIndex++;
					if (ringIndex == RING_LINEAR_ITEM)
					{
						CheckRingLinearCase(nIndex, ringValue);
					}
					bstringmatch = TRUE;
				}
				//margin linear
				if (SVD_margin_linear_black_edge0 + (blackIndex << 8) == nDefine)
				{
					marginBlack[blackIndex] = ucValue;
					blackIndex++;
					bstringmatch = TRUE;
				}
				if (SVD_margin_linear_white_edge0 + (whiteIndex << 8) == nDefine)
				{
					marginWhite[whiteIndex] = ucValue;
					whiteIndex++;
					if (blackIndex == MARGIN_LINEAR_ITEM && whiteIndex == MARGIN_LINEAR_ITEM)
					{
						CheckMarginLinearCase(nIndex, marginBlack, marginWhite);
					}
					bstringmatch = TRUE;
				}
				//filter adjust
				if (SVD_filter_dyst_balance_whole == nDefine)
				{
					pFilterAdj->dyst_balance_whole = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_dyst_balance_local == nDefine)
				{
					pFilterAdj->dyst_balance_local = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_filter_dyst_balance_dy_threshold1 == nDefine || SVD_filter_dyst_balance_dy_threshold2 == nDefine)
				{
					pFilterAdj->dyst_balance_dy_threshold = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_dyst_balance_dy_weighted == nDefine)
				{
					pFilterAdj->dyst_balance_dy_weighted = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_filter_dyst_balance_color == nDefine)
				{
					pFilterAdj->dyst_balance_color = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_filter_net_reduce_freq_detect1 == nDefine)
				{
					pFilterAdj->net_reduce_freq_detect = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_net_reduce_point_circular1 == nDefine || SVD_filter_net_reduce_point_circular2 == nDefine)
				{
					pFilterAdj->net_reduce_point_circular = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_filter_net_reduce_dc_variation == nDefine)
				{
					pFilterAdj->net_reduce_dc_variation = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_net_reduce_color_less == nDefine)
				{
					pFilterAdj->net_reduce_color_less = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_non3d_comb_filter_horizontal1 == nDefine || SVD_filter_non3d_comb_filter_horizontal2 == nDefine)
				{
					if (SVD_filter_non3d_comb_filter_horizontal2 != nDefine)
					{
						pFilterAdj->non3d_comb_filter_horizontal = ucValue;
					}
					bstringmatch = TRUE;
					
				}

				if (SVD_filter_non3d_comb_filter_vertical1 == nDefine || SVD_filter_non3d_comb_filter_vertical2 == nDefine)
				{
					if (SVD_filter_non3d_comb_filter_vertical2 != nDefine)
					{
						pFilterAdj->non3d_comb_filter_vertical = ucValue;
					}
					bstringmatch = TRUE;
				}

				if (SVD_filter_non3d_sig_vertical_bright == nDefine)
				{
					pFilterAdj->non3d_sig_vertical_bright = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_non3d_sig_vertical_color_thick == nDefine)
				{
					pFilterAdj->non3d_sig_vertical_color_thick = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_non3d_sig_vertical_color_var == nDefine)
				{
					pFilterAdj->non3d_sig_vertical_color_var = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_non3d_sig_horizontal_detail == nDefine)
				{
					pFilterAdj->non3d_sig_horizontal_detail = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_Post_Modification_En_1D == nDefine)
				{
					pFilterAdj->Post_Modification_En_1D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_Post_Modification_En_2D == nDefine)
				{
					pFilterAdj->Post_Modification_En_2D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_Post_Modification_Luma_change == nDefine)
				{
					pFilterAdj->Post_Modification_Ver_Luma_Change = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_Post_Modification_Chroma_Saturation == nDefine)
				{
					pFilterAdj->Post_Modification_Ver_Chroma_Saturation = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_Post_Modification_Chroma_Change == nDefine)
				{
					pFilterAdj->Post_Modification_Ver_Chroma_Change = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_filter_Post_Modification_Luma_Detail == nDefine)
				{
					pFilterAdj->Post_Modification_Hor_Luma_Detail = ucValue;
					bstringmatch = TRUE;
				}
				//misc control

				if (SVD_misc_edge_detect_std == nDefine)
				{
					pMiscCtrl->edge_detect_std = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_edge_detect_coef == nDefine)
				{
					pMiscCtrl->edge_detect_coef = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_misc_plane_detect_std == nDefine)
				{
					pMiscCtrl->plane_detect_std = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_plane_detect_coef == nDefine)
				{
					pMiscCtrl->plane_detect_coef = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_env_variation_std == nDefine)
				{
					pMiscCtrl->env_variation_std = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_env_variation_coef == nDefine)
				{
					pMiscCtrl->env_variation_coef = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_dy_compensation_if1 == nDefine || SVD_misc_dy_compensation_if2 == nDefine || SVD_misc_dy_compensation_if3 == nDefine || SVD_misc_dy_compensation_if4 == nDefine)
				{
					if (SVD_misc_dy_compensation_if4 != nDefine)
					{
						pMiscCtrl->dy_compensation_if = ucValue;
					}
					bstringmatch = TRUE;
				}

				if (SVD_misc_dy_compensation_fsc1 == nDefine || SVD_misc_dy_compensation_fsc2 == nDefine || SVD_misc_dy_compensation_fsc3 == nDefine || SVD_misc_dy_compensation_fsc4 == nDefine)
				{
					if (SVD_misc_dy_compensation_fsc2 != nDefine && SVD_misc_dy_compensation_fsc4 != nDefine)
					{
						pMiscCtrl->dy_compensation_fsc = ucValue;
					}
					bstringmatch = TRUE;
				}

				if (SVD_misc_dy_compensation_simularity == nDefine)
				{
					pMiscCtrl->dy_compensation_simularity = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_misc_st_low_freq_down == nDefine)
				{
					pMiscCtrl->st_low_freq_down = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_st_low_freq_up == nDefine)
				{
					pMiscCtrl->st_low_freq_up = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_st_whole_freq_down == nDefine)
				{
					pMiscCtrl->st_whole_freq_down = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_st_whole_freq_up == nDefine)
				{
					pMiscCtrl->st_whole_freq_up = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_mode == nDefine)
				{
					pMiscCtrl->bFalse_Color_Reduction_Mode = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_luma_th == nDefine)
				{
					pMiscCtrl->bFalse_Color_Reduction_Luma_TH = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_chroma_th == nDefine)
				{
					pMiscCtrl->bFalse_Color_Reduction_Chroma_TH = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_l_var_scale == nDefine)
				{
					pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_c_var_scale == nDefine)
				{
					pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale = ucValue;
					bstringmatch = TRUE;
				}

				if (g_nChipID >= CHIP_ID_8506)
				{
					if (SVD_misc_false_color_reduction_cb_gain_new == nDefine)
					{
						pMiscCtrl->bFalse_Color_Reduction_Cb_Gain = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_misc_false_color_reduction_cr_gain_new == nDefine)
					{
						pMiscCtrl->bFalse_Color_Reduction_Cr_Gain = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_misc_false_color_reduction_blend_mode_1 == nDefine)
					{
						pMiscCtrl->bFalse_Color_Blend_Mode = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_misc_false_color_reduction_blend_mode_2 == nDefine)
					{
						pMiscCtrl->bFalse_Color_Blend_Mode = ucValue;
						bstringmatch = TRUE;
					}
				}
				else
				{
					if (SVD_misc_false_color_reduction_cb_gain == nDefine)
					{
						pMiscCtrl->bFalse_Color_Reduction_Cb_Gain = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_misc_false_color_reduction_cr_gain == nDefine)
					{
						pMiscCtrl->bFalse_Color_Reduction_Cr_Gain = ucValue;
						bstringmatch = TRUE;
					}
				}

				if (SVD_misc_false_color_reduction_mot_dly == nDefine)
				{
					pMiscCtrl->bFalse_Color_Reduction_Mot_DLY = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_coner_diff_th == nDefine)
				{
					pMiscCtrl->bFalse_Color_Coner_Diff_TH = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_false_color_reduction_hor_c_th == nDefine)
				{
					pMiscCtrl->bFalse_Color_Hor_C_TH = ucValue;
					bstringmatch = TRUE;
				}

				//SECAM adjust
				if (SVD_misc_secam_virtical_filter_en == nDefine)
				{
					pSECAMAdj->bSECAM_Virtical_Filter_En = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_secam_virtical_filter_field_diff_th == nDefine)
				{
					pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_misc_secam_virtical_filter_frame_diff_th == nDefine)
				{
					pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_filter1 == nDefine)
				{
					pSECAMAdj->filter1_value = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_secam_filter2 == nDefine)
				{
					pSECAMAdj->filter2_value = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_filter3 == nDefine)
				{
					pSECAMAdj->filter3_value = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_secam_net_detail_var == nDefine)
				{
					pSECAMAdj->net_detail_var = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_mid_colbar_ring_reduce == nDefine)
				{
					pSECAMAdj->mid_colorbar_ring_reduce_value = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_mid_colbar_black_ring_reduce == nDefine)
				{
					pSECAMAdj->mid_colorbar_black_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_mid_colbar_white_ring_reduce == nDefine)
				{
					pSECAMAdj->mid_colorbar_white_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_mid_normal_ring_reduce == nDefine)
				{
					pSECAMAdj->mid_normal_ring_reduce_value = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_mid_normal_black_ring_reduce == nDefine)
				{
					pSECAMAdj->mid_normal_black_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_secam_mid_normal_white_ring_reduce == nDefine)
				{
					pSECAMAdj->mid_normal_white_ring_reduce = ucValue;
					bstringmatch = TRUE;
				}

				//adv adjust
				if (SVD_advadj_non3d_comb_color_low_bound == nDefine)
				{
					pAdvAdj->non3d_comb_color_low_bound = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_low == nDefine)
				{
					pAdvAdj->non3d_comb_color_low = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_low_thick_normal == nDefine)
				{
					pAdvAdj->non3d_comb_color_low_thick_normal = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_low_thick_nstd == nDefine)
				{
					pAdvAdj->non3d_comb_color_low_thick_nstd = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_mid == nDefine)
				{
					pAdvAdj->non3d_comb_color_mid = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_mid_thick_normal == nDefine)
				{
					pAdvAdj->non3d_comb_color_mid_thick_normal = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_mid_thick_nstd == nDefine)
				{
					pAdvAdj->non3d_comb_color_mid_thick_nstd = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_high_bound == nDefine)
				{
					pAdvAdj->non3d_comb_color_high_bound = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_high == nDefine)
				{
					pAdvAdj->non3d_comb_color_high = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_high_thick_normal == nDefine)
				{
					pAdvAdj->non3d_comb_color_high_thick_normal = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_advadj_non3d_comb_color_high_thick_nstd == nDefine)
				{
					pAdvAdj->non3d_comb_color_high_thick_nstd = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_less == nDefine)
				{
					pAdvAdj->non3d_comb_color_less = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_non3d_comb_color_normal == nDefine)
				{
					pAdvAdj->non3d_comb_color_normal = ucValue;
					bstringmatch = TRUE;
				}

				if (g_nChipID >= CHIP_ID_8503E)
                          {
                              if (SVD_advadj_sw_st_noise_small_new == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_small = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_st_noise_mid_new == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_mid = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_st_noise_big_new == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_big = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_st_noise_strong == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_strong = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_small_new == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_small = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_mid_new == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_mid = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_big_new == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_big = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_strong_new == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_strong = ucValue;
                                  bstringmatch = TRUE;
                              }
                          }
                          else
                          {
                              if (SVD_advadj_sw_st_noise_small == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_small = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_st_noise_mid == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_mid = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_st_noise_big == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_big = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_st_noise_strong == nDefine)
                              {
                                  pAdvAdj->sw_st_noise_strong = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_small == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_small = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_mid == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_mid = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_big == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_big = ucValue;
                                  bstringmatch = TRUE;
                              }
  
                              if (SVD_advadj_sw_color_noise_strong == nDefine)
                              {
                                  pAdvAdj->sw_color_noise_strong = ucValue;
                                  bstringmatch = TRUE;
                              }                            
                          }
				

				if (SVD_advadj_dc3d_normal_color_threshold == nDefine)
				{
					pAdvAdj->dc3d_normal_color_threshold = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_dc3d_colorless_threshold == nDefine)
				{
					pAdvAdj->dc3d_colorless_threshold = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_dc3d_color_conti_edge == nDefine)
				{
					pAdvAdj->dc3d_color_conti_edge = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_dc3d_color_low_freq == nDefine)
				{
					pAdvAdj->dc3d_color_low_freq = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_dc3d_color_high_freq == nDefine)
				{
					pAdvAdj->dc3d_color_high_freq = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_dc3d_color_freq_enable == nDefine)
				{
					pAdvAdj->dc3d_color_freq_enable = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_sw_colorful_adj == nDefine)
				{
					pAdvAdj->sw_colorful_adj = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_uv_interval_enable == nDefine)
				{
					pAdvAdj->uv_interval_enable = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_reduce_wrong_color_enable == nDefine)
				{
					pAdvAdj->reduce_wrong_color_enable = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_secam_color_average_amplitude == nDefine)
				{
					pAdvAdj->secam_color_average_amplitude = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_secam_color_immediate_amplitude == nDefine)
				{
					pAdvAdj->secam_color_immediate_amplitude = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_secam_color_dy_average_amplitude == nDefine)
				{
					pAdvAdj->secam_color_dy_average_amplitude = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_secam_color_dy_immediate_amplitude == nDefine)
				{
					pAdvAdj->secam_color_dy_immediate_amplitude = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_false_color_compen_enable == nDefine)
				{
					pAdvAdj->false_color_compen_enable = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_false_color_compen_intensity == nDefine)
				{
					pAdvAdj->false_color_compen_intensity = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_ntsc_motion_static_lack_color == nDefine)
				{
					pAdvAdj->ntsc_motion_static_lack_color = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_ntsc_motion_static_normal == nDefine)
				{
					pAdvAdj->ntsc_motion_static_normal = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_advadj_ntsc_lack_color_chroma_change == nDefine)
				{	
					pAdvAdj->ntsc_lack_color_chroma_change = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_ntsc_lack_color_flat_counter == nDefine)
				{
					pAdvAdj->ntsc_lack_color_flat_counter = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_ntsc_lack_color_flat_th == nDefine)
				{
					pAdvAdj->ntsc_lack_color_flat_th = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_ntsc_normal_chroma_change == nDefine)
				{
					pAdvAdj->ntsc_normal_chroma_change = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_ntsc_normal_flat_counter == nDefine)
				{
					pAdvAdj->ntsc_normal_flat_counter = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_advadj_ntsc_normal_flat_th == nDefine)
				{
					pAdvAdj->ntsc_normal_flat_th = ucValue;
					bstringmatch = TRUE;
				}
				
				//color sharp
				if (SVD_color_cb_first1 == nDefine)
				{
					pColorSharp->color_cb_first = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_cr_first1 == nDefine)
				{
					pColorSharp->color_cr_first = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_cb_second1 == nDefine)
				{
					pColorSharp->color_cb_second = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_cr_second1 == nDefine)
				{
					pColorSharp->color_cr_second = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_cb_third1 == nDefine)
				{
					pColorSharp->color_cb_third_value[0] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_cb_third2 == nDefine)
				{
					pColorSharp->color_cb_third_value[1] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_cr_third1 == nDefine)
				{
					pColorSharp->color_cr_third_value[0] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_cr_third2 == nDefine)
				{
					pColorSharp->color_cr_third_value[1] = ucValue;
					CheckColorSharp(nIndex);
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_cb_slope == nDefine)
				{
					pColorSharp->uvdelay_cb_slope = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_uvdelay_cr_slope == nDefine)
				{
					pColorSharp->uvdelay_cr_slope = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_cb_sig_width1 == nDefine || SVD_color_cb_sig_width2 == nDefine || SVD_color_cb_sig_width3 == nDefine)
				{
					pColorSharp->color_cb_sig_width = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_cr_sig_width1 == nDefine || SVD_color_cr_sig_width2 == nDefine || SVD_color_cr_sig_width3 == nDefine)
				{
					pColorSharp->color_cr_sig_width = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_cb_interval == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cb_G2M = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_uvdelay_scene_cross_cb_M2G == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cb_M2G = ucValue;
					bstringmatch = TRUE;
				}

				 if (SVD_color_uvdelay_scene_cross_cb_Y2C == nDefine)
				 {
					pColorSharp->uvdelay_scene_cross_cb_Y2C = ucValue;
					bstringmatch = TRUE;
				}
				 
				if (SVD_color_uvdelay_scene_cross_cb_C2Y == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cb_C2Y = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_scene_cross_cb_R2B == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cb_R2B = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_uvdelay_scene_cross_cb_B2R == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cb_B2R = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_cr_interval == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cr_G2M = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_scene_cross_cr_M2G == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cr_M2G = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_uvdelay_scene_cross_cr_Y2C == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cr_Y2C = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_scene_cross_cr_C2Y == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cr_C2Y = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_uvdelay_scene_cross_cr_R2B == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cr_R2B = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_scene_cross_cr_B2R == nDefine)
				{
					pColorSharp->uvdelay_scene_cross_cr_B2R = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_color_uvdelay_dbg_pixel_delay_1 == nDefine)
				{
					pColorSharp->uvdelay_dbg_pixel_delay = pColorSharp->uvdelay_dbg_pixel_delay | ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_uvdelay_dbg_pixel_delay_2 == nDefine)
				{
					pColorSharp->uvdelay_dbg_pixel_delay = pColorSharp->uvdelay_dbg_pixel_delay | (ucValue << 1);
					bstringmatch = TRUE;
				}
				
				if (SVD_color_low_saturation_scene == nDefine)
				{
					pColorSharp->color_low_saturation_scene = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_color_byp_bw_length == nDefine)
				{
					pColorSharp->byp_bw_length = ucValue;
					bstringmatch = TRUE;
				}

                        if (SVD_color_byPass_bw_en == nDefine)
				{
					pColorSharp->bByp_BW_en = ucValue;
					bstringmatch = TRUE;
				}

                        if (SVD_color_Axis_bw_en == nDefine)
				{
					pColorSharp->bAxis_SW_en = ucValue;
					bstringmatch = TRUE;
				}

				if (g_nChipID >= CHIP_ID_8506)
				{
					if (SVD_CbCr_Delay_Stage_2_Mode == nDefine)
					{
						if (ucValue == 0xb)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 1;
						}
						else if (ucValue == 0x10)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 2;
						}
						else if (ucValue == 0xf)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 3;
						}
						else if (ucValue == 0xe)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 4;
						}
						else if (ucValue == 0x13)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 5;
						}
						else if (ucValue == 0x12)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 6;
						}
						else if (ucValue == 0x11)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 7;
						}
						else if (ucValue == 0x1)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 8;
						}
						else if (ucValue == 0x2)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 9;
						}
						else if (ucValue == 0x3)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 10;
						}
						else if (ucValue == 0x4)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 11;
						}
						else if (ucValue == 0x6)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 12;
						}
						else if (ucValue == 0x7)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 13;
						}
						else if (ucValue == 0x8)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 14;
						}
						else if (ucValue == 0x9)
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 15;
						}
						else
						{
							pColorSharp->CbCr_Delay_Satge_2_Mode = 0;
						}
						bstringmatch = TRUE;
					}

					if (SVD_CbCr_Delay_Stage_2_Enable == nDefine)
					{
						pColorSharp->CbCr_Delay_Satge_2_Enable = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_CbCr_Delay_Stage_2_Color_Range == nDefine)
					{
						pColorSharp->CbCr_Delay_Satge_2_Color_Range = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_CbCr_Delay_Stage_2_Threshold == nDefine)
					{
						pColorSharp->CbCr_Delay_Satge_2_Threshold = ucValue;
						bstringmatch = TRUE;
					}
				}
				

				//Dering Filter
				if (SVD_Dering_Filter_VAR_Scale == nDefine)
				{
					pDebugMode->Dering_Filter_Var_Scale = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Dering_Filter_VAR_Gain_W == nDefine)
				{
					pDebugMode->Dering_Filter_Var_Gain_W = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Gain_B == nDefine)
				{
					pDebugMode->Dering_Filter_Var_Gain_B = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Gain_M == nDefine)
				{
					pDebugMode->Dering_Filter_Var_Gain_M = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Filter_Gain_W == nDefine)
				{
					pDebugMode->Dering_Filter_Filter_Gain_W = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Filter_Gain_B == nDefine)
				{
					pDebugMode->Dering_Filter_Filter_Gain_B = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Filter_Gain_M == nDefine)
				{
					pDebugMode->Dering_Filter_Filter_Gain_M = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_C_Diff_TH == nDefine)
				{
					pDebugMode->Dering_Filter_C_Diff_TH = ucValue;
					bstringmatch = TRUE;
				}
                        if (SVD_Dering_Filter_VAR_C_Diff_TH_LO == nDefine)
                        {
                            pDebugMode->Dering_Filter_C_Diff_TH_Lo = ucValue;
                            bstringmatch = TRUE;
                        }
				if (SVD_Dering_Filter_VAR_Var_TH_EN == nDefine)
				{
					pDebugMode->Dering_Filter_Var_TH_EN = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Var_TH_IIR == nDefine)
				{
					pDebugMode->Dering_Filter_Var_TH_IIR = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Mot_DLY == nDefine)
				{
					pDebugMode->Dering_Filter_Mot_DLY = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_B_M_TH == nDefine)
				{
					pDebugMode->Dering_Filter_B_M_TH = ucValue;
					bstringmatch = TRUE;
				}
                         if (SVD_Dering_Filter_VAR_M_W_TH == nDefine)
				{
					pDebugMode->Dering_Filter_M_W_TH = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Diff_TH_S == nDefine)
				{
					pDebugMode->Dering_Filter_Diff_TH_S = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_VAR_Diff_TH_L == nDefine)
				{
					pDebugMode->Dering_Filter_Diff_TH_L = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_FORCE_ALL == nDefine)
				{
					pDebugMode->Dering_Filter_Force_All = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Dering_Filter_HIGHLIGHT == nDefine)
				{
					pDebugMode->Dering_Filter_Highlight = ucValue;
					bstringmatch = TRUE;
				}
				
				// Store ALL entries in original order for round-trip preservation
					m_svdScript[nIndex].Add(nValue);
				
			}
			else if (strstr(szStr, "DWORD") != 0)
			{
				if (strstr(szStr, "pq_av_n443")) nIndex = CVD2_AV_PQ_NTSC443;
				else if (strstr(szStr, "pq_av_ntscm")) nIndex = CVD2_AV_PQ_NTSCM;
				else if (strstr(szStr, "pq_av_pal60")) nIndex = CVD2_AV_PQ_PAL60;
				else if (strstr(szStr, "pq_av_palm")) nIndex = CVD2_AV_PQ_PALM;
				else if (strstr(szStr, "pq_av_paln")) nIndex = CVD2_AV_PQ_PALN;
				else if (strstr(szStr, "pq_av_pal")) nIndex = CVD2_AV_PQ_PALIBGDK;
				else if (strstr(szStr, "pq_av_secam")) nIndex = CVD2_AV_PQ_SECAM;
				else if (strstr(szStr, "pq_atv_ntscm")) nIndex = CVD2_TV_PQ_NTSCM;
				else if (strstr(szStr, "pq_atv_palm")) nIndex = CVD2_TV_PQ_PALM;
				else if (strstr(szStr, "pq_atv_paln")) nIndex = CVD2_TV_PQ_PALN;
				else if (strstr(szStr, "pq_atv_pal")) nIndex = CVD2_TV_PQ_PALIBGDK;
				else if (strstr(szStr, "pq_atv_secam")) nIndex = CVD2_TV_PQ_SECAM;

				ringIndex = 0;
				blackIndex = 0;
				whiteIndex = 0;
				pImageEnhance = &m_svdBase.timing[nIndex].imageEnhance;
				pMarginLinear = &m_svdBase.timing[nIndex].marginLinear;
				pFilterAdj = &m_svdBase.timing[nIndex].filterAdjust;
				pMiscCtrl = &m_svdBase.timing[nIndex].miscControl;
				pSECAMAdj = &m_svdBase.timing[nIndex].SECAMAdjust;
				pAdvAdj = &m_svdBase.timing[nIndex].advAdjust;
				pColorSharp = &m_svdBase.timing[nIndex].colorSharp;
				pLumaadjust = &m_svdBase.timing[nIndex].lumaadjust;
				pChromaEnhance = &m_svdBase.timing[nIndex].ChromaEnhance;
				pMiscControlExt = &m_svdBase.timing[nIndex].MiscControlExt;
				pDeMesh = &m_svdBase.timing[nIndex].DeMesh;
				pDebugMode = &m_svdBase.timing[nIndex].debugMode;
				
			}
		}
		fclose(fp);
		memset(m_bSvdScriptDirty, 0, sizeof(m_bSvdScriptDirty));
		UpdateAllUI();
		return TRUE;
	}
	return FALSE;
}
void CVideoDecoderDlg::LoadInitialPQTable()
{
	// Build path to template/PQ_Table.h relative to executable directory
	TCHAR szExePath[MAX_PATH] = {0};
	GetModuleFileName(NULL, szExePath, MAX_PATH);
	TCHAR* pLastSlash = _tcsrchr(szExePath, _T('\\'));
	if (pLastSlash != NULL)
		*(pLastSlash + 1) = _T('\0');

	CString strPQTablePath;
	strPQTablePath.Format(_T("%stemplate\\PQ_Table.h"), szExePath);

	// Silently skip if file does not exist — fall back to hardcoded defaults
	if (GetFileAttributes(strPQTablePath) == INVALID_FILE_ATTRIBUTES)
		return;

	// Reuse existing .h file parsing and struct population logic
	LoadDefFileOld(strPQTablePath);
	LoadDefFile_ext(strPQTablePath);
}
BOOL CVideoDecoderDlg::SaveDefFile(LPCTSTR lpStrFilePath, LPCTSTR lpStrOutFilePath)
{
	vector<ArrayData> arrays;
	if (!CConvertCore::ParseTextToArrays(lpStrFilePath, arrays)) {
		return false;
	}
	if (arrays.empty()) {
		return false;
	}
	if (!CConvertCore::WriteBinary(lpStrOutFilePath, arrays)) {
		return false;
	}
	return true;
}
BOOL CVideoDecoderDlg::LoadDefFile(LPCTSTR lpStrFilePath) {
	vector<ArrayData> arrays;
	if (!CConvertCore::ReadBinary(lpStrFilePath, arrays, CVD2_END_TIME_IN)) {
		AfxMessageBox(_T("Read binary file failed!"));
		return FALSE;
	}
	if (arrays.empty()) {
		AfxMessageBox(_T("No data in binary file!"));
		return FALSE;
	}
	CString strTempPath;
	DWORD dwLen = ::GetTempPath(0, NULL);
	::GetTempPath(dwLen, strTempPath.GetBuffer(dwLen));
	strTempPath.ReleaseBuffer();

	CString strTempFile;
	::GetTempFileName(strTempPath, _T("PQ"), 0, strTempFile.GetBuffer(MAX_PATH));
	strTempFile.ReleaseBuffer();
	if (!CConvertCore::WriteText(strTempFile, arrays)) {
		AfxMessageBox(_T("Write text file failed!"));
		return FALSE;
	}
	LoadDefFileOld(strTempFile);
	LoadDefFile_ext(strTempFile);
	return TRUE;
}

BOOL CVideoDecoderDlg::LoadDefFile_ext(LPCTSTR lpStrFilePath)
{
	FILE* fp;
	
	fp = fopen(lpStrFilePath, "r");
	if (NULL != fp)
	{
		int i;
		int nIndex = -1;
		TCHAR szStr[1024] = _T("");
		UINT nValue;
		UINT nDefine;
		BYTE ucValue, ringIndex = 0, blackIndex = 0, whiteIndex = 0, SADWeightIndex = 0;
		IMAGE_ENHANCE* pImageEnhance;
		MARGIN_LINEAR* pMarginLinear;
		COMB_FILTER_ADJUST* pFilterAdj;
		MISC_CONTROL* pMiscCtrl;
		SECAM_ADJUST* pSECAMAdj;
		ADV_ADJUST* pAdvAdj;
		COLOR_SHARP* pColorSharp;
		LUMA_ADJUST* pLumaadjust;
		CHROMA_ENHANCE* pChromaEnhance;
		MISC_CONTROL_EXT* pMiscControlExt;
		DEMESH* pDeMesh;
		SAD_WEIGHT_PLAN* pSADWeight;
		BYTE ringValue[RING_LINEAR_ITEM] = { 0 };
		BYTE marginBlack[MARGIN_LINEAR_ITEM] = { 0 };
		BYTE marginWhite[MARGIN_LINEAR_ITEM] = { 0 };
		BYTE SADWeightvalue[SAD_WEIGHT_VARIANCE_ITEM] = { 0 };
		BOOL bstringmatch = FALSE;

		while (feof(fp) == 0)
		{
			fgets(szStr, 1024, fp);
			if (strstr(szStr, "0x") != 0)
			{
				nValue = _tcstoul(szStr, 0, 16);
				ucValue = nValue >> 24;
				nDefine = nValue & 0xffffff;
				bstringmatch = FALSE;

				//Luma Adjust
				if (SVD_Luma_Adjust_Color_Saturation_TH_1 == nDefine)
				{
					pLumaadjust->Color_Saturation_TH_1 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Color_Saturation_TH_2 == nDefine)
				{
					pLumaadjust->Color_Saturation_TH_2 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Noise_Level_TH == nDefine)
				{
					pLumaadjust->Noise_Level_TH = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_Trend_Mode == nDefine)
				{
					pLumaadjust->Trend_Mode = ucValue;
				      bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Trend_LowSat_1D == nDefine)
				{
					pLumaadjust->Trend_LowSat_1D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Trend_LowSat_2D == nDefine)
				{
					pLumaadjust->Trend_LowSat_2D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Trend_MidSat_1D == nDefine)
				{
					pLumaadjust->Trend_MidSat_1D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Trend_MidSat_2D == nDefine)
				{
					pLumaadjust->Trend_MidSat_2D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Trend_HighSat_1D == nDefine)
				{
					pLumaadjust->Trend_HighSat_1D = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_Trend_HighSat_2D == nDefine)
				{
					pLumaadjust->Trend_HighSat_2D = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Edge_Modify_Strength_H == nDefine)
				{
					pLumaadjust->EdgeModify_Strength_H = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Edge_Modify_Strength_V == nDefine)
				{
					pLumaadjust->EdgeModify_Strength_V = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_Edge_Modify_Sensitive == nDefine)
				{
					pLumaadjust->EdgeModify_Sensitive = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_3D_Compensate_LowSat_H == nDefine)
				{
					pLumaadjust->b3DComp_LowSat_H = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_3D_Compensate_LowSat_V == nDefine)
				{
					pLumaadjust->b3DComp_LowSat_V = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_3D_Compensate_MidSat_H == nDefine)
				{
					pLumaadjust->b3DComp_MidSat_H = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_3D_Compensate_MidSat_V == nDefine)
				{
					pLumaadjust->b3DComp_MidSat_V = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_3D_Compensate_HighSat_H == nDefine)
				{
					pLumaadjust->b3DComp_HighSat_H = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_3D_Compensate_HighSat_V == nDefine)
				{
					pLumaadjust->b3DComp_HighSat_V = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_H_Col_Edge_Normal_Hi == nDefine)
				{
					pLumaadjust->H_Col_Edge_Normal_Hi = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_H_Col_Edge_Normal_Lo == nDefine)
				{
					pLumaadjust->H_Col_Edge_Normal_Lo = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_H_Col_Edge_Noisy_Hi == nDefine)
				{
					pLumaadjust->H_Col_Edge_Noisy_Hi = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_H_Col_Edge_Noisy_Lo == nDefine)
				{
					pLumaadjust->H_Col_Edge_Noisy_Lo = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_H_Col_Edge_R1R4_Pdiff == nDefine)
				{
					pLumaadjust->H_Col_Edge_R1R4_Pdiff = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_V_Col_Ramp_Pdiff == nDefine)
				{
					pLumaadjust->V_Col_Ramp_Pdiff = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_V_Col_Ramp_Ldiff == nDefine)
				{
					pLumaadjust->V_Col_Ramp_Ldiff = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_V_Col_Ramp_Sat == nDefine)
				{
					pLumaadjust->V_Col_Ramp_Sat = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_1D_Comp_Cdiff == nDefine)
				{
					pLumaadjust->b1D_Comp_Cdiff = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_1D_Comp_LowSat == nDefine)
				{
					pLumaadjust->b1D_Comp_LowSat = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_1D_Comp_MidSat == nDefine)
				{
					pLumaadjust->b1D_Comp_MidSat = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_1D_Comp_HighSat == nDefine)
				{
					pLumaadjust->b1D_Comp_HighSat = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_1D_Comp_Chroma == nDefine)
				{
					pLumaadjust->b1D_Comp_Chroma = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_Edge_Modify_En == nDefine)
				{
					pLumaadjust->EdgeModifyEn = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_3D_Compensate_En_C == nDefine)
				{
					pLumaadjust->b3DCompensate_En_C = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R1 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R1 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R2 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R2 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R3 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R3 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R4 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R4 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R5 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R5 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R6 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R6 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_H_Col_Edge_R7 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R7 = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_H_Col_Edge_R8 == nDefine)
				{
					pLumaadjust->H_Col_Edge_R8 = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Luma_Adjust_1D_Compensate_En == nDefine)
				{
					pLumaadjust->b1D_Compensate_En = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_1D_Compensate_PhaseCheck == nDefine)
				{
					pLumaadjust->b1D_Compensate_PhaseCheck = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_1D_Compensate_High_Saturation == nDefine)
				{
					pLumaadjust->b1D_Compensate_High_Saturation = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Luma_Adjust_1D_Compensate_Advance_1D_Judge == nDefine)
				{
					pLumaadjust->b1D_Compensate_Advance_1D_judge = ucValue;
					bstringmatch = TRUE;
				}

				//Chroma Enhance
				if (SVD_Chroma_Enhance_False_Color_Eliminate_Th_1 == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Th_1 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_Th_2 == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Th_2 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_Low_Sat_S == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_Low_Sat_T == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_Mid_Sat_S == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_Mid_Sat_T == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_High_Sat_S == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_False_Color_Eliminate_High_Sat_T == nDefine)
				{
					pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_En == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_En = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Swap == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Swap = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Mode2 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Mode2 = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Range_H == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Range_V == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Pri == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Sec == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Pri_new == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Sec_new == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Delay_Width == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Width = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_1 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[0] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_2 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[1] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_3 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[2] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Angle_Level_4 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[3] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_1 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] = ucValue & 0x7;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1] = (ucValue & 0x38) >> 3;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] & 0x4;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] += (ucValue & 0xc0) >> 6;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_2 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] & 0x3;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] += (ucValue & 0x1) << 2;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3] = (ucValue & 0xe) >> 1;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5] = (ucValue & 0x70) >> 4;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] & 0x6;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] += (ucValue & 0x80) >> 7;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_3 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] & 0x1;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] += (ucValue & 0x3) << 1;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7] = (ucValue & 0x1c) >> 2;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] = (ucValue & 0xe0) >> 5;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_4 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[4] =  (ucValue & 0x7);
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_1 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[0] = ucValue;
					bstringmatch = TRUE;
				}
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_2 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[1] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_3 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[2] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_4 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[3] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_5 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[4] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_6 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[5] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_7 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[6] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_8 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[7] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Secondary_9 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[8] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_1 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] = ucValue & 0x7;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1] = (ucValue & 0x38) >> 3;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] & 0x4;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] += (ucValue & 0xc0) >> 6;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_2 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] & 0x3;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] += (ucValue & 0x1) << 2;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3] = (ucValue & 0xe) >> 1;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5] = (ucValue & 0x70) >> 4;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] & 0x6;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] += (ucValue & 0x80) >> 7;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_3 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] = pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] & 0x1;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] += (ucValue & 0x3) << 1;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7] = (ucValue & 0x1c) >> 2;
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] = (ucValue & 0xe0) >> 5;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_4 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[4] = (ucValue & 0x7);
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_1 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[0] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_2 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[1] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_3 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[2] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_4 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[3] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_5 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[4] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_6 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[5] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_7 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[6] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_8 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[7] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Secondary_9 == nDefine)
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[8] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_0_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_1_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_2_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_3_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_5_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_6_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_7_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cb_Primary_8_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_0_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_1_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1] = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_2_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_3_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_5_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_6_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_7_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7] = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_Chroma_Enhance_Adaptive_Chroma_Sharpness_Cr_Primary_8_Ver2 == nDefine) //new in 8503
				{
					pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] = ucValue;
					bstringmatch = TRUE;
				}

				//MISC Ext
				/*
				if (SVD_MISC_Ext_Pseudo_LB_Mode == nDefine)
				{
					pMiscControlExt->Pseudo_LB_Mode = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_MISC_Ext_Pseudo_LB_Sol == nDefine)
				{
					pMiscControlExt->Pseudo_LB_Sol = ucValue;
					bstringmatch = TRUE;
				}*/
				
				if (SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Range_DC == nDefine)
				{
					pMiscControlExt->b2D_Dot_Supress_Mode_Range_DC = ucValue;
					bstringmatch = TRUE;
				}

				if (SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Range_Sat == nDefine)
				{
					pMiscControlExt->b2D_Dot_Supress_Mode_Range_Sat = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Range_En == nDefine)
				{
					pMiscControlExt->b2D_Dot_Supress_Mode_Range_En = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_MISC_Ext_Pseudo_LB_2D_Dot_Supress_Mode_Mode == nDefine)
				{
					pMiscControlExt->b2D_Dot_Supress_Mode_Mode = ucValue;
					bstringmatch = TRUE;
				}

				//DeMesh
				if (g_nChipID >= CHIP_ID_8503)
				{
					if (SVD_DeMesh_Strength_Pre_Ver2 == nDefine)
					{
						pDeMesh->DeMesh_Strength_Pre = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_DeMesh_Strength_Pre_En_Ver2 == nDefine)
					{
						pDeMesh->DeMesh_Strength_Pre_En = ucValue;
						bstringmatch = TRUE;
					}
					
					if (SVD_DeMesh_Strength_Post_Ver2 == nDefine)
					{
						pDeMesh->DeMesh_Strength_Post = ucValue;
						bstringmatch = TRUE;
					}
					
					if (SVD_DeMesh_Strength_Post_En_Ver2 == nDefine)
					{
						pDeMesh->DeMesh_Strength_Post_En = ucValue;
						bstringmatch = TRUE;
					}

					if (g_nChipID >= CHIP_ID_8506)
					{
						if (SVD_DeMesh_Strength_Motion == nDefine)
						{
							pDeMesh->DeMesh_Strength_Motion = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_DeMesh_Strength_Flag_Mode == nDefine)
						{
							pDeMesh->DeMesh_Strength_Flag_Mode = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_DeMesh_Strength_Pipe_Delay == nDefine)
						{
							pDeMesh->DeMesh_Strength_Pipe_Delay = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_Th1 == nDefine)
						{
							pDeMesh->Comb_DeMesh_TH_1 = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_Th2 == nDefine)
						{
							pDeMesh->Comb_DeMesh_TH_2 = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Low_Sat_1D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Mid_Sat_1D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_High_Sat_1D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Low_Sat_2D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Mid_Sat_2D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_High_Sat_2D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Low_Sat_3D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Mid_Sat_3D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_High_Sat_3D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Low_Sat_Chroma_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Mid_Sat_Chroma_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_High_Sat_Chroma_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Low_Sat_Gain == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_Mid_Sat_Gain == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_HFY_High_Sat_Gain == nDefine)
						{
							pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Low_Sat_1D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Mid_Sat_1D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_High_Sat_1D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Low_Sat_2D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Mid_Sat_2D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_High_Sat_2D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Low_Sat_3D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Mid_Sat_3D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_High_Sat_3D_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Low_Sat_Chroma_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Mid_Sat_Chroma_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_High_Sat_Chroma_Th == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Low_Sat_Gain == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_Mid_Sat_Gain == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain = ucValue;
							bstringmatch = TRUE;
						}

						if (SVD_Comb_DeMesh_DC_High_Sat_Gain == nDefine)
						{
							pDeMesh->Comb_DeMesh_DC_High_Sat_Gain = ucValue;
							bstringmatch = TRUE;
						}
					}
					if (g_nChipID >= CHIP_ID_8503)
				      {
					    if (SVD_DeMesh_Strength_Pre_Color_Threshold == nDefine)
					    {
					        pDeMesh->DeMesh_Strength_Pre_Color_Threshold = ucValue;
					        bstringmatch = TRUE;
					    }

                                    if (SVD_DeMesh_Strength_Post_Color_Threshold == nDefine)
					    {
					        pDeMesh->DeMesh_Strength_Post_Color_Threshold = ucValue;
					        bstringmatch = TRUE;
					    }
                                }

				}
				else
				{
					if (SVD_DeMesh_Strength_Pre == nDefine)
					{
						pDeMesh->DeMesh_Strength_Pre = ucValue;
						bstringmatch = TRUE;
					}

					if (SVD_DeMesh_Strength_Pre_En == nDefine)
					{
						pDeMesh->DeMesh_Strength_Pre_En = ucValue;
						bstringmatch = TRUE;
					}
					
					if (SVD_DeMesh_Strength_Post == nDefine)
					{
						pDeMesh->DeMesh_Strength_Post = ucValue;
						bstringmatch = TRUE;
					}
					
					if (SVD_DeMesh_Strength_Post_En == nDefine)
					{
						pDeMesh->DeMesh_Strength_Post_En = ucValue;
						bstringmatch = TRUE;
					}
				}
				//SVD_SAD_WEIGHT_ENABLE
				if (SVD_SAD_WEIGHT_ENABLE == nDefine)
				{
					pSADWeight->bSADWeightEn = ucValue;
					bstringmatch = TRUE;
				}
				
				if (SVD_SAD_WEIGHT_VARIANCE_0 + (SADWeightIndex << 8) == nDefine)
				{
					SADWeightvalue[SADWeightIndex] = ucValue;
					SADWeightIndex++;
					if (SADWeightIndex == SAD_WEIGHT_VARIANCE_ITEM)
					{
						CheckSADWeightCase(nIndex, SADWeightvalue);
					}
					bstringmatch = TRUE;
				}
				
				// Entries already stored in m_svdScript by LoadDefFileOld, skip duplicate storage

			}
			else if (strstr(szStr, "DWORD") != 0)
			{
				if (strstr(szStr, "pq_av_n443")) nIndex = CVD2_AV_PQ_NTSC443;
				else if (strstr(szStr, "pq_av_ntscm")) nIndex = CVD2_AV_PQ_NTSCM;
				else if (strstr(szStr, "pq_av_pal60")) nIndex = CVD2_AV_PQ_PAL60;
				else if (strstr(szStr, "pq_av_palm")) nIndex = CVD2_AV_PQ_PALM;
				else if (strstr(szStr, "pq_av_paln")) nIndex = CVD2_AV_PQ_PALN;
				else if (strstr(szStr, "pq_av_pal")) nIndex = CVD2_AV_PQ_PALIBGDK;
				else if (strstr(szStr, "pq_av_secam")) nIndex = CVD2_AV_PQ_SECAM;
				else if (strstr(szStr, "pq_atv_ntscm")) nIndex = CVD2_TV_PQ_NTSCM;
				else if (strstr(szStr, "pq_atv_palm")) nIndex = CVD2_TV_PQ_PALM;
				else if (strstr(szStr, "pq_atv_paln")) nIndex = CVD2_TV_PQ_PALN;
				else if (strstr(szStr, "pq_atv_pal")) nIndex = CVD2_TV_PQ_PALIBGDK;
				else if (strstr(szStr, "pq_atv_secam")) nIndex = CVD2_TV_PQ_SECAM;

				ringIndex = 0;
				blackIndex = 0;
				whiteIndex = 0;
				SADWeightIndex = 0;
				pImageEnhance = &m_svdBase.timing[nIndex].imageEnhance;
				pMarginLinear = &m_svdBase.timing[nIndex].marginLinear;
				pFilterAdj = &m_svdBase.timing[nIndex].filterAdjust;
				pMiscCtrl = &m_svdBase.timing[nIndex].miscControl;
				pSECAMAdj = &m_svdBase.timing[nIndex].SECAMAdjust;
				pAdvAdj = &m_svdBase.timing[nIndex].advAdjust;
				pColorSharp = &m_svdBase.timing[nIndex].colorSharp;
				pLumaadjust = &m_svdBase.timing[nIndex].lumaadjust;
				pChromaEnhance = &m_svdBase.timing[nIndex].ChromaEnhance;
				pMiscControlExt = &m_svdBase.timing[nIndex].MiscControlExt;
				pDeMesh = &m_svdBase.timing[nIndex].DeMesh;
				pSADWeight = &m_svdBase.timing[nIndex].SADWeightPlan;
			}
		}
		fclose(fp);
		UpdateAllUI();
		return TRUE;
	}
	return FALSE;
}
void CVideoDecoderDlg::OnSaveDefFile() 
{
	CFileDialog dlg(FALSE,
		"bin",                          // 默??展名
		"PQ_Table",                     // 默?文件名
		OFN_OVERWRITEPROMPT,            // ?格
		"CVD2 PQ Table Files (*.bin)|*.bin|"
		"Header Files (*.h)|*.h|"       // 新增：支持 .h 文件
		"All Files (*.*)|*.*||",        // 注意末尾的???表示?束
		this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	CString strTempPath;
	DWORD dwLen = ::GetTempPath(0, NULL);
	::GetTempPath(dwLen, strTempPath.GetBuffer(dwLen));
	strTempPath.ReleaseBuffer();

	CString strTempFile;
	::GetTempFileName(strTempPath, _T("PQ"), 0, strTempFile.GetBuffer(MAX_PATH));
	strTempFile.ReleaseBuffer();

	
	if(dlg.DoModal() == IDOK)
	{
		CString t = dlg.GetPathName();
		if (t.Right(2).CompareNoCase(_T(".h")) == 0)
		{
			SaveDefFileOld(t);
			AfxMessageBox("Save OK!!", MB_ICONINFORMATION);
		}
		else {
			if (SaveDefFileOld(strTempFile)) {
				CString t = dlg.GetPathName();

				if (SaveDefFile(strTempFile, t))
					AfxMessageBox("Save OK!!", MB_ICONINFORMATION);
			}
		else
			AfxMessageBox("Save Fail!!", MB_ICONERROR);
	}


	}
}

void CVideoDecoderDlg::InvalidateOriginalData()
{
	// Mark the current timing's data as dirty — when saving, m_svdScript will be
	// rebuilt from current struct values, reflecting any UI modifications
	if (!m_bInitializingUI)
	{
		m_bSvdScriptDirty[m_nIDTiming] = TRUE;
	}
}

void CVideoDecoderDlg::OnLoadDefFile() 
{
	CFileDialog dlg(TRUE,
		"bin",                          // 默??展名
		"PQ_Table",                     // 默?文件名
		OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,            // ?格
		"CVD2 PQ Table Files (*.bin)|*.bin|"
		"Header Files (*.h)|*.h|"       // 新增：支持 .h 文件
		"All Files (*.*)|*.*||",        // 注意末尾的???表示?束
		this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{	CString t = dlg.GetPathName();
		if (t.Right(2).CompareNoCase(_T(".h")) == 0) {
			LoadDefFileOld(t);
			LoadDefFile_ext(t);
			// m_svdScript now contains all entries in original order for round-trip save
		}
		else {
			if (LoadDefFile(dlg.GetPathName()))
	{
				//LoadDefFileOld(dlg.GetPathName());
			AfxMessageBox("Load OK!!", MB_ICONINFORMATION);
			}

		else
			AfxMessageBox("Load Fail!!", MB_ICONERROR);
	}

	}
}

BYTE CVideoDecoderDlg::GetColorSys()
{
	BYTE colSys = COLOR_SYS_NONE;
	BYTE value1, value2;

	if (g_CFrmConnect->m_bTvConnect)
	{
		value1 = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_COLOR_SYS_ADDR1, 1, 4)>>1;
		value2 = g_CFrmConnect->ReadByteMaskByAddr(DEBUG_COLOR_SYS_ADDR2, 7, 7)>>7;

		if (value1 == 0 && value2 == 0)
			colSys = COLOR_SYS_NTSC;
		else if (value1 == 0 && value2 == 1)
			colSys = COLOR_SYS_NTSC443;
		else if (value1 == 9 && value2 == 0)
			colSys = COLOR_SYS_PAL;
		else if (value1 == 2 && value2 == 0)
			colSys = COLOR_SYS_PALM;
		else if (value1 == 0xb && value2 == 0)
			colSys = COLOR_SYS_PALN;
		else if (value1 == 1 && value2 == 0)
			colSys = COLOR_SYS_PAL60;
		else if (value1 == 0xc && value2 == 0)
			colSys = COLOR_SYS_SECAM;
	}

	return colSys;
}

void CVideoDecoderDlg::SetDebugMode(BYTE debugOpt)
{
	if (debugOpt < DEBUG_OPTION_NUM)
	{
		m_dlgSub5.UpdateValue(IDC_RADIO_DEBUG_FORMAL, debugOpt);
		UpdateAllUI();
	}
}

void CVideoDecoderDlg::CheckRingLinearCase(int timing, BYTE *pRingValue)
{
	IMAGE_ENHANCE *pImageEnhance = &m_svdBase.timing[timing].imageEnhance;
	int i;
	BYTE value[RING_LINEAR_CASE-1][RING_LINEAR_ITEM] =
		{{0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80},
		{0x80,0x7e,0x7c,0x7a,0x78,0x76,0x74,0x72,0x70,0x6e,0x6c,0x6a,0x68,0x66,0x64,0x62,0x60},
		{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},
		{0x80,0x7a,0x74,0x6e,0x68,0x62,0x5c,0x56,0x50,0x4a,0x44,0x3e,0x38,0x32,0x2c,0x26,0x20},
		{0x80,0x78,0x70,0x68,0x60,0x58,0x50,0x48,0x40,0x38,0x30,0x28,0x20,0x18,0x10,0x08,0x00}};

	pImageEnhance->ring_linear_case = 5;
	for (i=0; i<RING_LINEAR_CASE-1; i++)
	{
		if (memcmp(value[i], pRingValue, sizeof(BYTE)*RING_LINEAR_ITEM) == 0)
		{
			pImageEnhance->ring_linear_case = i;
			break;
		}
	}
	memcpy(pImageEnhance->ring_linear_value[pImageEnhance->ring_linear_case == 5 ? 1 : 0], pRingValue, sizeof(BYTE)*RING_LINEAR_ITEM);
}

void CVideoDecoderDlg::CheckMarginLinearCase(int timing, BYTE *pMarginBlack, BYTE *pMarginWhite)
{
	MARGIN_LINEAR *pMarginLinear = &m_svdBase.timing[timing].marginLinear;
	int i;
	BYTE value[MARGIN_LINEAR_CASE-1][MARGIN_LINEAR_ITEM] =
		{{0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80},
		{0x90,0x8e,0x8c,0x8a,0x88,0x86,0x84,0x82,0x80,0x7e,0x7c,0x7a,0x78,0x76,0x74,0x72,0x70},
		{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},
		{0xb0,0xaa,0xa4,0x9e,0x98,0x92,0x8c,0x86,0x80,0x7a,0x74,0x6e,0x68,0x62,0x5c,0x56,0x50},
		{0xc0,0xb8,0xb0,0xa8,0xa0,0x98,0x90,0x88,0x80,0x78,0x70,0x68,0x60,0x58,0x50,0x48,0x40}};

	pMarginLinear->black_edge_case = 5;
	for (i=0; i<MARGIN_LINEAR_CASE-1; i++)
	{
		if (memcmp(value[i], pMarginBlack, sizeof(BYTE)*MARGIN_LINEAR_ITEM) == 0)
		{
			pMarginLinear->black_edge_case = i;
			break;
		}
	}
	pMarginLinear->white_edge_case = 5;
	for (i=0; i<MARGIN_LINEAR_CASE-1; i++)
	{
		if (memcmp(value[i], pMarginWhite, sizeof(BYTE)*MARGIN_LINEAR_ITEM) == 0)
		{
			pMarginLinear->white_edge_case = i;
			break;
		}
	}
	
	memcpy(pMarginLinear->black_edge_value[pMarginLinear->black_edge_case == 5 ? 1 : 0], pMarginBlack, sizeof(BYTE)*MARGIN_LINEAR_ITEM);
	memcpy(pMarginLinear->white_edge_value[pMarginLinear->white_edge_case == 5 ? 1 : 0], pMarginWhite, sizeof(BYTE)*MARGIN_LINEAR_ITEM);
}

void CVideoDecoderDlg::CheckColorSharp(int timing)
{
	COLOR_SHARP *pColorSharp = &m_svdBase.timing[timing].colorSharp;
	BYTE value[5][2] = {{0,0},{1,0},{1,1},{1,2},{1,3}};
	int i;

	for(i=0; i<5; i++)
	{
		if (memcmp(value[i], pColorSharp->color_cb_third_value, sizeof(BYTE)*2) == 0)
		{
			pColorSharp->color_cb_third_option = i;
		}
		if (memcmp(value[i], pColorSharp->color_cr_third_value, sizeof(BYTE)*2) == 0)
		{
			pColorSharp->color_cr_third_option = i;
		}
	}
}

void CVideoDecoderDlg::CheckSADWeightCase(int timing, BYTE *pRingValue)
{
	SAD_WEIGHT_PLAN *pSADWeight = &m_svdBase.timing[timing].SADWeightPlan;
	int i;
	BYTE value[SAD_WEIGHT_VARIANCE_CASE-1][SAD_WEIGHT_VARIANCE_ITEM] =
		{{0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40},
		{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},
		{0x80,0x78,0x70,0x68,0x60,0x58,0x50,0x48,0x40,0x38,0x30,0x28,0x20,0x18,0x10,0x08,0x08},
		{0xc0,0xb0,0xa0,0x90,0x80,0x70,0x60,0x50,0x40,0x3a,0x35,0x2d,0x28,0x23,0x1e,0x19,0x14}};

	pSADWeight->bSADWeightPlanCase = 4;
	for (i=0; i<SAD_WEIGHT_VARIANCE_CASE-1; i++)
	{
		if (memcmp(value[i], pRingValue, sizeof(BYTE)*SAD_WEIGHT_VARIANCE_ITEM) == 0)
		{
			pSADWeight->bSADWeightPlanCase= i;
			break;
		}
	}
	memcpy(pSADWeight->bSADWeightValue[pSADWeight->bSADWeightPlanCase== 4 ? 1 : 0], pRingValue, sizeof(BYTE)*SAD_WEIGHT_VARIANCE_ITEM);
}


