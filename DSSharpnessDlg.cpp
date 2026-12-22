/*
*SPDX-FileContributor:  DSSharpness implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DSDirectDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "DSSharpnessDlg.h"
#include "SharpnessDlg.h"
#include "SLRSharpnessDlg.h"
#include "PeakingDlg.h"
#include "PreDCTI.h"
#include "PreDLTI.h"
#include "PostDCTI.h"
#include "PostDLTI.h"
#include "Post2DSharpness.h"
#include "PEAK_LTI.h"
#include "PEAK_LTI_CB.h"
#include "PEAK_LTI_CR.h"
#include "HSharpnessDlg.h"
#include "DPYTopSharpnessDlg.h"

CDSSharpnessDlg *g_pDSSharpness;
extern CSharpnessDlg *g_pSharpness;
extern CHSharpnessDlg *g_pHSharpness;
extern CSLRSharpnessDlg *g_pSLRSharpness;
extern CPeakingDlg *g_pPeaking;
extern CFrmConnect *g_CFrmConnect;
extern PREDCTI *gPreDCTI;
extern PREDLTI *gPreDLTI;
extern POSTDCTI *gPostDCTI;
extern POSTDLTI *gPostDLTI;
extern POST2DSHARPNESS *gPost2DSharp;
extern PEAK_LTI *gPeakLTI;
extern PEAK_LTI_CB *gPeakLTICb;
extern PEAK_LTI_CR *gPeakLTICr;
extern CDPYTopSharpnessDlg *gDpyTop;
static TCHAR st_szDirection[3][16] = {"All Angle", "H or V", "H/V"};
/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessDlg dialog


CDSSharpnessDlg::CDSSharpnessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDSSharpnessDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDSSharpnessDlg)
	m_nShowMode = DS_SHARP_SHOW_MODE_GAIN_CURVE;
	//}}AFX_DATA_INIT

	g_pDSSharpness = (CDSSharpnessDlg *)this;

	memset(&m_dptPosition, 0, sizeof(m_dptPosition));

	m_bSyncSel = TRUE;
	m_bMemc = FALSE;
	m_nTabItemNum = 3;
	m_nTabSel[TYPE_LUMA] = 1;
	m_nTabSel[TYPE_CHROMA] = 1;
	m_bCheckSrcMatch = FALSE;
	m_bSyncSlope = FALSE;

	m_bShowRef = TRUE;
	m_bShowPreview = FALSE;
	m_bShowPreviewExt = FALSE;
	m_bShowPreviewFree = FALSE;

	m_bMouseDown[TYPE_LUMA] = m_bMouseDown[TYPE_CHROMA] = m_bMouseDownDark = FALSE;
	m_bPositionLock[TYPE_LUMA] = m_bPositionLock[TYPE_CHROMA] = TRUE;
	m_bPositionShow[TYPE_LUMA] = m_bPositionShow[TYPE_CHROMA] = TRUE;
	m_bSync = FALSE;

	m_nPtSel = 0;
	m_nMaxRange = 1023;
	m_nModeSelect = SHARP_NORMAL;
	m_nResSel = SD_SEL;

	m_bShowDirectInfo = TRUE;
	m_bPreventDraw = TRUE;

	int i, j;

	m_dlgDSSharpSubItem[TYPE_LUMA].m_nType = TYPE_LUMA;
	m_dlgDSSharpSubItem[TYPE_CHROMA].m_nType = TYPE_CHROMA;

	for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
	{
		for (i=0; i<3; i++)
		{
			InitialSharpValue(i, j, TYPE_LUMA);
			InitialSharpValue(i, j, TYPE_CHROMA);
			InitialAngleValue(i, j);
			InitialRatioLumaValue(i, j);
		}
		InitialSharpDarkValue(j);
		InitialRatioChromaValue(j);
 	}
	

	EnableLimitByResolution(FALSE, FALSE);
	InitialMapSrcIndex(m_bySrcIndex);
	m_nDSSharpSrcSel = MAP_SRC_DTV_SD;
	m_nDSSharpSrcIdxSel = m_bySrcIndex[m_nDSSharpSrcSel];
}

CDSSharpnessDlg::~CDSSharpnessDlg()
{

}


void CDSSharpnessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDSSharpnessDlg)
	DDX_Control(pDX, IDC_STATIC_DO_ID_DARK, m_staticDoIDDark);
	DDX_Control(pDX, IDC_BTN_UNDO_DARK, m_btnUnDoDark);
	DDX_Control(pDX, IDC_BTN_REDO_DARK, m_btnReDoDark);
	DDX_Control(pDX, IDC_BTN_UNDO, m_btnUnDo);
	DDX_Control(pDX, IDC_BTN_REDO, m_btnReDo);
	DDX_Control(pDX, IDC_STATIC_DO_ID, m_staticDoID);
	DDX_Control(pDX, IDC_TAB_C, m_ctrlTabC);
	DDX_Control(pDX, IDC_TAB_L, m_ctrlTabL);
	DDX_Radio(pDX, IDC_RADIO_SHOW_GAIN_CURVE, m_nShowMode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDSSharpnessDlg, CDialog)
	//{{AFX_MSG_MAP(CDSSharpnessDlg)
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_L, OnSelchangeTabL)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_C, OnSelchangeTabC)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_SAVE, OnSave)
	ON_BN_CLICKED(IDC_BTN_LOAD, OnLoad)
	ON_BN_CLICKED(IDC_BTN_DIRECT_SEL, OnDirectSel)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_0_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_0_C, OnDeltaposSpinRatioChroma)
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET_GAIN, OnResetGain)
	ON_BN_CLICKED(IDC_BTN_RESET_RATIO, OnResetRatio)
	ON_BN_CLICKED(IDC_RADIO_SHOW_GAIN_CURVE, OnRadioShowMode)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_RESET_DARK, OnResetDark)
	ON_BN_CLICKED(IDC_BTN_REDO_DARK, OnRedoDark)
	ON_BN_CLICKED(IDC_BTN_UNDO_DARK, OnUndoDark)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_1_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_2_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_3_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_4_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_5_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_6_L, OnDeltaposSpinRatioLuma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_1_C, OnDeltaposSpinRatioChroma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_2_C, OnDeltaposSpinRatioChroma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_3_C, OnDeltaposSpinRatioChroma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_4_C, OnDeltaposSpinRatioChroma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_5_C, OnDeltaposSpinRatioChroma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RATIO_6_C, OnDeltaposSpinRatioChroma)
	ON_BN_CLICKED(IDC_RADIO_SHOW_DARK_MAP, OnRadioShowMode)
	ON_BN_CLICKED(IDC_BTN_DSSHARP_SET_INDEX, OnBtnDssharpSetIndex)
	ON_BN_CLICKED(IDC_BTN_DSSHARPNESS_ImportValue, OnBTNDSSHARPNESSImportValue)
	ON_BN_CLICKED(IDC_BTN_DSSHARPNESS_ExportValue, OnBTNDSSHARPNESSExportValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessDlg message handlers

BOOL CDSSharpnessDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_DSSHARP_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_DSSHARP_SRC_INDEX);
	int i;

	CDialog::OnInitDialog();

	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_0_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_1_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_2_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_3_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_4_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_5_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_6_L))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_0_C))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_1_C))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_2_C))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_3_C))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_4_C))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_5_C))->SetRange(0, 15);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RATIO_6_C))->SetRange(0, 15);

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nDSSharpSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_bySrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nDSSharpSrcSel);
	SetDlgItemInt(IDC_EDIT_DSSHARP_SRC_INDEX, m_bySrcIndex[m_nDSSharpSrcSel]);

	GetDlgItem(IDC_SHARPNESS_L)->GetWindowRect(&m_rect[TYPE_LUMA]);
	this->ScreenToClient(&m_rect[TYPE_LUMA]);
	GetDlgItem(IDC_SHARPNESS_C)->GetWindowRect(&m_rect[TYPE_CHROMA]);
	this->ScreenToClient(&m_rect[TYPE_CHROMA]);
	GetDlgItem(IDC_SHARPNESS_DARK)->GetWindowRect(&m_rectDark);
	this->ScreenToClient(&m_rectDark);
	
 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DPY_RANGE))->SetScrollRange(300, 1023, TRUE);
 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DPY_RANGE))->SetScrollPos(m_nMaxRange);
	SetDlgItemInt(IDC_EDIT_DPY_RANGE, m_nMaxRange);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC_SEL))->SetCheck(m_bSyncSel);
	((CButton*)GetDlgItem(IDC_CHECK_MEMC_DS))->SetCheck(m_bMemc);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);
	((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->SetCheck(m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][1].ucOSLimit[3]);

	CreatSharpTab();
	ChipSeperate();
	m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	m_dlgDSSharpDarkSubItem.UpdateUI();
	UpdateUI();

	SetShowMode();
	CalcDrawValueRange();
	
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_undoQueueDSSharp[i].InitialQueue(&m_dsshrpData[i]);
		m_undoQueueDSSharp[i].InitialUI(&m_btnUnDo, &m_btnReDo, &m_staticDoID);
		m_undoQueueDSSharpDark[i].InitialQueue(&m_dsshrpdkData[i]);
		m_undoQueueDSSharpDark[i].InitialUI(&m_btnUnDoDark, &m_btnReDoDark, &m_staticDoIDDark);
	}
	m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].RefreshUI();
	m_undoQueueDSSharpDark[m_nDSSharpSrcIdxSel].RefreshUI();
	//m_undoQueueDSSharpRatioChroma.InitialQueue(&m_ratioC);

	if(g_tooltype==TYPE_BASIC)
		HideChromaControl();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDSSharpnessDlg::HideChromaControl()
{
	GetDlgItem(IDC_SHARPNESS_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_TAB_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_0_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_1_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_2_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_3_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_4_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_5_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_RATIO_6_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_0_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_1_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_2_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_3_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_4_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_5_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_RATIO_6_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_0_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_1_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_2_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_3_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_4_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_5_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_SPIN_RATIO_6_C)->ShowWindow(SW_HIDE);
}

void CDSSharpnessDlg::InitialSharpDarkValue(int nSrc)
	{
		m_dsshrpdkData[nSrc].bEnable = FALSE;
		m_dsshrpdkData[nSrc].nTh[0] = 200;
		m_dsshrpdkData[nSrc].nTh[1] = 400;
		m_dsshrpdkData[nSrc].nTh[2] = 600;
		m_dsshrpdkData[nSrc].nTh[3] = 800;
		m_dsshrpdkData[nSrc].nFac[0] = 50;
		m_dsshrpdkData[nSrc].nFac[1] = 250;
		m_dsshrpdkData[nSrc].nFac[2] = 775;
		m_dsshrpdkData[nSrc].nFac[3] = 975;
		m_dsshrpdkData[nSrc].nSlope[0] = 4;
		m_dsshrpdkData[nSrc].nSlope[1] = 16;
		m_dsshrpdkData[nSrc].nSlope[2] = 42;
		m_dsshrpdkData[nSrc].nSlope[3] = 16;
		m_dsshrpdkData[nSrc].nSlope[4] = 4;

		memcpy(&m_dsshrpdkData_No_Memc, &m_dsshrpdkData, sizeof(DSSHRP_DARK_DATA[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_dsshrpdkData_Memc, &m_dsshrpdkData, sizeof(DSSHRP_DARK_DATA[MAP_SRCINDEX_MAX_NUM]));
}

void CDSSharpnessDlg::InitialSharpValue(int nStregth, int nSrc, int nType)
{
	if (nStregth == 0)
	{
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nTh0 = 40;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nTh1 = 600;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac0 = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac1 = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac2 = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nSlope0 = 47;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nSlope1 = 20;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nOSLimit = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nUSLimit = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[SD_SEL] = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[MD_SEL] = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[HD_SEL] = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[3] = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[SD_SEL] = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[MD_SEL] = 0;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[HD_SEL] = 0;
	}
	else if (nStregth == 1)
	{
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nTh0 = 40;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nTh1 = 600;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac0 = 24;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac1 = 48;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac2 = 36;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nSlope0 = 47;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nSlope1 = 20;
		if (nType == TYPE_LUMA)
		{
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nOSLimit = 64;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nUSLimit = 128;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[SD_SEL] = 64;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[MD_SEL] = 64;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[HD_SEL] = 64;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[3] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[SD_SEL] = 128;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[MD_SEL] = 128;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[HD_SEL] = 128;
		}
		else
		{
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nOSLimit = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nUSLimit = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[SD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[MD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[HD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[SD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[MD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[HD_SEL] = 0;
		}
	}
	else if (nStregth == 2)
	{
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nTh0 = 40;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nTh1 = 600;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac0 = 36;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac1 = 64;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nFac2 = 48;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nSlope0 = 47;
		m_dsshrpData[nSrc].dsshrp[nType][nStregth].nSlope1 = 20;
		if (nType == TYPE_LUMA)
		{
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nOSLimit = 96;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nUSLimit = 160;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[SD_SEL] = 96;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[MD_SEL] = 96;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[HD_SEL] = 96;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[3] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[SD_SEL] = 160;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[MD_SEL] = 160;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[HD_SEL] = 160;
		}
		else
		{
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nOSLimit = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].nUSLimit = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[SD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[MD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucOSLimit[HD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[SD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[MD_SEL] = 0;
			m_dsshrpData[nSrc].dsshrp[nType][nStregth].ucUSLimit[HD_SEL] = 0;
		}
	}
	memcpy(&m_dsshrpData_No_Memc, &m_dsshrpData, sizeof(DSSHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
	memcpy(&m_dsshrpData_Memc, &m_dsshrpData, sizeof(DSSHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
}

void CDSSharpnessDlg::RefreshRatioStaticText()
{
	SetDlgItemText(IDC_STATIC_RATIO_0_L, "90");
	SetDlgItemText(IDC_STATIC_RATIO_0_C, "90");
}

BOOL CDSSharpnessDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_DSSHARP_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_DSSHARP_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nDSSharpSrcIdxSel == nSel) break;
				m_nDSSharpSrcIdxSel = nSel;
				m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
				m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
				m_dlgDSSharpDarkSubItem.UpdateUI();
				UpdateUI();
				DrawCurveAll();
				DrawDarkCurve();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
				m_undoQueueDSSharp[nSel].RefreshUI();
				m_undoQueueDSSharpDark[nSel].RefreshUI();
			}
			else if (nCtrlID == IDC_COMBO_DSSHARP_SRC)
			{
				m_nDSSharpSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_DSSHARP_SRC_INDEX, m_bySrcIndex[m_nDSSharpSrcSel]);
			}
			break;
		case EN_CHANGE:
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SYNC)
			{
				m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck()?TRUE:FALSE;
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_CHECK_SYNC_SEL)
			{
				m_bSyncSel = ((CButton*)GetDlgItem(IDC_CHECK_SYNC_SEL))->GetCheck()?TRUE:FALSE;
			}
			else if (nCtrlID == IDC_CHECK_MEMC_DS)
			{
				bool bmemc = ((CButton*)GetDlgItem(IDC_CHECK_MEMC_DS))->GetCheck() ? TRUE : FALSE;
				if (bmemc != m_bMemc) {
					SetTableToMemc(m_bMemc);
					m_bMemc = bmemc;
					SetMemcToTable(bmemc);
					UpdateAllUI();
				}
			}
			else if (nCtrlID == IDC_RADIO_DS_SD_L)
			{
				m_nResSel = SD_SEL;
				m_dlgDSSharpSubItem[TYPE_LUMA].UpdateUI();
				m_dlgDSSharpSubItem[TYPE_CHROMA].UpdateUI();
				UpdateUI();
				DrawCurveAll();
			}
			else if (nCtrlID == IDC_RADIO_DS_MD_L)
			{
				m_nResSel = MD_SEL;
				m_dlgDSSharpSubItem[TYPE_LUMA].UpdateUI();
				m_dlgDSSharpSubItem[TYPE_CHROMA].UpdateUI();
				UpdateUI();
				DrawCurveAll();
			}
			else if (nCtrlID == IDC_RADIO_DS_HD_L)
			{
				m_nResSel = HD_SEL;
				m_dlgDSSharpSubItem[TYPE_LUMA].UpdateUI();
				m_dlgDSSharpSubItem[TYPE_CHROMA].UpdateUI();
				UpdateUI();
				DrawCurveAll();
			}
			else if (nCtrlID == IDC_CHECK_LIMIT_BY_RES)
			{
				EnableLimitByResolution(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_DSSHARP_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nDSSharpSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_DSSHARP_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
			break;
	}	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CDSSharpnessDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else	
	return CDialog::PreTranslateMessage(pMsg);
}

void CDSSharpnessDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	m_bPreventDraw = FALSE;
	DrawCurveAll();
	DrawDarkCurve();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CDSSharpnessDlg::ChipSeperate()
{
	int nCtrlID[] = {IDC_STATIC_RATIO_6_L, IDC_EDIT_RATIO_6_L, IDC_SPIN_RATIO_6_L, IDC_STATIC_RATIO_6_C, IDC_EDIT_RATIO_6_C, IDC_SPIN_RATIO_6_C};
	BOOL bEnable = (DS_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode);

	for (int i = 0; i < sizeof(nCtrlID)/sizeof(nCtrlID[0]); i++)
	{
		GetDlgItem(nCtrlID[i])->EnableWindow(bEnable);
		GetDlgItem(nCtrlID[i])->ShowWindow(bEnable?SW_SHOW:SW_HIDE);
	}

	RefreshRatioStaticText();
}

void CDSSharpnessDlg::EnableLimitByResolution(BOOL bEnable, BOOL bUpdateUI/*=TRUE*/)
{
	int i, j, k;
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		for (j=0; j<2; j++)
			for (k=0; k<3; k++)
				m_dsshrpData[i].dsshrp[j][k].ucOSLimit[3] = m_dsshrpData[i].dsshrp[j][k].ucUSLimit[3] = bEnable;

	if (bUpdateUI)
	{
		m_dlgDSSharpSubItem[TYPE_LUMA].UpdateUI();
		m_dlgDSSharpSubItem[TYPE_CHROMA].UpdateUI();
		UpdateUI();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	}
}

