/*
*SPDX-FileContributor:  CTargetDlg implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ProgressDlg.h"
#include "FineTuneDlg.h"
#include "TargetDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CTargetDlg *g_pTarget;
extern CFineTuneDlg *m_pFineTune;
extern CProgressDlg *g_pProgressDlg;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CTargetDlg dialog


CTargetDlg::CTargetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTargetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTargetDlg)
	m_strDayLightT = _T("");
	m_strDayLightX = _T("");
	m_strDayLightY = _T("");
	//}}AFX_DATA_INIT
	g_pTarget = (CTargetDlg *)this;

	m_bCalcXY = TRUE;
	m_nDoCount = 0;
	for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		pdGammaIdxLinear[i] = i;	
	m_dptStart.x = m_dptStartR.x = m_dptStartG.x = m_dptStartB.x = 0; 
	m_dptStart.y = m_dptStartR.y = m_dptStartG.y = m_dptStartB.y = 0;
	m_dptEnd.x = m_dptEndR.x = m_dptEndG.x = m_dptEndB.x = 1023; 
	m_dptEnd.y = m_dptEndR.y = m_dptEndG.y = m_dptEndB.y = 1023;
	m_dptMin.x = m_dptMin.y = 0;
	m_dptMax.x = m_dptMax.y = GAMMA_LEVEL_TOTAL - 1;
	
	m_dptLeftR.x = m_dptLeftG.x = m_dptLeftB.x = m_dptLeft.x = GAMMA_LEVEL_TOTAL/4-1;
	m_dptLeftR.y = m_dptLeftG.y = m_dptLeftB.y = m_dptLeft.y = GAMMA_LEVEL_TOTAL/4-1;
	m_dptMidR.x = m_dptMidG.x = m_dptMidB.x = m_dptMid.x = GAMMA_LEVEL_TOTAL/2-1;
	m_dptMidR.y = m_dptMidG.y = m_dptMidB.y = m_dptMid.y = GAMMA_LEVEL_TOTAL/2-1;
	m_dptRightR.x = m_dptRightG.x = m_dptRightB.x = m_dptRight.x = GAMMA_LEVEL_TOTAL*3/4-1;
	m_dptRightR.y = m_dptRightG.y = m_dptRightB.y = m_dptRight.y = GAMMA_LEVEL_TOTAL*3/4-1;
	
	// Extend
	if (g_nSPointExtend > 1) m_bExtendPointAdv = TRUE;
	else m_bExtendPointAdv = FALSE;
	m_dptLeftExt.x = m_dptLeftExt.y = GAMMA_LEVEL_TOTAL/8-1;
	m_dptMidLeft.x = m_dptMidLeft.y = GAMMA_LEVEL_TOTAL*3/8-1;
	m_dptMidRight.x = m_dptMidRight.y = GAMMA_LEVEL_TOTAL*5/8-1;
	m_dptRightExt.x = m_dptRightExt.y = GAMMA_LEVEL_TOTAL*7/8-1;
	
	m_bMouseDown = FALSE;

	if (g_bIsNeedUpdateGlobalPoints) UpdateGlobalPoints();
	else
	{
		g_dptStart.x = g_dptStartR.x = g_dptStartG.x = g_dptStartB.x = -1;
		g_dptLeft.x = g_dptLeftR.x = g_dptLeftG.x = g_dptLeftB.x = -1;
		g_dptMid.x = g_dptMidR.x = g_dptMidG.x = g_dptMidB.x = -1;
		g_dptRight.x = g_dptRightR.x = g_dptRightG.x = g_dptRightB.x = -1;
		g_dptEnd.x = g_dptEndR.x = g_dptEndG.x = g_dptEndB.x = -1;
		g_dptLeftExt.x = g_dptMidLeft.x = g_dptMidRight.x = g_dptRightExt.x = -1; // Extend
	}

	m_nTargetTableGammaIndexOld = 0;
	m_bRefresh = TRUE;
	m_bRefPanelOrgCurve = FALSE;
	m_bNeedRefreshAfterLoadSetting = FALSE;
	m_nTargetCTRefType = CT_REF_TYPE_MANUAL_GAMMA;
	m_bEnableSCurveOnTimePreview = FALSE;

	InitialQueue();
}

CTargetDlg::~CTargetDlg()
{
	RemoveAllQueue();
}


void CTargetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTargetDlg)
	DDX_Control(pDX, IDC_LIST_TARGET_TABLE, m_ctrlListTargetTable);
	DDX_Text(pDX, IDC_EDIT_DAYLIGHT_T, m_strDayLightT);
	DDX_Text(pDX, IDC_EDIT_DAYLIGHT_X, m_strDayLightX);
	DDX_Text(pDX, IDC_EDIT_DAYLIGHT_Y, m_strDayLightY);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTargetDlg, CDialog)
	//{{AFX_MSG_MAP(CTargetDlg)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_RADIO_S_TYPE_SPLINE1, OnRadioSelectCurveType)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_RENEW, OnReNewGamma)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_SAVE_GAMMA, OnSaveGamma)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_TARGET_TABLE, OnItemchangedListTargetTable)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_XY_MAX, OnSpinXyMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_XY_MIN, OnSpinXyMin)
	ON_EN_SETFOCUS(IDC_EDIT_DAYLIGHT_T, OnSetfocusEditDaylightT)
	ON_EN_SETFOCUS(IDC_EDIT_DAYLIGHT_X, OnSetfocusEditDaylightXY)
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	ON_BN_CLICKED(IDC_RADIO_S_TYPE_BEZIER, OnRadioSelectCurveType)
	ON_BN_CLICKED(IDC_RADIO_S_TYPE_SPLINE2, OnRadioSelectCurveType)
	ON_EN_SETFOCUS(IDC_EDIT_DAYLIGHT_Y, OnSetfocusEditDaylightXY)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTargetDlg message handlers

BOOL CTargetDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_dlgSCurve.Create(IDD_DIALOG_SCURVE, this);

	GetDlgItem(IDC_S_CURVE)->GetWindowRect(&m_rectSCurve);
	this->ScreenToClient(&m_rectSCurve);
	GetDlgItem(IDC_GAMMA_CURVE)->GetWindowRect(&m_rectGammaCurve);
	this->ScreenToClient(&m_rectGammaCurve);
	GetDlgItem(IDC_TARGET_LV_CURVE)->GetWindowRect(&m_rectTargetLv);
	this->ScreenToClient(&m_rectTargetLv);
	GetDlgItem(IDC_TARGET_XY_CURVE)->GetWindowRect(&m_rectTargetxy);
	this->ScreenToClient(&m_rectTargetxy);

	CreateTargetTable();
	DrawMemDC();

	((CButton*)GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);
	((CButton*)m_dlgSCurve.GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);
	((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(g_bAutoTargetLv);
	((CButton*)GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(m_bEnableSCurveOnTimePreview);
	((CButton*)m_dlgSCurve.GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(m_bEnableSCurveOnTimePreview);

	if (m_bNeedRefreshAfterLoadSetting) 
	{
		if (g_nLoadLvType == SELECT_TYPE_LV_TABLE)
		{
			SetTargetLvUseTable();
		}
		
		// Extend
		if (g_nSPointExtend > 1) m_bExtendPointAdv = TRUE;
		else m_bExtendPointAdv = FALSE;
		AddQueue();
		
		m_bNeedRefreshAfterLoadSetting = FALSE;
	}

	SetQueBtn();
	int nID = ((CVE_DATA*)m_CveDataList.GetAt(m_CveDataList.FindIndex(m_nCurQueSel)))->nID;
	SetDlgItemInt(IDC_STATIC_DO_ID, nID);
	m_dlgSCurve.SetDlgItemInt(IDC_STATIC_DO_ID, nID);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CTargetDlg::SetTargetLvItems(int nLoadType) 
{
	if (nLoadType == SELECT_TYPE_LV_CURVE)
	{
		GetDlgItem(IDC_STATIC_POWER_FACTOR)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_POWER_FACTOR)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_POWER_FACTOR)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_POWER_FACTOR)->ShowWindow(SW_SHOW);

//		GetDlgItem(IDC_STATIC_CONTRAST_RATIO)->EnableWindow(TRUE);
//		GetDlgItem(IDC_STATIC_CONTRAST_RATIO)->ShowWindow(SW_SHOW);

//		GetDlgItem(IDC_EDIT_CONTRAST_RATIO)->EnableWindow(TRUE);
//		GetDlgItem(IDC_EDIT_CONTRAST_RATIO)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_GROUP_S_TYPE)->EnableWindow(TRUE);
		GetDlgItem(IDC_GROUP_S_TYPE)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1)->EnableWindow(TRUE);
		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2)->EnableWindow(TRUE);
		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_RADIO_S_TYPE_BEZIER)->EnableWindow(TRUE);
		GetDlgItem(IDC_RADIO_S_TYPE_BEZIER)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_CHECK_POINT_EXT)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK_POINT_EXT)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_RADIO_S_CT_MANUAL_GAMMA)->EnableWindow(m_bEnableSCurveOnTimePreview);
		GetDlgItem(IDC_RADIO_S_CT_TARGET_XY)->EnableWindow(m_bEnableSCurveOnTimePreview);
		GetDlgItem(IDC_BTN_RENEW)->EnableWindow(m_bEnableSCurveOnTimePreview);
		GetDlgItem(IDC_BTN_SAVE_GAMMA)->EnableWindow(m_bEnableSCurveOnTimePreview);

		GetDlgItem(IDC_STATIC_TARGET_LV_TABLE)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_TARGET_LV_TABLE)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_LIST_TARGET_TABLE)->EnableWindow(FALSE);
		GetDlgItem(IDC_LIST_TARGET_TABLE)->ShowWindow(SW_HIDE);

		SetRadioCurve(g_nSCurveType);

		SetEditDoubleText(IDC_EDIT_POWER_FACTOR, g_dPowerFactor);
		SetEditDoubleText(IDC_EDIT_CONTRAST_RATIO, g_dContrastRatio);
	}
	else if (nLoadType == SELECT_TYPE_LV_TABLE)
	{
		GetDlgItem(IDC_STATIC_POWER_FACTOR)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_POWER_FACTOR)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_POWER_FACTOR)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_POWER_FACTOR)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_CONTRAST_RATIO)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_CONTRAST_RATIO)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_CONTRAST_RATIO)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_CONTRAST_RATIO)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_GROUP_S_TYPE)->EnableWindow(FALSE);
		GetDlgItem(IDC_GROUP_S_TYPE)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1)->EnableWindow(FALSE);
		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2)->EnableWindow(FALSE);
		GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_RADIO_S_TYPE_BEZIER)->EnableWindow(FALSE);
		GetDlgItem(IDC_RADIO_S_TYPE_BEZIER)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_CHECK_POINT_EXT)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK_POINT_EXT)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_RADIO_S_CT_TARGET_XY)->EnableWindow(m_bEnableSCurveOnTimePreview);
		GetDlgItem(IDC_BTN_RENEW)->EnableWindow(m_bEnableSCurveOnTimePreview);
		GetDlgItem(IDC_BTN_SAVE_GAMMA)->EnableWindow(m_bEnableSCurveOnTimePreview);

		GetDlgItem(IDC_RADIO_S_CT_MANUAL_GAMMA)->EnableWindow(FALSE);

		GetDlgItem(IDC_STATIC_TARGET_LV_TABLE)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_TARGET_LV_TABLE)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_LIST_TARGET_TABLE)->EnableWindow(TRUE);
		GetDlgItem(IDC_LIST_TARGET_TABLE)->ShowWindow(SW_SHOW);

		if (m_ctrlListTargetTable.m_bModified)
		{
			if (m_ctrlListTargetTable.m_nSubItem == 0)
				g_dptTargetTable[m_ctrlListTargetTable.m_nItem].x = m_ctrlListTargetTable.m_dItemValue;
			else if (m_ctrlListTargetTable.m_nSubItem == 1)
				g_dptTargetTable[m_ctrlListTargetTable.m_nItem].y = m_ctrlListTargetTable.m_dItemValue;
			m_ctrlListTargetTable.m_bModified = FALSE;

			for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++) g_pcmTarget[i].dY = -1;
			for (int j = 0; j < g_nLvTotal; j++)
			{
				g_pcmTarget[(int)g_dptTargetTable[j].x].dY = g_dptTargetTable[j].y;
			}
			m_nTargetTableGammaIndex = (int)g_dptTargetTable[m_ctrlListTargetTable.m_nItem].x;
			if (g_nLvTotal < GAMMA_LEVEL_TOTAL) TargetLvSPline(g_pcmTarget);
		}
		SetTargetTableText();
	}
}


void CTargetDlg::SetTargetXYItems(int nLoadType) 
{
	char szText[32];

	sprintf(szText, "%.2lf", g_dXYMax);
	SetDlgItemText(IDC_STATIC_XY_MAX, szText);
	sprintf(szText, "%.2lf", g_dXYMin);
	SetDlgItemText(IDC_STATIC_XY_MIN, szText);

	((CButton*)GetDlgItem(IDC_RADIO_S_CT_MANUAL_GAMMA))->SetCheck(CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType);
	((CButton*)GetDlgItem(IDC_RADIO_S_CT_TARGET_XY))->SetCheck(CT_REF_TYPE_TARGET_XY == m_nTargetCTRefType);

	if (SELECT_TYPE_XY_CURVE == nLoadType && 
		!(m_bEnableSCurveOnTimePreview && CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType))
	{
		// Add by Ren begin
		GetDlgItem(IDC_STATIC_ALPHA_XY)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_ALPHA_XY)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_ALPHA_XY_DARK)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_ALPHA_XY_DARK)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_ALPHA_XY_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_ALPHA_XY_LIGHT)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_ALPHA_XY_MAX_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_ALPHA_XY_MAX_LIGHT)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_ALPHA_XY_DARK)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_ALPHA_XY_DARK)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_ALPHA_XY_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_ALPHA_XY_LIGHT)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_ALPHA_XY_MAX_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_ALPHA_XY_MAX_LIGHT)->ShowWindow(SW_SHOW);
		// Add by Ren end

		GetDlgItem(IDC_STATIC_DARK)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_DARK_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK_X)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_DARK_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_DARK_X)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_DARK_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK_Y)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_DARK_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_DARK_Y)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_DARK_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK_T)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_DARK_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_DARK_T)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_BEFORE_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_BEFORE_STEP)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_BEFORE_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_BEFORE_STEP)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_BEFORE_TOTAL)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_BEFORE_TOTAL)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT_X)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LIGHT_X)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT_Y)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LIGHT_Y)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT_T)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LIGHT_T)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_AFTER_STEP)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_AFTER_STEP)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_AFTER_TOTAL)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_AFTER_TOTAL)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_MAX_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_X)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_Y)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_T)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_T)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_STEP)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_TOTAL)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_TOTAL)->ShowWindow(SW_SHOW);

		// Add by Ren begin
		SetEditDoubleText(IDC_EDIT_ALPHA_XY_DARK, g_dAlphaXYDark);
		SetEditDoubleText(IDC_EDIT_ALPHA_XY_LIGHT, g_dAlphaXYLight);
		SetEditDoubleText(IDC_EDIT_ALPHA_XY_MAX_LIGHT, g_dAlphaXYMaxLight);
		// Add by Ren end

		SetEditDoubleText(IDC_EDIT_DARK_X, g_dDarkX);
		SetEditDoubleText(IDC_EDIT_DARK_Y, g_dDarkY);

		_itoa(g_nIntervalBefore, szText, 10);
		SetDlgItemText(IDC_EDIT_BEFORE_STEP, szText);

		SetEditDoubleText(IDC_EDIT_LIGHT_X, g_dLightX);
		SetEditDoubleText(IDC_EDIT_LIGHT_Y, g_dLightY);

		_itoa(g_nIntervalAfter, szText, 10);
		SetDlgItemText(IDC_EDIT_AFTER_STEP, szText);

		SetEditDoubleText(IDC_EDIT_MAX_LIGHT_X, g_dMaxLightX);
		SetEditDoubleText(IDC_EDIT_MAX_LIGHT_Y, g_dMaxLightY);

		_itoa(g_nIntervalMaxLightAfter, szText, 10);
		SetDlgItemText(IDC_EDIT_MAX_LIGHT_AFTER_STEP, szText);

		SetTargetColorTemp(g_pcmTarget);
	}
	else if (nLoadType == SELECT_TYPE_XY_TABLE || 
		(m_bEnableSCurveOnTimePreview && CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType))
	{
		// Add by Ren begin
		GetDlgItem(IDC_STATIC_ALPHA_XY)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_ALPHA_XY)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_ALPHA_XY_DARK)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_ALPHA_XY_DARK)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_ALPHA_XY_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_ALPHA_XY_LIGHT)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_ALPHA_XY_MAX_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_ALPHA_XY_MAX_LIGHT)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_ALPHA_XY_DARK)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_ALPHA_XY_DARK)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_ALPHA_XY_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_ALPHA_XY_LIGHT)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_ALPHA_XY_MAX_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_ALPHA_XY_MAX_LIGHT)->ShowWindow(SW_HIDE);
		// Add by Ren end

		GetDlgItem(IDC_STATIC_DARK)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_DARK_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK_X)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_DARK_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_DARK_X)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_DARK_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK_Y)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_DARK_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_DARK_Y)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_DARK_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK_T)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_DARK_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_DARK_T)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_BEFORE_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_BEFORE_STEP)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_BEFORE_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_BEFORE_STEP)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_BEFORE_TOTAL)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_BEFORE_TOTAL)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT_X)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LIGHT_X)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT_Y)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LIGHT_Y)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT_T)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LIGHT_T)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_AFTER_STEP)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_AFTER_STEP)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_AFTER_TOTAL)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_AFTER_TOTAL)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_MAX_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_X)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_Y)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_T)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_T)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_STEP)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_TOTAL)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_TOTAL)->ShowWindow(SW_HIDE);
	}
}

void CTargetDlg::SetRadioCurve(int nCurveType)
{
	if (nCurveType == SELECT_TYPE_CURVE_SPLINE1)
	{
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->SetCheck(0);

		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->SetCheck(1);
		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->SetCheck(0);
		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->SetCheck(0);
		
	}
	else if (nCurveType == SELECT_TYPE_CURVE_SPLINE2)
	{
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->SetCheck(0);

		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->SetCheck(0);
		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->SetCheck(1);
		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->SetCheck(0);
	}
	else if (nCurveType == SELECT_TYPE_CURVE_BEZIER)
	{
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->SetCheck(1);

		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->SetCheck(0);
		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->SetCheck(0);
		((CButton*)m_dlgSCurve.GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->SetCheck(1);
	}
}

BOOL CTargetDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	int nIndex = 0;

	switch (wNotify)
	{
		case EN_CHANGE:
			// Add by Ren begin
			if (nCtrlID == IDC_EDIT_ALPHA_XY_DARK)
			{
				GetDlgItemText(IDC_EDIT_ALPHA_XY_DARK, szText, 32);
				g_dAlphaXYDark = atof(szText);

				if (GetDlgItem(IDC_EDIT_ALPHA_XY_DARK)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);
			}
			else if (nCtrlID == IDC_EDIT_ALPHA_XY_LIGHT)
			{
				GetDlgItemText(IDC_EDIT_ALPHA_XY_LIGHT, szText, 32);
				g_dAlphaXYLight = atof(szText);

				if (GetDlgItem(IDC_EDIT_ALPHA_XY_LIGHT)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);
			}
			else if (nCtrlID == IDC_EDIT_ALPHA_XY_MAX_LIGHT)
			{
				GetDlgItemText(IDC_EDIT_ALPHA_XY_MAX_LIGHT, szText, 32);
				g_dAlphaXYMaxLight = atof(szText);

				if (GetDlgItem(IDC_EDIT_ALPHA_XY_MAX_LIGHT)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);
			}
			// Add by Ren end
			else if (nCtrlID == IDC_EDIT_MAX_LIGHT_X)
			{
				GetDlgItemText(IDC_EDIT_MAX_LIGHT_X, szText, 32);
				g_dMaxLightX = atof(szText);

				if (GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);

				double T = CalcColorTemp(g_dMaxLightX, g_dMaxLightY);
				if (T < 0) SetDlgItemText(IDC_EDIT_MAX_LIGHT_T, "");
				else if (T > 25000) SetDlgItemText(IDC_EDIT_MAX_LIGHT_T, ">25000");
				else if (T < 2000) SetDlgItemText(IDC_EDIT_MAX_LIGHT_T, "<2000");
				else SetEditDoubleText(IDC_EDIT_MAX_LIGHT_T, T);
			}
			else if (nCtrlID == IDC_EDIT_MAX_LIGHT_Y)
			{
				GetDlgItemText(IDC_EDIT_MAX_LIGHT_Y, szText, 32);
				g_dMaxLightY = atof(szText);

				if (GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);

				double T = CalcColorTemp(g_dMaxLightX, g_dMaxLightY);
				if (T < 0) SetDlgItemText(IDC_EDIT_MAX_LIGHT_T, "");
				else if (T > 25000) SetDlgItemText(IDC_EDIT_MAX_LIGHT_T, ">25000");
				else if (T < 2000) SetDlgItemText(IDC_EDIT_MAX_LIGHT_T, "<2000");
				else SetEditDoubleText(IDC_EDIT_MAX_LIGHT_T, T);
			}
			else if (nCtrlID == IDC_EDIT_MAX_LIGHT_AFTER_STEP)
			{
				GetDlgItemText(IDC_EDIT_MAX_LIGHT_AFTER_STEP, szText, 32);
				g_nIntervalMaxLightAfter = atoi(szText);

				if (GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);
			}
			else if (nCtrlID == IDC_EDIT_LIGHT_X)
			{
				GetDlgItemText(IDC_EDIT_LIGHT_X, szText, 32);
				g_dLightX = atof(szText);

				if (GetDlgItem(IDC_EDIT_LIGHT_X)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);

				double T = CalcColorTemp(g_dLightX, g_dLightY);
				if (T < 0) SetDlgItemText(IDC_EDIT_LIGHT_T, "");
				else if (T > 25000) SetDlgItemText(IDC_EDIT_LIGHT_T, ">25000");
				else if (T < 2000) SetDlgItemText(IDC_EDIT_LIGHT_T, "<2000");
				else SetEditDoubleText(IDC_EDIT_LIGHT_T, T);
			}
			else if (nCtrlID == IDC_EDIT_LIGHT_Y)
			{
				GetDlgItemText(IDC_EDIT_LIGHT_Y, szText, 32);
				g_dLightY = atof(szText);

				if (GetDlgItem(IDC_EDIT_LIGHT_Y)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);

				double T = CalcColorTemp(g_dLightX, g_dLightY);
				if (T < 0) SetDlgItemText(IDC_EDIT_LIGHT_T, "");
				else if (T > 25000) SetDlgItemText(IDC_EDIT_LIGHT_T, ">25000");
				else if (T < 2000) SetDlgItemText(IDC_EDIT_LIGHT_T, "<2000");
				else SetEditDoubleText(IDC_EDIT_LIGHT_T, T);
			}
			else if (nCtrlID == IDC_EDIT_AFTER_STEP)
			{
				GetDlgItemText(IDC_EDIT_AFTER_STEP, szText, 32);
				g_nIntervalAfter = atoi(szText);

				if (GetDlgItem(IDC_EDIT_AFTER_STEP)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);
			}
			else if (nCtrlID == IDC_EDIT_DARK_X)
			{
				GetDlgItemText(IDC_EDIT_DARK_X, szText, 32);
				g_dDarkX = atof(szText);

				if (GetDlgItem(IDC_EDIT_DARK_X)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);

				double T = CalcColorTemp(g_dDarkX, g_dDarkY);
				if (T < 0) SetDlgItemText(IDC_EDIT_DARK_T, "");
				else if (T > 25000) SetDlgItemText(IDC_EDIT_DARK_T, ">25000");
				else if (T < 2000) SetDlgItemText(IDC_EDIT_DARK_T, "<2000");
				else SetEditDoubleText(IDC_EDIT_DARK_T, T);
			}
			else if (nCtrlID == IDC_EDIT_DARK_Y)
			{
				GetDlgItemText(IDC_EDIT_DARK_Y, szText, 32);
				g_dDarkY = atof(szText);

				if (GetDlgItem(IDC_EDIT_DARK_Y)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);

				double T = CalcColorTemp(g_dDarkX, g_dDarkY);
				if (T < 0) SetDlgItemText(IDC_EDIT_DARK_T, "");
				else if (T > 25000) SetDlgItemText(IDC_EDIT_DARK_T, ">25000");
				else if (T < 2000) SetDlgItemText(IDC_EDIT_DARK_T, "<2000");
				else SetEditDoubleText(IDC_EDIT_DARK_T, T);
			}
			else if (nCtrlID == IDC_EDIT_BEFORE_STEP)
			{
				GetDlgItemText(IDC_EDIT_BEFORE_STEP, szText, 32);
				g_nIntervalBefore = atoi(szText);

				if (GetDlgItem(IDC_EDIT_BEFORE_STEP)->IsWindowEnabled())
					SetTargetColorTemp(g_pcmTarget);
			}
			else if (nCtrlID == IDC_EDIT_POWER_FACTOR)
			{
				GetDlgItemText(IDC_EDIT_POWER_FACTOR, szText, 32);
				g_dPowerFactor = atof(szText);
				DrawMemDC(); // Add by Ren
			}
			else if (nCtrlID == IDC_EDIT_CONTRAST_RATIO)
			{
				GetDlgItemText(IDC_EDIT_CONTRAST_RATIO, szText, 32);
				g_dContrastRatio = atof(szText);
			}
			else if (nCtrlID == IDC_EDIT_DAYLIGHT_T)
			{
				if (m_bCalcXY)
				{
					GetDlgItemText(IDC_EDIT_DAYLIGHT_T, szText, 32);
					long double T = atof(szText);
					long double x, y;
					if (T > 7000 && T <= 25000)
					{
						 x = -2.0064*1000000000/(T*T*T) + 1901800/(T*T) + 247.48/T + 0.23704;
					}
					else if (T >= 4000 && T <= 7000)
					{
						x = -4.607*1000000000/(T*T*T) + 2967800/(T*T) + 99.11/T + 0.244063;
					}
					y = -3*x*x + 2.87*x - 0.275;
					if (T > 25000 || T < 4000)
					{
						SetDlgItemText(IDC_EDIT_DAYLIGHT_X, "");
						SetDlgItemText(IDC_EDIT_DAYLIGHT_Y, "");
					}
					else
					{
						double xd = (double)x;
						double yd = (double)y;
						SetEditDoubleText(IDC_EDIT_DAYLIGHT_X, xd);
						SetEditDoubleText(IDC_EDIT_DAYLIGHT_Y, yd);
					}
				}
			}
			else if (nCtrlID == IDC_EDIT_DAYLIGHT_X || nCtrlID == IDC_EDIT_DAYLIGHT_Y)
			{
				if (!m_bCalcXY)
				{
					GetDlgItemText(IDC_EDIT_DAYLIGHT_X, szText, 32);
					double dDarkX = atof(szText);
					GetDlgItemText(IDC_EDIT_DAYLIGHT_Y, szText, 32);
					double dDarkY = atof(szText);

					double T = CalcColorTemp(dDarkX, dDarkY);
					if (T < 0) SetDlgItemText(IDC_EDIT_DAYLIGHT_T, "");
					else if (T > 25000) SetDlgItemText(IDC_EDIT_DAYLIGHT_T, ">25000");
					else if (T < 2000) SetDlgItemText(IDC_EDIT_DAYLIGHT_T, "<2000");
					else SetEditDoubleText(IDC_EDIT_DAYLIGHT_T, T);
				}
			}
			break;

		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_TARGET_LV_AUTO)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->GetCheck())
				{
					g_bAutoTargetLv = 1;
				}
				else 
				{
					g_bAutoTargetLv = 0;
				}
			}
			else if (nCtrlID == IDC_CHECK_SCURVE_ON_TIME)
			{
				 m_bEnableSCurveOnTimePreview = ((CButton*)GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->GetCheck();
				((CButton*)m_dlgSCurve.GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(m_bEnableSCurveOnTimePreview);
				if (!m_bEnableSCurveOnTimePreview)
				{
					g_nSCurveColor = SELECT_COLOR_WHITE;	
					m_bRefPanelOrgCurve = FALSE;
				}
				else
				{
					if (g_nLoadLvType == SELECT_TYPE_LV_TABLE)
					{
						g_nSCurveColor = SELECT_COLOR_WHITE;
						m_nTargetCTRefType = CT_REF_TYPE_TARGET_XY;
						Invalidate(FALSE);
						m_bRefPanelOrgCurve = FALSE;
						m_dlgSCurve.Invalidate(FALSE);
					}
				}
				Invalidate(FALSE);
				m_dlgSCurve.Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_RADIO_S_CT_MANUAL_GAMMA)
			{				
				Invalidate(FALSE);
				m_nTargetCTRefType = CT_REF_TYPE_MANUAL_GAMMA;
				m_dlgSCurve.Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_RADIO_S_CT_TARGET_XY)
			{
				g_nSCurveColor = SELECT_COLOR_WHITE;
				m_nTargetCTRefType = CT_REF_TYPE_TARGET_XY;
				Invalidate(FALSE);
				m_bRefPanelOrgCurve = FALSE;
				m_dlgSCurve.Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_CHECK_POINT_EXT)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_POINT_EXT))->GetCheck())
				{
					if (m_bExtendPointAdv)
						g_nSPointExtend = 2;
					else
						g_nSPointExtend = 1;
				}
				else
				{
					g_nSPointExtend = 0;
				}
				Invalidate(FALSE);
				((CButton*)m_dlgSCurve.GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);
				m_dlgSCurve.Invalidate(FALSE);
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}


void CTargetDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	SetTargetLvItems(g_nLoadLvType);
	SetTargetXYItems(g_nLoadxyType);

	DrawSCurve(g_nLoadLvType);
	m_dlgSCurve.DrawSCurve(g_nLoadLvType);
	DrawGammaCurve(g_nLoadLvType);
	DrawTargetLvCurve(g_nLoadLvType);
	DrawTargetxyCurve();

	// Do not call CDialog::OnPaint() for painting messages
}


void CTargetDlg::SetEditDoubleText(int nCtrlID, double dValue) 
{
	char szText[32];

	_gcvt(dValue, 5, szText);

	if (strrchr(szText, '.') - szText == (int)strlen(szText) - 1) // Remove "." if integer
		strtok(szText, "."); // Will update original text

	SetDlgItemText(nCtrlID, szText);
}


void CTargetDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	DPOINT m_dptStartTemp, m_dptLeftTemp, m_dptMidTemp, m_dptRightTemp, m_dptEndTemp;
	DPOINT m_dptLeftExtTemp, m_dptMidLeftTemp, m_dptMidRightTemp, m_dptRightExtTemp; // Extend
	int nTolerance=30;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);

	if (m_rectSCurve.PtInRect(point))
	{
		if (g_nSCurveColor == SELECT_COLOR_WHITE)
		{
			m_dptStartTemp.x = m_dptStart.x;
			m_dptStartTemp.y = m_dptStart.y;
			m_dptLeftTemp.x = m_dptLeft.x;
			m_dptLeftTemp.y = m_dptLeft.y;
			m_dptMidTemp.x = m_dptMid.x;
			m_dptMidTemp.y = m_dptMid.y;
			m_dptRightTemp.x = m_dptRight.x;
			m_dptRightTemp.y = m_dptRight.y;
			m_dptEndTemp.x = m_dptEnd.x;
			m_dptEndTemp.y = m_dptEnd.y;

			// Extend
			m_dptLeftExtTemp.x = m_dptLeftExt.x;
			m_dptLeftExtTemp.y = m_dptLeftExt.y;
			m_dptMidLeftTemp.x = m_dptMidLeft.x;
			m_dptMidLeftTemp.y = m_dptMidLeft.y;
			m_dptMidRightTemp.x = m_dptMidRight.x;
			m_dptMidRightTemp.y = m_dptMidRight.y;
			m_dptRightExtTemp.x = m_dptRightExt.x;
			m_dptRightExtTemp.y = m_dptRightExt.y;
		}
		else if (g_nSCurveColor == SELECT_COLOR_RED)
		{
			m_dptStartTemp.x = m_dptStartR.x;
			m_dptStartTemp.y = m_dptStartR.y;
			m_dptLeftTemp.x = m_dptLeftR.x;
			m_dptLeftTemp.y = m_dptLeftR.y;
			m_dptMidTemp.x = m_dptMidR.x;
			m_dptMidTemp.y = m_dptMidR.y;
			m_dptRightTemp.x = m_dptRightR.x;
			m_dptRightTemp.y = m_dptRightR.y;
			m_dptEndTemp.x = m_dptEndR.x;
			m_dptEndTemp.y = m_dptEndR.y;
		}
		else if (g_nSCurveColor == SELECT_COLOR_GREEN)
		{
			m_dptStartTemp.x = m_dptStartG.x;
			m_dptStartTemp.y = m_dptStartG.y;
			m_dptLeftTemp.x = m_dptLeftG.x;
			m_dptLeftTemp.y = m_dptLeftG.y;
			m_dptMidTemp.x = m_dptMidG.x;
			m_dptMidTemp.y = m_dptMidG.y;
			m_dptRightTemp.x = m_dptRightG.x;
			m_dptRightTemp.y = m_dptRightG.y;
			m_dptEndTemp.x = m_dptEndG.x;
			m_dptEndTemp.y = m_dptEndG.y;
		}
		else if (g_nSCurveColor == SELECT_COLOR_BLUE)
		{
			m_dptStartTemp.x = m_dptStartB.x;
			m_dptStartTemp.y = m_dptStartB.y;
			m_dptLeftTemp.x = m_dptLeftB.x;
			m_dptLeftTemp.y = m_dptLeftB.y;
			m_dptMidTemp.x = m_dptMidB.x;
			m_dptMidTemp.y = m_dptMidB.y;
			m_dptRightTemp.x = m_dptRightB.x;
			m_dptRightTemp.y = m_dptRightB.y;
			m_dptEndTemp.x = m_dptEndB.x;
			m_dptEndTemp.y = m_dptEndB.y;
		}

		if (dpoint.x > m_dptStartTemp.x-nTolerance && dpoint.x < m_dptStartTemp.x+nTolerance && dpoint.y > m_dptStartTemp.y-nTolerance && dpoint.y < m_dptStartTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_START)
			{
				g_nSPointType = SELECT_TYPE_S_START;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptLeftExtTemp.x-nTolerance && dpoint.x < m_dptLeftExtTemp.x+nTolerance && dpoint.y > m_dptLeftExtTemp.y-nTolerance && dpoint.y < m_dptLeftExtTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_LEFT_EXT && g_nSPointExtend > 0)
			{
				g_nSPointType = SELECT_TYPE_S_LEFT_EXT;
				return;
			}
		}
		else if (dpoint.x > m_dptLeftTemp.x-nTolerance && dpoint.x < m_dptLeftTemp.x+nTolerance && dpoint.y > m_dptLeftTemp.y-nTolerance && dpoint.y < m_dptLeftTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_LEFT)
			{
				g_nSPointType = SELECT_TYPE_S_LEFT;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptMidLeftTemp.x-nTolerance && dpoint.x < m_dptMidLeftTemp.x+nTolerance && dpoint.y > m_dptMidLeftTemp.y-nTolerance && dpoint.y < m_dptMidLeftTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_MID_LEFT && g_nSPointExtend > 1)
			{
				g_nSPointType = SELECT_TYPE_S_MID_LEFT;
				return;
			}
		}
		else if (dpoint.x > m_dptMidTemp.x-nTolerance && dpoint.x < m_dptMidTemp.x+nTolerance && dpoint.y > m_dptMidTemp.y-nTolerance && dpoint.y < m_dptMidTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_MID)
			{
				g_nSPointType = SELECT_TYPE_S_MID;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptMidRightTemp.x-nTolerance && dpoint.x < m_dptMidRightTemp.x+nTolerance && dpoint.y > m_dptMidRightTemp.y-nTolerance && dpoint.y < m_dptMidRightTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_MID_RIGHT && g_nSPointExtend > 1)
			{
				g_nSPointType = SELECT_TYPE_S_MID_RIGHT;
				return;
			}
		}
		else if (dpoint.x > m_dptRightTemp.x-nTolerance && dpoint.x < m_dptRightTemp.x+nTolerance && dpoint.y > m_dptRightTemp.y-nTolerance && dpoint.y < m_dptRightTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_RIGHT)
			{
				g_nSPointType = SELECT_TYPE_S_RIGHT;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptRightExtTemp.x-nTolerance && dpoint.x < m_dptRightExtTemp.x+nTolerance && dpoint.y > m_dptRightExtTemp.y-nTolerance && dpoint.y < m_dptRightExtTemp.y+nTolerance  && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_RIGHT_EXT && g_nSPointExtend > 0)
			{
				g_nSPointType = SELECT_TYPE_S_RIGHT_EXT;
				return;
			}
		}
		else if (dpoint.x > m_dptEndTemp.x-nTolerance && dpoint.x < m_dptEndTemp.x+nTolerance && dpoint.y > m_dptEndTemp.y-nTolerance && dpoint.y < m_dptEndTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_END)
			{
				g_nSPointType = SELECT_TYPE_S_END;
				return;
			}
		}
	}

	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		if ((m_rectSCurve.PtInRect(point)) && ((dpoint.x <= g_nPatternLevel) && (dpoint.y <= g_nPatternLevel))) // S-curve
		{
			// Extend
			if (g_nSPointType == SELECT_TYPE_S_LEFT_EXT)
			{
				if ((dpoint.x > m_dptLeftTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{	
//					AfxMessageBox("Left point should be in the left of mid point, please choose again!");
					return;
				}
				else
					TransferValuePoint(&m_dptLeftExtTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			if (g_nSPointType == SELECT_TYPE_S_LEFT)
			{
				if (((dpoint.x < m_dptLeftExtTemp.x+1) || (dpoint.x > m_dptMidLeftTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{	
//					AfxMessageBox("Left point should be in the left of mid point, please choose again!");
					return;
				}
				else
					TransferValuePoint(&m_dptLeftTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			// Extend
			else if (g_nSPointType == SELECT_TYPE_S_MID_LEFT)
			{
				if (((dpoint.x < m_dptLeftTemp.x+1) || (dpoint.x > m_dptMidTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Mid point should be between left and right point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptMidLeftTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			else if (g_nSPointType == SELECT_TYPE_S_MID)
			{
				if (((dpoint.x < m_dptMidLeftTemp.x+1) || (dpoint.x > m_dptMidRightTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Mid point should be between left and right point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptMidTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			// Extend
			else if (g_nSPointType == SELECT_TYPE_S_MID_RIGHT)
			{
				if (((dpoint.x < m_dptMidTemp.x+1) || (dpoint.x > m_dptRightTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Mid point should be between left and right point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptMidRightTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			else if (g_nSPointType == SELECT_TYPE_S_RIGHT)
			{
				if (((dpoint.x < m_dptMidRightTemp.x+1) || (dpoint.x > m_dptRightExtTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Right point should be in the right of mid point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptRightTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			else if (g_nSPointType == SELECT_TYPE_S_RIGHT_EXT)
			{
				if ((dpoint.x < m_dptRightTemp.x+1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Right point should be in the right of mid point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptRightExtTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}

			if (g_nSCurveColor == SELECT_COLOR_WHITE)
			{
				m_dptStart.x = m_dptStartTemp.x;
				m_dptStart.y = m_dptStartTemp.y;
				m_dptLeft.x = m_dptLeftTemp.x;
				m_dptLeft.y = m_dptLeftTemp.y;
				m_dptMid.x = m_dptMidTemp.x;
				m_dptMid.y = m_dptMidTemp.y;
				m_dptRight.x = m_dptRightTemp.x;
				m_dptRight.y = m_dptRightTemp.y;
				m_dptEnd.x = m_dptEndTemp.x;
				m_dptEnd.y = m_dptEndTemp.y;

				// Extend
				m_dptLeftExt.x = m_dptLeftExtTemp.x;
				m_dptLeftExt.y = m_dptLeftExtTemp.y;
				m_dptMidLeft.x = m_dptMidLeftTemp.x;
				m_dptMidLeft.y = m_dptMidLeftTemp.y;
				m_dptMidRight.x = m_dptMidRightTemp.x;
				m_dptMidRight.y = m_dptMidRightTemp.y;
				m_dptRightExt.x = m_dptRightExtTemp.x;
				m_dptRightExt.y = m_dptRightExtTemp.y;
			}
			else if (g_nSCurveColor == SELECT_COLOR_RED)
			{
				m_dptStartR.x = m_dptStartTemp.x;
				m_dptStartR.y = m_dptStartTemp.y;
				m_dptLeftR.x = m_dptLeftTemp.x;
				m_dptLeftR.y = m_dptLeftTemp.y;
				m_dptMidR.x = m_dptMidTemp.x;
				m_dptMidR.y = m_dptMidTemp.y;
				m_dptRightR.x = m_dptRightTemp.x;
				m_dptRightR.y = m_dptRightTemp.y;
				m_dptEndR.x = m_dptEndTemp.x;
				m_dptEndR.y = m_dptEndTemp.y;
			}
			else if (g_nSCurveColor == SELECT_COLOR_GREEN)
			{
				m_dptStartG.x = m_dptStartTemp.x;
				m_dptStartG.y = m_dptStartTemp.y;
				m_dptLeftG.x = m_dptLeftTemp.x;
				m_dptLeftG.y = m_dptLeftTemp.y;
				m_dptMidG.x = m_dptMidTemp.x;
				m_dptMidG.y = m_dptMidTemp.y;
				m_dptRightG.x = m_dptRightTemp.x;
				m_dptRightG.y = m_dptRightTemp.y;
				m_dptEndG.x = m_dptEndTemp.x;
				m_dptEndG.y = m_dptEndTemp.y;
			}
			else if (g_nSCurveColor == SELECT_COLOR_BLUE)
			{
				m_dptStartB.x = m_dptStartTemp.x;
				m_dptStartB.y = m_dptStartTemp.y;
				m_dptLeftB.x = m_dptLeftTemp.x;
				m_dptLeftB.y = m_dptLeftTemp.y;
				m_dptMidB.x = m_dptMidTemp.x;
				m_dptMidB.y = m_dptMidTemp.y;
				m_dptRightB.x = m_dptRightTemp.x;
				m_dptRightB.y = m_dptRightTemp.y;
				m_dptEndB.x = m_dptEndTemp.x;
				m_dptEndB.y = m_dptEndTemp.y;
			}

			m_bMouseDown = TRUE;

			UpdateGammaIndex();
			DrawSCurve(g_nLoadLvType);
			m_dlgSCurve.DrawSCurve(g_nLoadLvType);
			DrawTargetLvCurve(g_nLoadLvType);
		}
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CTargetDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax,  &point, m_rectSCurve, POINT_TO_VALUE);

	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		if ((m_rectSCurve.PtInRect(point)) && ((dpoint.x <= g_nPatternLevel) && (dpoint.y <= g_nPatternLevel))) // S-curve
		{
			if (m_bMouseDown)
			{
				DPOINT m_dptStartTemp, m_dptLeftTemp, m_dptMidTemp, m_dptRightTemp, m_dptEndTemp;
				DPOINT m_dptLeftExtTemp, m_dptMidLeftTemp, m_dptMidRightTemp, m_dptRightExtTemp; // Extend

				if (g_nSCurveColor == SELECT_COLOR_WHITE)
				{
					m_dptStartTemp.x = m_dptStart.x;
					m_dptStartTemp.y = m_dptStart.y;
					m_dptLeftTemp.x = m_dptLeft.x;
					m_dptLeftTemp.y = m_dptLeft.y;
					m_dptMidTemp.x = m_dptMid.x;
					m_dptMidTemp.y = m_dptMid.y;
					m_dptRightTemp.x = m_dptRight.x;
					m_dptRightTemp.y = m_dptRight.y;
					m_dptEndTemp.x = m_dptEnd.x;
					m_dptEndTemp.y = m_dptEnd.y;

					// Extend
					m_dptLeftExtTemp.x = m_dptLeftExt.x;
					m_dptLeftExtTemp.y = m_dptLeftExt.y;
					m_dptMidLeftTemp.x = m_dptMidLeft.x;
					m_dptMidLeftTemp.y = m_dptMidLeft.y;
					m_dptMidRightTemp.x = m_dptMidRight.x;
					m_dptMidRightTemp.y = m_dptMidRight.y;
					m_dptRightExtTemp.x = m_dptRightExt.x;
					m_dptRightExtTemp.y = m_dptRightExt.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_RED)
				{
					m_dptStartTemp.x = m_dptStartR.x;
					m_dptStartTemp.y = m_dptStartR.y;
					m_dptLeftTemp.x = m_dptLeftR.x;
					m_dptLeftTemp.y = m_dptLeftR.y;
					m_dptMidTemp.x = m_dptMidR.x;
					m_dptMidTemp.y = m_dptMidR.y;
					m_dptRightTemp.x = m_dptRightR.x;
					m_dptRightTemp.y = m_dptRightR.y;
					m_dptEndTemp.x = m_dptEndR.x;
					m_dptEndTemp.y = m_dptEndR.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_GREEN)
				{
					m_dptStartTemp.x = m_dptStartG.x;
					m_dptStartTemp.y = m_dptStartG.y;
					m_dptLeftTemp.x = m_dptLeftG.x;
					m_dptLeftTemp.y = m_dptLeftG.y;
					m_dptMidTemp.x = m_dptMidG.x;
					m_dptMidTemp.y = m_dptMidG.y;
					m_dptRightTemp.x = m_dptRightG.x;
					m_dptRightTemp.y = m_dptRightG.y;
					m_dptEndTemp.x = m_dptEndG.x;
					m_dptEndTemp.y = m_dptEndG.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_BLUE)
				{
					m_dptStartTemp.x = m_dptStartB.x;
					m_dptStartTemp.y = m_dptStartB.y;
					m_dptLeftTemp.x = m_dptLeftB.x;
					m_dptLeftTemp.y = m_dptLeftB.y;
					m_dptMidTemp.x = m_dptMidB.x;
					m_dptMidTemp.y = m_dptMidB.y;
					m_dptRightTemp.x = m_dptRightB.x;
					m_dptRightTemp.y = m_dptRightB.y;
					m_dptEndTemp.x = m_dptEndB.x;
					m_dptEndTemp.y = m_dptEndB.y;
				}

				// Extend
				if (g_nSPointType == SELECT_TYPE_S_LEFT_EXT)
				{
					if (dpoint.x > m_dptLeftTemp.x-1 && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptLeftExtTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				if (g_nSPointType == SELECT_TYPE_S_LEFT)
				{
					if (((dpoint.x < m_dptLeftExtTemp.x+1) || (dpoint.x > m_dptMidLeftTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptLeftTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				// Extend
				else if (g_nSPointType == SELECT_TYPE_S_MID_LEFT)
				{
					if (((dpoint.x < m_dptLeftTemp.x+1) || (dpoint.x > m_dptMidTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptMidLeftTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				else if (g_nSPointType == SELECT_TYPE_S_MID)
				{
					if (((dpoint.x < m_dptMidLeftTemp.x+1) || (dpoint.x > m_dptMidRightTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptMidTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				// Extend
				else if (g_nSPointType == SELECT_TYPE_S_MID_RIGHT)
				{
					if (((dpoint.x < m_dptMidTemp.x+1) || (dpoint.x > m_dptRightTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptMidRightTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				else if (g_nSPointType == SELECT_TYPE_S_RIGHT)
				{
					if (((dpoint.x < m_dptMidRightTemp.x+1) || (dpoint.x > m_dptRightExtTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptRightTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				// Extend
				else if (g_nSPointType == SELECT_TYPE_S_RIGHT_EXT)
				{
					if (dpoint.x < m_dptRightTemp.x+1 && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptRightExtTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				else if (g_nSPointType == SELECT_TYPE_S_START)
				{
					TransferValuePoint(&m_dptStartTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
					m_dptStartTemp.x = 0;
				}
				else if (g_nSPointType == SELECT_TYPE_S_END)
				{
					TransferValuePoint(&m_dptEndTemp, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
					m_dptEndTemp.x = 1023;
				}

				if (g_nSCurveColor == SELECT_COLOR_WHITE)
				{
					m_dptStart.x = m_dptStartTemp.x;
					m_dptStart.y = m_dptStartTemp.y;
					m_dptLeft.x = m_dptLeftTemp.x;
					m_dptLeft.y = m_dptLeftTemp.y;
					m_dptMid.x = m_dptMidTemp.x;
					m_dptMid.y = m_dptMidTemp.y;
					m_dptRight.x = m_dptRightTemp.x;
					m_dptRight.y = m_dptRightTemp.y;
					m_dptEnd.x = m_dptEndTemp.x;
					m_dptEnd.y = m_dptEndTemp.y;

					// Extend
					m_dptLeftExt.x = m_dptLeftExtTemp.x;
					m_dptLeftExt.y = m_dptLeftExtTemp.y;
					m_dptMidLeft.x = m_dptMidLeftTemp.x;
					m_dptMidLeft.y = m_dptMidLeftTemp.y;
					m_dptMidRight.x = m_dptMidRightTemp.x;
					m_dptMidRight.y = m_dptMidRightTemp.y;
					m_dptRightExt.x = m_dptRightExtTemp.x;
					m_dptRightExt.y = m_dptRightExtTemp.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_RED)
				{
					m_dptStartR.x = m_dptStartTemp.x;
					m_dptStartR.y = m_dptStartTemp.y;
					m_dptLeftR.x = m_dptLeftTemp.x;
					m_dptLeftR.y = m_dptLeftTemp.y;
					m_dptMidR.x = m_dptMidTemp.x;
					m_dptMidR.y = m_dptMidTemp.y;
					m_dptRightR.x = m_dptRightTemp.x;
					m_dptRightR.y = m_dptRightTemp.y;
					m_dptEndR.x = m_dptEndTemp.x;
					m_dptEndR.y = m_dptEndTemp.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_GREEN)
				{
					m_dptStartG.x = m_dptStartTemp.x;
					m_dptStartG.y = m_dptStartTemp.y;
					m_dptLeftG.x = m_dptLeftTemp.x;
					m_dptLeftG.y = m_dptLeftTemp.y;
					m_dptMidG.x = m_dptMidTemp.x;
					m_dptMidG.y = m_dptMidTemp.y;
					m_dptRightG.x = m_dptRightTemp.x;
					m_dptRightG.y = m_dptRightTemp.y;
					m_dptEndG.x = m_dptEndTemp.x;
					m_dptEndG.y = m_dptEndTemp.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_BLUE)
				{
					m_dptStartB.x = m_dptStartTemp.x;
					m_dptStartB.y = m_dptStartTemp.y;
					m_dptLeftB.x = m_dptLeftTemp.x;
					m_dptLeftB.y = m_dptLeftTemp.y;
					m_dptMidB.x = m_dptMidTemp.x;
					m_dptMidB.y = m_dptMidTemp.y;
					m_dptRightB.x = m_dptRightTemp.x;
					m_dptRightB.y = m_dptRightTemp.y;
					m_dptEndB.x = m_dptEndTemp.x;
					m_dptEndB.y = m_dptEndTemp.y;
				}

				//CSCurveDlg *m_pSCurve = (CSCurveDlg *)m_pSCurveDlg;
				UpdateGammaIndex();
				DrawSCurve(g_nLoadLvType);
				m_dlgSCurve.DrawSCurve(g_nLoadLvType);
				DrawTargetLvCurve(g_nLoadLvType);
			}
		}
		else
		{
			m_bMouseDown = FALSE;
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}


void CTargetDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);

	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		if ((m_rectSCurve.PtInRect(point)) && ((dpoint.x <= g_nPatternLevel) && (dpoint.y <= g_nPatternLevel))) // S-curve
		{
			//UpdateGammaIndex();
			DrawSCurve(g_nLoadLvType);
			m_dlgSCurve.DrawSCurve(g_nLoadLvType);
			//DrawTargetLvCurve(g_nLoadLvType);
			if (m_bMouseDown) AddQueue();

			m_bMouseDown = FALSE;
		}
	}

	CDialog::OnLButtonUp(nFlags, point);
}


void CTargetDlg::DrawSCurve(int nLoadType)
{
	int i, j;
	CPoint pt;
	DPOINT dptValue;
	BOOL bFindLeft = FALSE, bFindMid = FALSE, bFindRight = FALSE;
	BOOL bFindLeftExt = FALSE, bFindMidLeft = FALSE, bFindMidRight = FALSE, bFindRightExt = FALSE; // Extend
	CRect rect, rectPoint;
	CDC* pDC=GetDlgItem(IDC_S_CURVE)->GetDC();
	GetDlgItem(IDC_S_CURVE)->GetClientRect(&rect);
	CPen *penRGB[4], *penDarkRGB[4];
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penCyanDash(PS_DASH, 1, RGB(0, 255, 255));
	CPen penDarkGreenDash(PS_DASH, 1, RGB(0, 128, 0));
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penDarkGreen(PS_SOLID, 2, RGB(0, 128, 0));
	penDarkRGB[0] = new CPen(PS_SOLID, 2, RGB(128, 128, 128));
	penDarkRGB[1] = new CPen(PS_SOLID, 2, RGB(128, 0, 0));
	penDarkRGB[2] = new CPen(PS_SOLID, 2, RGB(0, 128, 0));
	penDarkRGB[3] = new CPen(PS_SOLID, 2, RGB(0, 0, 128));
	penRGB[0] = new CPen(PS_SOLID, 2, RGB(255, 255, 255));
	penRGB[1] = new CPen(PS_SOLID, 2, RGB(255, 0, 0));
	penRGB[2] = new CPen(PS_SOLID, 2, RGB(0, 255, 0));
	penRGB[3] = new CPen(PS_SOLID, 2, RGB(0, 0, 255));
	CBrush brushBlack(RGB(0, 0, 0));
	CBrush brushWhite(RGB(255, 255, 255));
	CBrush brushDarkGreen(RGB(0, 128, 0));
	CBrush brushGreen(RGB(0, 255, 0));
	CBrush brushCyan(RGB(0, 255, 255));

	// Draw entire region of S-curve 
	CPen* ppenOld;
	CBrush* pbrushOld;

	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGrid, 0, 0, SRCCOPY);

	MemDC.SetBkMode(TRANSPARENT);

	// Draw S-Curve
	if (nLoadType == SELECT_TYPE_LV_CURVE)
	{
		double g_pdGammaIdxSTemp[4][GAMMA_LEVEL_TOTAL];
		int nColorStart, nColorEnd;

		if (g_bIsNeedUpdateGlobalPoints) UpdateGlobalPoints();

		for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		{
			g_pdGammaIdxSTemp[0][i] = g_pdGammaIdxS[i];
			g_pdGammaIdxSTemp[1][i] = g_pdGammaIdxSR[i];
			g_pdGammaIdxSTemp[2][i] = g_pdGammaIdxSG[i];
			g_pdGammaIdxSTemp[3][i] = g_pdGammaIdxSB[i];
		}

		if (g_nSCurveColor == SELECT_COLOR_WHITE)
		{
			nColorStart = 0; nColorEnd = 0;
		}
		else if (g_bSCurveShowRGB)
		{
			nColorStart = 1; nColorEnd = 3;
		}
		else if (g_nSCurveColor == SELECT_COLOR_RED)
		{
			nColorStart = 1; nColorEnd = 1;
		}
		else if (g_nSCurveColor == SELECT_COLOR_GREEN)
		{
			nColorStart = 2; nColorEnd = 2;
		}
		else if (g_nSCurveColor == SELECT_COLOR_BLUE)
		{
			nColorStart = 3; nColorEnd = 3;
		}

		rect.DeflateRect(1, 1);


		for (j = nColorStart; j <= nColorEnd; j++)
		{
			if (j+100 == g_nSCurveColor)
				ppenOld = MemDC.SelectObject(penRGB[j]);
			else
				ppenOld = MemDC.SelectObject(penDarkRGB[j]);


			dptValue.x = 0;
			dptValue.y = g_pdGammaIdxSTemp[j][0];

			TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				dptValue.x = (double)i;
				dptValue.y = g_pdGammaIdxSTemp[j][i];

				TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);

				if (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2)
				{
					// Extend
					if ((i == ROUND(m_dptLeftExt.x)) && !bFindLeft && g_nSPointExtend > 0)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_LEFT_EXT?&brushCyan:&brushDarkGreen);

						bFindLeftExt = TRUE;
					}

					if ((i == ROUND(m_dptLeft.x)) && !bFindLeft)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_LEFT?&brushCyan:&brushDarkGreen);

						bFindLeft = TRUE;
					}

					// Extend
					if ((i == ROUND(m_dptMidLeft.x)) && !bFindMidLeft && g_nSPointExtend > 1)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_MID_LEFT?&brushCyan:&brushDarkGreen);

						bFindMidLeft = TRUE;
					}

					if ((i == ROUND(m_dptMid.x)) && !bFindMid)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_MID?&brushCyan:&brushDarkGreen);

						bFindMid = TRUE;
					}

					// Extend
					if ((i == ROUND(m_dptMidRight.x)) && !bFindMidRight && g_nSPointExtend > 1)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_MID_RIGHT?&brushCyan:&brushDarkGreen);

						bFindMidRight = TRUE;
					}

					if ((i == ROUND(m_dptRight.x)) && !bFindRight)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_RIGHT?&brushCyan:&brushDarkGreen);

						bFindRight = TRUE;
					}

					// Extend
					if ((i == ROUND(m_dptRightExt.x)) && !bFindRightExt && g_nSPointExtend > 0)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_RIGHT_EXT?&brushCyan:&brushDarkGreen);

						bFindRightExt = TRUE;
					}
				}

				if (j+100 == g_nSCurveColor)
				{
					if (i == ROUND(m_dptStart.x) && g_nSPointType == SELECT_TYPE_S_START)
					{
						rectPoint = CRect(pt.x, pt.y, pt.x + 5, pt.y - 5);
						MemDC.FillRect(&rectPoint, &brushCyan);
					}

					if (i == ROUND(m_dptEnd.x) && g_nSPointType == SELECT_TYPE_S_END)
					{
						rectPoint = CRect(pt.x - 5, pt.y + 5, pt.x, pt.y);
						MemDC.FillRect(&rectPoint, &brushCyan);
					}
				}
			}
			MemDC.SelectObject(ppenOld);
		}

		if (g_nSCurveType == SELECT_TYPE_CURVE_BEZIER)
		{
			// Draw Reference Point
			ppenOld = MemDC.SelectObject(&penCyanDash);
			pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

			dptValue.x = 0;
			dptValue.y = g_pdGammaIdxSTemp[g_nSCurveColor-100][0];
			TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			switch (g_nSCurveColor)
			{
			case SELECT_COLOR_WHITE:
				dptValue.x = m_dptLeft.x;
				dptValue.y = m_dptLeft.y;
				break;
			case SELECT_COLOR_RED:
				dptValue.x = m_dptLeftR.x;
				dptValue.y = m_dptLeftR.y;
				break;
			case SELECT_COLOR_GREEN:
				dptValue.x = m_dptLeftG.x;
				dptValue.y = m_dptLeftG.y;
				break;
			case SELECT_COLOR_BLUE:
				dptValue.x = m_dptLeftB.x;
				dptValue.y = m_dptLeftB.y;
				break;
			default:
				;
			}
			TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rect, VALUE_TO_POINT);
			if (g_nSPointType == SELECT_TYPE_S_LEFT) MemDC.SelectObject(&penCyanDash);
			else MemDC.SelectObject(&penDarkGreenDash);
			MemDC.LineTo(pt);
			MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);

			dptValue.x = GAMMA_LEVEL_TOTAL-1;
			dptValue.y = g_pdGammaIdxSTemp[g_nSCurveColor-100][GAMMA_LEVEL_TOTAL-1];
			TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			switch (g_nSCurveColor)
			{
			case SELECT_COLOR_WHITE:
				dptValue.x = m_dptRight.x;
				dptValue.y = m_dptRight.y;
				break;
			case SELECT_COLOR_RED:
				dptValue.x = m_dptRightR.x;
				dptValue.y = m_dptRightR.y;
				break;
			case SELECT_COLOR_GREEN:
				dptValue.x = m_dptRightG.x;
				dptValue.y = m_dptRightG.y;
				break;
			case SELECT_COLOR_BLUE:
				dptValue.x = m_dptRightB.x;
				dptValue.y = m_dptRightB.y;
				break;
			default:
				;
			}
			TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rect, VALUE_TO_POINT);
			if (g_nSPointType == SELECT_TYPE_S_RIGHT) MemDC.SelectObject(&penCyanDash);
			else MemDC.SelectObject(&penDarkGreenDash);
			MemDC.LineTo(pt);
			MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);

			MemDC.SelectObject(pbrushOld);
			MemDC.SelectObject(ppenOld);
		}
	}

	GetDlgItem(IDC_S_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_S_CURVE)->ReleaseDC(pDC);

	for (i = 0; i < 4; i++)
	{
		penRGB[i]->DeleteObject();
		delete penRGB[i];
		penDarkRGB[i]->DeleteObject();
		delete penDarkRGB[i];
	}
}


void CTargetDlg::UpdateGammaIndex()
{
	//int i;

	if (g_nSCurveType == SELECT_TYPE_CURVE_BEZIER) 
	{
		if (g_nSCurveColor == SELECT_COLOR_WHITE)
			BezierCurve(ROUND(m_dptStart.x), ROUND(m_dptStart.y), ROUND(m_dptEnd.x), ROUND(m_dptEnd.y), ROUND(m_dptLeft.x), ROUND(m_dptLeft.y), ROUND(m_dptRight.x), ROUND(m_dptRight.y), g_pdGammaIdxS);
		else if (g_nSCurveColor == SELECT_COLOR_RED)
			BezierCurve(ROUND(m_dptStartR.x), ROUND(m_dptStartR.y), ROUND(m_dptEndR.x), ROUND(m_dptEndR.y), ROUND(m_dptLeftR.x), ROUND(m_dptLeftR.y), ROUND(m_dptRightR.x), ROUND(m_dptRightR.y), g_pdGammaIdxSR);
		else if (g_nSCurveColor == SELECT_COLOR_GREEN)
			BezierCurve(ROUND(m_dptStartG.x), ROUND(m_dptStartG.y), ROUND(m_dptEndG.x), ROUND(m_dptEndG.y), ROUND(m_dptLeftG.x), ROUND(m_dptLeftG.y), ROUND(m_dptRightG.x), ROUND(m_dptRightG.y), g_pdGammaIdxSG);
		else if (g_nSCurveColor == SELECT_COLOR_BLUE)
			BezierCurve(ROUND(m_dptStartB.x), ROUND(m_dptStartB.y), ROUND(m_dptEndB.x), ROUND(m_dptEndB.y), ROUND(m_dptLeftB.x), ROUND(m_dptLeftB.y), ROUND(m_dptRightB.x), ROUND(m_dptRightB.y), g_pdGammaIdxSB);
	}
	else if (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2)
	{
		//SplineCurve2(ROUND(m_dptStart.x), ROUND(m_dptStart.y), ROUND(m_dptLeft.x), ROUND(m_dptLeft.y), ROUND(m_dptMid.x), ROUND(m_dptMid.y), ROUND(m_dptRight.x), ROUND(m_dptRight.y), ROUND(m_dptEnd.x), ROUND(m_dptEnd.y), g_pdGammaIdxS);
		int nSNum;

		if (g_nSPointExtend == 0) nSNum = 5;
		else if (g_nSPointExtend == 1) nSNum = 7;
		else if (g_nSPointExtend == 2) nSNum = 9;
		POINT* nptS = new POINT[nSNum];
		int nIndex = 0;

		nptS[nIndex].x = ROUND(m_dptStart.x);
		nptS[nIndex].y = ROUND(m_dptStart.y);
		nIndex++;
		if (g_nSPointExtend > 0)
		{
			nptS[nIndex].x = ROUND(m_dptLeftExt.x);
			nptS[nIndex].y = ROUND(m_dptLeftExt.y);
			nIndex++;
		}
		nptS[nIndex].x = ROUND(m_dptLeft.x);
		nptS[nIndex].y = ROUND(m_dptLeft.y);
		nIndex++;
		if (g_nSPointExtend > 1)
		{
			nptS[nIndex].x = ROUND(m_dptMidLeft.x);
			nptS[nIndex].y = ROUND(m_dptMidLeft.y);
			nIndex++;
		}
		nptS[nIndex].x = ROUND(m_dptMid.x);
		nptS[nIndex].y = ROUND(m_dptMid.y);
		nIndex++;
		if (g_nSPointExtend > 1)
		{
			nptS[nIndex].x = ROUND(m_dptMidRight.x);
			nptS[nIndex].y = ROUND(m_dptMidRight.y);
			nIndex++;
		}
		nptS[nIndex].x = ROUND(m_dptRight.x);
		nptS[nIndex].y = ROUND(m_dptRight.y);
		nIndex++;
		if (g_nSPointExtend > 0)
		{
			nptS[nIndex].x = ROUND(m_dptRightExt.x);
			nptS[nIndex].y = ROUND(m_dptRightExt.y);
			nIndex++;
		}
		nptS[nIndex].x = ROUND(m_dptEnd.x);
		nptS[nIndex].y = ROUND(m_dptEnd.y);

		if (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1)
			SplineCurve1(nptS, nSNum, g_pdGammaIdxS);
		else
			SplineCurve2(nptS, nSNum, g_pdGammaIdxS);

		if (g_nSPointExtend == 0)
		{
			m_dptLeftExt.x = ROUND(m_dptLeft.x/2);
			m_dptLeftExt.y = g_pdGammaIdxS[(int)m_dptLeftExt.x];
			m_dptMidLeft.x = ROUND((m_dptMid.x+m_dptLeft.x)/2);
			m_dptMidLeft.y = g_pdGammaIdxS[(int)m_dptMidLeft.x];
			m_dptMidRight.x = ROUND((m_dptMid.x+m_dptRight.x)/2);
			m_dptMidRight.y = g_pdGammaIdxS[(int)m_dptMidRight.x];
			m_dptRightExt.x = ROUND((m_dptEnd.x+m_dptRight.x)/2);
			m_dptRightExt.y = g_pdGammaIdxS[(int)m_dptRightExt.x];
		}
		else if (g_nSPointExtend == 1)
		{
			m_dptMidLeft.x = ROUND((m_dptMid.x+m_dptLeft.x)/2);
			m_dptMidLeft.y = g_pdGammaIdxS[(int)m_dptMidLeft.x];
			m_dptMidRight.x = ROUND((m_dptMid.x+m_dptRight.x)/2);
			m_dptMidRight.y = g_pdGammaIdxS[(int)m_dptMidRight.x];
		}

		delete [] nptS;
	}

	if (g_nSCurveColor == SELECT_COLOR_WHITE)
	{
		g_dptStart.x = m_dptStart.x;
		g_dptStart.y = m_dptStart.y;
		g_dptLeft.x = m_dptLeft.x;
		g_dptLeft.y = m_dptLeft.y;
		g_dptMid.x = m_dptMid.x;
		g_dptMid.y = m_dptMid.y;
		g_dptRight.x = m_dptRight.x;
		g_dptRight.y = m_dptRight.y;
		g_dptEnd.x = m_dptEnd.x;
		g_dptEnd.y = m_dptEnd.y;

		// Extend
		g_dptLeftExt.x = m_dptLeftExt.x;
		g_dptLeftExt.y = m_dptLeftExt.y;
		g_dptMidLeft.x = m_dptMidLeft.x;
		g_dptMidLeft.y = m_dptMidLeft.y;
		g_dptMidRight.x = m_dptMidRight.x;
		g_dptMidRight.y = m_dptMidRight.y;
		g_dptRightExt.x = m_dptRightExt.x;
		g_dptRightExt.y = m_dptRightExt.y;
	} 
	else if (g_nSCurveColor == SELECT_COLOR_RED)
	{
		g_dptStartR.x = m_dptStartR.x;
		g_dptStartR.y = m_dptStartR.y;
		g_dptLeftR.x = m_dptLeftR.x;
		g_dptLeftR.y = m_dptLeftR.y;
		g_dptMidR.x = m_dptMidR.x;
		g_dptMidR.y = m_dptMidR.y;
		g_dptRightR.x = m_dptRightR.x;
		g_dptRightR.y = m_dptRightR.y;
		g_dptEndR.x = m_dptEndR.x;
		g_dptEndR.y = m_dptEndR.y;
	}
	else if (g_nSCurveColor == SELECT_COLOR_GREEN)
	{
		g_dptStartG.x = m_dptStartG.x;
		g_dptStartG.y = m_dptStartG.y;
		g_dptLeftG.x = m_dptLeftG.x;
		g_dptLeftG.y = m_dptLeftG.y;
		g_dptMidG.x = m_dptMidG.x;
		g_dptMidG.y = m_dptMidG.y;
		g_dptRightG.x = m_dptRightG.x;
		g_dptRightG.y = m_dptRightG.y;
		g_dptEndG.x = m_dptEndG.x;
		g_dptEndG.y = m_dptEndG.y;
	}
	else if (g_nSCurveColor == SELECT_COLOR_BLUE)
	{
		g_dptStartB.x = m_dptStartB.x;
		g_dptStartB.y = m_dptStartB.y;
		g_dptLeftB.x = m_dptLeftB.x;
		g_dptLeftB.y = m_dptLeftB.y;
		g_dptMidB.x = m_dptMidB.x;
		g_dptMidB.y = m_dptMidB.y;
		g_dptRightB.x = m_dptRightB.x;
		g_dptRightB.y = m_dptRightB.y;
		g_dptEndB.x = m_dptEndB.x;
		g_dptEndB.y = m_dptEndB.y;
	}
}


void CTargetDlg::DrawGammaCurve(int nLoadType)
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_GAMMA_CURVE)->GetDC();
	GetDlgItem(IDC_GAMMA_CURVE)->GetClientRect(&rect);

	// Create pen and brush
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));

	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGrid, 0, 0, SRCCOPY);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.y = 1;

	// Draw gamma correction Curve
	CPen* ppenOld = pDC->SelectObject(&penWhite);
	if (nLoadType == SELECT_TYPE_LV_CURVE && !m_bRefPanelOrgCurve)
	{
		rect.DeflateRect(1, 1);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		pDC->MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			dptValue.x = pdGammaIdxLinear[i];
			dptValue.y = pdGammaLvRef [i] = 1 / g_dContrastRatio + pow(pdGammaIdxLinear[i] / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			pDC->LineTo(pt);
		}
	}
	else if (nLoadType == SELECT_TYPE_LV_CURVE && m_bRefPanelOrgCurve)
	{
		POSITION pos;
		CHROMATICITY* pcmMeasure;
		if (NULL == (pos = g_cmMeasureList.FindIndex(0))) return;
		else pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);

		dptValue.x = 0;
		dptValue.y = pcmMeasure[0].dY / pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		pDC->MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			if (pcmMeasure[i].dY != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = pcmMeasure[i].dY / pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				pDC->LineTo(pt);
			}
		}
	}
	pDC->SelectObject(ppenOld);	

	GetDlgItem(IDC_GAMMA_CURVE)->ReleaseDC(pDC);	
}


void CTargetDlg::DrawTargetLvCurve(int nLoadType)
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_TARGET_LV_CURVE)->GetDC();
	GetDlgItem(IDC_TARGET_LV_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CBrush brushBlack(RGB(0, 0, 0));
	CBrush brushCyan(RGB(0, 255, 255));

	// Draw entire region of S-curve 
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCTargetLv, 0, 0, SRCCOPY);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.y = 1;

	rect.DeflateRect(1, 1);

	// Draw target Lv Curve
	CPen* ppenOld = MemDC.SelectObject(&penWhite);

	POSITION pos;
	CHROMATICITY* pcmMeasure;
	if ((pos = g_cmMeasureList.FindIndex(0)) == NULL && g_nLoadLvType == SELECT_TYPE_LV_CURVE && m_bRefPanelOrgCurve) goto end_session;
	else if (g_cmMeasureList.GetCount() > 0) pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);

	dptValue.x = 0;
	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE && !m_bRefPanelOrgCurve)
		dptValue.y = 1 / g_dContrastRatio + pow(g_pdGammaIdxS[0] / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor);
	else if (g_nLoadLvType == SELECT_TYPE_LV_CURVE && m_bRefPanelOrgCurve)
		dptValue.y = pcmMeasure[0].dY / pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY;
	else if (g_nLoadLvType == SELECT_TYPE_LV_TABLE)
		dptValue.y = g_pcmTarget[0].dY / max(g_pcmTarget[GAMMA_LEVEL_TOTAL - 1].dY, g_pcmTarget[g_nPatternLevel].dY);

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType && m_bEnableSCurveOnTimePreview && g_nLoadLvType == SELECT_TYPE_LV_CURVE && !m_bRefPanelOrgCurve && g_cmMeasureList.GetCount() == 0)
		{
		}
		else if (g_nLoadLvType == SELECT_TYPE_LV_CURVE && !m_bRefPanelOrgCurve)
		{
			dptValue.x = (double)i;
			dptValue.y = 1 / g_dContrastRatio + pow(g_pdGammaIdxS[i] / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);
		}
		else if (g_nLoadLvType == SELECT_TYPE_LV_CURVE && m_bRefPanelOrgCurve)
		{
			if (pcmMeasure[i].dY != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = pcmMeasure[ROUND(g_pdGammaIdxS[i])].dY / pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);
			}
		}
		else if (g_nLoadLvType == SELECT_TYPE_LV_TABLE)
		{
			if (g_pcmTarget[i].dY != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = g_pcmTarget[i].dY / max(g_pcmTarget[GAMMA_LEVEL_TOTAL - 1].dY, g_pcmTarget[g_nPatternLevel].dY);

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				if (i == m_nTargetTableGammaIndex)
				{
					int nLeft = pt.x - 3, nTop = pt.y - 3, nRight = pt.x + 3, nBottom = pt.y + 3;

					if (pt.x <= 3) nLeft = 0;						
					if (pt.x >= rect.right - 3) nRight = rect.right;
					if (pt.y <= 4) nTop = 0;
					if (pt.y >= rect.bottom - 3) nBottom = rect.bottom;

					CRect rectPoint = CRect(nLeft, nTop, nRight, nBottom);

					MemDC.FillRect(&rectPoint, &brushCyan);
				}

				MemDC.LineTo(pt);
			}
		}
	}

	MemDC.SelectObject(ppenOld);

end_session:
	GetDlgItem(IDC_TARGET_LV_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_TARGET_LV_CURVE)->ReleaseDC(pDC);	
}


void CTargetDlg::DrawTargetxyCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_TARGET_XY_CURVE)->GetDC();
	GetDlgItem(IDC_TARGET_XY_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(255, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 255, 0));

	CPen* ppenOld;

	if (m_bEnableSCurveOnTimePreview && 
		CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType) goto end_session;

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = g_dXYMin;
	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.y = g_dXYMax;

	rect.DeflateRect(1, 1);

	// Draw target x Curve
	ppenOld = MemDC.SelectObject(&penRed);

	dptValue.x = 0;
	dptValue.y = g_pcmTarget[0].dx;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_pcmTarget[i].dx != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmTarget[i].dx;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);
		}
	}

	MemDC.SelectObject(ppenOld);

	// Draw target y Curve
	ppenOld = MemDC.SelectObject(&penGreen);

	dptValue.x = 0;
	dptValue.y = g_pcmTarget[0].dy;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_pcmTarget[i].dy != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmTarget[i].dy;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);
		}
	}

	MemDC.SelectObject(ppenOld);

end_session:
	GetDlgItem(IDC_TARGET_XY_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_TARGET_XY_CURVE)->ReleaseDC(pDC);	
}

BOOL CTargetDlg::PreTranslateMessage(MSG* pMsg) 
{
	if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_POWER_FACTOR)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_CONTRAST_RATIO)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_ALPHA_XY_DARK)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_ALPHA_XY_LIGHT)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_ALPHA_XY_MAX_LIGHT)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_DARK_X)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_DARK_Y)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_BEFORE_STEP)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_LIGHT_X)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_LIGHT_Y)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_AFTER_STEP)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->Detach()))
	{
		if (pMsg->wParam == VK_RETURN)
			Invalidate(FALSE);
	}
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

void CTargetDlg::DrawMemDC()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	GetDlgItem(IDC_TARGET_LV_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_TARGET_LV_CURVE)->GetDC();
	m_MemDCTargetLv.DeleteDC();
	m_MemDCTargetLv.CreateCompatibleDC(pDC);
	m_MemBitmapTargetLv.DeleteObject();
	m_MemBitmapTargetLv.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitTargetLv = m_MemDCTargetLv.SelectObject(&m_MemBitmapTargetLv);
	m_MemDCTargetLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	m_MemDCGrid.DeleteDC();
	m_MemDCGrid.CreateCompatibleDC(pDC);
	m_MemBitmapGrid.DeleteObject();
	m_MemBitmapGrid.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitGrid = m_MemDCGrid.SelectObject(&m_MemBitmapGrid);

	// Modufy by Ren begin
	// Create pen and brush
	CPen penMagenta(PS_SOLID, 1, RGB(192, 0, 192));
	CPen penCyan(PS_SOLID, 1, RGB(0, 192, 192));
	CPen penYellow(PS_SOLID, 1, RGB(192, 192, 0));
	CPen penGreen(PS_SOLID, 1, RGB(0, 192, 0));
	CPen penNull(PS_NULL, 1, RGB(0, 0, 0));
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region of S-curve 
	CPen* ppenOld = m_MemDCTargetLv.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCTargetLv.SelectObject(&brushBlack);

	m_MemDCTargetLv.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCTargetLv.SelectObject(pbrushOld);
	m_MemDCTargetLv.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDCTargetLv.SetBkMode(TRANSPARENT);
	ppenOld = m_MemDCTargetLv.SelectObject(&penGrayVirtual);

	for (i=1; i<16; i++)
	{
		m_MemDCTargetLv.MoveTo(rect.left+1, rect.bottom*i/16);
		m_MemDCTargetLv.LineTo(rect.right-1, rect.bottom*i/16);
		m_MemDCTargetLv.MoveTo(rect.right*i/16, rect.top+1);
		m_MemDCTargetLv.LineTo(rect.right*i/16, rect.bottom-1);
	}

	m_MemDCTargetLv.SelectObject(&penGrayLightVirtual);
	for (i=1; i<4; i++)
	{
		m_MemDCTargetLv.MoveTo(rect.left+1, rect.bottom*i/4);
		m_MemDCTargetLv.LineTo(rect.right-1, rect.bottom*i/4);
		m_MemDCTargetLv.MoveTo(rect.right*i/4, rect.top+1);
		m_MemDCTargetLv.LineTo(rect.right*i/4, rect.bottom-1);
	}

	m_MemDCTargetLv.SelectObject(ppenOld);
	// Modufy by Ren end

	m_MemDCGrid.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCTargetLv, 0, 0, SRCCOPY);   //copy grid for SCurve and 

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.y = 1;

	rect.DeflateRect(1, 1);

	// Draw gamma reference Curve
	// Draw 2.0, 2.2, 2.5, g_dPowerFactor

	double dGamma[4] = {2.0, 2.2, 2.5, g_dPowerFactor};
	CPen *pen[4] = {&penMagenta, &penCyan, &penYellow, &penGreen};
	CString strLabel;

	m_MemDCTargetLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	for (int nGammFactor = 0; nGammFactor < 4; nGammFactor++)
	{
		ppenOld = m_MemDCTargetLv.SelectObject(pen[nGammFactor]);

		dptValue.x = dptValue.x = pdGammaIdxLinear[0];
		dptValue.y = 1 / g_dContrastRatio;
		
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCTargetLv.MoveTo(pt);
		
		for (i = 1 ; i < GAMMA_LEVEL_TOTAL; i++)
		{
			if (48 < i%64 && i%64) continue;
			dptValue.x = pdGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(pdGammaIdxLinear[i] / (GAMMA_LEVEL_TOTAL - 1), dGamma[nGammFactor]);
			
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
			if (0 == i%64)
				m_MemDCTargetLv.MoveTo(pt);
			else
				m_MemDCTargetLv.LineTo(pt);
				
		}
		
		// Draw text
		strLabel.Format("G=%.1f", dGamma[nGammFactor]);
		m_MemDCTargetLv.TextOut(rect.left + 5, rect.top + 5 + 20*nGammFactor, strLabel);
		m_MemDCTargetLv.MoveTo(40, rect.top + 10 + 20*nGammFactor);
		m_MemDCTargetLv.LineTo(55, rect.top + 10 + 20*nGammFactor);

		m_MemDCTargetLv.SelectObject(ppenOld);
	}
	m_MemDCTargetLv.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_TARGET_LV_CURVE)->ReleaseDC(pDC);
}

void CTargetDlg::OnRadioSelectCurveType() 
{
	if (((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->GetCheck())
	{
		g_dptLeft.y = g_pdGammaIdxS[ROUND(g_dptLeft.x)];
		g_dptMid.y = g_pdGammaIdxS[ROUND(g_dptMid.x)];
		g_dptRight.y = g_pdGammaIdxS[ROUND(g_dptRight.x)];
		g_nSCurveType = SELECT_TYPE_CURVE_SPLINE1;
		g_nSCurveColor = SELECT_COLOR_WHITE;
		g_bIsNeedUpdateGlobalPoints = TRUE;
	}
	else if (((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->GetCheck())
	{
		g_dptLeft.y = g_pdGammaIdxS[ROUND(g_dptLeft.x)];
		g_dptMid.y = g_pdGammaIdxS[ROUND(g_dptMid.x)];
		g_dptRight.y = g_pdGammaIdxS[ROUND(g_dptRight.x)];
		g_nSCurveType = SELECT_TYPE_CURVE_SPLINE2;
		g_nSCurveColor = SELECT_COLOR_WHITE;
		g_bIsNeedUpdateGlobalPoints = TRUE;
	}
	else if (((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->GetCheck())
	{
		if (g_nSPointType == SELECT_TYPE_S_MID)
			g_nSPointType = SELECT_TYPE_S_LEFT;
		g_nSCurveType = SELECT_TYPE_CURVE_BEZIER;
	}
	SetRadioCurve(g_nSCurveType);
	DrawSCurve(g_nLoadLvType);
	m_dlgSCurve.DrawSCurve(g_nLoadLvType);
}

void CTargetDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectSCurve.PtInRect(point) && g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_BRINGOUT, "Bring Out");
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_RESET, "Reset Curve");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_LOAD, "Load S-Curve");
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_SAVE, "Save S-Curve");
		if (g_nSCurveType == SELECT_TYPE_CURVE_BEZIER)
		{
			SubMenu.AppendMenu(MF_SEPARATOR);
			SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_WHITE?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_WHITE, "WHITE");
			if (m_bEnableSCurveOnTimePreview && CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType)
			{
				SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_RED?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_RED, "RED");
				SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_GREEN?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_GREEN, "GREEN");
				SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_BLUE?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_BLUE, "BLUE");
				SubMenu.AppendMenu(MF_SEPARATOR);
				SubMenu.AppendMenu(MF_STRING | (g_bSCurveShowRGB?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_RGB, "ViewRGB");
				SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_COLOR_RGB_TO_WHITE, "RGB->WHITE");
			}
		}
		else if (g_nSPointExtend > 0)
		{
			SubMenu.AppendMenu(MF_SEPARATOR);
			SubMenu.AppendMenu(MF_STRING | (m_bExtendPointAdv?0:MFS_CHECKED) ,IDM_SCURVE_MENU_EXTEND_POINT, "Extend 2 Points");
			SubMenu.AppendMenu(MF_STRING | (m_bExtendPointAdv?MFS_CHECKED:0) ,IDM_SCURVE_MENU_EXTEND_POINT_ADV, "Extend 4 Points");
		}

		RECT rect;
		GetWindowRect(&rect);
		int i = 0;
		char szFile[256];

		CFileDialog dlgload(TRUE, "cuv", "SCurve", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Curve Files (*.cuv)|*.cuv|All Files (*.*)|*.*||", this);
		CFileDialog dlgsave(FALSE, "cuv", "SCurve", OFN_OVERWRITEPROMPT, "Curve Files (*.cuv)|*.cuv|All Files (*.*)|*.*||", this);

		switch (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
		case IDM_SCURVE_MENU_BRINGOUT:
			m_dlgSCurve.ShowWindow(SW_SHOW);
			if (m_bMouseDown) AddQueue();
			m_bMouseDown = FALSE;
			m_dlgSCurve.m_bMouseDown = FALSE;
			break;
		case IDM_SCURVE_MENU_RESET:

			g_dptLeftR.x = g_dptLeftG.x = g_dptLeftB.x = g_dptLeft.x = m_dptLeft.x = GAMMA_LEVEL_TOTAL/4-1;
			g_dptMidR.x = g_dptMidG.x = g_dptMidB.x = g_dptMid.x = m_dptMid.x = GAMMA_LEVEL_TOTAL/2-1;
			g_dptRightR.x = g_dptRightG.x = g_dptRightB.x = g_dptRight.x = m_dptRight.x = GAMMA_LEVEL_TOTAL*3/4-1;
			g_dptLeftR.y = g_dptLeftG.y = g_dptLeftB.y = g_dptLeft.y = m_dptLeft.y = GAMMA_LEVEL_TOTAL/4-1;
			g_dptMidR.y = g_dptMidG.y = g_dptMidB.y = g_dptMid.y = m_dptMid.y = GAMMA_LEVEL_TOTAL/2-1;
			g_dptRightR.y = g_dptRightG.y = g_dptRightB.y = g_dptRight.y = m_dptRight.y = GAMMA_LEVEL_TOTAL*3/4-1;

			// Extend
			g_dptLeftExt.x = g_dptLeftExt.y = m_dptLeftExt.x = m_dptLeftExt.y = GAMMA_LEVEL_TOTAL/8-1;
			g_dptMidLeft.x = g_dptMidLeft.y = m_dptMidLeft.x = m_dptMidLeft.y = GAMMA_LEVEL_TOTAL*3/8-1;
			g_dptMidRight.x = g_dptMidRight.y = m_dptMidRight.x = m_dptMidRight.y = GAMMA_LEVEL_TOTAL*5/8-1;
			g_dptRightExt.x = g_dptRightExt.y = m_dptRightExt.x = m_dptRightExt.y = GAMMA_LEVEL_TOTAL*7/8-1;

			g_dptStartR.x = g_dptStartG.x = g_dptStartB.x = g_dptStart.x = 0; 
			g_dptStartR.y = g_dptStartG.y = g_dptStartB.y = g_dptStart.y = 0;
			g_dptEndR.x = g_dptEndG.x = g_dptEndB.x = g_dptEnd.x = 1023;
			g_dptEndR.y = g_dptEndG.y = g_dptEndB.y = g_dptEnd.y = 1023;

			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				g_pdGammaIdxSR[i] = g_pdGammaIdxSG[i] = g_pdGammaIdxSB[i] = g_pdGammaIdxS[i] = i;
			}
			g_bIsNeedUpdateGlobalPoints = TRUE;
			AddQueue();
			break;
		case IDM_SCURVE_MENU_LOAD:
			if (g_bUseWorkDirDefault) dlgload.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

			if(dlgload.DoModal() == IDOK)
			{
				sprintf(szFile, "%s", (LPCTSTR)dlgload.GetPathName());
				LoadSCurve(szFile);
			}
			if (g_nSCurveColor != SELECT_COLOR_WHITE)
			{
				m_bEnableSCurveOnTimePreview = TRUE;
				((CButton*)GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(m_bEnableSCurveOnTimePreview);
			}
			((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(g_bAutoTargetLv);
			
			// Extend
			((CButton*)GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);
			((CButton*)m_dlgSCurve.GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend); 
			if (g_nSPointExtend > 1) m_bExtendPointAdv = TRUE;
			else m_bExtendPointAdv = FALSE;

			Invalidate(FALSE);
			SetRadioCurve(g_nSCurveType);
			AddQueue();
			break;
		case IDM_SCURVE_MENU_SAVE:
			if (g_bUseWorkDirDefault) dlgsave.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

			if(dlgsave.DoModal() == IDOK)
			{
				sprintf(szFile, "%s", (LPCTSTR)dlgsave.GetPathName());
				SaveSCurve(szFile);
			}
			break;
		case IDM_SCURVE_MENU_COLOR_WHITE:
			g_nSCurveColor = SELECT_COLOR_WHITE;
			break;
		case IDM_SCURVE_MENU_COLOR_RED:
			g_nSCurveColor = SELECT_COLOR_RED;
			break;
		case IDM_SCURVE_MENU_COLOR_GREEN:
			g_nSCurveColor = SELECT_COLOR_GREEN;
			break;
		case IDM_SCURVE_MENU_COLOR_BLUE:
			g_nSCurveColor = SELECT_COLOR_BLUE;
			break;
		case IDM_SCURVE_MENU_COLOR_RGB:
			g_bSCurveShowRGB = !g_bSCurveShowRGB;
			if (g_bSCurveShowRGB && g_nSCurveColor == SELECT_COLOR_WHITE) g_nSCurveColor = SELECT_COLOR_RED;
			break;
		case IDM_SCURVE_MENU_COLOR_RGB_TO_WHITE:
			g_dptLeftR.x = g_dptLeftG.x = g_dptLeftB.x = g_dptLeft.x = m_dptLeft.x;
			g_dptMidR.x = g_dptMidG.x = g_dptMidB.x = g_dptMid.x = m_dptMid.x;
			g_dptRightR.x = g_dptRightG.x = g_dptRightB.x = g_dptRight.x = m_dptRight.x;
			g_dptLeftR.y = g_dptLeftG.y = g_dptLeftB.y = g_dptLeft.y = m_dptLeft.y;
			g_dptMidR.y = g_dptMidG.y = g_dptMidB.y = g_dptMid.y = m_dptMid.y;
			g_dptRightR.y = g_dptRightG.y = g_dptRightB.y = g_dptRight.y = m_dptRight.y;

			g_dptStartR.x = g_dptStartG.x = g_dptStartB.x = g_dptStart.x = m_dptStart.x;
			g_dptStartR.y = g_dptStartG.y = g_dptStartB.y = g_dptStart.y = m_dptStart.y;
			g_dptEndR.x = g_dptEndG.x = g_dptEndB.x = g_dptEnd.x = m_dptEnd.x;
			g_dptEndR.y = g_dptEndG.y = g_dptEndB.y = g_dptEnd.y = m_dptEnd.y;
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				g_pdGammaIdxSR[i] = g_pdGammaIdxSG[i] = g_pdGammaIdxSB[i] = g_pdGammaIdxS[i];
			}
			g_bIsNeedUpdateGlobalPoints = TRUE;
			break;
		case IDM_SCURVE_MENU_EXTEND_POINT:
			g_nSPointExtend = 1;
			m_bExtendPointAdv = FALSE;
			break;
		case IDM_SCURVE_MENU_EXTEND_POINT_ADV:
			g_nSPointExtend = 2;
			m_bExtendPointAdv = TRUE;
			break;
		default:
			;
		}
		DrawSCurve(g_nLoadLvType);
		m_dlgSCurve.DrawSCurve(g_nLoadLvType);
		DrawTargetLvCurve(g_nLoadLvType);
	}
	else if (m_rectGammaCurve.PtInRect(point) && g_cmMeasureList.GetCount() > 0 && 
		m_bEnableSCurveOnTimePreview && CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType)
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING | (m_bRefPanelOrgCurve?0:MFS_CHECKED),100, "Standard Curve");
		SubMenu.AppendMenu(MF_STRING | (m_bRefPanelOrgCurve?MFS_CHECKED:0),101, "Panel Original Curve");

		int nSelection;
		RECT rect;
		GetWindowRect(&rect);

		nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);

		if (nSelection == 100)
		{
			m_bRefPanelOrgCurve = FALSE;
		}
		else if (nSelection == 101)
		{
			m_bRefPanelOrgCurve = TRUE;
		}
		DrawGammaCurve(g_nLoadLvType);
		DrawTargetLvCurve(g_nLoadLvType);

	}
	else if (m_rectTargetLv.PtInRect(point) && g_nLoadLvType == SELECT_TYPE_LV_TABLE)
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_LOAD, "Load Target Lv Curve");
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_SAVE, "Save Target Lv Curve");

		RECT rect;
		GetWindowRect(&rect);
		CFileDialog dlgload(TRUE, "txt", "TargetLv", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Target Lv Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
		CFileDialog dlgsave(FALSE, "txt", "TargetLv", OFN_OVERWRITEPROMPT, "Target Lv Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);

		switch(SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
		case IDM_SCURVE_MENU_LOAD:
			if (g_bUseWorkDirDefault) dlgload.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
			
			if(dlgload.DoModal() == IDOK)
			{
				for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++) g_pcmTarget[i].dY = -1;
				sprintf(g_szTargetLvFile, "%s", (LPCTSTR)dlgload.GetPathName());
				LoadTargetLv(g_szTargetLvFile, g_pcmTarget);

				if (g_dptTargetTable != NULL)
					delete [] g_dptTargetTable;
				g_dptTargetTable = new DPOINT[g_nLvTotal];
				int nIndex = 0;
				for (int j = 0; j < GAMMA_LEVEL_TOTAL; j++)
				{
					if (g_pcmTarget[j].dY != -1)
					{
						g_dptTargetTable[nIndex].x = j;
						g_dptTargetTable[nIndex].y = g_pcmTarget[j].dY;

						nIndex++;
					}
				}
				CleanTargetTable();
				if (g_nLvTotal < GAMMA_LEVEL_TOTAL) TargetLvSPline(g_pcmTarget);
				Invalidate(FALSE);
			}
			break;
			
		case IDM_SCURVE_MENU_SAVE:
			if (g_bUseWorkDirDefault) dlgsave.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
			
			if(dlgsave.DoModal() == IDOK)
			{
				FILE *fpTargetLv;
				char szFile[MAX_PATH];

				sprintf(szFile, "%s", (LPCTSTR)dlgsave.GetPathName());
				fpTargetLv = fopen(szFile, "w");
				if (fpTargetLv != NULL && g_dptTargetTable != NULL)
				{
					for (int i = 0; i < g_nLvTotal; i++)
					{
						fprintf(fpTargetLv, "%d\t%.3lf\n", (int)g_dptTargetTable[i].x, g_dptTargetTable[i].y);
					}
				}
				fclose(fpTargetLv);
			}
			break;

		default:
			;
		}
	}
	else if (m_rectTargetLv.PtInRect(point) && g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING,1, "Save Target Lv Curve(1024 Level)");
		SubMenu.AppendMenu(MF_STRING,2, "Save Target Lv Curve(256 Level)");

		RECT rect;
		GetWindowRect(&rect);
		CFileDialog dlgsave(FALSE, "xls", "TargetLv", OFN_OVERWRITEPROMPT, "Target Lv Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);

		switch(SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
		case 1:
			if (g_bUseWorkDirDefault) dlgsave.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
			if(dlgsave.DoModal() == IDOK)
			{
//				FILE *fpTargetLv;
				char szFile[MAX_PATH];
				double pdY[GAMMA_LEVEL_TOTAL], pdLvS[GAMMA_LEVEL_TOTAL];
				int nIndex = 0;
				double dLvMin, dLvMax;

				if (g_cmMeasureList.GetCount() > 0)
				{
					CHROMATICITY *pcmTemp;
					POSITION pos;
					pos = g_cmMeasureList.FindIndex(0);
					pcmTemp = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
					dLvMax = pcmTemp[GAMMA_LEVEL_TOTAL - 1].dY;
					dLvMin = pcmTemp[0].dY;
				}
				else
				{
					dLvMax = g_dLvMaxLimit;
					dLvMin = g_dLvMinLimit;
				}

				// Calculate Lvt
				while(nIndex < GAMMA_LEVEL_TOTAL)
				{
					pdY[nIndex] = dLvMin + (dLvMax - dLvMin) * pow(nIndex / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor);
					nIndex++;
				}

				GenerateTable(pdLvS, g_pdGammaIdxS, pdY, NULL, GAMMA_LEVEL_TOTAL, g_nPatternLevel);

				g_bExcelRunning = TRUE;
				Excel_Init();
				Excel_CreateWorkBook(&g_pexBook, &g_pexSheets, 0);
				SetExcelTarget(g_pexSheets, pdLvS, 1024);
				sprintf(szFile, "%s", (LPCTSTR)dlgsave.GetPathName());
				Excel_SaveFile(g_pexBook, szFile, FALSE);
				Excel_Destroy();
				g_bExcelRunning = FALSE;

/*
				fpTargetLv = fopen(szFile, "w");
				if (fpTargetLv != NULL)
				{
					for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++)
					{
						fprintf(fpTargetLv, "%d\t%.3lf\n", i, pdLvS[i]);
					}
				}
				fclose(fpTargetLv);
*/
			}
			break;
		case 2:
			if (g_bUseWorkDirDefault) dlgsave.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
			if(dlgsave.DoModal() == IDOK)
			{
//				FILE *fpTargetLv;
				char szFile[MAX_PATH];
				double pdY[GAMMA_LEVEL_TOTAL], pdLvS[GAMMA_LEVEL_TOTAL];
				int nIndex = 0;
				double dLvMin, dLvMax;

				if (g_cmMeasureList.GetCount() > 0)
				{
					CHROMATICITY *pcmTemp;
					POSITION pos;
					pos = g_cmMeasureList.FindIndex(0);
					pcmTemp = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
					dLvMax = pcmTemp[GAMMA_LEVEL_TOTAL - 1].dY;
					dLvMin = pcmTemp[0].dY;
				}
				else
				{
					dLvMax = g_dLvMaxLimit;
					dLvMin = g_dLvMinLimit;
				}

				// Calculate Lvt
				while(nIndex < GAMMA_LEVEL_TOTAL)
				{
					pdY[nIndex] = dLvMin + (dLvMax - dLvMin) * pow(nIndex / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor);
					nIndex++;
				}

				GenerateTable(pdLvS, g_pdGammaIdxS, pdY, NULL, GAMMA_LEVEL_TOTAL, g_nPatternLevel);

				g_bExcelRunning = TRUE;
				Excel_Init();
				Excel_CreateWorkBook(&g_pexBook, &g_pexSheets, 0);
				SetExcelTarget(g_pexSheets, pdLvS, 256);
				sprintf(szFile, "%s", (LPCTSTR)dlgsave.GetPathName());
				Excel_SaveFile(g_pexBook, szFile, FALSE);
				Excel_Destroy();
				g_bExcelRunning = FALSE;
/*
				sprintf(szFile, "%s", (LPCTSTR)dlgsave.GetPathName());
				fpTargetLv = fopen(szFile, "w");
				if (fpTargetLv != NULL)
				{
					for (int i = 0; i < GAMMA_LEVEL_TOTAL/4; i++)
					{
						fprintf(fpTargetLv, "%d\t%.3lf\n", i*4, pdLvS[i*4]);
					}
				}
				fclose(fpTargetLv);
*/
			}
			break;

		default:
			;
		}
		
	}
	else if (m_rectTargetxy.PtInRect(point) && g_nLoadxyType == SELECT_TYPE_XY_TABLE)
	{
		int nPoint;
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING,1, "8 Interval Smoothing");
		SubMenu.AppendMenu(MF_STRING,2, "16 Interval Smoothing");
		SubMenu.AppendMenu(MF_STRING,3, "32 Interval Smoothing");
		SubMenu.AppendMenu(MF_STRING,4, "64 Interval Smoothing");
		SubMenu.AppendMenu(MF_STRING,5, "128 Interval Smoothing");
		SubMenu.AppendMenu(MF_STRING,6, "256 Interval Smoothing");

		RECT rect;
		GetWindowRect(&rect);

		nPoint = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);

		if (nPoint > 0) TargetXYSmoothing((int)pow((double)2, nPoint+2));
	}

	
	CDialog::OnRButtonDown(nFlags, point);
}

void CTargetDlg::OnReNewGamma()
{
	if (g_bThreadRunning) return;
	else if (!g_CFrmConnect->m_bTvConnect && g_nToolMode != 2363)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	g_CFrmConnect->WriteRegByAddr(0x5840c090, g_CFrmConnect->ReadRegByAddr(0x5840c090)&0xfffffeff+0); // Enable Gamma Table effect
	g_CFrmConnect->WriteRegByAddr(0x5840c000, (g_CFrmConnect->ReadRegByAddr(0x5840c000)&0xfffffcff)+g_nDitheringBit<<8); // Enable dithering effect
	g_CFrmConnect->WriteRegByAddr(0x5840c000, ((g_CFrmConnect->ReadRegByAddr(0x5840c000) | 0x00000010))); // Enable TNR effect

	HANDLE hReNewGamma;
	g_bThreadRunning = TRUE;
	hReNewGamma = (HANDLE)_beginthreadex(0 , 0 , CTargetDlg::ReNewThread , (LPVOID)this , 0 , 0);
	if (hReNewGamma != NULL)
	{
		CloseHandle(hReNewGamma);
	}
}

void CTargetDlg::ReNewFun()
{
	int i;

	if (CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType)
	{
		COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];

		if (g_nSCurveColor == SELECT_COLOR_WHITE)
		{
			if(m_bRefPanelOrgCurve || g_cmMeasureList.GetCount() == 0)
			{
				for (i = 0; i < GAMMA_LEVEL_TOTAL; i++) prgbGamma[i].dR = prgbGamma[i].dB = prgbGamma[i].dG = g_pdGammaIdxS[i];
			}
			else
			{
				double dMx[GAMMA_LEVEL_TOTAL], dMy[GAMMA_LEVEL_TOTAL], dMY[GAMMA_LEVEL_TOTAL];
				double LinerGamma[GAMMA_LEVEL_TOTAL], TargetGamma[GAMMA_LEVEL_TOTAL], EstimateLv[GAMMA_LEVEL_TOTAL];

				for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
				{
					LinerGamma[i] = TargetGamma[i] = i;
					EstimateLv[i] = g_pcmMeasure[0].dY +
						(
						pow(g_pdGammaIdxS[i] / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor)*
						(GAMMA_LEVEL_TOTAL - 1)/g_nPatternLevel
						)*
						(g_pcmMeasure[g_nPatternLevel].dY - g_pcmMeasure[0].dY);
				}

				TransferIn(g_pcmMeasure, dMx, dMy, dMY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);

				GenerateTable(TargetGamma, EstimateLv, LinerGamma, dMY, GAMMA_LEVEL_TOTAL, g_nPatternLevel);
				for (i = 0; i < GAMMA_LEVEL_TOTAL; i++) prgbGamma[i].dR = prgbGamma[i].dB = prgbGamma[i].dG = TargetGamma[i];
			}
		}
		else 
		{
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				prgbGamma[i].dR = g_pdGammaIdxSR[i];
				prgbGamma[i].dG = g_pdGammaIdxSG[i];
				prgbGamma[i].dB = g_pdGammaIdxSB[i];
			}
		}

		if (m_dlgSCurve.IsWindowVisible() && g_CFrmConnect->m_bTvConnect)
		{
				WriteGamma_1024(prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, m_dlgSCurve.m_pProgress, m_dlgSCurve.m_pStaticPercent);
		}
		else
		{
			g_pProgressDlg->m_pProgress->SetPos(0);
			g_pProgressDlg->m_pStaticPercent->SetWindowText("0");
			g_pProgressDlg->ShowWindow(SW_SHOW);
			if (g_CFrmConnect->m_bTvConnect)
			{
				WriteGamma_1024(prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, g_pProgressDlg->m_pProgress, g_pProgressDlg->m_pStaticPercent);
			}
			while(g_pProgressDlg->IsWindowVisible())
			{
				g_pProgressDlg->ShowWindow(SW_HIDE);
			}
		}

	}
	else if (CT_REF_TYPE_TARGET_XY == m_nTargetCTRefType)
	{
		if (g_cmMeasureList.GetCount() == 0)
		{
			while(g_pProgressDlg->IsWindowVisible())
			{
				g_pProgressDlg->ShowWindow(SW_HIDE);
			}
			AfxMessageBox("No Panel Measured Data!!");
			g_bThreadRunning = FALSE;
			return;
		} 
		else
		{
			g_pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(g_cmMeasureList.FindIndex(0));
			g_prgbMeasure = (COLORRGB*)g_rgbMeasureList.GetAt(g_rgbMeasureList.FindIndex(0));
			g_prgbMax = (COLORRGB*)g_rgbMaxList.GetAt(g_rgbMaxList.FindIndex(0));
			g_prgbMin = (COLORRGB*)g_rgbMinList.GetAt(g_rgbMinList.FindIndex(0));

			ResetData((LPVOID*)&g_prgbGamma, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL, -100);
			memcpy(g_prgbGammaOrg, g_prgbGamma, sizeof(COLORRGB)*GAMMA_LEVEL_TOTAL);

			CorrectGamma(g_prgbCorrect, g_pdLvCorrect);
			SetTargetChroma(g_pcmTarget, g_prgbTarget);
			GammaColorTempCorrection(g_pcmEstimate, g_prgbEstimate);
			CorrectByTargetRGB(g_prgbGamma, g_prgbEstimate, g_prgbGammaOrg, g_prgbMeasure, GAMMA_LEVEL_TOTAL, g_nPatternLevel);

			m_pFineTune->AddQueue(FALSE);


			if (m_dlgSCurve.IsWindowVisible() && g_CFrmConnect->m_bTvConnect)
			{
					WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, m_dlgSCurve.m_pProgress, m_dlgSCurve.m_pStaticPercent);
			}
			else
			{
				g_pProgressDlg->m_pProgress->SetPos(0);
				g_pProgressDlg->m_pStaticPercent->SetWindowText("0");
				g_pProgressDlg->ShowWindow(SW_SHOW);
				if (g_CFrmConnect->m_bTvConnect)
				{
					WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, g_pProgressDlg->m_pProgress, g_pProgressDlg->m_pStaticPercent);
				}
				while(g_pProgressDlg->IsWindowVisible())
				{
					g_pProgressDlg->ShowWindow(SW_HIDE);
				}
			}
		}
	}

	while(g_pProgressDlg->IsWindowVisible())
	{
		g_pProgressDlg->ShowWindow(SW_HIDE);
	}
}