void CDSSharpnessDlg::UpdateUI()
{
	char szText[32] = "";

	((CButton*)GetDlgItem(IDC_RADIO_DS_SD_L))->SetCheck(m_nResSel==SD_SEL);
	((CButton*)GetDlgItem(IDC_RADIO_DS_MD_L))->SetCheck(m_nResSel==MD_SEL);
	((CButton*)GetDlgItem(IDC_RADIO_DS_HD_L))->SetCheck(m_nResSel==HD_SEL);

	((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->SetCheck(m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][1].ucOSLimit[3]);

	DS_RATIO* dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
	DS_RATIO* dsRatioC = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC;
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio0*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_0_L, szText);
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio1*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_1_L, szText);
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio2*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_2_L, szText);
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio3*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_3_L, szText);
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio4*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_4_L, szText);
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio5*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_5_L, szText);
	sprintf_s(szText, "%.3lf", dsRatioL->nRatio6*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_6_L, szText);

	sprintf_s(szText, "%.3lf", dsRatioC->nRatio0*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_0_C, szText);
	sprintf_s(szText, "%.3lf", dsRatioC->nRatio1*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_1_C, szText);
	sprintf_s(szText, "%.3lf", dsRatioC->nRatio2*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_2_C, szText);
	sprintf_s(szText, "%.3lf", dsRatioC->nRatio3*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_3_C, szText);
	sprintf_s(szText, "%.3lf", dsRatioC->nRatio4*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_4_C, szText);
	sprintf_s(szText, "%.3lf", dsRatioC->nRatio5*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_5_C, szText);
	sprintf_s(szText, "%.3lf", dsRatioC->nRatio6*0.125);
	SetDlgItemText(IDC_EDIT_RATIO_6_C, szText);
}

void CDSSharpnessDlg::InitialAngleValue(int nResolution, int nSrc)
{
	m_dsshrpData[nSrc].nDSDirectSel[nResolution] = ANGLE_TYPE_ALL;
	m_dsshrpData[nSrc].nDSHVDirectSel[nResolution] = ANGLE_SEL_H;
}

void CDSSharpnessDlg::CreatSharpTab()
{
	INT i;
	CRect rect;

	m_dlgDSSharpSubItem[TYPE_LUMA].Create(IDD_DIALOG_DS_SHARPNESS_ITEM, &m_ctrlTabL);
	m_dlgDSSharpSubItem[TYPE_CHROMA].Create(IDD_DIALOG_DS_SHARPNESS_ITEM, &m_ctrlTabC);

	m_dlgDSSharpDarkSubItem.Create(IDD_DIALOG_H_SHARPNESS_DARK_ITEM, this);

	for (i = 0; i < m_nTabItemNum; i++)
	{
		m_ctrlTabL.InsertItem(i, g_szStrengthPer[i]);
		m_ctrlTabC.InsertItem(i, g_szStrengthPer[i]);
	}

	GetDlgItem(IDC_TAB_L)->GetWindowRect(&rect);
	m_ctrlTabL.ScreenToClient(&rect);
	m_ctrlTabL.AdjustRect(FALSE, &rect);
	m_dlgDSSharpSubItem[TYPE_LUMA].MoveWindow(&rect, FALSE);

	GetDlgItem(IDC_TAB_C)->GetWindowRect(&rect);
	m_ctrlTabC.ScreenToClient(&rect);
	m_ctrlTabC.AdjustRect(FALSE, &rect);
	m_dlgDSSharpSubItem[TYPE_CHROMA].MoveWindow(&rect, FALSE);

	GetDlgItem(IDC_TAB_L)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabL.AdjustRect(FALSE, &rect);
	m_dlgDSSharpDarkSubItem.MoveWindow(&rect, FALSE);

	m_ctrlTabL.SetCurSel(m_nTabSel[TYPE_LUMA]);
	m_dlgDSSharpSubItem[TYPE_LUMA].EnableWindow(TRUE);
	m_dlgDSSharpSubItem[TYPE_LUMA].ShowWindow(SW_SHOW);
	m_ctrlTabC.SetCurSel(m_nTabSel[TYPE_CHROMA]);
	m_dlgDSSharpSubItem[TYPE_CHROMA].EnableWindow(TRUE);
	m_dlgDSSharpSubItem[TYPE_CHROMA].ShowWindow(SW_SHOW);
}

void CDSSharpnessDlg::SetShowMode()
{
	BOOL bShowGainCurve = (DS_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode);
	
	m_ctrlTabL.ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	m_ctrlTabC.ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_SHARPNESS_L)->ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_SHARPNESS_C)->ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	
	m_dlgDSSharpDarkSubItem.ShowWindow(bShowGainCurve?SW_HIDE:SW_SHOW);
	GetDlgItem(IDC_SHARPNESS_DARK)->ShowWindow(bShowGainCurve?SW_HIDE:SW_SHOW);

	int i;
	int nCtrlID[] = {
		IDC_CHECK_LIMIT_BY_RES,
		IDC_STATIC_RATIO_L, IDC_STATIC_RATIO_C, IDC_STATIC_RATIO_L_BY, IDC_RADIO_DS_SD_L, IDC_RADIO_DS_MD_L, IDC_RADIO_DS_HD_L,
		IDC_STATIC_RATIO_0_L, IDC_EDIT_RATIO_0_L, IDC_SPIN_RATIO_0_L, IDC_STATIC_RATIO_0_C, IDC_EDIT_RATIO_0_C, IDC_SPIN_RATIO_0_C,
		IDC_STATIC_RATIO_1_L, IDC_EDIT_RATIO_1_L, IDC_SPIN_RATIO_1_L, IDC_STATIC_RATIO_1_C, IDC_EDIT_RATIO_1_C, IDC_SPIN_RATIO_1_C,
		IDC_STATIC_RATIO_2_L, IDC_EDIT_RATIO_2_L, IDC_SPIN_RATIO_2_L, IDC_STATIC_RATIO_2_C, IDC_EDIT_RATIO_2_C, IDC_SPIN_RATIO_2_C,
		IDC_STATIC_RATIO_3_L, IDC_EDIT_RATIO_3_L, IDC_SPIN_RATIO_3_L, IDC_STATIC_RATIO_3_C, IDC_EDIT_RATIO_3_C, IDC_SPIN_RATIO_3_C,
		IDC_STATIC_RATIO_4_L, IDC_EDIT_RATIO_4_L, IDC_SPIN_RATIO_4_L, IDC_STATIC_RATIO_4_C, IDC_EDIT_RATIO_4_C, IDC_SPIN_RATIO_4_C,
		IDC_STATIC_RATIO_5_L, IDC_EDIT_RATIO_5_L, IDC_SPIN_RATIO_5_L, IDC_STATIC_RATIO_5_C, IDC_EDIT_RATIO_5_C, IDC_SPIN_RATIO_5_C,
		IDC_STATIC_RATIO_6_L, IDC_EDIT_RATIO_6_L, IDC_SPIN_RATIO_6_L, IDC_STATIC_RATIO_6_C, IDC_EDIT_RATIO_6_C, IDC_SPIN_RATIO_6_C,
		IDC_BTN_UNDO, IDC_BTN_REDO, IDC_STATIC_DO_ID
	};
	int nCtrlIDDark[] = { IDC_BTN_UNDO_DARK, IDC_BTN_REDO_DARK, IDC_STATIC_DO_ID_DARK };

	for (i = 0; i < sizeof(nCtrlID)/sizeof(int); i++)
	{
			//GetDlgItem(nCtrlID[i])->EnableWindow(bShowGainCurve);
			GetDlgItem(nCtrlID[i])->ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	}

	for (i = 0; i < sizeof(nCtrlIDDark)/sizeof(int); i++)
	{
		//GetDlgItem(nCtrlIDDark[i])->EnableWindow(!bShowGainCurve);
		GetDlgItem(nCtrlIDDark[i])->ShowWindow(!bShowGainCurve?SW_SHOW:SW_HIDE);
	}

	ChipSeperate();
}

void CDSSharpnessDlg::CalcDrawValueRange()
{
	int nMaxX = GetDlgItemInt(IDC_EDIT_DPY_RANGE);
	int nHeight = ROUND((double)160*m_rect[TYPE_LUMA].Height()/(m_rect[TYPE_LUMA].Height()-25));
	int nWidth = ROUND((double)nMaxX*m_rect[TYPE_LUMA].Width()/(m_rect[TYPE_LUMA].Width()-25));
	m_rectDrawValueRange.SetRect(nMaxX-nWidth, 160-nHeight, nMaxX, 160);
	
	nWidth = ROUND((double)1023*m_rectDark.Width()/(m_rectDark.Width()-25));
	nHeight = ROUND((double)nWidth*m_rectDark.Height()/m_rectDark.Width());
	int nVStart = nHeight*25/m_rectDark.Height();
	m_rectDrawValueRangeDark.SetRect(1023-nWidth, 0-nVStart, 1023, nHeight-nVStart);
}

void CDSSharpnessDlg::DrawBG(CMemDCEx &mdc)
{
	char szText[256];
	CRect rect = mdc.m_rect;
	CRect rectCenter, rectText;
	rectCenter.SetRect(rect.left+25, rect.top, rect.right, rect.bottom-25);
	
	mdc.DrawValueColorLine(0, 0, m_rectDrawValueRange.right, 0, PS_SOLID, 1, RGB(192,192,192));
	mdc.DrawValueColorLine(0, 0, 0, 160, PS_SOLID, 1, RGB(192,192,192));
	mdc.DrawValueColorLine(0, 32, m_rectDrawValueRange.right, 32, PS_DOT, 1, RGB(96,96,96));
	mdc.DrawValueColorLine(0, 64, m_rectDrawValueRange.right, 64, PS_DOT, 1, RGB(96,96,96));
	mdc.DrawValueColorLine(0, 127, m_rectDrawValueRange.right, 127, PS_DOT, 1, RGB(96,96,96));
	
	rectText.SetRect(rect.left, rect.bottom-35, rect.left+23, rect.bottom-15);
	mdc.DrawText("0",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)*128/160-10, rect.left+23, (rect.bottom-25)*128/160+10);
	mdc.DrawText("32",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)*96/160-10, rect.left+23, (rect.bottom-25)*96/160+10);
	mdc.DrawText("64",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)*33/160-10, rect.left+23, (rect.bottom-25)*33/160+10);
	mdc.DrawText("127",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	
	mdc.DrawText(" Gain",rect,DT_LEFT);
	mdc.DrawText("Edge",rect,DT_RIGHT | DT_BOTTOM | DT_SINGLELINE);
	
	// Draw Text
	std::string str = "";
	rectCenter.SetRect(rect.left+25, rect.top, rect.right, rect.bottom-25);
	rectText.SetRect(rect.left, (rect.bottom-25)+2, rect.right, rect.bottom);
	sprintf_s(szText, "%d", m_rectDrawValueRange.right);
	mdc.DrawColorText(szText,rectText,DT_RIGHT | DT_TOP | DT_SINGLELINE, GetSysColor(COLOR_ACTIVEBORDER));
	
	if (m_bShowRef)
	{
		sprintf_s(szText, "%s  0%%", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(255,0,255));
		str = str+"\n";
		sprintf_s(szText, "%s  50%%", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(0,255,255));
		str = str+"\n";
		sprintf_s(szText, "%s  100%%", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(255,255,0));
		str = str+"\n";
	}
	if (m_bShowPreview)
	{
		sprintf_s(szText, "%s  25%% (Preview)", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(255,0,0));
		str = str+"\n";
		sprintf_s(szText, "%s  75%% (Preview)", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(0,255,0));
		str = str+"\n";
	}
	if (m_bShowPreviewExt)
	{
		sprintf_s(szText, "%s  49%% (Preview)", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(128,0,0));
		str = str+"\n";
		sprintf_s(szText, "%s  99%% (Preview)", str.c_str());
		mdc.DrawColorText(szText,rectCenter,DT_LEFT,RGB(0,128,0));
		str = str+"\n";
	}
}

void CDSSharpnessDlg::DrawGainLine(CMemDCEx &mdc, DSSHARPPT *dsshrpPT, Graphics &graphics, Pen &pen)
{
	PointD1 ptPath;
	ptPath.SetSize(7);
	int nPos = 0;
	
	ptPath[nPos++] = mdc.ValueToGdiplusPoint(0, dsshrpPT->npt0.y);
	ptPath[nPos++] = mdc.ValueToGdiplusPoint(dsshrpPT->npt0.x, dsshrpPT->npt0.y);
	ptPath[nPos++] = mdc.ValueToGdiplusPoint(dsshrpPT->npt1.x, dsshrpPT->npt1.y);
	ptPath[nPos++] = mdc.ValueToGdiplusPoint(dsshrpPT->npt2.x, dsshrpPT->npt2.y);
	ptPath[nPos++] = mdc.ValueToGdiplusPoint(dsshrpPT->npt3.x, dsshrpPT->npt3.y);
	ptPath[nPos++] = mdc.ValueToGdiplusPoint(1023, dsshrpPT->npt3.y);
	
	GraphicsPath path;
	for (int j = 0; j < nPos-1; j++)	
	{	
		path.AddLine(ptPath[j], ptPath[j+1]);	
	}	
	graphics.DrawPath(&pen, &path);
}

void CDSSharpnessDlg::DrawCurveAll()
{
	if (m_bPreventDraw) return;
	DrawCurve(TYPE_LUMA);
	DrawCurve(TYPE_CHROMA);
}

void CDSSharpnessDlg::DrawCurve(int nType)
{
	if (m_nShowMode != DS_SHARP_SHOW_MODE_GAIN_CURVE) return;
	INT i;
	char szText[256];
	CString strText;
	CPoint pt;
	CRect rectCenter, rectText;
	CMemDCEx MemDC((TYPE_LUMA == nType)?GetDlgItem(IDC_SHARPNESS_L):GetDlgItem(IDC_SHARPNESS_C));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(m_rectDrawValueRange.left, m_rectDrawValueRange.top, m_rectDrawValueRange.right, m_rectDrawValueRange.bottom);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);
	graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);

	Color crDark[3] = {Color(255, 192, 0, 192), Color(255, 0, 192, 192), Color(255, 192, 192, 0)};
	Color cr[3] = {Color(255, 255, 0, 255), Color(255, 0, 255, 255), Color(255, 255, 255, 0)};
	Color crPreview[2] = {Color(255, 192, 0, 0), Color(255, 0, 192, 0)};
	Color crPreviewExt[2] = {Color(255, 128, 0, 0), Color(255, 0, 128, 0)};
	Color crPreviewFree = Color(255, 128, 128, 128);
	
	// Draw entire region
	DrawBG(MemDC);

	strText.Format("\n%s Sharpness Gain\n( %s - %s )", (TYPE_LUMA == nType)?"Luma":"Chroma", g_szMapSrcIdx[m_nDSSharpSrcIdxSel], g_szStrengthPer[m_nTabSel[TYPE_LUMA]]);
	MemDC.DrawColorText(strText,MemDC.m_rect,DT_CENTER, RGB(192, 192, 192));

	DSSHARPPT dsshrpPoint;
	DSSHARPPT *dsshrpPT = &dsshrpPoint;

	// Draw Reference
	if (m_bShowRef)
	for (i = 0; i < m_nTabItemNum; i++)
	{
		if (m_nTabSel[nType] == i) continue;
		Pen pen(crDark[i%3], 1);
		REAL dashvalue[] = { 8, 3 };
		pen.SetDashPattern(dashvalue, 2);
		CalcPoint(&m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][i], dsshrpPT);
		DrawGainLine(MemDC, dsshrpPT, graphics, pen);
	}

	// Draw 25%/75%
	DSSHARPPT dsshrpPreview;
	if (m_bShowPreview)
		for (i = 0; i < 2; i++)
		{
			Pen pen(crPreview[i], 1);
			pen.SetDashStyle(DashStyleDashDot);
			CalcPreview(&m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][i], &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][i+1], &dsshrpPreview, 25);
			DrawGainLine(MemDC, &dsshrpPreview, graphics, pen);
		}

	// Draw 49%/99%
	if (m_bShowPreviewExt)
		for (i = 0; i < 2; i++)	
		{
			Pen pen(crPreviewExt[i], 1);	
			pen.SetDashStyle(DashStyleDashDot);	
			CalcPreview(&m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][i], &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][i+1], &dsshrpPreview, 49);	
			DrawGainLine(MemDC, &dsshrpPreview, graphics, pen);
		}

	// Draw Curve
	dsshrpPT = &m_dlgDSSharpSubItem[nType].m_dsshrpPT;
	Pen pen(cr[m_nTabSel[nType]%3], 2);
	DrawGainLine(MemDC, dsshrpPT, graphics, pen);

	// Draw Sel point
	int nPtx[4] = {dsshrpPT->npt0.x, dsshrpPT->npt1.x, dsshrpPT->npt2.x, dsshrpPT->npt3.x};
	int nPty[4] = {dsshrpPT->npt0.y, dsshrpPT->npt1.y, dsshrpPT->npt2.y, dsshrpPT->npt3.y};
	char szPt[4][4] = {"P0", "P1", "P2", "P3"};
	int offset[4][5] = {{2, 0, 20, 20, DT_LEFT}, {-20, -20, -2, 0, DT_RIGHT}, {2, -20, 20, 0, DT_LEFT}, {-20, 0, -2, 20, DT_RIGHT}};
	for (i = 0; i <4; i++)
	{
		pt = MemDC.ValueToPoint(nPtx[i], nPty[i]);
		MemDC.EllipseEx(pt.x, pt.y, 1, RGB(255, 255, 255), RGB(255, 255, 255), 4);
		rectText.SetRect(pt.x+offset[i][0], pt.y+offset[i][1], pt.x+offset[i][2], pt.y+offset[i][3]);
		MemDC.DrawText(szPt[i],rectText,offset[i][4] | DT_VCENTER | DT_SINGLELINE);
	}

	// Draw Position Line
	if (m_bPositionShow[nType])
	{
		MemDC.DrawValueColorLine(ROUND(m_dptPosition[nType].x), 0, ROUND(m_dptPosition[nType].x), 160, PS_DOT, 1, RGB(255,128,0));
		pt = MemDC.ValueToPoint(ROUND(m_dptPosition[nType].x), 0);
		rectText.SetRect(pt.x-10, pt.y+2, pt.x+10, pt.y+30);
		sprintf_s(szText, "%d", ROUND(m_dptPosition[nType].x));
		MemDC.DrawColorText(szText,rectText,DT_CENTER | DT_SINGLELINE, RGB(255,128,0));
	}

	// DrawDirectInfo
	if (m_bShowDirectInfo && TYPE_LUMA == nType)
	{
		//string strDirInfo;
		CRect rectHead, rectValue;
		rectHead.SetRect(MemDC.m_rect.left, MemDC.m_rect.top, MemDC.m_rect.right-50, MemDC.m_rect.bottom);
		rectValue.SetRect(MemDC.m_rect.right-50, MemDC.m_rect.top, MemDC.m_rect.right, MemDC.m_rect.bottom);
		
		MemDC.SetTextColor(RGB(192,192,192));
		sprintf_s(szText, "%s480i/p : \n%s720p : \n%s1080i/p : ", 
			(m_nResSel==0)?"*":"", (m_nResSel==1)?"*":"", (m_nResSel==2)?"*":"");
		MemDC.DrawText(szText,rectHead,DT_RIGHT);
		sprintf_s(szText, "%s\n%s\n%s", 
			(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[SD_SEL]==1)?(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[SD_SEL]?"H":"V"):st_szDirection[m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[SD_SEL]], 
			(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[MD_SEL]==1)?(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[MD_SEL]?"H":"V"):st_szDirection[m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[MD_SEL]], 
			(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[HD_SEL]==1)?(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[HD_SEL]?"H":"V"):st_szDirection[m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[HD_SEL]]);
		MemDC.DrawText(szText,rectValue,DT_LEFT);
	}

	// Draw Tip
	if (m_bMouseDown[nType])
	{
		pt = MemDC.ValueToPoint(nPtx[m_nPtSel], nPty[m_nPtSel]);
		pt.Offset(-35, -40);
		if (pt.x < 0) pt.x = 0; 
		else if (pt.x+70 > MemDC.m_rect.right) pt.x = MemDC.m_rect.right-70;
		CMemDCEx magMemDC((TYPE_LUMA == nType)?GetDlgItem(IDC_SHARPNESS_L):GetDlgItem(IDC_SHARPNESS_C), CONST_COLOR_W, CRect(pt, CSize(70, 20)));
		magMemDC.SetAutoBltBack(FALSE);
		magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		sprintf_s(szText, _T("%s(%d, %d)"), szPt[m_nPtSel], nPtx[m_nPtSel], nPty[m_nPtSel]);
		magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE, 0);
		BLENDFUNCTION blend;
		blend.BlendOp=AC_SRC_OVER;
		blend.BlendFlags=0;
		blend.SourceConstantAlpha=200;
		blend.AlphaFormat=0;
		
		AlphaBlend(MemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),
			magMemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),blend);
	}
}