unsigned _stdcall CTargetDlg::ReNewThread(LPVOID arg)
{
	CTargetDlg* apThis = (CTargetDlg*)arg;
	apThis->ReNewFun();
	if(g_m_bSmooth)
	{
		m_pFineTune->AutoSmoothGamma();
	}
	g_bThreadRunning = FALSE;
	return 0;
}

void CTargetDlg::UpdateGlobalPoints()
{
	if ( (g_dptStart.x != -1) && (g_dptLeft.x != -1) && (g_dptMid.x != -1) && (g_dptRight.x != -1) && (g_dptEnd.x != -1) )
	{
		m_dptStart.x = g_dptStart.x;
		m_dptStart.y = g_dptStart.y;
		m_dptLeft.x = g_dptLeft.x;
		m_dptLeft.y = g_dptLeft.y;
		m_dptMid.x = g_dptMid.x;
		m_dptMid.y = g_dptMid.y;
		m_dptRight.x = g_dptRight.x;
		m_dptRight.y = g_dptRight.y;
		m_dptEnd.x = g_dptEnd.x;
		m_dptEnd.y = g_dptEnd.y;
	}
	// Extend
	if ( (g_dptLeftExt.x != -1) && (g_dptMidLeft.x != -1) && (g_dptMidRight.x != -1) && (g_dptRightExt.x != -1) )
	{
		m_dptLeftExt.x = g_dptLeftExt.x;
		m_dptLeftExt.y = g_dptLeftExt.y;
		m_dptMidLeft.x = g_dptMidLeft.x;
		m_dptMidLeft.y = g_dptMidLeft.y;
		m_dptMidRight.x = g_dptMidRight.x;
		m_dptMidRight.y = g_dptMidRight.y;
		m_dptRightExt.x = g_dptRightExt.x;
		m_dptRightExt.y = g_dptRightExt.y;
	}
	if ( (g_dptStart.x != -1) && (g_dptLeft.x != -1) && (g_dptMid.x != -1) && (g_dptRight.x != -1) && (g_dptEnd.x != -1) )
	{
		if (g_nSPointExtend == 0)
		{
			m_dptLeftExt.x = ROUND(g_dptLeft.x/2);
			m_dptLeftExt.y = g_pdGammaIdxS[(int)m_dptLeftExt.x];
			m_dptMidLeft.x = ROUND((g_dptMid.x+g_dptLeft.x)/2);
			m_dptMidLeft.y = g_pdGammaIdxS[(int)m_dptMidLeft.x];
			m_dptMidRight.x = ROUND((g_dptMid.x+g_dptRight.x)/2);
			m_dptMidRight.y = g_pdGammaIdxS[(int)m_dptMidRight.x];
			m_dptRightExt.x = ROUND((g_dptEnd.x+g_dptRight.x)/2);
			m_dptRightExt.y = g_pdGammaIdxS[(int)m_dptRightExt.x];
		}
		else if (g_nSPointExtend == 1)
		{
			m_dptMidLeft.x = ROUND((g_dptMid.x+g_dptLeft.x)/2);
			m_dptMidLeft.y = g_pdGammaIdxS[(int)m_dptMidLeft.x];
			m_dptMidRight.x = ROUND((g_dptMid.x+g_dptRight.x)/2);
			m_dptMidRight.y = g_pdGammaIdxS[(int)m_dptMidRight.x];
		}
	}
	if ( (g_dptStartR.x != -1) && (g_dptLeftR.x != -1) && (g_dptMidR.x != -1) && (g_dptRightR.x != -1) && (g_dptEndR.x != -1) )
	{
		m_dptStartR.x = g_dptStartR.x;
		m_dptStartR.y = g_dptStartR.y;
		m_dptLeftR.x = g_dptLeftR.x;
		m_dptLeftR.y = g_dptLeftR.y;
		m_dptMidR.x = g_dptMidR.x;
		m_dptMidR.y = g_dptMidR.y;
		m_dptRightR.x = g_dptRightR.x;
		m_dptRightR.y = g_dptRightR.y;
		m_dptEndR.x = g_dptEndR.x;
		m_dptEndR.y = g_dptEndR.y;
	}
	if ( (g_dptStartG.x != -1) && (g_dptLeftG.x != -1) && (g_dptMidG.x != -1) && (g_dptRightG.x != -1) && (g_dptEndG.x != -1) )
	{
		m_dptStartG.x = g_dptStartG.x;
		m_dptStartG.y = g_dptStartG.y;
		m_dptLeftG.x = g_dptLeftG.x;
		m_dptLeftG.y = g_dptLeftG.y;
		m_dptMidG.x = g_dptMidG.x;
		m_dptMidG.y = g_dptMidG.y;
		m_dptRightG.x = g_dptRightG.x;
		m_dptRightG.y = g_dptRightG.y;
		m_dptEndG.x = g_dptEndG.x;
		m_dptEndG.y = g_dptEndG.y;
	}
	if ( (g_dptStartB.x != -1) && (g_dptLeftB.x != -1) && (g_dptMidB.x != -1) && (g_dptRightB.x != -1) && (g_dptEndB.x != -1) )
	{
		m_dptStartB.x = g_dptStartB.x;
		m_dptStartB.y = g_dptStartB.y;
		m_dptLeftB.x = g_dptLeftB.x;
		m_dptLeftB.y = g_dptLeftB.y;
		m_dptMidB.x = g_dptMidB.x;
		m_dptMidB.y = g_dptMidB.y;
		m_dptRightB.x = g_dptRightB.x;
		m_dptRightB.y = g_dptRightB.y;
		m_dptEndB.x = g_dptEndB.x;
		m_dptEndB.y = g_dptEndB.y;
	}

	g_bIsNeedUpdateGlobalPoints = FALSE;
}

void CTargetDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	m_dlgSCurve.DestroyWindow();
	UpdateData(TRUE);
}

void CTargetDlg::SaveGammaNoCalc()
{
	int i;
	COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];
	
	CFileDialog dlg(FALSE, "xml", "Gamma", OFN_OVERWRITEPROMPT, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		if (CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType)
		{
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				if (g_nSCurveColor == SELECT_COLOR_WHITE)
					prgbGamma[i].dR = prgbGamma[i].dG = prgbGamma[i].dB = g_pdGammaIdxS[i];
				else
				{
					prgbGamma[i].dR = g_pdGammaIdxSR[i];
					prgbGamma[i].dG = g_pdGammaIdxSG[i];
					prgbGamma[i].dB = g_pdGammaIdxSB[i];
				}
			}
		}
		else if (CT_REF_TYPE_TARGET_XY == m_nTargetCTRefType)
		{
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				prgbGamma[i].dR = g_prgbGamma[i].dR;
				prgbGamma[i].dG = g_prgbGamma[i].dG;
				prgbGamma[i].dB = g_prgbGamma[i].dB;
			}
		}
		char szFile[256], szFileDrv[256],szFileXml[256];
		CString szName = dlg.GetPathName();
		
		sprintf_s(szFile, "%s.txt", (LPCTSTR)szName.Left(szName.Find(".txt")));
		sprintf_s(szFileDrv, "%s.bin", (LPCTSTR)szName.Left(szName.Find(".txt")));
		sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".txt")));
		SaveGammaTable(szFile, szFileDrv, szFileXml, prgbGamma);
	}
}