void CDSSharpnessDlg::DrawBGDrak(CMemDCEx &mdc, DSSHARPDKBASE *dsshrpdkBase)
{
	int i;
	char szText[256];
	CRect rect = mdc.m_rect;
	CRect rectText;
	CPoint pt;
	int x[4] = {200, 400, 600, 800};
	int y[4] = {50, 250, 775, 975};
	
	memcpy(x, dsshrpdkBase->nTh, sizeof(x));
	memcpy(y, dsshrpdkBase->nFac, sizeof(y));
	
	mdc.DrawValueColorLine(0, 0, 1023, 0, PS_SOLID, 1, RGB(192,192,192));
	mdc.DrawValueColorLine(0, 0, 0, 1023, PS_SOLID, 1, RGB(192,192,192));
	pt = mdc->ValueToPoint(0, 0);
	rectText.SetRect(pt.x-30, pt.y+2, pt.x-2, pt.y+20);
	mdc.DrawText("0",rectText,DT_RIGHT);
	pt = mdc->ValueToPoint(0, 1023);
	rectText.SetRect(pt.x-30, pt.y-10, pt.x-2, pt.y+10);
	mdc.DrawText("1023",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	pt = mdc->ValueToPoint(1023, 0);
	rectText.SetRect(pt.x-30, pt.y+2, pt.x, pt.y+20);
	mdc.DrawText("1023",rectText,DT_RIGHT);
	
	
	for (i = 0; i < 4; i++)
	{
		mdc.DrawValueColorLine(0, y[i], 1023, y[i], PS_DOT, 1, RGB(96,96,96));
		mdc.DrawValueColorLine(x[i], 1023, x[i], 0, PS_DOT, 1, RGB(96,96,96));
		
		pt = mdc->ValueToPoint(0, y[i]);
		rectText.SetRect(pt.x-30, pt.y-10, pt.x-2, pt.y+10);
		mdc.DrawText(_itoa(y[i], szText, 10),rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
		pt = mdc->ValueToPoint(x[i], 0);
		rectText.SetRect(pt.x-20, pt.y+2, pt.x+20, pt.y+20);
		mdc.DrawText(_itoa(x[i], szText, 10),rectText, DT_CENTER);
	}
	
	mdc.DrawValueColorLine(0, 1023, 1023, 1023, PS_SOLID, 1, RGB(192,192,192));
	
	mdc.DrawText(" Y_out",rect,DT_LEFT);
	mdc.DrawText("Y_in",rect,DT_RIGHT | DT_BOTTOM | DT_SINGLELINE);
}

void CDSSharpnessDlg::DrawDarkCurve()
{
	if (m_bPreventDraw) return;
	int i;
	CString strText;
	CPoint pt;
	CRect rectCenter, rectText;
	CMemDCEx MemDC(GetDlgItem(IDC_SHARPNESS_DARK));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(m_rectDrawValueRangeDark.left, m_rectDrawValueRangeDark.top, m_rectDrawValueRangeDark.right, m_rectDrawValueRangeDark.bottom);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	DSSHARPDKBASE *hshrpdkBase = &m_dsshrpdkData[m_nDSSharpSrcIdxSel];
	
	DrawBGDrak(MemDC, hshrpdkBase);
	
	int x[6] = {0, 200, 400, 600, 800, 1023};
	int y[6] = {0, 50, 250, 775, 975, 1023};
	memcpy(&x[1], hshrpdkBase->nTh, sizeof(int)*4);
	memcpy(&y[1], hshrpdkBase->nFac, sizeof(int)*4);
	
	for (i = 0; i < 5; i++)
	{
		MemDC.DrawValueColorLine(x[i], y[i], x[i+1], (x[i+1]-x[i])*hshrpdkBase->nSlope[i]/16+y[i], PS_SOLID, 2, CONST_COLOR_C);
		if (i) MemDC.EllipseValueEx(x[i], y[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
	}
}
void CDSSharpnessDlg::SetValue()
{
	DSSHARPBASE *dsshrpBase;
	//Ratio
	memcpy(&m_dsshrpSingleData.chromaRatio,&m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC,sizeof(DS_RATIO));
	//luma
	dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
	DS_RATIO* dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
	m_dsshrpSingleData.lumaParam.nRatio0 = dsRatioL->nRatio0;
	m_dsshrpSingleData.lumaParam.nRatio1 = dsRatioL->nRatio1;
	m_dsshrpSingleData.lumaParam.nRatio2 = dsRatioL->nRatio2;
	m_dsshrpSingleData.lumaParam.nRatio3 = dsRatioL->nRatio3;
	m_dsshrpSingleData.lumaParam.nRatio4 = dsRatioL->nRatio4;
	m_dsshrpSingleData.lumaParam.nRatio5 = dsRatioL->nRatio5;
	m_dsshrpSingleData.lumaParam.nRatio6 = dsRatioL->nRatio6;
	m_dsshrpSingleData.lumaParam.nFac0 = dsshrpBase->nFac0;
	m_dsshrpSingleData.lumaParam.nFac1 = dsshrpBase->nFac1;
	m_dsshrpSingleData.lumaParam.nFac2 = dsshrpBase->nFac2;
	m_dsshrpSingleData.lumaParam.nTh0 = dsshrpBase->nTh0;
	m_dsshrpSingleData.lumaParam.nTh1 = dsshrpBase->nTh1;
	m_dsshrpSingleData.lumaParam.nSlope0 = dsshrpBase->nSlope0;
	m_dsshrpSingleData.lumaParam.nSlope1 = dsshrpBase->nSlope1;

	if (dsshrpBase->ucUSLimit[3])
	{
		m_dsshrpSingleData.lumaParam.nOversht = dsshrpBase->ucOSLimit[m_nResSel];
		m_dsshrpSingleData.lumaParam.nUnderSht = dsshrpBase->ucUSLimit[m_nResSel];
	}
	else
	{
		m_dsshrpSingleData.lumaParam.nOversht = dsshrpBase->nOSLimit;
		m_dsshrpSingleData.lumaParam.nUnderSht = dsshrpBase->nUSLimit;
	}

	//Chorma
	dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
	m_dsshrpSingleData.chromaParam.nFac0 = dsshrpBase->nFac0;
	m_dsshrpSingleData.chromaParam.nFac1 = dsshrpBase->nFac1;
	m_dsshrpSingleData.chromaParam.nFac2 = dsshrpBase->nFac2;
	m_dsshrpSingleData.chromaParam.nTh0 = dsshrpBase->nTh0;
	m_dsshrpSingleData.chromaParam.nTh1 = dsshrpBase->nTh1;
	m_dsshrpSingleData.chromaParam.nSlope0 = dsshrpBase->nSlope0;
	m_dsshrpSingleData.chromaParam.nSlope1 = dsshrpBase->nSlope1;
	if (dsshrpBase->ucUSLimit[3])
	{
		m_dsshrpSingleData.chromaParam.nOversht = dsshrpBase->ucOSLimit[m_nResSel];
		m_dsshrpSingleData.chromaParam.nUnderSht = dsshrpBase->ucUSLimit[m_nResSel];
	}
	else
	{
		m_dsshrpSingleData.chromaParam.nOversht = dsshrpBase->nOSLimit;
		m_dsshrpSingleData.chromaParam.nUnderSht = dsshrpBase->nUSLimit;
	}


	//Res Param
	m_dsshrpSingleData.resParam.disableFuncEn = m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[m_nResSel];
	m_dsshrpSingleData.resParam.disableAngleSel = m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[m_nResSel];
	//Dark
	memcpy(&(m_dsshrpSingleData.darkParam),&m_dsshrpdkData[m_nDSSharpSrcIdxSel],sizeof(DSSHRP_DARK_DATA));
	int memc = m_bMemc ? 1 : 0;
	BOOL bRetMemc = g_CFrmConnect->WriteTuningModule(E_DPY_SHARPNESS_MEMC, BSL_CMD_WRITE_TUNING_MODULE, &memc, sizeof(memc));
	if (!bRetMemc)
	{
		AfxMessageBox("Write DSSharpness MEMC Failed!");
		return;
	}
	BOOL bRet = g_CFrmConnect->WriteTuningModule(E_DSSharpness,BSL_CMD_WRITE_TUNING_MODULE, &m_dsshrpSingleData, sizeof(m_dsshrpSingleData));
	if (!bRet)
	{
		AfxMessageBox("Write DSSharpness parameter Failed!");
	}
	else 
	{
		//DrawCurveAll();
		AfxMessageBox("Write DSSharpness parameter Successed!");
	}

}
/*
void CDSSharpnessDlg::SetValue()
{
	// Write Direction Selection
	g_CFrmConnect->WriteRegByAddr(0x5810d2fe, (g_CFrmConnect->ReadRegByAddr(0x5810d2fe)&0xff000000)+(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[m_nResSel]?0x10000:0)+(m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[m_nResSel]<<8)+m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[m_nResSel]);

	DSSHARPBASE *dsshrpBase;
	UINT nOverShoot = 0;

	// Write H Luma
	dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
	DS_RATIO* dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
	g_CFrmConnect->WriteRegByAddr(0x5810d310, (g_CFrmConnect->ReadRegByAddr(0x5810d310)&0xff000000)+((dsshrpBase->nFac2&0x7f)<<16)+((dsshrpBase->nFac1&0x7f)<<8)+((dsshrpBase->nFac0)&0x7f));
	g_CFrmConnect->WriteRegByAddr(0x5810d320, ((dsshrpBase->nTh0)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810d324, ((dsshrpBase->nTh1)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810d328, ((dsshrpBase->nSlope0)&0x1fff));
	g_CFrmConnect->WriteRegByAddr(0x5810d32c, ((dsshrpBase->nSlope1)&0x1fff));

	g_CFrmConnect->WriteRegByAddr(0x5810d314, ((dsRatioL->nRatio2&0xf)<<24)+((dsRatioL->nRatio1&0xf)<<16)+((dsRatioL->nRatio0&0x7f)<<8)+((dsRatioL->nRatio6)&0x7f));
	g_CFrmConnect->WriteRegByAddr(0x5810d318, (g_CFrmConnect->ReadRegByAddr(0x5810d318)&0xff000000)+((dsRatioL->nRatio5&0xf)<<16)+((dsRatioL->nRatio4&0xf)<<8)+(dsRatioL->nRatio3&0xf));

	if (dsshrpBase->ucUSLimit[3])
		nOverShoot = (dsshrpBase->ucUSLimit[m_nResSel]<<16) + dsshrpBase->ucOSLimit[m_nResSel];
	else
		nOverShoot = ((dsshrpBase->nUSLimit&0xff)<<16) + (dsshrpBase->nOSLimit&0xff);

	// Write H Chroma
	dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
	g_CFrmConnect->WriteRegByAddr(0x5810d410, (g_CFrmConnect->ReadRegByAddr(0x5810d410)&0xff000000)+((dsshrpBase->nFac2&0x7f)<<16)+((dsshrpBase->nFac1&0x7f)<<8)+((dsshrpBase->nFac0)&0x7f));
	g_CFrmConnect->WriteRegByAddr(0x5810d420, ((dsshrpBase->nTh0)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810d424, ((dsshrpBase->nTh1)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810d428, ((dsshrpBase->nSlope0)&0x1fff));
	g_CFrmConnect->WriteRegByAddr(0x5810d42c, ((dsshrpBase->nSlope1)&0x1fff));

	g_CFrmConnect->WriteRegByAddr(0x5810d414, ((m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio2&0xf)<<24)+((m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio1&0xf)<<16)+((m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio0&0xf)<<8)+((m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio6)&0xf));
	g_CFrmConnect->WriteRegByAddr(0x5810d418, (g_CFrmConnect->ReadRegByAddr(0x5810d418)&0xff000000)+((m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio5&0xf)<<16)+((m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio4&0xf)<<8)+(m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio3&0xf));

	if (dsshrpBase->ucUSLimit[3])
		nOverShoot = nOverShoot+(dsshrpBase->ucUSLimit[m_nResSel]<<24)+(dsshrpBase->ucOSLimit[m_nResSel]<<8);
	else
		nOverShoot = nOverShoot+((dsshrpBase->nUSLimit&0xff)<<24)+((dsshrpBase->nOSLimit&0xff)<<8);
	// Write OverShoot/UnderShoot
	g_CFrmConnect->WriteRegByAddr(0x5810d304, nOverShoot);

	DrawCurveAll();

	DSSHARPDKBASE *dsshrpdkBase;
	dsshrpdkBase = &m_dsshrpdkData[m_nDSSharpSrcIdxSel];

	g_CFrmConnect->WriteByteByAddr(reg_slr_ds_dark_sharp_en, dsshrpdkBase->bEnable);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_th0, dsshrpdkBase->nTh[0]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_th1, dsshrpdkBase->nTh[1]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_th2, dsshrpdkBase->nTh[2]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_th3, dsshrpdkBase->nTh[3]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_fac0, dsshrpdkBase->nFac[0]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_fac1, dsshrpdkBase->nFac[1]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_fac2, dsshrpdkBase->nFac[2]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_fac3, dsshrpdkBase->nFac[3]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_slope0, dsshrpdkBase->nSlope[0]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_slope1, dsshrpdkBase->nSlope[1]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_slope2, dsshrpdkBase->nSlope[2]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_slope3, dsshrpdkBase->nSlope[3]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_ds_dark_sharp_slope4, dsshrpdkBase->nSlope[4]);
}
*/
void CDSSharpnessDlg::GetValue()
{
	UINT nWidthSRC = 0, nHeightSRC = 0;
	BOOL bInterlace= (g_CFrmConnect->ReadRegByAddr(reg_vdi_6000) & 0x8)?TRUE:FALSE;
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}
	nHeightSRC *= (bInterlace+1);

	if (nHeightSRC > 900)
		m_nResSel = HD_SEL;
	else if (nHeightSRC < 648)
		m_nResSel = SD_SEL;
	else
		m_nResSel = MD_SEL;
	int memc = m_bMemc ? 1 : 0;
	BOOL bRetMemc = g_CFrmConnect->WriteTuningModule(E_DPY_SHARPNESS_MEMC, BSL_CMD_WRITE_TUNING_MODULE, &memc, sizeof(memc));
	if (!bRetMemc)
	{
		AfxMessageBox("Write DSSharpness MEMC Failed!");
		return;
	}
	INT nRet = g_CFrmConnect->ReadTuningModule(E_DSSharpness, BSL_CMD_READ_TUNING_MODULE, &m_dsshrpSingleData, sizeof(m_dsshrpSingleData));
	if (nRet != sizeof(m_dsshrpSingleData))
	{
		CString msg;
		msg.Format("Read DSSharpness parameter Failed! nRet=%d size=%d", nRet, (int)sizeof(m_dsshrpSingleData));
		AfxMessageBox(msg);
	}
	else
	{
		DSSHARPBASE *dsshrpBase;
		//Ration
		memcpy(&m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC,&m_dsshrpSingleData.chromaRatio,sizeof(DS_RATIO));
		//luma
		dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
		DS_RATIO* dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
		dsRatioL->nRatio0 = m_dsshrpSingleData.lumaParam.nRatio0;
		dsRatioL->nRatio1 = m_dsshrpSingleData.lumaParam.nRatio1;
		dsRatioL->nRatio2 = m_dsshrpSingleData.lumaParam.nRatio2;
		dsRatioL->nRatio3 = m_dsshrpSingleData.lumaParam.nRatio3;
		dsRatioL->nRatio4 = m_dsshrpSingleData.lumaParam.nRatio4;
		dsRatioL->nRatio5 = m_dsshrpSingleData.lumaParam.nRatio5;
		dsRatioL->nRatio6 = m_dsshrpSingleData.lumaParam.nRatio6;
		dsshrpBase->nFac0 = m_dsshrpSingleData.lumaParam.nFac0;
		dsshrpBase->nFac1 = m_dsshrpSingleData.lumaParam.nFac1;
		dsshrpBase->nFac2 = m_dsshrpSingleData.lumaParam.nFac2;
		dsshrpBase->nTh0 = m_dsshrpSingleData.lumaParam.nTh0;
		dsshrpBase->nTh1 = m_dsshrpSingleData.lumaParam.nTh1;
		dsshrpBase->nSlope0 = m_dsshrpSingleData.lumaParam.nSlope0;
		dsshrpBase->nSlope1 = m_dsshrpSingleData.lumaParam.nSlope1;
		if (dsshrpBase->ucUSLimit[3])
		{
			dsshrpBase->ucOSLimit[m_nResSel] = m_dsshrpSingleData.lumaParam.nOversht;
			dsshrpBase->ucUSLimit[m_nResSel] = m_dsshrpSingleData.lumaParam.nUnderSht;
		}
		else
		{
			dsshrpBase->nOSLimit = m_dsshrpSingleData.lumaParam.nOversht;
			dsshrpBase->nUSLimit = m_dsshrpSingleData.lumaParam.nUnderSht;
		}
		//Chorma
		dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
		dsshrpBase->nFac0 = m_dsshrpSingleData.chromaParam.nFac0;
		dsshrpBase->nFac1 = m_dsshrpSingleData.chromaParam.nFac1;
		dsshrpBase->nFac2 = m_dsshrpSingleData.chromaParam.nFac2;
		dsshrpBase->nTh0 = m_dsshrpSingleData.chromaParam.nTh0;
		dsshrpBase->nTh1 = m_dsshrpSingleData.chromaParam.nTh1;
		dsshrpBase->nSlope0 = m_dsshrpSingleData.chromaParam.nSlope0;
		dsshrpBase->nSlope1 = m_dsshrpSingleData.chromaParam.nSlope1;
		if (dsshrpBase->ucUSLimit[3])
		{
			dsshrpBase->ucOSLimit[m_nResSel] = m_dsshrpSingleData.chromaParam.nOversht;
			dsshrpBase->ucUSLimit[m_nResSel] = m_dsshrpSingleData.chromaParam.nUnderSht;
		}
		else
		{
			dsshrpBase->nOSLimit = m_dsshrpSingleData.chromaParam.nOversht;
			dsshrpBase->nUSLimit = m_dsshrpSingleData.chromaParam.nUnderSht;
		}
		//Res Param
		m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[m_nResSel] = m_dsshrpSingleData.resParam.disableFuncEn;
		m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[m_nResSel] = m_dsshrpSingleData.resParam.disableAngleSel;
		//Dark
		memcpy(&m_dsshrpdkData[m_nDSSharpSrcIdxSel],&m_dsshrpSingleData.darkParam,sizeof(DSSHRP_DARK_DATA));
		AfxMessageBox("Read DSSharpness parameter SSuccessed!");
	}

}
/*
void CDSSharpnessDlg::GetValue()
{
	UINT nWidthSRC = 0, nHeightSRC = 0;
	BOOL bInterlace= (g_CFrmConnect->ReadRegByAddr(reg_vdi_6000) & 0x8)?TRUE:FALSE;
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}
	nHeightSRC *= (bInterlace+1);

	if (nHeightSRC > 900)
		m_nResSel = HD_SEL;
	else if (nHeightSRC < 648)
		m_nResSel = SD_SEL;
	else
		m_nResSel = MD_SEL;

	UINT nValue = g_CFrmConnect->ReadRegByAddr(0x5810d2fe); 
	m_dsshrpData[m_nDSSharpSrcIdxSel].nDSDirectSel[m_nResSel] = (nValue>>8)&0xf;
	m_dsshrpData[m_nDSSharpSrcIdxSel].nDSHVDirectSel[m_nResSel] = nValue&0xf;

	DSSHARPBASE *dsshrpBase;
	unsigned long ulTemp;

	// Luma
	dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
	DS_RATIO* dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d310);
	dsshrpBase->nFac0 = ulTemp&0x7f;
	dsshrpBase->nFac1 = (ulTemp>>8)&0x7f;
	dsshrpBase->nFac2 = (ulTemp>>16)&0x7f;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d320);
	dsshrpBase->nTh0 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d324);
	dsshrpBase->nTh1 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d328);
	dsshrpBase->nSlope0 = ulTemp&0x1fff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d32c);
	dsshrpBase->nSlope1 = ulTemp&0x1fff;

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d314);
	dsRatioL->nRatio6 = ulTemp&0xf;
	dsRatioL->nRatio0 = (ulTemp>>8)&0xf;
	dsRatioL->nRatio1 = (ulTemp>>16)&0xf;
	dsRatioL->nRatio2 = (ulTemp>>24)&0xf;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d318);
	dsRatioL->nRatio3 = ulTemp&0xf;
	dsRatioL->nRatio4 = (ulTemp>>8)&0xf;
	dsRatioL->nRatio5 = (ulTemp>>16)&0xf;


	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d304);
	if (dsshrpBase->ucOSLimit[3])
	{
		dsshrpBase->ucOSLimit[m_nResSel] = ulTemp&0xff;
		dsshrpBase->ucUSLimit[m_nResSel] = (ulTemp>>16)&0xff;
	}
	else
	{
		dsshrpBase->nOSLimit = ulTemp&0xff;
		dsshrpBase->nUSLimit = (ulTemp>>16)&0xff;
	}

	// Chroma H
	dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d410);
	dsshrpBase->nFac0 = ulTemp&0x7f;
	dsshrpBase->nFac1 = (ulTemp>>8)&0x7f;
	dsshrpBase->nFac2 = (ulTemp>>16)&0x7f;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d420);
	dsshrpBase->nTh0 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d424);
	dsshrpBase->nTh1 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d428);
	dsshrpBase->nSlope0 = ulTemp&0x1fff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d42c);
	dsshrpBase->nSlope1 = ulTemp&0x1fff;

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d414);
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio6 = ulTemp&0xf;
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio0 = (ulTemp>>8)&0xf;
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio1 = (ulTemp>>16)&0xf;
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio2 = (ulTemp>>24)&0xf;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d418);
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio3 = ulTemp&0xf;
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio4 = (ulTemp>>8)&0xf;
	m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC.nRatio5 = (ulTemp>>16)&0xf;

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810d304);
	if (dsshrpBase->ucOSLimit[3])
	{
		dsshrpBase->ucOSLimit[m_nResSel] = (ulTemp>>8)&0xff;
		dsshrpBase->ucUSLimit[m_nResSel] = (ulTemp>>24)&0xff;
	}
	else
	{
		dsshrpBase->nOSLimit = (ulTemp>>8)&0xff;
		dsshrpBase->nUSLimit = (ulTemp>>24)&0xff;
	}

	DSSHARPDKBASE *dsshrpdkBase;
	dsshrpdkBase = &m_dsshrpdkData[m_nDSSharpSrcIdxSel];

	dsshrpdkBase->bEnable = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_en)&0x1;
	dsshrpdkBase->nTh[0] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_th0)&0x3ff;
	dsshrpdkBase->nTh[1] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_th1)&0x3ff;
	dsshrpdkBase->nTh[2] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_th2)&0x3ff;
	dsshrpdkBase->nTh[3] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_th3)&0x3ff;
	dsshrpdkBase->nFac[0] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_fac0)&0x3ff;
	dsshrpdkBase->nFac[1] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_fac1)&0x3ff;
	dsshrpdkBase->nFac[2] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_fac2)&0x3ff;
	dsshrpdkBase->nFac[3] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_fac3)&0x3ff;
	dsshrpdkBase->nSlope[0] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_slope0)&0xff;
	dsshrpdkBase->nSlope[1] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_slope1)&0xff;
	dsshrpdkBase->nSlope[2] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_slope2)&0xff;
	dsshrpdkBase->nSlope[3] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_slope3)&0xff;
	dsshrpdkBase->nSlope[4] = g_CFrmConnect->ReadRegByAddr(reg_slr_ds_dark_sharp_slope4)&0xff;
}
*/
void CDSSharpnessDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_DPY_RANGE:
		m_nMaxRange = pScrollBar->GetScrollPos();
		SetDlgItemInt(IDC_EDIT_DPY_RANGE, m_nMaxRange);
		CalcDrawValueRange();
		DrawCurveAll();
		break;
	default:
		;
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDSSharpnessDlg::OnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	int i;
	DSSHRP_DATA *dsshrpDataCurSrc, *dsshrpDataTarget;
	DSSHRP_DARK_DATA *dsshrpDarkDataCurSrc, *dsshrpDarkDataTarget;
	
	dsshrpDataCurSrc = &m_dsshrpData[m_nDSSharpSrcIdxSel];
	dsshrpDarkDataCurSrc = &m_dsshrpdkData[m_nDSSharpSrcIdxSel];
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		dsshrpDataTarget = &m_dsshrpData[i];
		memcpy(dsshrpDataTarget, dsshrpDataCurSrc, sizeof(DSSHRP_DATA));
		dsshrpDarkDataTarget = &m_dsshrpdkData[i];
		memcpy(dsshrpDarkDataTarget, dsshrpDarkDataCurSrc, sizeof(DSSHRP_DARK_DATA));
		if (i != m_nDSSharpSrcIdxSel)
		{
			m_undoQueueDSSharp[i].AddQueue();
			m_undoQueueDSSharpDark[i].AddQueue();
		}
	}
}

void CDSSharpnessDlg::OnSelchangeTabL(NMHDR* pNMHDR, LRESULT* pResult) 
{
	m_nTabSel[TYPE_LUMA] = m_ctrlTabL.GetCurSel();
	m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	
	if (m_bSyncSel)
	{
		m_ctrlTabC.SetCurSel(m_nTabSel[TYPE_LUMA]);
		m_nTabSel[TYPE_CHROMA] = m_nTabSel[TYPE_LUMA];
		m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	}

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();

	*pResult = 0;
}

void CDSSharpnessDlg::OnSelchangeTabC(NMHDR* pNMHDR, LRESULT* pResult) 
{
	m_nTabSel[TYPE_CHROMA] = m_ctrlTabC.GetCurSel();
	m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		
	if (m_bSyncSel)
	{
		m_ctrlTabL.SetCurSel(m_nTabSel[TYPE_CHROMA]);
		m_nTabSel[TYPE_LUMA] = m_nTabSel[TYPE_CHROMA];
		m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	}
			
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();

	*pResult = 0;
}

void CDSSharpnessDlg::OnSetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nDSSharpSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	SetValue();
}

void CDSSharpnessDlg::OnGetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nDSSharpSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	GetValue();

	m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();
	DrawCurveAll();
	m_dlgDSSharpDarkSubItem.UpdateUI();
	DrawDarkCurve();

	m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
	m_undoQueueDSSharpDark[m_nDSSharpSrcIdxSel].AddQueue();
	//m_undoQueueDSSharpRatioChroma.AddQueue();
}

void CDSSharpnessDlg::CalcPoint(IN DSSHARPBASE* dsshrpBase, OUT DSSHARPPT* dsshrpPT)
{
	dsshrpPT->npt0.x = dsshrpBase->nTh0;
	dsshrpPT->npt0.y = dsshrpBase->nFac0;
	if(dsshrpBase->nSlope0 != 0) dsshrpPT->npt1.x = dsshrpPT->npt0.x + 512*(dsshrpBase->nFac1-dsshrpBase->nFac0)/dsshrpBase->nSlope0;
	else dsshrpPT->npt1.x = dsshrpBase->nTh0;
	dsshrpPT->npt1.y = dsshrpBase->nFac1;
	dsshrpPT->npt2.x = dsshrpBase->nTh1;
	dsshrpPT->npt2.y = dsshrpBase->nFac1;
	if(dsshrpBase->nSlope1 != 0) dsshrpPT->npt3.x = (dsshrpBase->nFac1-dsshrpBase->nFac2)*512/dsshrpBase->nSlope1+dsshrpBase->nTh1;
	else dsshrpPT->npt3.x = dsshrpBase->nTh1+32;
	dsshrpPT->npt3.y = dsshrpBase->nFac2;

	// Fix outline
	if (dsshrpPT->npt1.x < dsshrpPT->npt0.x) dsshrpPT->npt1.x = dsshrpPT->npt0.x;
	if (dsshrpPT->npt2.x < dsshrpPT->npt1.x) dsshrpPT->npt2.x = dsshrpPT->npt1.x;
	if (dsshrpPT->npt3.x < dsshrpPT->npt2.x) dsshrpPT->npt3.x = dsshrpPT->npt2.x;
}

void CDSSharpnessDlg::CalcPreview(DSSHARPBASE* dsshrpBaseIn1, DSSHARPBASE* dsshrpBaseIn2, DSSHARPPT* dsshrpPTOut, int nPercent)
{
	DSSHARPBASE dsshrpBase;

	int nRatio = 63*nPercent/50;
	dsshrpBase.nFac0 = dsshrpBaseIn1->nFac0+(dsshrpBaseIn2->nFac0-dsshrpBaseIn1->nFac0)*nRatio/63;
	dsshrpBase.nFac1 = dsshrpBaseIn1->nFac1+(dsshrpBaseIn2->nFac1-dsshrpBaseIn1->nFac1)*nRatio/63;
	dsshrpBase.nFac2 = dsshrpBaseIn1->nFac2+(dsshrpBaseIn2->nFac2-dsshrpBaseIn1->nFac2)*nRatio/63;
	dsshrpBase.nSlope0 = dsshrpBaseIn1->nSlope0+(dsshrpBaseIn2->nSlope0-dsshrpBaseIn1->nSlope0)*nRatio/63;
	dsshrpBase.nSlope1 = dsshrpBaseIn1->nSlope1+(dsshrpBaseIn2->nSlope1-dsshrpBaseIn1->nSlope1)*nRatio/63;
	dsshrpBase.nTh0 = dsshrpBaseIn1->nTh0+(dsshrpBaseIn2->nTh0-dsshrpBaseIn1->nTh0)*nRatio/63;
	dsshrpBase.nTh1 = dsshrpBaseIn1->nTh1+(dsshrpBaseIn2->nTh1-dsshrpBaseIn1->nTh1)*nRatio/63;

	CalcPoint(&dsshrpBase, dsshrpPTOut);
}

void CDSSharpnessDlg::CalcData()
{
	INT i, j, k;
	DSSHARPBASE* dsshrpBase;

	for (i=0; i < m_nTabItemNum; i++)
	{
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			for (k=0; k<2; k++)
			{
				dsshrpBase = &m_dsshrpData[j].dsshrp[k][i];
			}
		}
	}

}

void CDSSharpnessDlg::CalcMove(DSSHARPBASE *dsshrpBase, int nType, DPOINT* pdpoint) 
{
	DSSHARPPT* dsshrpPT = &m_dlgDSSharpSubItem[nType].m_dsshrpPT;

	switch(m_nPtSel)
	{
	case 0:
		dsshrpBase->nTh0 = ROUND(pdpoint->x);
		if (dsshrpBase->nTh0 < 0) dsshrpBase->nTh0 = 0;
		else if (dsshrpBase->nTh0 > 1023) dsshrpBase->nTh0 = 1023;
		dsshrpBase->nFac0 = ROUND(pdpoint->y);
		if (dsshrpBase->nFac0 < 0) dsshrpBase->nFac0 = 0;
		else if (dsshrpBase->nFac0 > 127) dsshrpBase->nFac0 = 127;

		m_dlgDSSharpSubItem[nType].CalcRegToPointAndUpdateUI();
		break;
	case 1:
		if (ROUND(pdpoint->x) > dsshrpPT->npt0.x)
		{
			dsshrpBase->nFac1 = ROUND(pdpoint->y);
			if (dsshrpBase->nFac1 < dsshrpBase->nFac0) dsshrpBase->nFac1 = dsshrpBase->nFac0;
			else if (dsshrpBase->nFac1 > 127) dsshrpBase->nFac1 = 127;
			dsshrpBase->nSlope0 = 512*(dsshrpBase->nFac1-dsshrpBase->nFac0)/(ROUND(pdpoint->x) - dsshrpPT->npt0.x);
			if (dsshrpBase->nSlope0 < 0) dsshrpBase->nSlope0 = 0;
			else if (dsshrpBase->nSlope0 > 4095) dsshrpBase->nSlope0 = 4095;

			m_dlgDSSharpSubItem[nType].CalcRegToPointAndUpdateUI();
		}
		break;
	case 2:
		{
			dsshrpBase->nTh1 = ROUND(pdpoint->x);
			if (dsshrpBase->nTh1 < dsshrpBase->nTh0) dsshrpBase->nTh1 = dsshrpBase->nTh0;
			else if (dsshrpBase->nTh1 > 1023) dsshrpBase->nTh1 = 1023;
			dsshrpBase->nFac1 = ROUND(pdpoint->y);
			if (dsshrpBase->nFac1 < dsshrpBase->nFac0) dsshrpBase->nFac1 = dsshrpBase->nFac0;
			else if (dsshrpBase->nFac1 < dsshrpBase->nFac2) dsshrpBase->nFac2 = dsshrpBase->nFac1;
			else if (dsshrpBase->nFac1 > 127) dsshrpBase->nFac1 = 127;
					
			m_dlgDSSharpSubItem[nType].CalcRegToPointAndUpdateUI();
		}
		break;
	case 3:
		if (ROUND(pdpoint->x) > dsshrpPT->npt2.x)
		{
			dsshrpBase->nFac2 = ROUND(pdpoint->y);
			if (dsshrpBase->nFac2 > dsshrpBase->nFac1) dsshrpBase->nFac2 = dsshrpBase->nFac1;
			else if (dsshrpBase->nFac2 > 127) dsshrpBase->nFac2 = 127;
			else if (dsshrpBase->nFac2 < 0) dsshrpBase->nFac2 = 0;
			dsshrpBase->nSlope1 = (dsshrpBase->nFac1-dsshrpBase->nFac2)*512/(ROUND(pdpoint->x)-dsshrpBase->nTh1);
			if (dsshrpBase->nSlope1 < 0) dsshrpBase->nSlope1 = 0;
			else if (dsshrpBase->nSlope1 > 4095) dsshrpBase->nSlope1 = 4095;

			m_dlgDSSharpSubItem[nType].CalcRegToPointAndUpdateUI();
		}
		break;
	default:
		;
	}
}