void CTargetDlg::SaveGammaCalcWithTargetLv()
{
	int i;
	COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];
	
	CFileDialog dlg(FALSE, "xml", "Gamma", OFN_OVERWRITEPROMPT, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		double dGammaTarget[GAMMA_LEVEL_TOTAL];
		double dLvTarget[GAMMA_LEVEL_TOTAL];
		double dGammaLiner[GAMMA_LEVEL_TOTAL];
		double dMeasureLv[GAMMA_LEVEL_TOTAL];

		POSITION pos;
		CHROMATICITY* pcmMeasure;
		if ((pos = g_cmMeasureList.FindIndex(0)) == NULL) return;
		else pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);

		double diffLv = pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY-pcmMeasure[0].dY;
		for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		{
			dGammaLiner[i] = i;
			dMeasureLv[i] = pcmMeasure[i].dY;
			dLvTarget[i] = pcmMeasure[0].dY + diffLv * pow(g_pdGammaIdxS[i] / (double)(GAMMA_LEVEL_TOTAL - 1), g_dPowerFactor);
		}

		GenerateTable(dGammaTarget, dLvTarget, dGammaLiner, dMeasureLv, GAMMA_LEVEL_TOTAL, g_nPatternLevel);
		for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		{
			prgbGamma[i].dR = prgbGamma[i].dG = prgbGamma[i].dB = dGammaTarget[i];
		}
		char szFile[256], szFileDrv[256], szFileXml[256];
		CString szName = dlg.GetPathName();
		
		sprintf_s(szFile, "%s.txt", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileDrv, "%s.bin", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".xml")));		
		SaveGammaTable(szFile, szFileDrv, szFileXml, prgbGamma);
	}
}

void CTargetDlg::OnSaveGamma() 
{

	if (g_cmMeasureList.GetCount() > 0 && 
		CT_REF_TYPE_MANUAL_GAMMA == m_nTargetCTRefType && 
		g_nSCurveColor == SELECT_COLOR_WHITE)
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		
		SubMenu.AppendMenu(MF_STRING ,100, "No Calc");
		SubMenu.AppendMenu(MF_STRING ,101, "Calc with target Lv Curve");
		
		POINT curPos;
		::GetCursorPos(&curPos);
		
		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
		
		if (nSelection == 100)
			SaveGammaNoCalc();
		else if (nSelection == 101)
			SaveGammaCalcWithTargetLv();
	}
	else
		SaveGammaNoCalc();
}

void CTargetDlg::CreateTargetTable()
{
	LVITEM lvi;
	int nIndex = 0, nSize;
	CRect rectTargetTableList;

	m_ctrlListTargetTable.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	GetDlgItem(IDC_LIST_TARGET_TABLE)->GetClientRect(&rectTargetTableList);
	nSize = (rectTargetTableList.Width()-18);

	m_ctrlListTargetTable.InsertColumn(0, "Index", LVCFMT_LEFT, nSize*3/7);
	m_ctrlListTargetTable.InsertColumn(1, "Lv", LVCFMT_LEFT, nSize*4/7);

	m_bRefresh = FALSE;
	m_ctrlListTargetTable.DeleteAllItems();
	while (nIndex < g_nLvTotal)
	{
		lvi.mask =  LVIF_IMAGE;
		lvi.iItem = nIndex;

		lvi.iSubItem = 0;
		m_ctrlListTargetTable.InsertItem(&lvi); // Set index column
		
		lvi.iSubItem = 1;
		m_ctrlListTargetTable.SetItem(&lvi); // Set red column

		nIndex++;
	}
	m_bRefresh = TRUE;
}