void CDSSharpnessDlg::MovePointDark(CPoint point)
{
	if (m_nShowMode != DS_SHARP_SHOW_MODE_DARK_MAP) return;
	CCalcDCValue calcDC(GetDlgItem(IDC_SHARPNESS_DARK));
	calcDC.SetCoord(m_rectDrawValueRangeDark.left, m_rectDrawValueRangeDark.top, m_rectDrawValueRangeDark.right, m_rectDrawValueRangeDark.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	if (m_bMouseDownDark)
	{
		DSSHARPDKBASE *dsshrpdkBase = &m_dsshrpdkData[m_nDSSharpSrcIdxSel];
		dsshrpdkBase->nTh[m_nPtSel] = max(0, min(ROUND(dpoint.x), 1023));
		dsshrpdkBase->nFac[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
		m_dlgDSSharpDarkSubItem.CalcSlope(m_nPtSel);
		m_dlgDSSharpDarkSubItem.UpdateUI();
	}
}

void CDSSharpnessDlg::MovePoint(CPoint point, int nType)
{
	if (m_nShowMode != DS_SHARP_SHOW_MODE_GAIN_CURVE) return;
	CCalcDCValue calcDC((TYPE_LUMA == nType)?GetDlgItem(IDC_SHARPNESS_L):GetDlgItem(IDC_SHARPNESS_C));
	calcDC.SetCoord(m_rectDrawValueRange.left, m_rectDrawValueRange.top, m_rectDrawValueRange.right, m_rectDrawValueRange.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	if (m_bMouseDown[nType])
	{
		DSSHARPBASE *dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][m_nTabSel[nType]];
		CalcMove(dsshrpBase, nType, &dpoint);
	}
	else if (!m_bPositionLock[nType] && m_bPositionShow[nType])
	{
		m_dptPosition[nType].x  = max(0, min(m_rectDrawValueRangeDark.right, dpoint.x));
		m_dptPosition[nType].y = dpoint.y;
		
		DrawCurve(nType);
	}
}

void CDSSharpnessDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (DS_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode)
	{
		if (m_rect[TYPE_LUMA].PtInRect(point))
		{
			MovePoint(point, TYPE_LUMA);
		}
		else if (m_rect[TYPE_CHROMA].PtInRect(point))
		{
			MovePoint(point, TYPE_CHROMA);
		}
	}
	else
	{
		if (m_rectDark.PtInRect(point))
			MovePointDark(point);
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CDSSharpnessDlg::SelectPtDark(CPoint point)
{
	if (m_nShowMode != DS_SHARP_SHOW_MODE_DARK_MAP) return;
	CCalcDCValue calcDC(GetDlgItem(IDC_SHARPNESS_DARK));
	calcDC.SetCoord(m_rectDrawValueRangeDark.left, m_rectDrawValueRangeDark.top, m_rectDrawValueRangeDark.right, m_rectDrawValueRangeDark.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	int dTolerance = 10;
	
	DSSHARPDKBASE *dsshrpdkBase = &m_dsshrpdkData[m_nDSSharpSrcIdxSel];
	
	int i;
	for (i = 0; i < 4; i++)
	{
		if (abs(dsshrpdkBase->nTh[i]-dpoint.x)<dTolerance && abs(dsshrpdkBase->nFac[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDownDark = TRUE;
			break;
		}
	}
}

void CDSSharpnessDlg::SelectPt(CPoint point, int nType)
{
	if (m_nShowMode != DS_SHARP_SHOW_MODE_GAIN_CURVE) return;
	CCalcDCValue calcDC((TYPE_LUMA == nType)?GetDlgItem(IDC_SHARPNESS_L):GetDlgItem(IDC_SHARPNESS_C));
	calcDC.SetCoord(m_rectDrawValueRange.left, m_rectDrawValueRange.top, m_rectDrawValueRange.right, m_rectDrawValueRange.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	
	DSSHARPBASE *dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[nType][m_nTabSel[nType]];
	DSSHARPPT *dsshrpPT = &m_dlgDSSharpSubItem[nType].m_dsshrpPT;
	
	int nPtx[4] = {dsshrpPT->npt0.x, dsshrpPT->npt1.x, dsshrpPT->npt2.x, dsshrpPT->npt3.x};
	int nPty[4] = {dsshrpPT->npt0.y, dsshrpPT->npt1.y, dsshrpPT->npt2.y, dsshrpPT->npt3.y};
	
	int i;
	for (i = 0; i < 4; i++)
	{
		if (abs(nPtx[i]-dpoint.x)<dTolerance && abs(nPty[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown[nType] = TRUE;
			if (3 == i) memcpy(&m_dsshrpTemp, dsshrpBase, sizeof(DSSHARPBASE));
			break;
		}
	}
}

void CDSSharpnessDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (DS_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode)
	{
		if (m_rect[TYPE_LUMA].PtInRect(point))
		{
			SelectPt(point, TYPE_LUMA);
		}
		else if (m_rect[TYPE_CHROMA].PtInRect(point))
		{
			SelectPt(point, TYPE_CHROMA);
		}
	}
	else
	{
		if (m_rectDark.PtInRect(point))
			SelectPtDark(point);
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CDSSharpnessDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (DS_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode)
	{
		if (m_bMouseDown[TYPE_LUMA] || m_bMouseDown[TYPE_CHROMA])
		{
			m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
			if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		}
		else if (m_rect[TYPE_LUMA].PtInRect(point))
		{
			if (!m_bMouseDown[TYPE_LUMA]) m_bPositionLock[TYPE_LUMA] = !m_bPositionLock[TYPE_LUMA];
		}
		else if (m_rect[TYPE_CHROMA].PtInRect(point))
		{
			if (!m_bMouseDown[TYPE_CHROMA]) m_bPositionLock[TYPE_CHROMA] = !m_bPositionLock[TYPE_CHROMA];
		}
	}
	else	
	{
		if (m_rectDark.PtInRect(point))
		{
			if (m_bMouseDownDark)
			{
				m_undoQueueDSSharpDark[m_nDSSharpSrcIdxSel].AddQueue();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}	
		}
	}
	
	m_bMouseDown[TYPE_LUMA] = m_bMouseDown[TYPE_CHROMA] = m_bMouseDownDark = FALSE;
	DrawCurveAll();
	DrawDarkCurve();
	CDialog::OnLButtonUp(nFlags, point);
}

void CDSSharpnessDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect[TYPE_LUMA].PtInRect(point) || m_rect[TYPE_CHROMA].PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING | m_bShowRef?MFS_CHECKED:0, 110, "Show 0%/50%/100%");
		SubMenu.AppendMenu(MF_STRING | m_bShowPreview?MFS_CHECKED:0, 120, "Show 25%/75% Preview");
		SubMenu.AppendMenu(MF_STRING | m_bShowPreviewExt?MFS_CHECKED:0, 130, "Show 49%/99% Preview");
		SubMenu.AppendMenu(MF_STRING | m_bShowPreviewFree?MFS_CHECKED:0, 140, "Show Custome Preview");

		RECT rect;
		GetWindowRect(&rect);

//		POINT curPos;
//		::GetCursorPos(&curPos);
//		int nSelection=SubMenu.TrackPopupMenu(TPM_LEFTBUTTON | TPM_LEFTALIGN | 
//			TPM_BOTTOMALIGN|TPM_NONOTIFY|TPM_RETURNCMD,curPos.x,curPos.y,this);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
		switch (nSelection)
		{
		case 110:
			m_bShowRef = !m_bShowRef;
			DrawCurveAll();
			break;
		case 120:
			m_bShowPreview = !m_bShowPreview;
			DrawCurveAll();
			break;
		case 130:
			m_bShowPreviewExt = !m_bShowPreviewExt;
			DrawCurveAll();
			break;
		case 140:
			m_bShowPreviewFree = !m_bShowPreviewFree;
			DrawCurveAll();
			break;
		default:
			;
		}
	}

	CDialog::OnRButtonDown(nFlags, point);
}

void CDSSharpnessDlg::OnSave() 
{
	char szFile[MAX_PATH];
	CFileDialog dlg(FALSE, "dspd", "SharpnessData", OFN_OVERWRITEPROMPT, "Sharpness Data Files (*.dspd)|*.dspd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		FILE *fp;
		
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		fp = fopen(szFile, "w");
		if (fp != NULL)
		{
			DSSHARPBASE* dsshrpBase;
			DS_RATIO* dsRatioL;
			DS_RATIO* dsRatioC;
			
			// Luma
			dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
			dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
			dsRatioC = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC;
			fprintf(fp, "VIP_reg_slr_sharp_fac_0=%d\n", dsshrpBase->nFac0);
			fprintf(fp, "VIP_reg_slr_sharp_fac_1=%d\n", dsshrpBase->nFac1);
			fprintf(fp, "VIP_reg_slr_sharp_fac_2=%d\n", dsshrpBase->nFac2);
			fprintf(fp, "VIP_reg_slr_ds_sharp_th_0=%d\n", dsshrpBase->nTh0);
			fprintf(fp, "VIP_reg_slr_ds_sharp_th_1=%d\n", dsshrpBase->nTh1);
			fprintf(fp, "VIP_reg_slr_ds_sharp_slope_0=%d\n", dsshrpBase->nSlope0);
			fprintf(fp, "VIP_reg_slr_ds_sharp_slope_1=%d\n", dsshrpBase->nSlope1);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_0=%d\n", dsRatioL->nRatio0);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_1=%d\n", dsRatioL->nRatio1);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_2=%d\n", dsRatioL->nRatio2);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_3=%d\n", dsRatioL->nRatio3);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_4=%d\n", dsRatioL->nRatio4);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_5=%d\n", dsRatioL->nRatio5);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_6=%d\n", dsRatioL->nRatio6);
			if (dsshrpBase->ucOSLimit[3])
			{
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_ylmt_sd=%d\n", dsshrpBase->ucOSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_ylmt_sd=%d\n", dsshrpBase->ucUSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_ylmt_md=%d\n", dsshrpBase->ucOSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_ylmt_md=%d\n", dsshrpBase->ucUSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_ylmt_hd=%d\n", dsshrpBase->ucOSLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_ylmt_hd=%d\n", dsshrpBase->ucUSLimit[HD_SEL]);
			}
			else
			{
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_ylmt=%d\n", dsshrpBase->nOSLimit);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_ylmt=%d\n", dsshrpBase->nUSLimit);
			}
			
			// Chroma
			dsshrpBase = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
			fprintf(fp, "VIP_reg_slr_sharp_fac_0_c=%d\n", dsshrpBase->nFac0);
			fprintf(fp, "VIP_reg_slr_sharp_fac_1_c=%d\n", dsshrpBase->nFac1);
			fprintf(fp, "VIP_reg_slr_sharp_fac_2_c=%d\n", dsshrpBase->nFac2);
			fprintf(fp, "VIP_reg_slr_ds_sharp_th_0_c=%d\n", dsshrpBase->nTh0);
			fprintf(fp, "VIP_reg_slr_ds_sharp_th_1_c=%d\n", dsshrpBase->nTh1);
			fprintf(fp, "VIP_reg_slr_ds_sharp_slope_0_c=%d\n", dsshrpBase->nSlope0);
			fprintf(fp, "VIP_reg_slr_ds_sharp_slope_1_c=%d\n", dsshrpBase->nSlope1);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_0_c=%d\n", dsRatioC->nRatio0);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_1_c=%d\n", dsRatioC->nRatio1);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_2_c=%d\n", dsRatioC->nRatio2);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_3_c=%d\n", dsRatioC->nRatio3);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_4_c=%d\n", dsRatioC->nRatio4);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_5_c=%d\n", dsRatioC->nRatio5);
			fprintf(fp, "VIP_reg_slr_sharp_ratio_6_c=%d\n", dsRatioC->nRatio6);
			if (dsshrpBase->ucOSLimit[3])
			{
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_clmt_sd=%d\n", dsshrpBase->ucOSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_clmt_sd=%d\n", dsshrpBase->ucUSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_clmt_md=%d\n", dsshrpBase->ucOSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_clmt_md=%d\n", dsshrpBase->ucUSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_clmt_hd=%d\n", dsshrpBase->ucOSLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_clmt_hd=%d\n", dsshrpBase->ucUSLimit[HD_SEL]);
			}
			else
			{
				fprintf(fp, "VIP_reg_slr_dscale_sharp_oversht_clmt=%d\n", dsshrpBase->nOSLimit);
				fprintf(fp, "VIP_reg_slr_dscale_sharp_undersht_clmt=%d\n", dsshrpBase->nUSLimit);
			}
			
			fclose(fp);
		}
	}	
}