void CTargetDlg::CleanTargetTable()
{
	LVITEM lvi;
	int nIndex = 0;

	m_bRefresh = FALSE;
	m_ctrlListTargetTable.DeleteAllItems();
	while (nIndex < g_nLvTotal)
	{
		lvi.mask =  LVIF_IMAGE;
		lvi.iItem = nIndex;

		lvi.iSubItem = 0;
		m_ctrlListTargetTable.InsertItem(&lvi); // Set index column
		
		lvi.iSubItem = 1;
		m_ctrlListTargetTable.SetItem(&lvi); // Set red column

		nIndex++;
	}
	m_bRefresh = TRUE;
}

void CTargetDlg::SetTargetTableText()
{
	int nIndex = 0;
	char szText[16];

	m_bRefresh = FALSE;
	while (nIndex < g_nLvTotal)
	{
		sprintf(szText, "%d", (int)g_dptTargetTable[nIndex].x);
		m_ctrlListTargetTable.SetItemText(nIndex, 0, szText);

		sprintf(szText, "%.3lf", g_dptTargetTable[nIndex].y);
		m_ctrlListTargetTable.SetItemText(nIndex, 1, szText);

		nIndex++;
	}
	m_bRefresh = TRUE;
}

void CTargetDlg::OnItemchangedListTargetTable(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	m_nTargetTableGammaIndex = (int)g_dptTargetTable[pNMListView->iItem].x;
	if (m_bRefresh && g_dptTargetTable != NULL && m_nTargetTableGammaIndex != m_nTargetTableGammaIndexOld)
	{
		DrawTargetLvCurve(g_nLoadLvType);
		m_nTargetTableGammaIndexOld = m_nTargetTableGammaIndex;
	}
	
	*pResult = 0;
}

void CTargetDlg::OnSpinXyMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	g_dXYMax = g_dXYMax+pNMUpDown->iDelta*0.01;
	if (g_dXYMax > 0.8) g_dXYMax = 0.8;
	if (g_dXYMax <= g_dXYMin) g_dXYMax = g_dXYMin+0.01;
	sprintf(szText, "%.2lf", g_dXYMax);
	SetDlgItemText(IDC_STATIC_XY_MAX, szText);

	DrawTargetxyCurve();
	g_bReDrawMeasurePattern = TRUE;
	
	*pResult = 0;
}

void CTargetDlg::OnSpinXyMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	g_dXYMin = g_dXYMin+pNMUpDown->iDelta*0.01;
	if (g_dXYMin < 0) g_dXYMin = 0;
	if (g_dXYMin >= g_dXYMax) g_dXYMin = g_dXYMax-0.01;
	sprintf(szText, "%.2lf", g_dXYMin);
	SetDlgItemText(IDC_STATIC_XY_MIN, szText);

	DrawTargetxyCurve();
	g_bReDrawMeasurePattern = TRUE;

	*pResult = 0;
}

void CTargetDlg::SetExcelTarget(Worksheets* pexSheets, double* dTargetLv, int nInterval)
{
	int i;
	double dLv, dGamma;
	int nStep = GAMMA_LEVEL_TOTAL / nInterval;

	g_pexSheet->AttachDispatch(pexSheets->GetItem(COleVariant((short)1))); // Get each sheet

	COleSafeArray saRet;
	DWORD numElements[2];
	long index[2];

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1), COleVariant((short)3)));
	numElements[0]= 1;   //Number of rows in the range.
	numElements[1]= 3;

	saRet.Create(VT_BSTR, 2, numElements);

	VARIANT v;
	CString s;
	VariantInit(&v);
	v.vt = VT_BSTR;

	index[0] = 0;
	index[1] = 0;

	s = "Index";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "Lv";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "Gamma";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	VariantClear(&v);
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();

/*

	LPDISPATCH lpDisp; 
	Font fontBG;

	lpDisp = g_pexRange->GetFont();
	fontBG.AttachDispatch(lpDisp);
	fontBG.SetColorIndex(COleVariant((short)4));

  //set   background   color   
  lpDisp = g_pexRange->GetInterior();   
  Interior cellinterior;   
  cellinterior.AttachDispatch(lpDisp);   
  cellinterior.SetColorIndex(COleVariant((short)3));  
  cellinterior.ReleaseDispatch();

  lpDisp   =   g_pexRange->GetBorders();
  Borders   bds;   
  bds.AttachDispatch(lpDisp);
  bds.SetLineStyle(COleVariant((short)1));
  g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

  char szCell[32];
  for (i = 1; i < 57; i++)
  {
  sprintf(szCell, "A%d", i);
  g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
  lpDisp = g_pexRange->GetInterior();
  cellinterior.AttachDispatch(lpDisp);   
  cellinterior.SetColorIndex(COleVariant((short)i));
  cellinterior.ReleaseDispatch();
  }

*/
	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A2"), COleVariant("A2")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)nInterval), COleVariant((short)3)));
	numElements[0]= nInterval;   //Number of rows in the range.
	numElements[1]= 3;   //Number of columns in the range.
	saRet.Create(VT_R8, 2, numElements);

	for (i = 0; i < nInterval; i++)
	{
		double dIndex;

		dLv = dTargetLv[i*nStep];
		dGamma = dTargetLv[i*nStep]/dTargetLv[GAMMA_LEVEL_TOTAL-1];

		index[0] = i;

		index[1] = 0;
		dIndex = i*nStep;
		saRet.PutElement(index, &dIndex);
		(index[1])++;

		saRet.PutElement(index, &dLv);
		(index[1])++;
		saRet.PutElement(index, &dGamma);
	}
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();

 // lpDisp   =   g_pexRange->GetBorders();   
 // bds;   
 // bds.AttachDispatch(lpDisp);
 //bds.SetLineStyle(COleVariant((short)4)); 
  //bds.SetWeight(COleVariant((short)4)); 
}

void CTargetDlg::TargetXYSmoothing(int nInterval)
{
	int i, j, nStep = GAMMA_LEVEL_TOTAL/nInterval;

	DPOINT TargetXY[GAMMA_LEVEL_TOTAL];

	for (i = 0; i<GAMMA_LEVEL_TOTAL; i++)
	{
		TargetXY[i].x = g_pcmTarget[i].dx*10000;
		TargetXY[i].y = g_pcmTarget[i].dy*10000;
	}

	double* x = new double[nInterval];
	double* y = new double[nInterval];
	double dTemp;
	int nCount;
	for (i = 0; i < nInterval; i++)
	{
		x[i] = i * nStep;
		if (i > 0 && i < nInterval-1)
		{
			dTemp = 0, nCount = 0;
			for (j = i - (nStep/32); j <= i + (nStep/32); j++)
			{
				if (j > 0 && j < nInterval-1)
				{
					dTemp = TargetXY[j*nStep].x+dTemp;
					nCount = nCount+1;
				}
				
			}
			y[i] = dTemp/nCount;
		}
		else
		{
			y[i] = TargetXY[i * nStep].x;
		}
	}

	double *dy = new double[nInterval];
	tangent(y,dy,nInterval);

	double s,xa;
	for(xa = x[0]; xa <= x[nInterval-1]; xa+=1)
	{
		s=spline(x,y,dy,xa,nInterval);
		TargetXY[(int)xa].x = s;
	}

	delete [] x;
	delete [] y;
	delete [] dy;

	x = new double[nInterval];
	y = new double[nInterval];
	for (i = 0; i < nInterval; i++)
	{
		x[i] = i * nStep;
		y[i] = TargetXY[i * nStep].y;
	}

	dy = new double[nInterval];
	tangent(y,dy,nInterval);

	for(xa = x[0]; xa <= x[nInterval-1]; xa+=1)
	{
		s=spline(x,y,dy,xa,nInterval);
		TargetXY[(int)xa].y = s;
	}

	delete [] x;
	delete [] y;
	delete [] dy;

	for (i = 0; i<GAMMA_LEVEL_TOTAL; i++)
	{
		g_pcmTarget[i].dx = TargetXY[i].x/10000;
		g_pcmTarget[i].dy = TargetXY[i].y/10000;
	}

	DrawTargetxyCurve();
}

void CTargetDlg::OnSetfocusEditDaylightT() 
{
	m_bCalcXY = TRUE;
	((CEdit*)GetDlgItem(IDC_EDIT_DAYLIGHT_T))->SetReadOnly(FALSE);
	((CEdit*)GetDlgItem(IDC_EDIT_DAYLIGHT_X))->SetReadOnly(TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_DAYLIGHT_Y))->SetReadOnly(TRUE);
}

void CTargetDlg::OnSetfocusEditDaylightXY() 
{
	m_bCalcXY = FALSE;
	((CEdit*)GetDlgItem(IDC_EDIT_DAYLIGHT_T))->SetReadOnly(TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_DAYLIGHT_X))->SetReadOnly(FALSE);
	((CEdit*)GetDlgItem(IDC_EDIT_DAYLIGHT_Y))->SetReadOnly(FALSE);
}

void CTargetDlg::InitialQueue()
{
	RemoveAllQueue();
	AddTailQueue(FALSE);
	m_nCurQueSel = 0;
}

void CTargetDlg::AddQueue(BOOL bRedraw/*=TRUE*/)
{
	int nCount = m_CveDataList.GetCount();
	for (int i = m_nCurQueSel+1; i < nCount; i++)
	{
		RemoveTailQueue();
	}
	AddTailQueue(bRedraw);

	m_nCurQueSel = m_CveDataList.GetCount()-1;
	if (bRedraw) SetQueBtn();
	m_bNeedRefreshQueBtn = !bRedraw;
}

void CTargetDlg::AddTailQueue(BOOL bRedraw/*=TRUE*/)
{
	CVE_DATA *cveData = new CVE_DATA;
	BackupData(cveData);
	cveData->nID = m_nDoCount;
	m_CveDataList.AddTail(cveData);
	m_nDoCount++;
	if (m_CveDataList.GetCount() > MAX_CVE_HISTORY) RemoveHeadQueue();
	if (bRedraw)
	{
		SetDlgItemInt(IDC_STATIC_DO_ID, cveData->nID);
		m_dlgSCurve.SetDlgItemInt(IDC_STATIC_DO_ID, cveData->nID);
	}
}

void CTargetDlg::RemoveTailQueue()
{
	CVE_DATA *cveData;

	cveData = (CVE_DATA*) m_CveDataList.GetTail();
	m_CveDataList.RemoveTail();
	free(cveData);
}

void CTargetDlg::RemoveHeadQueue()
{
	CVE_DATA *cveData;
	cveData = (CVE_DATA*) m_CveDataList.GetHead();
	m_CveDataList.RemoveHead();
	free(cveData);
}

void CTargetDlg::RemoveAllQueue()
{
	int j, nCount;
	CVE_DATA *cveData;

	nCount = m_CveDataList.GetCount();
	for (j = nCount-1; j >= 0; j--)
	{
		cveData = (CVE_DATA*)m_CveDataList.GetTail();
		m_CveDataList.RemoveTail();
		free(cveData);
	}
}

void CTargetDlg::BackupData(CVE_DATA *cveData)
{
/*
	int nCveType;
	DPOINT dptStart, dptLeft, dptMid, dptRight, dptEnd;
	DPOINT dptLeftExt, dptMidLeft, dptMidRight, dptRightExt; // Extend
	DPOINT dptStartR, dptLeftR, dptMidR, dptRightR, dptEndR;
	DPOINT dptStartG, dptLeftG, dptMidG, dptRightG, dptEndG;
	DPOINT dptStartB, dptLeftB, dptMidB, dptRightB, dptEndB;
*/
	cveData->nCveType = g_nSCurveType;
	cveData->nPTExt = g_nSPointExtend;
	cveData->nCveColor = g_nSCurveColor;

	memcpy(&cveData->dptStart, &m_dptStart, sizeof(DPOINT));
	memcpy(&cveData->dptLeft, &m_dptLeft, sizeof(DPOINT));
	memcpy(&cveData->dptMid, &m_dptMid, sizeof(DPOINT));
	memcpy(&cveData->dptRight, &m_dptRight, sizeof(DPOINT));
	memcpy(&cveData->dptEnd, &m_dptEnd, sizeof(DPOINT));

	memcpy(&cveData->dptLeftExt, &m_dptLeftExt, sizeof(DPOINT));
	memcpy(&cveData->dptMidLeft, &m_dptMidLeft, sizeof(DPOINT));
	memcpy(&cveData->dptMidRight, &m_dptMidRight, sizeof(DPOINT));
	memcpy(&cveData->dptRightExt, &m_dptRightExt, sizeof(DPOINT));

	memcpy(&cveData->dptStartR, &m_dptStartR, sizeof(DPOINT));
	memcpy(&cveData->dptLeftR, &m_dptLeftR, sizeof(DPOINT));
	memcpy(&cveData->dptMidR, &m_dptMidR, sizeof(DPOINT));
	memcpy(&cveData->dptRightR, &m_dptRightR, sizeof(DPOINT));
	memcpy(&cveData->dptEndR, &m_dptEndR, sizeof(DPOINT));

	memcpy(&cveData->dptStartG, &m_dptStartG, sizeof(DPOINT));
	memcpy(&cveData->dptLeftG, &m_dptLeftG, sizeof(DPOINT));
	memcpy(&cveData->dptMidG, &m_dptMidG, sizeof(DPOINT));
	memcpy(&cveData->dptRightG, &m_dptRightG, sizeof(DPOINT));
	memcpy(&cveData->dptEndG, &m_dptEndG, sizeof(DPOINT));

	memcpy(&cveData->dptStartB, &m_dptStartB, sizeof(DPOINT));
	memcpy(&cveData->dptLeftB, &m_dptLeftB, sizeof(DPOINT));
	memcpy(&cveData->dptMidB, &m_dptMidB, sizeof(DPOINT));
	memcpy(&cveData->dptRightB, &m_dptRightB, sizeof(DPOINT));
	memcpy(&cveData->dptEndB, &m_dptEndB, sizeof(DPOINT));
}

void CTargetDlg::RestoreData(CVE_DATA *cveData)
{
	g_nSCurveType = cveData->nCveType;
	g_nSPointExtend = cveData->nPTExt;
	g_nSCurveColor = cveData->nCveColor;

	memcpy(&m_dptStart, &cveData->dptStart, sizeof(DPOINT));
	memcpy(&m_dptLeft, &cveData->dptLeft, sizeof(DPOINT));
	memcpy(&m_dptMid, &cveData->dptMid, sizeof(DPOINT));
	memcpy(&m_dptRight, &cveData->dptRight, sizeof(DPOINT));
	memcpy(&m_dptEnd, &cveData->dptEnd, sizeof(DPOINT));

	memcpy(&m_dptLeftExt, &cveData->dptLeftExt, sizeof(DPOINT));
	memcpy(&m_dptMidLeft, &cveData->dptMidLeft, sizeof(DPOINT));
	memcpy(&m_dptMidRight, &cveData->dptMidRight, sizeof(DPOINT));
	memcpy(&m_dptRightExt, &cveData->dptRightExt, sizeof(DPOINT));

	memcpy(&m_dptStartR, &cveData->dptStartR, sizeof(DPOINT));
	memcpy(&m_dptLeftR, &cveData->dptLeftR, sizeof(DPOINT));
	memcpy(&m_dptMidR, &cveData->dptMidR, sizeof(DPOINT));
	memcpy(&m_dptRightR, &cveData->dptRightR, sizeof(DPOINT));
	memcpy(&m_dptEndR, &cveData->dptEndR, sizeof(DPOINT));

	memcpy(&m_dptStartG, &cveData->dptStartG, sizeof(DPOINT));
	memcpy(&m_dptLeftG, &cveData->dptLeftG, sizeof(DPOINT));
	memcpy(&m_dptMidG, &cveData->dptMidG, sizeof(DPOINT));
	memcpy(&m_dptRightG, &cveData->dptRightG, sizeof(DPOINT));
	memcpy(&m_dptEndG, &cveData->dptEndG, sizeof(DPOINT));

	memcpy(&m_dptStartB, &cveData->dptStartB, sizeof(DPOINT));
	memcpy(&m_dptLeftB, &cveData->dptLeftB, sizeof(DPOINT));
	memcpy(&m_dptMidB, &cveData->dptMidB, sizeof(DPOINT));
	memcpy(&m_dptRightB, &cveData->dptRightB, sizeof(DPOINT));
	memcpy(&m_dptEndB, &cveData->dptEndB, sizeof(DPOINT));


	if (g_nSCurveColor != SELECT_COLOR_WHITE)
	{
		m_bEnableSCurveOnTimePreview = TRUE;
		((CButton*)GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(m_bEnableSCurveOnTimePreview);
	}
	((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(g_bAutoTargetLv);

	// Extend
	((CButton*)GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);
	((CButton*)m_dlgSCurve.GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend); 
	if (g_nSPointExtend > 1) m_bExtendPointAdv = TRUE;
	else m_bExtendPointAdv = FALSE;

	Invalidate(FALSE);
	SetRadioCurve(g_nSCurveType);

	UpdateGammaIndex();
	DrawSCurve(g_nLoadLvType);
	m_dlgSCurve.DrawSCurve(g_nLoadLvType);
	DrawTargetLvCurve(g_nLoadLvType);
}

void CTargetDlg::OnUndo() 
{
	Undo();
}

void CTargetDlg::Undo() 
{
	if (m_nCurQueSel > 0)
	{
		m_nCurQueSel -= 1;

		CVE_DATA *cveData = (CVE_DATA*)m_CveDataList.GetAt(m_CveDataList.FindIndex(m_nCurQueSel));
		RestoreData(cveData);
		SetDlgItemInt(IDC_STATIC_DO_ID, cveData->nID);
		m_dlgSCurve.SetDlgItemInt(IDC_STATIC_DO_ID, cveData->nID);
	}
	SetQueBtn();
}

void CTargetDlg::OnRedo() 
{
	Redo();
}

void CTargetDlg::Redo() 
{
	if (m_nCurQueSel < m_CveDataList.GetCount()-1)
	{
		m_nCurQueSel += 1;

		CVE_DATA *cveData = (CVE_DATA*)m_CveDataList.GetAt(m_CveDataList.FindIndex(m_nCurQueSel));
		RestoreData(cveData);
		SetDlgItemInt(IDC_STATIC_DO_ID, cveData->nID);
		m_dlgSCurve.SetDlgItemInt(IDC_STATIC_DO_ID, cveData->nID);
	}
	SetQueBtn();
}

void CTargetDlg::SetQueBtn()
{
	// History Control
	if (m_nCurQueSel == 0)
	{
		GetDlgItem(IDC_BTN_UNDO)->EnableWindow(FALSE);
		m_dlgSCurve.GetDlgItem(IDC_BTN_UNDO)->EnableWindow(FALSE);
	}
	else
	{
		GetDlgItem(IDC_BTN_UNDO)->EnableWindow(TRUE);
		m_dlgSCurve.GetDlgItem(IDC_BTN_UNDO)->EnableWindow(TRUE);
	}
	if (m_nCurQueSel == m_CveDataList.GetCount()-1 || m_CveDataList.IsEmpty())
	{
		GetDlgItem(IDC_BTN_REDO)->EnableWindow(FALSE);
		m_dlgSCurve.GetDlgItem(IDC_BTN_REDO)->EnableWindow(FALSE);
	}
	else
	{
		GetDlgItem(IDC_BTN_REDO)->EnableWindow(TRUE);
		m_dlgSCurve.GetDlgItem(IDC_BTN_REDO)->EnableWindow(TRUE);
	}
}

void CTargetDlg::SetTargetLvUseTable()
{
	g_nSCurveColor = SELECT_COLOR_WHITE;
	m_nTargetCTRefType = CT_REF_TYPE_TARGET_XY;
	m_bRefPanelOrgCurve = FALSE;
}