void CDSSharpnessDlg::OnLoad() 
{
	char szTitle[256] = "";
	char szContent[256] = "";
	char szLine[256] = "";
	char szTemp[256] = "";
	int nValue;

	char szFile[MAX_PATH];
	CFileDialog dlg(TRUE, "dspd", "SharpnessData", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Sharpness Data Files (*.dspd)|*.dspd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		FILE *fp;

		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		fp = fopen(szFile, "r");
		if (fp != NULL)
		{
			DSSHARPBASE* dsshrpBaseL = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
			DSSHARPBASE* dsshrpBaseC = &m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
			DS_RATIO* dsRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
			DS_RATIO* dsRatioC = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC;

			while (feof(fp) == 0)
			{
				//fscanf(fp, "%[^\n]\n", &szLine);
				fgets(szLine, 256, fp);
				sscanf(szLine, "%[^ \t=] = %[^=\t\n]", szTitle, szContent);
				nValue = _tcstoul(szContent, 0,(szContent[1]=='x')?16:10);

				if (strcmp(szTitle, "VIP_reg_slr_sharp_fac_0") == 0)	
					dsshrpBaseL->nFac0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_fac_1") == 0)	
					dsshrpBaseL->nFac1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_fac_2") == 0)	
					dsshrpBaseL->nFac2 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_th_0") == 0)	
					dsshrpBaseL->nTh0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_th_1") == 0)	
					dsshrpBaseL->nTh1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_slope_0") == 0)	
					dsshrpBaseL->nSlope0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_slope_1") == 0)	
					dsshrpBaseL->nSlope1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_0") == 0)	
					dsRatioL->nRatio0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_1") == 0)	
					dsRatioL->nRatio1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_2") == 0)	
					dsRatioL->nRatio2 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_3") == 0)	
					dsRatioL->nRatio3 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_4") == 0)	
					dsRatioL->nRatio4 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_5") == 0)	
					dsRatioL->nRatio5 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_6") == 0)	
					dsRatioL->nRatio6 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_ylmt") == 0)	
				{
					dsshrpBaseL->nOSLimit = nValue;
					if (dsshrpBaseL->ucOSLimit[3])
						dsshrpBaseL->ucOSLimit[SD_SEL] = dsshrpBaseL->ucOSLimit[MD_SEL] = dsshrpBaseL->ucOSLimit[HD_SEL] = dsshrpBaseL->nOSLimit;
				}	
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_ylmt") == 0)	
				{	
					dsshrpBaseL->nUSLimit = nValue;	

					if (dsshrpBaseL->ucUSLimit[3])
						dsshrpBaseL->ucUSLimit[SD_SEL] = dsshrpBaseL->ucUSLimit[MD_SEL] = dsshrpBaseL->ucUSLimit[HD_SEL] = dsshrpBaseL->nUSLimit;
				}
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_ylmt_sd") == 0)	
					dsshrpBaseL->ucOSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_ylmt_md") == 0)	
					dsshrpBaseL->ucOSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_ylmt_hd") == 0)	
					dsshrpBaseL->ucOSLimit[HD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_ylmt_sd") == 0)	
					dsshrpBaseL->ucUSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_ylmt_md") == 0)	
					dsshrpBaseL->ucUSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_ylmt_hd") == 0)	
					dsshrpBaseL->ucUSLimit[HD_SEL] = nValue;
				if (strcmp(szTitle, "VIP_reg_slr_sharp_fac_0_c") == 0)	
					dsshrpBaseC->nFac0 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_fac_1_c") == 0)	
					dsshrpBaseC->nFac1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_fac_2_c") == 0)	
					dsshrpBaseC->nFac2 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_th_0_c") == 0)	
					dsshrpBaseC->nTh0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_th_1_c") == 0)	
					dsshrpBaseC->nTh1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_slope_0_c") == 0)	
					dsshrpBaseC->nSlope0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_ds_sharp_slope_1_c") == 0)	
					dsshrpBaseC->nSlope1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_0_c") == 0)	
					dsRatioC->nRatio0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_1_c") == 0)	
					dsRatioC->nRatio1 = nValue;					
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_2_c") == 0)	
					dsRatioC->nRatio2 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_3_c") == 0)	
					dsRatioC->nRatio3 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_4_c") == 0)	
					dsRatioC->nRatio4 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_5_c") == 0)	
					dsRatioC->nRatio5 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_sharp_ratio_6_c") == 0)	
					dsRatioC->nRatio6 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_clmt") == 0)	
				{	
					dsshrpBaseC->nOSLimit = nValue;
					
					if (dsshrpBaseC->ucOSLimit[3])
						dsshrpBaseC->ucOSLimit[SD_SEL] = dsshrpBaseC->ucOSLimit[MD_SEL] = dsshrpBaseC->ucOSLimit[HD_SEL] = dsshrpBaseC->nOSLimit;
				}	
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_clmt") == 0)	
				{	
					dsshrpBaseC->nUSLimit = nValue;

					if (dsshrpBaseC->ucUSLimit[3])
						dsshrpBaseC->ucUSLimit[SD_SEL] = dsshrpBaseC->ucUSLimit[MD_SEL] = dsshrpBaseC->ucUSLimit[HD_SEL] = dsshrpBaseC->nUSLimit;
				}
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_clmt_sd") == 0)	
					dsshrpBaseC->ucOSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_clmt_md") == 0)	
					dsshrpBaseC->ucOSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_oversht_clmt_hd") == 0)	
					dsshrpBaseC->ucOSLimit[HD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_clmt_sd") == 0)	
					dsshrpBaseC->ucUSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_clmt_md") == 0)	
					dsshrpBaseC->ucUSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_dscale_sharp_undersht_clmt_hd") == 0)	
					dsshrpBaseC->ucUSLimit[HD_SEL] = nValue;
			}
			fclose(fp);


			m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI(FALSE);
			m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI(FALSE);
			UpdateUI();
			m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
			//m_undoQueueDSSharpRatioChroma.AddQueue();
		}
	}
}

void CDSSharpnessDlg::OnDirectSel() 
{
	CDSDirectDlg dlgDirect;

	dlgDirect.DoModal();

	DrawCurveAll();
}

void CDSSharpnessDlg::OnDeltaposSpinRatioLuma(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	DS_RATIO* pRatioL = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioL[m_nResSel];
	
	switch(pNMHDR->idFrom)
	{
	case IDC_SPIN_RATIO_0_L:
		pRatioL->nRatio0 += pNMUpDown->iDelta;
		if (pRatioL->nRatio0 < 0) pRatioL->nRatio0 = 0;
		if (pRatioL->nRatio0 > 15) pRatioL->nRatio0 = 15;
		break;
	case IDC_SPIN_RATIO_1_L:
		pRatioL->nRatio1 += pNMUpDown->iDelta;
		if (pRatioL->nRatio1 < 0) pRatioL->nRatio1 = 0;
		if (pRatioL->nRatio1 > 15) pRatioL->nRatio1 = 15;
		break;
	case IDC_SPIN_RATIO_2_L:
		pRatioL->nRatio2 += pNMUpDown->iDelta;
		if (pRatioL->nRatio2 < 0) pRatioL->nRatio2 = 0;
		if (pRatioL->nRatio2 > 15) pRatioL->nRatio2 = 15;
		break;
	case IDC_SPIN_RATIO_3_L:
		pRatioL->nRatio3 += pNMUpDown->iDelta;
		if (pRatioL->nRatio3 < 0) pRatioL->nRatio3 = 0;
		if (pRatioL->nRatio3 > 15) pRatioL->nRatio3 = 15;
		break;
	case IDC_SPIN_RATIO_4_L:
		pRatioL->nRatio4 += pNMUpDown->iDelta;
		if (pRatioL->nRatio4 < 0) pRatioL->nRatio4 = 0;
		if (pRatioL->nRatio4 > 15) pRatioL->nRatio4 = 15;
		break;
	case IDC_SPIN_RATIO_5_L:
		pRatioL->nRatio5 += pNMUpDown->iDelta;
		if (pRatioL->nRatio5 < 0) pRatioL->nRatio5 = 0;
		if (pRatioL->nRatio5 > 15) pRatioL->nRatio5 = 15;
		break;
	case IDC_SPIN_RATIO_6_L:
		pRatioL->nRatio6 += pNMUpDown->iDelta;
		if (pRatioL->nRatio6 < 0) pRatioL->nRatio6 = 0;
		if (pRatioL->nRatio6 > 15) pRatioL->nRatio6 = 15;
		break;
	}
	UpdateUI();
	m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	*pResult = 0;
}

void CDSSharpnessDlg::OnDeltaposSpinRatioChroma(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	DS_RATIO* pRatioC = &m_dsshrpData[m_nDSSharpSrcIdxSel].ratioC;
	switch(pNMHDR->idFrom)
	{	
	case IDC_SPIN_RATIO_0_C:
		pRatioC->nRatio0 += pNMUpDown->iDelta;
		if (pRatioC->nRatio0 < 0) pRatioC->nRatio0 = 0;
		if (pRatioC->nRatio0 > 15) pRatioC->nRatio0 = 15;
		break;
	case IDC_SPIN_RATIO_1_C:
		pRatioC->nRatio1 += pNMUpDown->iDelta;
		if (pRatioC->nRatio1 < 0) pRatioC->nRatio1 = 0;
		if (pRatioC->nRatio1 > 15) pRatioC->nRatio1 = 15;
		break;
	case IDC_SPIN_RATIO_2_C:
		pRatioC->nRatio2 += pNMUpDown->iDelta;
		if (pRatioC->nRatio2 < 0) pRatioC->nRatio2 = 0;
		if (pRatioC->nRatio2 > 15) pRatioC->nRatio2 = 15;
		break;
	case IDC_SPIN_RATIO_3_C:
		pRatioC->nRatio3 += pNMUpDown->iDelta;
		if (pRatioC->nRatio3 < 0) pRatioC->nRatio3 = 0;
		if (pRatioC->nRatio3 > 15) pRatioC->nRatio3 = 15;
		break;
	case IDC_SPIN_RATIO_4_C:
		pRatioC->nRatio4 += pNMUpDown->iDelta;
		if (pRatioC->nRatio4 < 0) pRatioC->nRatio4 = 0;
		if (pRatioC->nRatio4 > 15) pRatioC->nRatio4 = 15;
		break;
	case IDC_SPIN_RATIO_5_C:
		pRatioC->nRatio5 += pNMUpDown->iDelta;
		if (pRatioC->nRatio5 < 0) pRatioC->nRatio5 = 0;
		if (pRatioC->nRatio5 > 15) pRatioC->nRatio5 = 15;
		break;
	case IDC_SPIN_RATIO_6_C:
		pRatioC->nRatio6 += pNMUpDown->iDelta;
		if (pRatioC->nRatio6 < 0) pRatioC->nRatio6= 0;
		if (pRatioC->nRatio6 > 15) pRatioC->nRatio6 = 15;
		break;
	}
	UpdateUI();
	m_undoQueueDSSharpRatioChroma.AddQueue();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	*pResult = 0;
}

void CDSSharpnessDlg::InitialRatioLumaValue(int nResolution, int nSrc)
{	
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio0 = 6;
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio1 = 8;
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio2 = 8;
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio3 = 10;
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio4 = 8;
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio5 = 8;
	m_dsshrpData[nSrc].ratioL[nResolution].nRatio6 = 6;
}

void CDSSharpnessDlg::InitialRatioChromaValue(int nSrc)
{
	m_dsshrpData[nSrc].ratioC.nRatio0 = 6;
	m_dsshrpData[nSrc].ratioC.nRatio1 = 8;
	m_dsshrpData[nSrc].ratioC.nRatio2 = 8;
	m_dsshrpData[nSrc].ratioC.nRatio3 = 10;
	m_dsshrpData[nSrc].ratioC.nRatio4 = 8;
	m_dsshrpData[nSrc].ratioC.nRatio5 = 8;
	m_dsshrpData[nSrc].ratioC.nRatio6 = 6;
}

void CDSSharpnessDlg::OnUndo() 
{
	DSSHRP_DATA *pdsshprData;

	BOOL bEnable = m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][1].ucOSLimit[3];
	m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].GetUndo(&pdsshprData);
	EnableLimitByResolution(bEnable, FALSE);
	
 	m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
 	m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CDSSharpnessDlg::OnRedo() 
{
	DSSHRP_DATA *pdsshprData;

	BOOL bEnable = m_dsshrpData[m_nDSSharpSrcIdxSel].dsshrp[TYPE_LUMA][1].ucOSLimit[3];
	m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].GetRedo(&pdsshprData);
	EnableLimitByResolution(bEnable, FALSE);

	m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
 	m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CDSSharpnessDlg::OnApplyTo() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	InitialCMenuMapSrc(&SubMenu, m_bySrcIndex, 100);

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
				if (i == m_nDSSharpSrcIdxSel) continue;
				memcpy(&m_dsshrpData[i], &m_dsshrpData[m_nDSSharpSrcIdxSel], sizeof(DSSHRP_DATA));
				m_undoQueueDSSharp[i].AddQueue();
				memcpy(&m_dsshrpdkData[i], &m_dsshrpdkData[m_nDSSharpSrcIdxSel], sizeof(DSSHRP_DARK_DATA));
				m_undoQueueDSSharpDark[i].AddQueue();
			}
		}
		else
		{
			memcpy(&m_dsshrpData[nIndex], &m_dsshrpData[m_nDSSharpSrcIdxSel], sizeof(DSSHRP_DATA));
			m_undoQueueDSSharp[nIndex].AddQueue();
			memcpy(&m_dsshrpdkData[nIndex], &m_dsshrpdkData[m_nDSSharpSrcIdxSel], sizeof(DSSHRP_DARK_DATA));
			m_undoQueueDSSharpDark[nIndex].AddQueue();
		}
	}
}

void CDSSharpnessDlg::OnResetGain() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	SubMenu.AppendMenu(MF_STRING, 100, "Luma");
	SubMenu.AppendMenu(MF_STRING, 101, "Chroma");
	SubMenu.AppendMenu(MF_STRING, 200, "All Luma strength");
	SubMenu.AppendMenu(MF_STRING, 201, "All Chroma strength");
	
	POINT curPos;
	::GetCursorPos(&curPos);
	
	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	switch (nSelection)
	{
	case 100:
		InitialSharpValue(m_nTabSel[TYPE_LUMA], m_nDSSharpSrcIdxSel, TYPE_LUMA);
		m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
		m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_LUMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;

	case 101:
		InitialSharpValue(m_nTabSel[TYPE_CHROMA], m_nDSSharpSrcIdxSel, TYPE_CHROMA);
		m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
		m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_CHROMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	case 200:
		for (i = 0; i < 3; i++)
			InitialSharpValue(i, m_nDSSharpSrcIdxSel, TYPE_LUMA);
		m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
		m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_LUMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	case 201:
		for (i = 0; i < 3; i++)
			InitialSharpValue(i, m_nDSSharpSrcIdxSel, TYPE_CHROMA);
		m_undoQueueDSSharp[m_nDSSharpSrcIdxSel].AddQueue();
		m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_CHROMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	}
}

void CDSSharpnessDlg::OnResetRatio() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();
	
	SubMenu.AppendMenu(MF_STRING, 100, "Luma");
	SubMenu.AppendMenu(MF_STRING, 101, "Chroma");
	SubMenu.AppendMenu(MF_STRING, 200, "All Luma resolution");
	
	POINT curPos;
	::GetCursorPos(&curPos);
	
	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
	
	switch (nSelection)
	{
	case 100:
		InitialRatioLumaValue(m_nResSel, m_nDSSharpSrcIdxSel);
		UpdateUI();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
		
	case 101:
		InitialRatioChromaValue(m_nDSSharpSrcIdxSel);
		UpdateUI();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	case 200:
		for (i = 0; i < 3; i++)
			InitialRatioLumaValue(i, m_nDSSharpSrcIdxSel);
		UpdateUI();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	}
}

void CDSSharpnessDlg::OnRadioShowMode() 
{
	UpdateData(TRUE);
	SetShowMode();
}

void CDSSharpnessDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	for(int i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_undoQueueDSSharp[i].UninitialUI();
		m_undoQueueDSSharpDark[i].UninitialUI();
	}
	SetTableToMemc(m_bMemc);
}

void CDSSharpnessDlg::OnResetDark() 
{
	InitialSharpDarkValue(m_nDSSharpSrcIdxSel);
	m_undoQueueDSSharpDark[m_nDSSharpSrcIdxSel].AddQueue();
	m_dlgDSSharpDarkSubItem.UpdateUI();
	DrawDarkCurve();
	
}

void CDSSharpnessDlg::OnUndoDark() 
{
	DSSHRP_DARK_DATA *pdssharpdkData;
	
	m_undoQueueDSSharpDark[m_nDSSharpSrcIdxSel].GetUndo(&pdssharpdkData);
	
	m_dlgDSSharpDarkSubItem.UpdateUI();
	
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CDSSharpnessDlg::OnRedoDark() 
{
	DSSHRP_DARK_DATA *pdssharpdkData;
	
	m_undoQueueDSSharpDark[m_nDSSharpSrcIdxSel].GetRedo(&pdssharpdkData);
	
	m_dlgDSSharpDarkSubItem.UpdateUI();
	
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();	
}

void CDSSharpnessDlg::OnBtnDssharpSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_DSSHARP_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_DSSHARP_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~5 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nDSSharpSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nDSSharpSrcSel);
}

CString CDSSharpnessDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CDSSharpnessDlg::OnBTNDSSHARPNESSImportValue() 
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
				char g_szXmldic[MAX_PATH];

				GetExeFilePath(g_szXmldic, "", MAX_PATH);
				_tcscat(g_szXmldic, _T("\\template"));

				CreateDirectory(g_szXmldic, NULL);

				strcpy(xmlPath, g_szXmldic);
				_tcscat(xmlPath, _T("\\Sharpness.xml"));

				if (!K6LinuxUartGetFile("/vendor/etc/enhance/Sharpness.xml", xmlPath))
				{
					CString msg;
					msg.Format(_T("Get TV Sharpness XML Failed!\r\n%s"), (LPCTSTR)K6LinuxUartGetLastErrorText());
					AfxMessageBox(msg);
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
        AfxMessageBox(_T("Import Sharpness xml Fail!"));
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
			g_pSharpness->ImportXml(memc_node, tabidx, i);             //dpy_sharpness
			g_pSLRSharpness->ImportXml(memc_node, tabidx, i); 		 //slr_sharpness
		}
		tab_node = tab_node.next_sibling();
	}
	UpdateAllUI();
	AfxMessageBox(_T("Import Sharpness Parameter Successed!"));
	
}

void CDSSharpnessDlg::OnBTNDSSHARPNESSExportValue() 
{
	SetTableToMemc(m_bMemc);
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
			g_pSharpness->ExportXml(memc_node, tabidx, i);             //dpy_sharpness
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

void CDSSharpnessDlg::ExportXml(xml_node tab_node, int tabidx, bool memc)
{ 
	if (!memc) {
		memcpy(&m_dsshrpData[tabidx], &m_dsshrpData_No_Memc[tabidx], sizeof(DSSHRP_DATA));
		memcpy(&m_dsshrpdkData[tabidx], &m_dsshrpdkData_No_Memc[tabidx], sizeof(DSSHRP_DARK_DATA));
	}
	else {
		memcpy(&m_dsshrpData[tabidx], &m_dsshrpData_Memc[tabidx], sizeof(DSSHRP_DATA));
		memcpy(&m_dsshrpdkData[tabidx], &m_dsshrpdkData_Memc[tabidx], sizeof(DSSHRP_DARK_DATA));
	}
	xml_node ds_sharpness = tab_node.append_child("mode");//ds_sharpness
	ds_sharpness.append_attribute("Name") = "ds_sharpness";

	xml_node config = ds_sharpness.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node chroma_ratio_0 = config.append_child("param");
	chroma_ratio_0.append_attribute("Name") = "chroma_ratio_0";
	chroma_ratio_0.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio0;

	xml_node chroma_ratio_1 = config.append_child("param");
	chroma_ratio_1.append_attribute("Name") = "chroma_ratio_1";
	chroma_ratio_1.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio1;

	xml_node chroma_ratio_2 = config.append_child("param");
	chroma_ratio_2.append_attribute("Name") = "chroma_ratio_2";
	chroma_ratio_2.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio2;

	xml_node chroma_ratio_3 = config.append_child("param");
	chroma_ratio_3.append_attribute("Name") = "chroma_ratio_3";
	chroma_ratio_3.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio3;

	xml_node chroma_ratio_4 = config.append_child("param");
	chroma_ratio_4.append_attribute("Name") = "chroma_ratio_4";
	chroma_ratio_4.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio4;

	xml_node chroma_ratio_5 = config.append_child("param");
	chroma_ratio_5.append_attribute("Name") = "chroma_ratio_5";
	chroma_ratio_5.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio5;

	xml_node chroma_ratio_6 = config.append_child("param");
	chroma_ratio_6.append_attribute("Name") = "chroma_ratio_6";
	chroma_ratio_6.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioC.nRatio6;

	for (int modeidx = 0; modeidx < 3; modeidx++)
	{
		config = ds_sharpness.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();

		for (int typeidx = 0; typeidx < 2; typeidx++)
		{
			xml_node channel = config.append_child("channel");
			channel.append_attribute("type") = ((typeidx == 0) ? "luma" : "chroma");

			if (typeidx == 0)
			{
				xml_node ratio_0 = channel.append_child("param");
				ratio_0.append_attribute("Name") = "ratio_0";
				ratio_0.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio0;

				xml_node ratio_1 = channel.append_child("param");
				ratio_1.append_attribute("Name") = "ratio_1";
				ratio_1.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio1;

				xml_node ratio_2 = channel.append_child("param");
				ratio_2.append_attribute("Name") = "ratio_2";
				ratio_2.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio2;

				xml_node ratio_3 = channel.append_child("param");
				ratio_3.append_attribute("Name") = "ratio_3";
				ratio_3.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio3;

				xml_node ratio_4 = channel.append_child("param");
				ratio_4.append_attribute("Name") = "ratio_4";
				ratio_4.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio4;

				xml_node ratio_5 = channel.append_child("param");
				ratio_5.append_attribute("Name") = "ratio_5";
				ratio_5.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio5;

				xml_node ratio_6 = channel.append_child("param");
				ratio_6.append_attribute("Name") = "ratio_6";
				ratio_6.append_attribute("DecValue") = m_dsshrpData[tabidx].ratioL[modeidx].nRatio6;
			}

			xml_node fac_0 = channel.append_child("param");
			fac_0.append_attribute("Name") = "fac_0";
			fac_0.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nFac0;

			xml_node fac_1 = channel.append_child("param");
			fac_1.append_attribute("Name") = "fac_1";
			fac_1.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nFac1;

			xml_node fac_2 = channel.append_child("param");
			fac_2.append_attribute("Name") = "fac_2";
			fac_2.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nFac2;

			xml_node th_0 = channel.append_child("param");
			th_0.append_attribute("Name") = "th_0";
			th_0.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nTh0;

			xml_node th_1 = channel.append_child("param");
			th_1.append_attribute("Name") = "th_1";
			th_1.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nTh1;

			xml_node slp_0 = channel.append_child("param");
			slp_0.append_attribute("Name") = "slp_0";
			slp_0.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nSlope0;

			xml_node slp_1 = channel.append_child("param");
			slp_1.append_attribute("Name") = "slp_1";
			slp_1.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nSlope1;


			xml_node oversht = channel.append_child("param");
			oversht.append_attribute("Name") = "oversht";
			xml_node undersht = channel.append_child("param");
			undersht.append_attribute("Name") = "undersht";

			if (m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].ucOSLimit[3])
			{
				oversht.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].ucOSLimit[m_nResSel];
				undersht.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].ucUSLimit[m_nResSel];
			}
			else
			{
				oversht.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nOSLimit;
				undersht.append_attribute("DecValue") = m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nUSLimit;
			}
		}
	}

	//sd
	config = ds_sharpness.append_child("config");
	config.append_attribute("mode") = "sd";

	xml_node disable_func_en = config.append_child("param");
	disable_func_en.append_attribute("Name") = "disable_func_en";
	disable_func_en.append_attribute("DecValue") = m_dsshrpData[tabidx].nDSDirectSel[0];

	xml_node disable_angle_sel = config.append_child("param");
	disable_angle_sel.append_attribute("Name") = "disable_angle_sel";
	disable_angle_sel.append_attribute("DecValue") = m_dsshrpData[tabidx].nDSHVDirectSel[0];

	//hd
	config = ds_sharpness.append_child("config");
	config.append_attribute("mode") = "hd";

	disable_func_en = config.append_child("param");
	disable_func_en.append_attribute("Name") = "disable_func_en";
	disable_func_en.append_attribute("DecValue") = m_dsshrpData[tabidx].nDSDirectSel[1];

	disable_angle_sel = config.append_child("param");
	disable_angle_sel.append_attribute("Name") = "disable_angle_sel";
	disable_angle_sel.append_attribute("DecValue") = m_dsshrpData[tabidx].nDSHVDirectSel[1];

	//uhd
	config = ds_sharpness.append_child("config");
	config.append_attribute("mode") = "uhd";

	disable_func_en = config.append_child("param");
	disable_func_en.append_attribute("Name") = "disable_func_en";
	disable_func_en.append_attribute("DecValue") = m_dsshrpData[tabidx].nDSDirectSel[2];

	disable_angle_sel = config.append_child("param");
	disable_angle_sel.append_attribute("Name") = "disable_angle_sel";
	disable_angle_sel.append_attribute("DecValue") = m_dsshrpData[tabidx].nDSHVDirectSel[2];

	config = ds_sharpness.append_child("config");
	config.append_attribute("mode") = "ds_dark_sharp";

	xml_node enable = config.append_child("param");
	enable.append_attribute("Name") = "enable";
	enable.append_attribute("DecValue") = m_dsshrpdkData[tabidx].bEnable;

	xml_node th_0 = config.append_child("param");
	th_0.append_attribute("Name") = "th_0";
	th_0.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nTh[0];

	xml_node th_1 = config.append_child("param");
	th_1.append_attribute("Name") = "th_1";
	th_1.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nTh[1];

	xml_node th_2 = config.append_child("param");
	th_2.append_attribute("Name") = "th_2";
	th_2.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nTh[2];

	xml_node th_3 = config.append_child("param");
	th_3.append_attribute("Name") = "th_3";
	th_3.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nTh[3];

	xml_node fac_0 = config.append_child("param");
	fac_0.append_attribute("Name") = "fac_0";
	fac_0.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nFac[0];

	xml_node fac_1 = config.append_child("param");
	fac_1.append_attribute("Name") = "fac_1";
	fac_1.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nFac[1];

	xml_node fac_2 = config.append_child("param");
	fac_2.append_attribute("Name") = "fac_2";
	fac_2.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nFac[2];

	xml_node fac_3 = config.append_child("param");
	fac_3.append_attribute("Name") = "fac_3";
	fac_3.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nFac[3];

	xml_node slp_0 = config.append_child("param");
	slp_0.append_attribute("Name") = "slp_0";
	slp_0.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nSlope[0];

	xml_node slp_1 = config.append_child("param");
	slp_1.append_attribute("Name") = "slp_1";
	slp_1.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nSlope[1];

	xml_node slp_2 = config.append_child("param");
	slp_2.append_attribute("Name") = "slp_2";
	slp_2.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nSlope[2];

	xml_node slp_3 = config.append_child("param");
	slp_3.append_attribute("Name") = "slp_3";
	slp_3.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nSlope[3];

	xml_node slp_4 = config.append_child("param");
	slp_4.append_attribute("Name") = "slp_4";
	slp_4.append_attribute("DecValue") = m_dsshrpdkData[tabidx].nSlope[4];

	if (memc && tabidx == MAP_SRCINDEX_MAX_NUM - 1) 
	{
		SetMemcToTable(m_bMemc);
	}
}

void CDSSharpnessDlg::ImportXml(xml_node tab_node, int tabidx, bool emec)
{ 
	xml_node ds_sharpness = tab_node.find_child_by_attribute("mode", "Name", "ds_sharpness");

	xml_node config = ds_sharpness.first_child();

	xml_node paramnode = config.first_child();
	m_dsshrpData[tabidx].ratioC.nRatio0 = atoi(paramnode.attribute("DecValue").value());//chroma_ratio_0

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].ratioC.nRatio1 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].ratioC.nRatio2 = atoi(paramnode.attribute("DecValue").value());//chroma_ratio_2

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].ratioC.nRatio3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].ratioC.nRatio1 = atoi(paramnode.attribute("DecValue").value());//chroma_ratio_4

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].ratioC.nRatio5 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].ratioC.nRatio6 = atoi(paramnode.attribute("DecValue").value());

	for (int modeidx = 0; modeidx < 3; modeidx++)
	{
		config = config.next_sibling();//weak medium strong

		for (int typeidx = 0; typeidx < 2; typeidx++)
		{
			xml_node channel = (typeidx == 0) ? config.first_child() : channel.next_sibling();

			xml_node paramnode = channel.first_child();

			if (typeidx == 0)//luma
			{

				m_dsshrpData[tabidx].ratioL[modeidx].nRatio0 = atoi(paramnode.attribute("DecValue").value());//ratio_0

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].ratioL[modeidx].nRatio1 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].ratioL[modeidx].nRatio2 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].ratioL[modeidx].nRatio3 = atoi(paramnode.attribute("DecValue").value());//ratio_3

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].ratioL[modeidx].nRatio4 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].ratioL[modeidx].nRatio5 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].ratioL[modeidx].nRatio6 = atoi(paramnode.attribute("DecValue").value());//ratio_6

				paramnode = paramnode.next_sibling();
			}

			//chroma
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nFac0 = atoi(paramnode.attribute("DecValue").value());//fac_0

			paramnode = paramnode.next_sibling();
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nFac1 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nFac2 = atoi(paramnode.attribute("DecValue").value());//fac_2

			paramnode = paramnode.next_sibling();
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nTh0 = atoi(paramnode.attribute("DecValue").value());//th_0

			paramnode = paramnode.next_sibling();
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nTh1 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0

			paramnode = paramnode.next_sibling();
			m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nSlope1 = atoi(paramnode.attribute("DecValue").value());

			if (m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].ucOSLimit[3])
			{
				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].ucOSLimit[m_nResSel] = atoi(paramnode.attribute("DecValue").value());//oversht

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].ucUSLimit[m_nResSel] = atoi(paramnode.attribute("DecValue").value());//undersht

			}
			else
			{
				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nOSLimit = atoi(paramnode.attribute("DecValue").value());//oversht

				paramnode = paramnode.next_sibling();
				m_dsshrpData[tabidx].dsshrp[typeidx][modeidx].nUSLimit = atoi(paramnode.attribute("DecValue").value());//undersht

			}
		}
	}

	//sd
	config = config.next_sibling();

	paramnode = config.first_child();
	m_dsshrpData[tabidx].nDSDirectSel[0] = atoi(paramnode.attribute("DecValue").value());//disable_func_en

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].nDSHVDirectSel[0] = atoi(paramnode.attribute("DecValue").value());//disable_angle_sel

	//hd
	config = config.next_sibling();

	paramnode = config.first_child();
	m_dsshrpData[tabidx].nDSDirectSel[1] = atoi(paramnode.attribute("DecValue").value());//disable_func_en

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].nDSHVDirectSel[1] = atoi(paramnode.attribute("DecValue").value());//disable_angle_sel

	//uhd
	config = config.next_sibling();

	paramnode = config.first_child();
	m_dsshrpData[tabidx].nDSDirectSel[2] = atoi(paramnode.attribute("DecValue").value());//disable_func_en

	paramnode = paramnode.next_sibling();
	m_dsshrpData[tabidx].nDSHVDirectSel[2] = atoi(paramnode.attribute("DecValue").value());//disable_angle_sel

	//ds_dark_sharp
	config = config.next_sibling();

	paramnode = config.first_child();
	g_pDSSharpness->m_dsshrpdkData[tabidx].bEnable = atoi(paramnode.attribute("DecValue").value());//enable

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nTh[0] = atoi(paramnode.attribute("DecValue").value());//th_0

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nTh[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nTh[2] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nTh[3] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nFac[0] = atoi(paramnode.attribute("DecValue").value());//fac_0

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nFac[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nFac[2] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nFac[3] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nSlope[0] = atoi(paramnode.attribute("DecValue").value());//slp_0

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nSlope[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nSlope[2] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nSlope[3] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	g_pDSSharpness->m_dsshrpdkData[tabidx].nSlope[4] = atoi(paramnode.attribute("DecValue").value());//slp_4

	if (!emec) {
		memcpy(&m_dsshrpData_No_Memc[tabidx], &m_dsshrpData[tabidx], sizeof(DSSHRP_DATA));
		memcpy(&m_dsshrpdkData_No_Memc[tabidx], &m_dsshrpdkData[tabidx], sizeof(DSSHRP_DARK_DATA));
	}
	else {
		memcpy(&m_dsshrpData_Memc[tabidx], &m_dsshrpData[tabidx], sizeof(DSSHRP_DATA));
		memcpy(&m_dsshrpdkData_Memc[tabidx], &m_dsshrpdkData[tabidx], sizeof(DSSHRP_DARK_DATA));
		if (tabidx == MAP_SRCINDEX_MAX_NUM - 1) {
			SetMemcToTable(m_bMemc);
		}
	}
}

void CDSSharpnessDlg::SetTableToMemc(bool bmemc) {
	if (bmemc) {
		memcpy(&m_dsshrpData_Memc, &m_dsshrpData, sizeof(DSSHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_dsshrpdkData_Memc, &m_dsshrpdkData, sizeof(DSSHRP_DARK_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
	else {
		memcpy(&m_dsshrpData_No_Memc, &m_dsshrpData, sizeof(DSSHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_dsshrpdkData_No_Memc, &m_dsshrpdkData, sizeof(DSSHRP_DARK_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
}

void CDSSharpnessDlg::SetMemcToTable(bool bmemc) {
	if (bmemc) {
		memcpy(&m_dsshrpData, &m_dsshrpData_Memc, sizeof(DSSHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_dsshrpdkData, &m_dsshrpdkData_Memc, sizeof(DSSHRP_DARK_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
	else {
		memcpy(&m_dsshrpData, &m_dsshrpData_No_Memc, sizeof(DSSHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_dsshrpdkData, &m_dsshrpdkData_No_Memc, sizeof(DSSHRP_DARK_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
}

void CDSSharpnessDlg::UpdateAllUI() {
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_DSSHARP_SRC);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nDSSharpSrcSel);
	m_nDSSharpSrcIdxSel = m_bySrcIndex[m_nDSSharpSrcSel];

	CComboBox* pComboSrcIndex = (CComboBox*)GetDlgItem(IDC_COMBO_DSSHARP_SRC_INDEX);
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nDSSharpSrcIdxSel);
	SetDlgItemInt(IDC_EDIT_DSSHARP_SRC_INDEX, m_bySrcIndex[m_nDSSharpSrcSel]);

	m_dlgDSSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgDSSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();
	DrawCurveAll();
	m_dlgDSSharpDarkSubItem.UpdateUI();
	DrawDarkCurve();
}
