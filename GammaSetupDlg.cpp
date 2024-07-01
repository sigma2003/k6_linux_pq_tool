/*
*SPDX-FileContributor:  GammaSetup implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "GammaSelDlg.h"
#include "TargetDlg.h"
#include "FineTuneDlg.h"
#include "GammaSetupDlg.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define WM_ON_MEASURE_CORRECTION_MSG WM_USER+1001

extern CTargetDlg *g_pTarget;
extern CFineTuneDlg *m_pFineTune;
extern CMainFrame *g_pMainFrame;
extern CFrmConnect *g_CFrmConnect;

/////////////////////////////////////////////////////////////////////////////
// CGammaSetupDlg dialog

CGammaSetupDlg::CGammaSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaSetupDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaSetupDlg)
	m_strGammaTableLabel = _T("");
	m_bAddGammaCRC = FALSE;
	m_strMsg = _T("");
	m_strPercent = _T("0");
	//}}AFX_DATA_INIT
	g_nPatternLevel = (int)((pow((double)2, (double)g_nPanelBit) - 1) * pow((double)2, (double)(10 - g_nPanelBit)));
	m_bRebackToolMode = FALSE;
}


void CGammaSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaSetupDlg)
	DDX_Control(pDX, IDC_STATIC_PERCENT, m_ctrlStaticPercent);
	DDX_Control(pDX, IDC_PROGRESS, m_ctrlProgress);
	DDX_Control(pDX, IDC_STATIC_MESSAGE, m_ctrlStaticMsg);
	DDV_MaxChars(pDX, m_strGammaTableLabel, 31);
	DDX_Text(pDX, IDC_STATIC_MESSAGE, m_strMsg);
	DDX_Text(pDX, IDC_STATIC_PERCENT, m_strPercent);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGammaSetupDlg, CDialog)
	//{{AFX_MSG_MAP(CGammaSetupDlg)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_RADIO_LV_CURVE, OnRadioTargetLv)
	ON_BN_CLICKED(IDC_BTN_LOAD_TARGET_LV, OnLoadTargetLv)
	ON_BN_CLICKED(IDC_RADIO_XY_CURVE, OnRadioTargetXY)
	ON_BN_CLICKED(IDC_BTN_LOAD_TARGET_XY, OnLoadTargetXY)
	ON_BN_CLICKED(IDC_BTN_MEASURE_CORRECTION, OnMeasureCorrection)
	ON_BN_CLICKED(IDC_BTN_SAVE_GAMMA, OnSaveGamma)
	ON_BN_CLICKED(IDC_BTN_SAVE_SETTING, OnSaveSetting)
	ON_BN_CLICKED(IDC_BTN_LOAD_SETTING, OnLoadSetting)
	ON_BN_CLICKED(IDC_BTN_CHANGE_DIR, OnChangeDir)
	ON_MESSAGE(WM_ON_MEASURE_CORRECTION_MSG, NotifyMeasureCorrection)

	ON_BN_CLICKED(IDC_BTN_LOAD_DATA, OnLoadData)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_RADIO_LV_TABLE, OnRadioTargetLv)
	ON_BN_CLICKED(IDC_RADIO_XY_TABLE, OnRadioTargetXY)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_GAMMA_ENABLE, &CGammaSetupDlg::OnGammaEnable)
	ON_BN_CLICKED(IDC_BTN_GAMMA_DISABLE, &CGammaSetupDlg::OnGammaDisable)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaSetupDlg message handlers

BOOL CGammaSetupDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

#ifdef CUSTOMER
	GetDlgItem(IDC_CHECK_GAMMA_BIN_EXTEND)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_GAMMA_BIN_EXTEND)->ShowWindow(SW_HIDE);
#endif

	// Operation Setting
	InitInterval((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL));
	InitGammaLevel((CComboBox*)GetDlgItem(IDC_COMBO_GAMMA_BITS));
	InitPanelPixel((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_BITS));
	InitDithering((CComboBox*)GetDlgItem(IDC_COMBO_DITHERING));

	// Message
	m_pStaticMsg = &m_ctrlStaticMsg;
	m_pProgress = &m_ctrlProgress;
	m_pProgress->SetRange(0, 100);
	m_pStaticPercent = &m_ctrlStaticPercent;
	m_ctrlProgress.SetPos(atoi(m_strPercent));

	((CButton*)GetDlgItem(IDC_CHECK_MEASURE_RGB))->SetCheck(g_bIsMeasureRGB);
	((CButton*)GetDlgItem(IDC_CHECK_AUTO_SMOOTH))->SetCheck(g_m_bSmooth);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CGammaSetupDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	char szText[32];

	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL), g_nInterval);
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_GAMMA_BITS), g_nGammaBit);
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_BITS), g_nPanelBit);
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_DITHERING), g_nDithering);

	SetDlgItemText(IDC_STATIC_DIR, g_szWorkDir);

	SetTargetLvItems(g_nLoadLvType);

	SetEditDoubleText(IDC_EDIT_POWER_FACTOR, g_dPowerFactor);
	SetEditDoubleText(IDC_EDIT_LV_MIN, g_dLvMinLimit);
	SetEditDoubleText(IDC_EDIT_LV_MAX, g_dLvMaxLimit);

	SetTargetXYItems(g_nLoadxyType);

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

	_itoa(g_nLoopCount, szText, 10);
	SetDlgItemText(IDC_EDIT_LOOP_COUNT, szText);

	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CGammaSetupDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	int nIndex = 0;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_INTERVAL)
			{
				nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL))->GetCurSel();
				((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL))->GetLBText(nIndex, szText);

				g_nInterval = atoi(szText);
			}
			else if (nCtrlID == IDC_COMBO_GAMMA_BITS)
			{
				nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_GAMMA_BITS))->GetCurSel();
				((CComboBox*)GetDlgItem(IDC_COMBO_GAMMA_BITS))->GetLBText(nIndex, szText);

				g_nGammaBit = atoi(szText);
				g_nPatternLevel = (int)((pow((double)2, (double)g_nPanelBit) - 1) * pow((double)2, (double)(10 - g_nPanelBit)));

				if (g_CFrmConnect->m_bTvConnect) 
				{
					g_CFrmConnect->WriteRegByAddr(0x5840c000, (g_CFrmConnect->ReadRegByAddr(0x5840c000)&0xfeffffff)+0);
				}
			}
			else if (nCtrlID == IDC_COMBO_PANEL_BITS)
			{
				nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_BITS))->GetCurSel();
				((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_BITS))->GetLBText(nIndex, szText);

				g_nPanelBit = atoi(szText);
				g_nPatternLevel = (int)((pow((double)2, (double)g_nPanelBit) - 1) * pow((double)2, (double)(10 - g_nPanelBit)));
				InitInterval((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL));


				if (g_nPanelBit == 10)
				{
					g_nDithering = 10;
					SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_DITHERING), g_nDithering);
					g_nDitheringBit = ((CComboBox*)GetDlgItem(IDC_COMBO_DITHERING))->GetCurSel();
					if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c000, (g_CFrmConnect->ReadRegByAddr(0x5840c000)&0xfffffcff)+g_nDitheringBit);
				}
			}
			else if (nCtrlID == IDC_COMBO_DITHERING)
			{
				g_nDitheringBit = nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_DITHERING))->GetCurSel();
				((CComboBox*)GetDlgItem(IDC_COMBO_DITHERING))->GetLBText(nIndex, szText);

				g_nDithering = atoi(szText);
				if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c000, (g_CFrmConnect->ReadRegByAddr(0x5840c000)&0xfffffcff)+g_nDitheringBit); // Enable dithering effect
			}
			break;

		case CBN_DROPDOWN:
			break;

		case EN_CHANGE:
			if (nCtrlID == IDC_EDIT_MAX_LIGHT_X)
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
			}
			else if (nCtrlID == IDC_EDIT_LV_MIN)
			{
				GetDlgItemText(IDC_EDIT_LV_MIN, szText, 32);
				g_dLvMinLimit = atof(szText);
			}
			else if (nCtrlID == IDC_EDIT_LV_MAX)
			{
				GetDlgItemText(IDC_EDIT_LV_MAX, szText, 32);
				g_dLvMaxLimit = atof(szText);
			}
			else if (nCtrlID == IDC_EDIT_LOOP_COUNT)
			{
				GetDlgItemText(IDC_EDIT_LOOP_COUNT, szText, 32);
				g_nLoopCount = atoi(szText);

				if (g_nLoopCount > 5)
					g_nLoopCount = 5;
			}

			break; 

		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_TARGET_LV_AUTO)
			{
				g_bAutoTargetLv = ((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->GetCheck();
				GetDlgItem(IDC_EDIT_LV_MIN)->EnableWindow(!g_bAutoTargetLv);
				GetDlgItem(IDC_EDIT_LV_MAX)->EnableWindow(!g_bAutoTargetLv);
			}
			else if (nCtrlID == IDC_CHECK_MEASURE_RGB)
			{
				g_bIsMeasureRGB = ((CButton*)GetDlgItem(IDC_CHECK_MEASURE_RGB))->GetCheck();
			}
			else if (nCtrlID == IDC_BTN_ENABLE_GAMMA_PATTERN)
			{
				SetGammaPatternGen(TRUE);
			}
			else if (nCtrlID == IDC_BTN_DISABLE_GAMMA_PATTERN)
			{
				SetGammaPatternGen(FALSE);
			}
			else if (nCtrlID==IDC_CHECK_AUTO_SMOOTH)
			{
				g_m_bSmooth = ((CButton*)GetDlgItem(IDC_CHECK_AUTO_SMOOTH))->GetCheck();
			}

			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}


BOOL CGammaSetupDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CGammaSetupDlg::InitInterval(CComboBox* pCombo) 
{
	int i;
	char szText[32];

	for (i = pCombo->GetCount()-1; i >= 0; i--)
	{
		pCombo->DeleteString(i);
	}

	for (i = 5; i <= g_nPanelBit; i++)
	{
		sprintf_s(szText, "%d intervals", (int)pow(2, (double)i));
		pCombo->AddString(szText);
	}

	if (pow(2, (double)g_nPanelBit) < g_nInterval) g_nInterval = (int)pow(2, (double)g_nPanelBit);	
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL), g_nInterval);
}

void CGammaSetupDlg::InitGammaLevel(CComboBox* pCombo) 
{
	pCombo->AddString("10-bit system");
	pCombo->AddString("12-bit system");
}

void CGammaSetupDlg::InitPanelPixel(CComboBox* pCombo) 
{
	pCombo->AddString("6-bit panel");
	pCombo->AddString("8-bit panel");
	pCombo->AddString("10-bit panel");
}

void CGammaSetupDlg::InitDithering(CComboBox* pCombo)
{
	pCombo->AddString("12-bit");
	pCombo->AddString("10-bit");
	pCombo->AddString("9-bit");
	pCombo->AddString("8-bit");
}

void CGammaSetupDlg::SetTargetLvItems(int nLoadType) 
{
	if (g_bThreadRunning) return; // Add by Ren

	if (nLoadType == SELECT_TYPE_LV_CURVE)
	{
		((CButton*)GetDlgItem(IDC_RADIO_LV_CURVE))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_RADIO_LV_TABLE))->SetCheck(0);

		GetDlgItem(IDC_STATIC_POWER_FACTOR)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_POWER_FACTOR)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_NOTE)->EnableWindow(TRUE);

		GetDlgItem(IDC_BTN_LOAD_TARGET_LV)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_LOAD_TARGET_LV)->ShowWindow(SW_HIDE);
	}
	else if (nLoadType == SELECT_TYPE_LV_TABLE)
	{
		((CButton*)GetDlgItem(IDC_RADIO_LV_CURVE))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_LV_TABLE))->SetCheck(1);

		GetDlgItem(IDC_STATIC_POWER_FACTOR)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_POWER_FACTOR)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_NOTE)->EnableWindow(FALSE);

		GetDlgItem(IDC_BTN_LOAD_TARGET_LV)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_LOAD_TARGET_LV)->ShowWindow(SW_SHOW);
	}
	if (g_bAutoTargetLv == 0)
	{
		((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(0);
		GetDlgItem(IDC_EDIT_LV_MIN)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LV_MAX)->EnableWindow(TRUE);
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(1);
		GetDlgItem(IDC_EDIT_LV_MIN)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LV_MAX)->EnableWindow(FALSE);
	}
}


void CGammaSetupDlg::SetTargetXYItems(int nLoadType) 
{
	if (g_bThreadRunning) return; // Add by Ren

	if (nLoadType == SELECT_TYPE_XY_CURVE)
	{
		((CButton*)GetDlgItem(IDC_RADIO_XY_CURVE))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_RADIO_XY_TABLE))->SetCheck(0);

		GetDlgItem(IDC_BTN_LOAD_TARGET_XY)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_LOAD_TARGET_XY)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_DARK)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_DARK_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_DARK_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_DARK_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_DARK_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_BEFORE_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_BEFORE_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_BEFORE_TOTAL)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_AFTER_TOTAL)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_T)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->EnableWindow(TRUE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_TOTAL)->EnableWindow(TRUE);

		SetTargetColorTemp(g_pcmTarget);
	}
	else if (nLoadType == SELECT_TYPE_XY_TABLE)
	{
		((CButton*)GetDlgItem(IDC_RADIO_XY_CURVE))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_XY_TABLE))->SetCheck(1);

		GetDlgItem(IDC_BTN_LOAD_TARGET_XY)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_LOAD_TARGET_XY)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_DARK)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_DARK_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_DARK_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_DARK_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_DARK_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_BEFORE_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_BEFORE_TOTAL)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_BEFORE_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_AFTER_TOTAL)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_X)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_Y)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_T)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_MAX_LIGHT_AFTER_STEP)->EnableWindow(FALSE);
		GetDlgItem(IDC_STATIC_MAX_LIGHT_AFTER_TOTAL)->EnableWindow(FALSE);
	}
}

void CGammaSetupDlg::SetEditDoubleText(int nCtrlID, double dValue) 
{
	char szText[32];

	_gcvt(dValue, 5, szText);

	if (strrchr(szText, '.') - szText == (int)strlen(szText) - 1) // Remove "." if integer
		strtok(szText, "."); // Will update original text

	SetDlgItemText(nCtrlID, szText);
}

void CGammaSetupDlg::OnRadioTargetLv() 
{
	int i;

	if (g_bThreadRunning) return; // Add by Ren

	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		g_pcmTarget[i].dY = -1;

	if (((CButton*)GetDlgItem(IDC_RADIO_LV_CURVE))->GetCheck())
		g_nLoadLvType = SELECT_TYPE_LV_CURVE;
	else if (((CButton*)GetDlgItem(IDC_RADIO_LV_TABLE))->GetCheck())
	{
		FILE *fp;

		g_nLoadLvType = SELECT_TYPE_LV_TABLE;
		if (strcmp(g_szTargetLvFile, "") != 0)
		if ((fp = fopen(g_szTargetLvFile, "r")) != NULL)
		{
			fclose(fp);
			for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++) g_pcmTarget[i].dY = -1;
			LoadTargetLv(g_szTargetLvFile, g_pcmTarget);

			if (g_dptTargetTable != NULL) delete [] g_dptTargetTable;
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

			if (g_nLvTotal < GAMMA_LEVEL_TOTAL) TargetLvSPline(g_pcmTarget);
		}
		g_pTarget->SetTargetLvUseTable();
	}
	SetTargetLvItems(g_nLoadLvType);
}


void CGammaSetupDlg::OnRadioTargetXY() 
{
	int i;

	if (g_bThreadRunning) return; // Add by Ren

	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		g_pcmTarget[i].dx = g_pcmTarget[i].dy = -1;

	if (((CButton*)GetDlgItem(IDC_RADIO_XY_CURVE))->GetCheck())
		g_nLoadxyType = SELECT_TYPE_XY_CURVE;

	else if (((CButton*)GetDlgItem(IDC_RADIO_XY_TABLE))->GetCheck())
	{
		FILE *fp;

		g_nLoadxyType = SELECT_TYPE_XY_TABLE;
		if (strcmp(g_szTargetXYFile, "") != 0)
		if ((fp = fopen(g_szTargetXYFile, "r")) != NULL)
		{
			fclose(fp);
			for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++) g_pcmTarget[i].dx = g_pcmTarget[i].dy = -1;
			LoadTargetXY(g_szTargetXYFile, g_pcmTarget);
		}
	}
	SetTargetXYItems(g_nLoadxyType);
}


void CGammaSetupDlg::OnLoadTargetLv() 
{
	CFileDialog dlg(TRUE, "txt", "TargetLv", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Target Lv Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++) g_pcmTarget[i].dY = -1;
		sprintf_s(g_szTargetLvFile, "%s", (LPCTSTR)dlg.GetPathName());
		LoadTargetLv(g_szTargetLvFile, g_pcmTarget);

		if (g_dptTargetTable != NULL) delete [] g_dptTargetTable;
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
		if (g_nLvTotal < GAMMA_LEVEL_TOTAL) TargetLvSPline(g_pcmTarget);
	}
}

void CGammaSetupDlg::OnLoadTargetXY() 
{
	CFileDialog dlg(TRUE, "txt", "Targetxy", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Target xy Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		for (int i = 0; i < GAMMA_LEVEL_TOTAL; i++) g_pcmTarget[i].dx = g_pcmTarget[i].dy = -1;
		sprintf_s(g_szTargetXYFile, "%s", (LPCTSTR)dlg.GetPathName());
		LoadTargetXY(g_szTargetXYFile, g_pcmTarget);
	}
}
LRESULT CGammaSetupDlg::NotifyMeasureCorrection(WPARAM wParam, LPARAM lParam)
{
	OnMeasureCorrection();
	return 0;
}
// Modify by Ren begin
// MultiThread
void CGammaSetupDlg::OnMeasureCorrection() 
{
	char szText[256];
	GetDlgItemText(IDC_BTN_MEASURE_CORRECTION, szText, 256);
	if (strcmp(szText, "Stop") == 0)
	{
		g_CFrmConnect->m_bIRQ = TRUE;
		return;
	}

	if (g_nLoadLvType == SELECT_TYPE_LV_TABLE)
	{
		FILE *fp;
	
		if (strcmp(g_szTargetLvFile, "") == 0 || (fp = fopen(g_szTargetLvFile, "r")) == NULL)
		{
			AfxMessageBox("Please load Target Lv Table first.");
			return;
		}
		fclose(fp);
	}
	if (g_nLoadxyType == SELECT_TYPE_XY_TABLE)
	{
		FILE *fp;
	
		if (strcmp(g_szTargetXYFile, "") == 0 || (fp = fopen(g_szTargetXYFile, "r")) == NULL)
		{
			AfxMessageBox("Please load Target x, y Table first.");
			return;
		}
		fclose(fp);
	}

	// begin Thread
	HANDLE hMeasureCorrection;
	g_bThreadRunning = TRUE;

	hMeasureCorrection = (HANDLE)_beginthreadex(0 , 0 , CGammaSetupDlg::MeasureCorrectionFunc , (LPVOID)this , 0 , 0);
    
	if (hMeasureCorrection != NULL)
	{
		CloseHandle(hMeasureCorrection);
	}
}
// Modify by Ren end

void CGammaSetupDlg::SetGammaPatternGen(BOOL bEnable)
{
	static unsigned long dpy_dtype;

	if (g_CFrmConnect->m_bTvConnect)
	{
		if(bEnable)
		{
			dpy_dtype = g_CFrmConnect->ReadRegByAddr(0x5840c51c);
			g_CFrmConnect->WriteRegByAddr(0x5840c51c, 1); 
		}
		else
		{
			g_CFrmConnect->WriteRegByAddr(0x5840c51c, dpy_dtype); 
		}
		int iEnable = 0;
		if (bEnable) iEnable = 0x1000000;
		g_CFrmConnect->WriteRegByAddr(0x5840c0e4, (g_CFrmConnect->ReadRegByAddr(0x5840c0e4)&0xfeffffff)+iEnable); // Matrix fix input
		if (bEnable) iEnable = 0x100;
		g_CFrmConnect->WriteRegByAddr(0x5840c6ac, (g_CFrmConnect->ReadRegByAddr(0x5840c6ac)&0xfffffeff)+iEnable); // Bypass YCC2RGB Matri
	}
	else AfxMessageBox("Please connect TV first.");
}

// Add by Ren begin
unsigned __stdcall CGammaSetupDlg::MeasureCorrectionFunc(LPVOID arg)
{
	CGammaSetupDlg* apThis = (CGammaSetupDlg*)arg;

 	if (!g_CFrmConnect->m_bTvConnect) 
 	{
 		AfxMessageBox(_T("Please Connect Tv"), MB_ICONERROR);
		g_CFrmConnect->m_bIRQ = FALSE;
		g_bThreadRunning = FALSE;
 		return 0;
 	}

	int i,ret = 0;
	int nIndex = 0;
	CPtrList pWndCtrlList;
	unsigned long ulTemp = 0, dpy_dtype = 0, dpy_fl_detect_en = 0;
	char ccolor_mtx_flag =	FALSE;

	// Disable Window Control
	CWnd * pWndCtrl = apThis->GetDlgItem(IDC_BTN_CHANGE_DIR);
	
	if (g_CFrmConnect->m_bTvConnect) ulTemp = g_CFrmConnect->ReadRegByAddr(0x5840caa8)&0x100;
	if (g_CFrmConnect->m_bTvConnect) dpy_dtype = g_CFrmConnect->ReadRegByAddr(0x5840c51c);
	if (g_CFrmConnect->m_bTvConnect) dpy_fl_detect_en = g_CFrmConnect->ReadRegByAddr(0x5840c6ac);
	if(ulTemp == 0x1)
	{
		ccolor_mtx_flag = TRUE;
		g_CFrmConnect->WriteRegByAddr(0x5840caa8, 0);
		
	}
	
	for (i=0; pWndCtrl != NULL && pWndCtrl->IsWindowEnabled(); i++)
	{
		pWndCtrlList.AddTail(pWndCtrl);
		pWndCtrl->EnableWindow(FALSE);
		pWndCtrl = apThis->GetNextDlgTabItem(pWndCtrl);
	}

	apThis->GetDlgItem(IDC_BTN_MEASURE_CORRECTION)->EnableWindow(TRUE);
	apThis->SetDlgItemText(IDC_BTN_MEASURE_CORRECTION, "Stop");

	// Start Measure & Correction
	if ((g_bCAConnect && g_CFrmConnect->m_bTvConnect) || g_nToolMode == 2363)
	{
		apThis->saResult = new COleSafeArray [g_nLoopCount];
		apThis->saResultExt = new COleSafeArray [g_nLoopCount];
		apThis->saResultStr = new COleSafeArray [g_nLoopCount];
		apThis->saResultStrExt = new COleSafeArray [g_nLoopCount];

		// Remote CA-210 On
		//if (g_bCAConnect) g_CA.Enable_Measurement(TRUE); //Add by Ren

		//Initial
		int i, nCount;
		nCount = g_rgbGammaList.GetCount();

		
		if (nCount > 0)
		{
			for (i = nCount-1; i >= 0; i--)
			{
				g_prgbGamma = (COLORRGB*)g_rgbGammaList.GetAt(g_rgbGammaList.FindIndex(i));
				g_rgbGammaList.RemoveTail();
				free(g_prgbGamma);
			}
			
			NewData((LPVOID*)&g_prgbGamma, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL, -100);
			g_rgbGammaList.AddTail(g_prgbGamma);
		}

		nCount = g_cmMeasureList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			g_pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(g_cmMeasureList.FindIndex(i));
			g_cmMeasureList.RemoveTail();
			free(g_pcmMeasure);
		}
		nCount = g_rgbMeasureList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			g_prgbMeasure = (COLORRGB*)g_rgbMeasureList.GetAt(g_rgbMeasureList.FindIndex(i));
			g_rgbMeasureList.RemoveTail();
			free(g_prgbMeasure);
		}
		nCount = g_rgbMaxList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			g_prgbMax = (COLORRGB*)g_rgbMaxList.GetAt(g_rgbMaxList.FindIndex(i));
			g_rgbMaxList.RemoveTail();
			free(g_prgbMax);
		}
		nCount = g_rgbMinList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			g_prgbMin = (COLORRGB*)g_rgbMinList.GetAt(g_rgbMinList.FindIndex(i));
			g_rgbMinList.RemoveTail();
			free(g_prgbMin);
		}

		if (g_nToolMode == 2363)
		{
			g_nLoopCount = 1;
		}
		else
		{
			 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c51c, 1);  // c51c VIP_reg_dpy_dpy_dtype
			 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c0e4, (g_CFrmConnect->ReadRegByAddr(0x5840c0e4)&0xfeffffff)+0x1000000); //Matrix fix input
			 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c6ac, (g_CFrmConnect->ReadRegByAddr(0x5840c6ac)&0xfffffeff)+0x100); // Bypass YCC2RGB Matrix
			 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfffffcff)); // Disable OSD
		}

		while (nIndex < g_nLoopCount)
		{
			apThis->m_nCurLoop = nIndex + 1;


			memcpy(g_prgbGammaOrg, g_prgbGamma, sizeof(COLORRGB)*GAMMA_LEVEL_TOTAL);

			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				if (g_nGammaBit == 12)
				{
					g_prgbGammaOrg[i].dR = (double)ROUND(g_prgbGammaOrg[i].dR*4)/4;
					g_prgbGammaOrg[i].dG = (double)ROUND(g_prgbGammaOrg[i].dG*4)/4;
					g_prgbGammaOrg[i].dB = (double)ROUND(g_prgbGammaOrg[i].dB*4)/4;
				}
				else
				{
					g_prgbGammaOrg[i].dR = ROUND(g_prgbGammaOrg[i].dR);
					g_prgbGammaOrg[i].dG = ROUND(g_prgbGammaOrg[i].dG);
					g_prgbGammaOrg[i].dB = ROUND(g_prgbGammaOrg[i].dB);
				}
			}
			
			NewData((LPVOID*)&g_prgbGamma, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL, -100);

			if (g_nToolMode != 2363)
			{
				g_CFrmConnect->WriteRegByAddr(0x5840c090, (g_CFrmConnect->ReadRegByAddr(0x5840c090) & 0xfffffeff) + 0);
				ret = WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);
				if (!ret || g_CFrmConnect->m_bIRQ) {
					apThis->SetDlgItemText(IDC_BTN_MEASURE_CORRECTION, "Measure and Correction");
					g_CFrmConnect->m_bIRQ = FALSE;
					g_bThreadRunning = FALSE;
					return 0;
				}
			}
			apThis->GenerateMeasureData(&g_pcmMeasure, &g_prgbMeasure, &g_prgbMax, &g_prgbMin); // Step 1, 2
			if (g_nToolMode == 2363 && !g_bReadExcel)
			{
				//free(g_prgbGamma);
				//g_prgbGamma = NULL;
				break;
			}

			if (apThis->m_nCurLoop == 1)
			{	
				//base on panel max/min RGB stand gamma
				CorrectGamma(g_prgbCorrect, g_pdLvCorrect); // Step 3a, 3b  stand gamma RGB & x,y,Y curve calculate base on  panel's max/min RGB
				SetTargetChroma(g_pcmTarget, g_prgbTarget); // Step 3,4, g_pcmTarget's Y modify by g_pdLvCorrect that convert from g_prgbCorrect
				GammaColorTempCorrection(g_pcmEstimate, g_prgbEstimate); // Step 5
			}			
			
			CorrectByTargetRGB(g_prgbGamma, g_prgbEstimate, g_prgbGammaOrg, g_prgbMeasure, GAMMA_LEVEL_TOTAL, g_nPatternLevel);

			if(g_m_bSmooth && nIndex==0)
			{
				g_prgbGamma[0].dR=0;
				g_prgbGamma[0].dG=0;
				g_prgbGamma[0].dB=0;
			}

			g_rgbGammaList.AddTail(g_prgbGamma);

			//apThis->SetResultValue(apThis->m_nCurLoop-1, TRUE);
			apThis->SetResultValue(apThis->m_nCurLoop-1, FALSE);

			m_pFineTune->AddQueue(FALSE);
			nIndex++;
		}

		if (g_nToolMode == 2363)
		{
			if (!g_bReadExcel) {
			}
			else if (g_CFrmConnect->m_bTvConnect)
				{
						ret = WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);
						if (!ret || g_CFrmConnect->m_bIRQ) {
							apThis->SetDlgItemText(IDC_BTN_MEASURE_CORRECTION, "Measure and Correction");
							g_CFrmConnect->m_bIRQ = FALSE;
							g_bThreadRunning = FALSE;
							return 0;
						}

				}
		}
		else
		{
			// Remote CA-210 Off
			//if (g_bCAConnect) g_CA.Enable_Measurement(FALSE); //Add by Ren
		}

		 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfffffcff)+0x1100); // Enable OSD

		if (g_nToolMode != 2363 && !g_CFrmConnect->m_bIRQ)
		{
			// Dump Excel log
			g_bExcelRunning = TRUE;
			Excel_Init();
			Excel_CreateWorkBook(&g_pexBook, &g_pexSheets, TRUE, g_nLoopCount-3); // Internal used
			Excel_CreateWorkBook(&g_pexBookExt, &g_pexSheetsExt, TRUE, g_nLoopCount-3); // External used
			//apThis->SetExcelResult(g_pexSheets, TRUE); // Internal used
			apThis->SetExcelResult(g_pexSheetsExt, FALSE); // External used

			//apThis->SaveExcelFile(g_pexBook, FALSE, TRUE); // Internal used
			apThis->SaveExcelFile(g_pexBookExt, TRUE, FALSE); // External used

			Excel_Destroy();

			apThis->MoveExcelFile();
			g_bExcelRunning = FALSE;
		}

		delete [] apThis->saResult;
		delete [] apThis->saResultExt;
		delete [] apThis->saResultStr;
		delete [] apThis->saResultStrExt;
	}
	else
	{
		char szBuf[256];
		sprintf_s(szBuf, "Connection State : CA=%d, TV=%d", g_bCAConnect, g_CFrmConnect->m_bTvConnect);
		apThis->m_pStaticMsg->SetWindowText(szBuf);
	}

	// Enable Window Control
	POSITION pos;
	pos = pWndCtrlList.FindIndex(0);
	for (i=0; i<pWndCtrlList.GetCount(); i++)
	{
		pWndCtrl = (CWnd*)pWndCtrlList.GetNext(pos);
		pWndCtrl->EnableWindow(TRUE);
	}


	apThis->SetDlgItemText(IDC_BTN_MEASURE_CORRECTION, "Measure and Correction");
	g_CFrmConnect->m_bIRQ = FALSE;
	g_bThreadRunning = FALSE;
	if (apThis->m_bRebackToolMode) g_nToolMode	= 1039;

	if(ccolor_mtx_flag == TRUE)
	{
		 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840caa8, 0x100);
	}

	 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c51c, dpy_dtype); 

	if (g_CFrmConnect->m_bTvConnect)
	{
		g_CFrmConnect->WriteRegByAddr(0x5840c6ac, dpy_fl_detect_en);
	}

	if(g_m_bSmooth)
		m_pFineTune->AutoSmoothGamma();
	return 0;
}
// Add by Ren end


/**
 * @brief Generate Measured Data
 *
 * This function 
 *
 * @param ppcmMeasure : keep the x, y, Lv value from CA-210 in each internal pattern
 * @return n/a
*/
void CGammaSetupDlg::GenerateMeasureData(CHROMATICITY** ppcmMeasure, COLORRGB** pprgbMeasure, COLORRGB** pprgbMax, COLORRGB** pprgbMin) 
{
	double dMR[GAMMA_LEVEL_TOTAL], dMG[GAMMA_LEVEL_TOTAL], dMB[GAMMA_LEVEL_TOTAL];

	NewData((LPVOID*)ppcmMeasure, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);
	NewData((LPVOID*)pprgbMeasure, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
	NewData((LPVOID*)pprgbMax, DATA_TYPE_RGB, 1, 0); // From Small To Big
	NewData((LPVOID*)pprgbMin, DATA_TYPE_RGB, 1, GAMMA_LEVEL_TOTAL); // From Big to Small

	MeasurePanel(*ppcmMeasure);
	
	if (g_nToolMode == 2363 && !g_bReadExcel) 
	{
		free(*ppcmMeasure);		*ppcmMeasure = NULL;
		free(*pprgbMeasure);	*pprgbMeasure = NULL;
		free(*pprgbMax);		*pprgbMax = NULL;
		free(*pprgbMin);		*pprgbMin = NULL;
		return;
	}

	GenerateAllSteps(*ppcmMeasure, *pprgbMeasure, (double *) g_dMatrixXYZ2RGB, GAMMA_LEVEL_TOTAL, g_nInterval, g_nPatternLevel);
	
	// Get max and min of R, G, B from pprgbMeasure, then copy to g_prgbMin(pprgbMin) and g_prgbMax(pprgbMax)
	TransferIn(*pprgbMeasure, dMR, dMG, dMB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
	GetExtremeValue(dMR, 0, GAMMA_LEVEL_TOTAL, &((*pprgbMax)->dR), &((*pprgbMin)->dR));
	GetExtremeValue(dMG, 0, GAMMA_LEVEL_TOTAL, &((*pprgbMax)->dG), &((*pprgbMin)->dG));
	GetExtremeValue(dMB, 0, GAMMA_LEVEL_TOTAL, &((*pprgbMax)->dB), &((*pprgbMin)->dB));

	g_cmMeasureList.AddTail(*ppcmMeasure);
	g_rgbMeasureList.AddTail(*pprgbMeasure);
	g_rgbMaxList.AddTail(*pprgbMax);
	g_rgbMinList.AddTail(*pprgbMin);
	g_nMaxPosition = g_cmMeasureList.GetCount();
	g_nCurrentPosition = g_nMaxPosition-1;
	g_bDrawReadResult = FALSE;
}

void CGammaSetupDlg::OnSaveGamma() 
{
	if (g_rgbGammaList.GetCount() < 2)
	{
		AfxMessageBox("Please run Measure and Correction first.");
		return;
	}

	POSITION pos = NULL;
	COLORRGB* prgbGamma;
	int nIndex = 1;

	CFileDialog dlg(FALSE, "xml", "Gamma", OFN_OVERWRITEPROMPT, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		while (nIndex < g_rgbGammaList.GetCount())
		{
			pos = g_rgbGammaList.FindIndex(nIndex);
			prgbGamma = (COLORRGB*)g_rgbGammaList.GetAt(pos);

			char szFile[256], szFileDrv[256], szFileXml[256];
			CString szName = dlg.GetPathName();

			if (g_rgbGammaList.GetCount() == 2)
			{
				sprintf_s(szFile, "%s.txt", (LPCTSTR)szName.Left(szName.Find(".xml")));
				sprintf_s(szFileDrv, "%s.bin", (LPCTSTR)szName.Left(szName.Find(".xml")));
				sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".xml")));
			}
			else
			{
				sprintf_s(szFile, "%s%d.txt", (LPCTSTR)szName.Left(szName.Find(".xml")), nIndex);
				sprintf_s(szFileDrv, "%s%d.bin", (LPCTSTR)szName.Left(szName.Find(".xml")), nIndex);
				sprintf_s(szFileXml, "%s%d.xml", (LPCTSTR)szName.Left(szName.Find(".xml")), nIndex);
			}

			SaveGammaTable(szFile, szFileDrv, szFileXml, prgbGamma);

			nIndex++;
		}
	}
}

/**
 * @brief generate internal pattern then get Chromaticity from CA210/	CA310/ CA410
 *
 * This function 
 *
 * @param pcmMeasure : keep the x, y, Lv value from CA-210 in each internal pattern
 * @return n/a
*/
void CGammaSetupDlg::MeasurePanel(CHROMATICITY* pcmMeasure)
{
	char szMsg[256], szPos[16];
	int nPos, nInterval = 0, nIndex = 0;
	int nStep = GAMMA_LEVEL_TOTAL / g_nInterval;

	m_pStaticMsg->SetWindowText("Start measure panel ..");
	
	if (g_nToolMode == 2363)
	{
		if (!(g_bReadExcel=GetExcelResult(m_nCurLoop)))
			return;
	}

	//SetLvxyCalMode for CA410
	//if (g_nToolMode != 2363)
	//{
 //		g_CA.SetxyLvMode(); 
 //		Sleep(100);
	//}
        
	// Capture max of R, G, B, W
	if (m_nCurLoop == 1)
	{
		if (g_nToolMode != 2363)
		{
			GetPanelMatrix(GAMMA_LEVEL_TOTAL-1, m_pStaticMsg);   //g_pcmMaxR g_pcmMaxG g_pcmMaxB g_pcmMaxW g_dMatrixRGB2XYZ g_dMatrixXYY2RGB
		}
		else
		{
			g_pcmMaxR->dx = g_pcmMaxRExcel.dx;
			g_pcmMaxR->dy = g_pcmMaxRExcel.dy;
			g_pcmMaxR->dY = g_pcmMaxRExcel.dY;
			g_pcmMaxG->dx = g_pcmMaxGExcel.dx;
			g_pcmMaxG->dy = g_pcmMaxGExcel.dy;
			g_pcmMaxG->dY = g_pcmMaxGExcel.dY;
			g_pcmMaxB->dx = g_pcmMaxBExcel.dx;
			g_pcmMaxB->dy = g_pcmMaxBExcel.dy;
			g_pcmMaxB->dY = g_pcmMaxBExcel.dY;
			g_pcmMaxW->dx = g_pcmMaxWExcel.dx;
			g_pcmMaxW->dy = g_pcmMaxWExcel.dy;
			g_pcmMaxW->dY = g_pcmMaxWExcel.dY;
			g_pcmMin->dx = g_pcmMinExcel.dx;
			g_pcmMin->dy = g_pcmMinExcel.dy;
			g_pcmMin->dY = g_pcmMinExcel.dY;

			ComputePanelMatrix((double*)g_dMatrixRGB2XYZ, (double*)g_dMatrixXYZ2RGB, g_pcmMaxR, g_pcmMaxG, g_pcmMaxB, g_pcmMaxW);
		}
	}


    if (g_CFrmConnect->m_bTvConnect & !g_CFrmConnect->m_bIRQ)
    {
        g_CFrmConnect->WriteRegByAddr(0x5840c090, g_CFrmConnect->ReadRegByAddr(0x5840c090)&0xfffffeff+0); // Enable Gamma Table effect
        g_CFrmConnect->WriteRegByAddr(0x5840c000, (g_CFrmConnect->ReadRegByAddr(0x5840c000)&0xfffffcff)+g_nDitheringBit<<8); // Enable dithering effect
        g_CFrmConnect->WriteRegByAddr(0x5840c000, ((g_CFrmConnect->ReadRegByAddr(0x5840c000) | 0x00000010))); // Enable TNR effect
    }
		
    // Capture panel RGB chromaticity
    if (g_nPanelBit == 10 && g_nDithering == 10) 
    {
        g_bPanel10BitMeasure = TRUE;
         if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c020, (g_CFrmConnect->ReadRegByAddr(0x5840c020) & 0xfffffcff) + 0x100);
    }

    if (m_nCurLoop == 1 && g_bIsMeasureRGB == 1)  //g_pcmMeasureR[1024]  g_pcmMeasureG[1024]  g_pcmMeasureB[1024]
    {
        int nStep = GAMMA_LEVEL_TOTAL / g_nInterval;
        double dx[GAMMA_LEVEL_TOTAL], dy[GAMMA_LEVEL_TOTAL], dY[GAMMA_LEVEL_TOTAL];

         if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c054, (g_CFrmConnect->ReadRegByAddr(0x5840c054) & 0xff000000));
         if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c05c, (g_CFrmConnect->ReadRegByAddr(0x5840c05c) & 0xff00));

        // Capture R
        nInterval = 0;
        while (nInterval < g_nInterval)
        {
            if (g_CFrmConnect->m_bIRQ) return;
            nIndex = nStep * nInterval;
            if (g_nToolMode != 2363)
			{
				GetChromaticity(nIndex, 0, 0, &g_pcmMeasureR[nIndex]);
			}
			else
			{
				g_pcmMeasureR[nIndex].dx = g_pcmMeasureRExcel[nIndex].dx;
				g_pcmMeasureR[nIndex].dy = g_pcmMeasureRExcel[nIndex].dy;
				g_pcmMeasureR[nIndex].dY = g_pcmMeasureRExcel[nIndex].dY;
			}

			// Show percentage message
			nPos = nIndex * 100 / GAMMA_LEVEL_TOTAL;
			sprintf_s(szPos, "%d", nPos);
			sprintf_s(szMsg, "Measure Red : Index = %d, x = %lf, y = %lf, Y = %lf\nLoop%d", nIndex, g_pcmMeasureR[nIndex].dx, g_pcmMeasureR[nIndex].dy, g_pcmMeasureR[nIndex].dY, m_nCurLoop);

			m_pProgress->SetPos(nPos);
			m_pStaticPercent->SetWindowText(szPos);
			m_pStaticMsg->SetWindowText(szMsg);

            nInterval++;
        }
        
        if ((g_nInterval-1)*nStep < g_nPatternLevel)
        {
            if (g_nToolMode != 2363)
            {
                GetChromaticity(g_nPatternLevel, 0, 0, &g_pcmMeasureR[g_nPatternLevel]);
			}
			else
			{
				g_pcmMeasureR[g_nPatternLevel].dx = g_pcmMeasureRExcel[g_nPatternLevel].dx;
				g_pcmMeasureR[g_nPatternLevel].dy = g_pcmMeasureRExcel[g_nPatternLevel].dy;
				g_pcmMeasureR[g_nPatternLevel].dY = g_pcmMeasureRExcel[g_nPatternLevel].dY;
			}
        }


        // Capture G
        nInterval = 0;
        while (nInterval < g_nInterval)
        {
        	if (g_CFrmConnect->m_bIRQ) return;
        	nIndex = nStep * nInterval;
        	if (g_nToolMode != 2363)
        	{
        		GetChromaticity(0, nIndex, 0, &g_pcmMeasureG[nIndex]);
        	}
        	else
        	{
        		g_pcmMeasureG[nIndex].dx = g_pcmMeasureGExcel[nIndex].dx;
        		g_pcmMeasureG[nIndex].dy = g_pcmMeasureGExcel[nIndex].dy;
        		g_pcmMeasureG[nIndex].dY = g_pcmMeasureGExcel[nIndex].dY;
        	}

        	// Show percentage message
        	nPos = nIndex * 100 / GAMMA_LEVEL_TOTAL;
        	sprintf_s(szPos, "%d", nPos);
        	sprintf_s(szMsg, "Measure Green : Index = %d, x = %lf, y = %lf, Y = %lf\nLoop%d", nIndex, g_pcmMeasureG[nIndex].dx, g_pcmMeasureG[nIndex].dy, g_pcmMeasureG[nIndex].dY, m_nCurLoop);

        	m_pProgress->SetPos(nPos);
        	m_pStaticPercent->SetWindowText(szPos);
        	m_pStaticMsg->SetWindowText(szMsg);

        	nInterval++;
        }
        
        if ((g_nInterval-1)*nStep < g_nPatternLevel)
        {
        	if (g_nToolMode != 2363)
        	{
        		GetChromaticity(0, g_nPatternLevel, 0, &g_pcmMeasureG[g_nPatternLevel]);
        	}
        	else
        	{
        		g_pcmMeasureG[g_nPatternLevel].dx = g_pcmMeasureGExcel[g_nPatternLevel].dx;
        		g_pcmMeasureG[g_nPatternLevel].dy = g_pcmMeasureGExcel[g_nPatternLevel].dy;
        		g_pcmMeasureG[g_nPatternLevel].dY = g_pcmMeasureGExcel[g_nPatternLevel].dY;
        	}
        }

        if (g_nPanelBit == 10 && g_nDithering == 10 && g_nToolMode != 2363)
        {
        	 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c080, 0);
        	 if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c084, ROUND(g_prgbGammaOrg[0].dG) * 1024 * 1024 + ROUND(g_prgbGammaOrg[0].dB) * 1024 + ROUND(g_prgbGammaOrg[0].dR));
        }


        // Capture B
        nInterval = 0;
        while (nInterval < g_nInterval)
        {
        	if (g_CFrmConnect->m_bIRQ) return;
        	nIndex = nStep * nInterval;
        	if (g_nToolMode != 2363)
        	{
        		GetChromaticity(0, 0, nIndex, &g_pcmMeasureB[nIndex]);
        	}
        	else
        	{
        		g_pcmMeasureB[nIndex].dx = g_pcmMeasureBExcel[nIndex].dx;
        		g_pcmMeasureB[nIndex].dy = g_pcmMeasureBExcel[nIndex].dy;
        		g_pcmMeasureB[nIndex].dY = g_pcmMeasureBExcel[nIndex].dY;
        	}

        	// Show percentage message
        	nPos = nIndex * 100 / GAMMA_LEVEL_TOTAL;
        	sprintf_s(szPos, "%d", nPos);
        	sprintf_s(szMsg, "Measure Blue : Index = %d, x = %lf, y = %lf, Y = %lf\nLoop%d", nIndex, g_pcmMeasureB[nIndex].dx, g_pcmMeasureB[nIndex].dy, g_pcmMeasureB[nIndex].dY, m_nCurLoop);

        	m_pProgress->SetPos(nPos);
        	m_pStaticPercent->SetWindowText(szPos);
        	m_pStaticMsg->SetWindowText(szMsg);

        	nInterval++;
        }
        
        if ((g_nInterval-1)*nStep < g_nPatternLevel)
        {
        	if (g_nToolMode != 2363)
        	{
        		GetChromaticity(0, 0, g_nPatternLevel, &g_pcmMeasureB[g_nPatternLevel]);
        	}
        	else
        	{
        		g_pcmMeasureB[g_nPatternLevel].dx = g_pcmMeasureBExcel[g_nPatternLevel].dx;
        		g_pcmMeasureB[g_nPatternLevel].dy = g_pcmMeasureBExcel[g_nPatternLevel].dy;
        		g_pcmMeasureB[g_nPatternLevel].dY = g_pcmMeasureBExcel[g_nPatternLevel].dY;
        	}
        }

        if (nStep > 1)
        {
        	TransferIn(g_pcmMeasureR, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);
        	Interpolation(dx, nStep);
        	Interpolation(dy, nStep);
        	Interpolation(dY, nStep);
        	TransferOut(g_pcmMeasureR, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);

        	TransferIn(g_pcmMeasureG, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);
        	Interpolation(dx, nStep);
        	Interpolation(dy, nStep);
        	Interpolation(dY, nStep);
        	TransferOut(g_pcmMeasureG, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);

        	TransferIn(g_pcmMeasureB, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);
        	Interpolation(dx, nStep);
        	Interpolation(dy, nStep);
        	Interpolation(dY, nStep);
        	TransferOut(g_pcmMeasureB, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);
        }
    }
		
    if(g_nPanelBit == 10 && g_nDithering == 10 && g_nToolMode != 2363)
    {
    	if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c080, 0);
    	if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c084, ROUND(g_prgbGammaOrg[0].dG) * 1024 * 1024 + ROUND(g_prgbGammaOrg[0].dB) * 1024 + ROUND(g_prgbGammaOrg[0].dR));
    }
	
	
    // Capture panel chromaticity
    nInterval = 0;
    while (nInterval < g_nInterval)
    {
        if (g_CFrmConnect->m_bIRQ) return;
        nIndex = nStep * nInterval;
        if (g_nToolMode != 2363)
        {
        	GetChromaticity(nIndex, nIndex, nIndex, &pcmMeasure[nIndex]);
        }
        else
        {
        	pcmMeasure[nIndex].dx = g_pcmMeasureExcel[nIndex].dx;
        	pcmMeasure[nIndex].dy = g_pcmMeasureExcel[nIndex].dy;
        	pcmMeasure[nIndex].dY = g_pcmMeasureExcel[nIndex].dY;
        }

        // Show percentage message
        nPos = nIndex * 100 / GAMMA_LEVEL_TOTAL;
        sprintf_s(szPos, "%d", nPos);
        sprintf_s(szMsg, "Measure panel : Index = %d, x = %lf, y = %lf, Y = %lf\nLoop%d", nIndex, pcmMeasure[nIndex].dx, pcmMeasure[nIndex].dy, pcmMeasure[nIndex].dY, m_nCurLoop);

        m_pProgress->SetPos(nPos);
        m_pStaticPercent->SetWindowText(szPos);
        m_pStaticMsg->SetWindowText(szMsg);

        nInterval++;
    }
	 
    if ((g_nInterval-1)*nStep < g_nPatternLevel)
    {
        if (g_nToolMode != 2363)
        {
            GetChromaticity(g_nPatternLevel, g_nPatternLevel, g_nPatternLevel, &pcmMeasure[g_nPatternLevel]);
        }
        else
        {
            pcmMeasure[g_nPatternLevel].dx = g_pcmMeasureExcel[g_nPatternLevel].dx;
            pcmMeasure[g_nPatternLevel].dy = g_pcmMeasureExcel[g_nPatternLevel].dy;
            pcmMeasure[g_nPatternLevel].dY = g_pcmMeasureExcel[g_nPatternLevel].dY;
        }
    }

    if (g_bPanel10BitMeasure)
    {
        if(g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c080, 0);
        if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c084, ROUND(g_prgbGammaOrg[0].dG) * 1024 * 1024 + ROUND(g_prgbGammaOrg[0].dB) * 1024 + ROUND(g_prgbGammaOrg[0].dR));
    }
	if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c054, (g_CFrmConnect->ReadRegByAddr(0x5840c054) & 0xff000000));
	if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c05c, (g_CFrmConnect->ReadRegByAddr(0x5840c05c) & 0xff00));

    g_bPanel10BitMeasure = FALSE;

    sprintf_s(szPos, "100");
    m_pProgress->SetPos(100);
    m_pStaticPercent->SetWindowText(szPos);
    m_pStaticMsg->SetWindowText("End measure panel!");
}

void CGammaSetupDlg::SetExcelResult(Worksheets* pexSheets, BOOL bIsDump)
{
	char szPos[16], szText[32];

	m_pStaticMsg->SetWindowText("Start dump file ..");
	// Paste SafeArray to Excel
	for (int iLoop = 1; iLoop<=g_nLoopCount; iLoop++)
	{
		g_pexSheet->AttachDispatch(pexSheets->GetItem(COleVariant((short)iLoop))); // Get each sheet
		g_pexSheet->Activate(); // Set default sheet while opening file
		sprintf_s(szText, "Loop%d", iLoop);
		g_pexSheet->SetName(szText);

		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1")));
		if (bIsDump)
		{
			g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)2), COleVariant((short)37)));
			g_pexRange->SetValue2(COleVariant(saResultStr[iLoop-1]));
		}
		else
		{
			g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)2), COleVariant((short)8)));
			g_pexRange->SetValue2(COleVariant(saResultStrExt[iLoop-1]));
		}

		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A3"), COleVariant("A3")));
		if (bIsDump) g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)37)));
		else g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)8)));
		if (bIsDump)
		{
			g_pexRange->SetValue2(COleVariant(saResult[iLoop-1]));
			saResult[iLoop-1].Detach();
		}
		else
		{
			g_pexRange->SetValue2(COleVariant(saResultExt[iLoop-1]));
			saResultExt[iLoop-1].Detach();
		}

		if (bIsDump)
		{
			SetExcelExtreme(GAMMA_LEVEL_TOTAL + 4, bIsDump);
			SetExcelMatrix(GAMMA_LEVEL_TOTAL + 10);
			if (iLoop == 1 && g_bIsMeasureRGB == 1) SetExcelMeasureRGB(GAMMA_LEVEL_TOTAL + 15, bIsDump);
		}
		else
		{
			SetExcelExtreme(GAMMA_LEVEL_TOTAL + 4, bIsDump);
			if (iLoop == 1 && g_bIsMeasureRGB == 1) SetExcelMeasureRGB(1, bIsDump);
		}

		// Set Cell properties
		if (bIsDump)
		{
			LPDISPATCH lpDisp; 
			Excel::Font cellFont;
			Interior cellInterior;
			Borders cellBorders;
			
			//Set Merge
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1"), COleVariant("N1")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O1"), COleVariant("P1")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Q1"), COleVariant("V1")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("W1"), COleVariant("AB1")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AC1"), COleVariant("AH1")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AI1"), COleVariant("AK1")));
			g_pexRange->Merge(COleVariant((short)TRUE));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1034"), COleVariant("C1034")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->SetHorizontalAlignment(COleVariant((long)-4108));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("AK2")));
			g_pexRange->SetHorizontalAlignment(COleVariant((long)-4108));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("AK1")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetBold(COleVariant((short)TRUE));

			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1039"), COleVariant("D1039")));
				g_pexRange->Merge(COleVariant((short)TRUE));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1039"), COleVariant("G1039")));
				g_pexRange->Merge(COleVariant((short)TRUE));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H1039"), COleVariant("J1039")));
				g_pexRange->Merge(COleVariant((short)TRUE));

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1039"), COleVariant("J1040")));
				g_pexRange->SetHorizontalAlignment(COleVariant((long)-4108));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1039"), COleVariant("J1039")));
				lpDisp = g_pexRange->GetFont();
				cellFont.AttachDispatch(lpDisp);
				cellFont.SetBold(COleVariant((short)TRUE));
			}

			// Set Font Color
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B3"), COleVariant("B1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("C3"), COleVariant("C1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("D3"), COleVariant("D1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H3"), COleVariant("H1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I3"), COleVariant("I1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("J3"), COleVariant("J1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("K3"), COleVariant("K1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("L3"), COleVariant("L1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("M3"), COleVariant("M1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("T3"), COleVariant("T1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("U3"), COleVariant("U1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("V3"), COleVariant("V1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Z3"), COleVariant("Z1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AA3"), COleVariant("AA1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AB3"), COleVariant("AB1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AF3"), COleVariant("AF1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AG3"), COleVariant("AG1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AH3"), COleVariant("AH1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AI3"), COleVariant("AI1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AJ3"), COleVariant("AJ1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AK3"), COleVariant("AK1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1028"), COleVariant("G1028")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1029"), COleVariant("G1029")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1030"), COleVariant("G1030")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1031"), COleVariant("G1031")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)16));

			cellFont.ReleaseDispatch();

			//Set BackGround Color
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B2"), COleVariant("B2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("C2"), COleVariant("C2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("D2"), COleVariant("D2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H2"), COleVariant("H2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I2"), COleVariant("I2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("J2"), COleVariant("J2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("K2"), COleVariant("K2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("L2"), COleVariant("L2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("M2"), COleVariant("M2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("T2"), COleVariant("T2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("U2"), COleVariant("U2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("V2"), COleVariant("V2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Z2"), COleVariant("Z2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AA2"), COleVariant("AA2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AB2"), COleVariant("AB2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AF2"), COleVariant("AF2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AG2"), COleVariant("AG2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AH2"), COleVariant("AH2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AI2"), COleVariant("AI2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AJ2"), COleVariant("AJ2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AK2"), COleVariant("AK2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));


			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E2"), COleVariant("F1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("G2"), COleVariant("G1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("N2"), COleVariant("P1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Q2"), COleVariant("R1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("S2"), COleVariant("S1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("W2"), COleVariant("X1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Y2"), COleVariant("Y1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AC2"), COleVariant("AD1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AE2"), COleVariant("AE1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1028"), COleVariant("F1032")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("G1028"), COleVariant("G1032")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));

			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1039"), COleVariant("D1039")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)38));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1039"), COleVariant("G1039")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)35));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H1039"), COleVariant("J1039")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)37));

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1040"), COleVariant("C2064")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)36));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("D1040"), COleVariant("D2064")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)15));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1040"), COleVariant("F2064")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)36));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("G1040"), COleVariant("G2064")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)15));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H1040"), COleVariant("I2064")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)36));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("J1040"), COleVariant("J2064")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)15));
			}

			cellInterior.ReleaseDispatch();

			// Set Borders
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("AK1026")));
			lpDisp = g_pexRange->GetBorders();
			cellBorders.AttachDispatch(lpDisp);
			cellBorders.SetLineStyle(COleVariant((short)1));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1028"), COleVariant("G1032")));
			lpDisp = g_pexRange->GetBorders();
			cellBorders.AttachDispatch(lpDisp);
			cellBorders.SetLineStyle(COleVariant((short)1));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1034"), COleVariant("C1037")));
			lpDisp = g_pexRange->GetBorders();
			cellBorders.AttachDispatch(lpDisp);
			cellBorders.SetLineStyle(COleVariant((short)1));

			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1039"), COleVariant("J2064")));
				lpDisp = g_pexRange->GetBorders();
				cellBorders.AttachDispatch(lpDisp);
				cellBorders.SetLineStyle(COleVariant((short)1));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1040"), COleVariant("J1040")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1039"), COleVariant("A2064")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1039"), COleVariant("D2064")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1039"), COleVariant("G2064")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H1039"), COleVariant("J2064")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			}

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A2"), COleVariant("A1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B2"), COleVariant("D1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E2"), COleVariant("G1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H2"), COleVariant("J1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("K2"), COleVariant("N1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O2"), COleVariant("P1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Q2"), COleVariant("S1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("T2"), COleVariant("V1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("W2"), COleVariant("Y1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Z2"), COleVariant("AB1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AC2"), COleVariant("AE1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AF2"), COleVariant("AH1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AI2"), COleVariant("AK1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A2"), COleVariant("AK2")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1"), COleVariant("N1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O1"), COleVariant("P1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Q1"), COleVariant("V1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("W1"), COleVariant("AB1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AC1"), COleVariant("AH1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("AI1"), COleVariant("AK1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 3, g_covOptional);

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1028"), COleVariant("A1032")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1028"), COleVariant("D1032")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1028"), COleVariant("G1032")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1034"), COleVariant("C1034")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1035"), COleVariant("C1037")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

			cellBorders.ReleaseDispatch();

			// Set Number Format
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E3"), COleVariant("AK1026")));
			g_pexRange->SetNumberFormat(COleVariant("0.0000"));
			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1041"), COleVariant("J2064")));
				g_pexRange->SetNumberFormat(COleVariant("0.0000"));
			}
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E1028"), COleVariant("G1032")));
			g_pexRange->SetNumberFormat(COleVariant("0.0000"));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1035"), COleVariant("C1037")));
			g_pexRange->SetNumberFormat(COleVariant("0.00000"));

			// Freeze Panes
			/*{
				Windows wnds;
				lpDisp = g_pexApp->GetWindows();
				wnds.AttachDispatch(lpDisp);
				Window wnd;
				lpDisp = wnds.GetItem(COleVariant((short)1));
				wnd.AttachDispatch(lpDisp);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B3"), COleVariant("B3")));
				wnd.SetFreezePanes(COleVariant((short)FALSE));
				g_pexRange->Select();
				wnd.SetFreezePanes(COleVariant((short)TRUE));
				wnd.ReleaseDispatch();
				wnds.ReleaseDispatch();
			}*/
		} //bIsDump
		else
		{
			LPDISPATCH lpDisp; 
			Excel::Font cellFont;
			Interior cellInterior;
			Borders cellBorders;

			//Set Merge
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1"), COleVariant("E1")));
			g_pexRange->Merge(COleVariant((short)TRUE));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("F1"), COleVariant("H1")));
			g_pexRange->Merge(COleVariant((short)TRUE));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("H2")));
			g_pexRange->SetHorizontalAlignment(COleVariant((long)-4108));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("H1")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetBold(COleVariant((short)TRUE));

			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I1"), COleVariant("K1")));
				g_pexRange->Merge(COleVariant((short)TRUE));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("L1"), COleVariant("N1")));
				g_pexRange->Merge(COleVariant((short)TRUE));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O1"), COleVariant("Q1")));
				g_pexRange->Merge(COleVariant((short)TRUE));

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I1"), COleVariant("Q2")));
				g_pexRange->SetHorizontalAlignment(COleVariant((long)-4108));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I1"), COleVariant("Q1")));
				lpDisp = g_pexRange->GetFont();
				cellFont.AttachDispatch(lpDisp);
				cellFont.SetBold(COleVariant((short)TRUE));
			}

			// Set Font Color
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("F3"), COleVariant("F1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("G3"), COleVariant("G1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H3"), COleVariant("H1026")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1028"), COleVariant("D1028")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)3));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1029"), COleVariant("D1029")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)10));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1030"), COleVariant("D1030")));
			lpDisp = g_pexRange->GetFont();
			cellFont.AttachDispatch(lpDisp);
			cellFont.SetColorIndex(COleVariant((short)25));

			cellFont.ReleaseDispatch();

			//Set BackGround Color
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("F2"), COleVariant("F2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)38));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("G2"), COleVariant("G2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)35));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("H2"), COleVariant("H2")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)37));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B2"), COleVariant("C1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("D2"), COleVariant("D1026")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1028"), COleVariant("C1030")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)36));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("D1028"), COleVariant("D1030")));
			lpDisp = g_pexRange->GetInterior();
			cellInterior.AttachDispatch(lpDisp);
			cellInterior.SetColorIndex(COleVariant((short)15));

			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I1"), COleVariant("K1")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)38));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("L1"), COleVariant("N1")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)35));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O1"), COleVariant("Q1")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)37));

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I2"), COleVariant("J1026")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)36));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("K2"), COleVariant("K1026")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)15));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("L2"), COleVariant("M1026")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)36));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("N2"), COleVariant("N1026")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)15));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O2"), COleVariant("P1026")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)36));
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("Q2"), COleVariant("Q1026")));
				lpDisp = g_pexRange->GetInterior();
				cellInterior.AttachDispatch(lpDisp);
				cellInterior.SetColorIndex(COleVariant((short)15));
			}

			cellInterior.ReleaseDispatch();

			// Set Borders
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("H1026")));
			lpDisp = g_pexRange->GetBorders();
			cellBorders.AttachDispatch(lpDisp);
			cellBorders.SetLineStyle(COleVariant((short)1));
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1028"), COleVariant("D1030")));
			lpDisp = g_pexRange->GetBorders();
			cellBorders.AttachDispatch(lpDisp);
			cellBorders.SetLineStyle(COleVariant((short)1));

			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I1"), COleVariant("Q1026")));
				lpDisp = g_pexRange->GetBorders();
				cellBorders.AttachDispatch(lpDisp);
				cellBorders.SetLineStyle(COleVariant((short)1));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I2"), COleVariant("Q2")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I1"), COleVariant("K1026")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("M1"), COleVariant("N1026")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("O1"), COleVariant("Q1026")));
				g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			}

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A2"), COleVariant("H2")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1"), COleVariant("E1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("F1"), COleVariant("H1026")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1028"), COleVariant("A1030")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1028"), COleVariant("D1030")));
			g_pexRange->BorderAround(COleVariant((short)1), 3, 1, g_covOptional);

			cellBorders.ReleaseDispatch();

			// Set Number Format
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B3"), COleVariant("G1026")));
			g_pexRange->SetNumberFormat(COleVariant("0.0000"));
			if (iLoop == 1 && g_bIsMeasureRGB == 1)
			{
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("I3"), COleVariant("Q1026")));
				g_pexRange->SetNumberFormat(COleVariant("0.0000"));
			}
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B1028"), COleVariant("D1030")));
			g_pexRange->SetNumberFormat(COleVariant("0.0000"));

			//Draw Chart
			ChartObjects pexChartobjects;
			ChartObject pexChartobject;
			_Chart pexChart;
			CRect rect(300, 50, 800, 400);

			pexChartobjects.AttachDispatch(g_pexSheet->ChartObjects(g_covOptional));
			pexChartobject.AttachDispatch(pexChartobjects.Add(rect.left, rect.top, rect.Width(), rect.Height()));
			pexChart.AttachDispatch(pexChartobject.GetChart());

			VARIANT var;
			var.vt = VT_DISPATCH;
			var.pdispVal = g_pexSheet->GetRange(COleVariant("A2"), COleVariant("C1026"));
			pexChart.ChartWizard(var, // Source
								  COleVariant((short)4), // Gallery = 3D Column
								  g_covOptional, // Format = default 
								  COleVariant((short)2), // PlotBy = xlColumns
								  COleVariant((short)1), // CategoryLabels
								  COleVariant((short)1), // SeriesLabels
								  COleVariant((short)TRUE), // HasLegend
								  COleVariant("Measure Panel x,y Curve"), // Title
								  COleVariant("Index"), // CategoryTitle
								  COleVariant("x,y Value"), // ValueTitles
								  g_covOptional); // ExtraTitle

			// Freeze Panes
			/*{
				Windows wnds;
				lpDisp = g_pexApp->GetWindows();
				wnds.AttachDispatch(lpDisp);
				Window wnd;
				lpDisp = wnds.GetItem(COleVariant((short)1));
				wnd.AttachDispatch(lpDisp);
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B3"), COleVariant("B3")));
				wnd.SetFreezePanes(COleVariant((short)FALSE));
				g_pexRange->Select();
				wnd.SetFreezePanes(COleVariant((short)TRUE));
				wnd.ReleaseDispatch();
				wnds.ReleaseDispatch();
			}*/
		}
	}

/*	if (g_nLoopCount < 3)
		for (int i = 3; i > g_nLoopCount; i--)
		{
			g_pexSheet->AttachDispatch(pexSheets->GetItem(COleVariant((short)i))); // Get each sheet
			g_pexSheet->Delete(); // Delete sheet
		}*/

	g_pexSheet->AttachDispatch(pexSheets->GetItem(COleVariant((short)1))); // Get First sheet
	g_pexSheet->Activate(); // Set default sheet while opening file

//	Excel_DrawChart(nColLBegin, nColRBegin, nRowBegin, nColLEnd, nColREnd, nRowEnd);
	sprintf_s(szPos, "100");
	m_pProgress->SetPos(100);
	m_pStaticPercent->SetWindowText(szPos);
	m_pStaticMsg->SetWindowText("End measure panel!");
}
//Modify by Ren end

// Add by Ren begin
void CGammaSetupDlg::SetResultValue(int nLoop, BOOL bIsDump)
{
	DWORD numElements[2];
	long index[2];//数组的每个维度的索引数组的指针,index[0]表示行,index[1]表示列

	numElements[0]= 2;   //Number of rows in the range.
	if (bIsDump)
	{
		numElements[1]= 37;   //Number of columns in the range.
		saResultStr[nLoop].Create(VT_BSTR, 2, numElements);
	}	
	else
	{
		numElements[1]= 8;
		saResultStrExt[nLoop].Create(VT_BSTR, 2, numElements);
	}


	{
	VARIANT v;
	CString s;
	VariantInit(&v);
	v.vt = VT_BSTR;

	index[0] = 0;
	index[1] = 0;

	if (bIsDump)
	{
		index[0] = 1;
		s = "Index";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		if (nLoop == 0)
			s = "Panel Original Measure";
		else
			s.Format("Gamma%d Measure", nLoop);
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s = "Gamma R'm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gamma G'm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gamma B'm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "xm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "ym";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Rm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Bm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Rs3t";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gs3t";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Bs3t";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvs3t";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		s = "S-Curve";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s = "GmIdxS";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvsct";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		s = "Before correction";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s =	"xt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "yt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Rt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Bt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		s = "After revised Lv";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s = "xt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "yt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Rt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Bt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		s = "After correction";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s = "xt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "yt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Rt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Bt";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		s.Format("Final Gamma%d", nLoop+1);
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s = "Gamma R'm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gamma G'm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gamma B'm";
		v.bstrVal = s.AllocSysString();
		saResultStr[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);

		VariantClear(&v);
	}
	else
	{
		s = "Ver1";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);

		index[0] = 1;
		s = "Index";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		if (nLoop == 0)
			s = "Panel Original Measure";
		else
			s.Format("Gamma%d Measure", nLoop);
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;

		s = "xm";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "ym";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Lvm";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Tm";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		index[0] = 0;
		s.Format("Final Gamma%d", nLoop+1);
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		index[0] = 1;
		s = "Gamma R'm";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gamma G'm";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;

		s = "Gamma B'm";
		v.bstrVal = s.AllocSysString();
		saResultStrExt[nLoop].PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);

		VariantClear(&v);
	}
	}

	long iRow;

	numElements[0]= 1024;   //Number of rows in the range.
	if (bIsDump)
	{
		numElements[1]= 37;   //Number of columns in the range.
		saResult[nLoop].Create(VT_R8, 2, numElements);
	}
	else
	{
		numElements[1]= 8;
		saResultExt[nLoop].Create(VT_R8, 2, numElements);
	}

    for(iRow = 0; iRow < GAMMA_LEVEL_TOTAL; iRow++)
	{
		double dIndex;
		double dT = g_pcmMeasure[iRow].lT;

		index[0] = iRow;
		index[1] = 0;
		if (bIsDump)
		{
			dIndex = iRow;
			saResult[nLoop].PutElement(index, &dIndex);
			(index[1])++;
			if (g_nGammaBit == 12)
			{
				double dR = ROUND(g_prgbGammaOrg[iRow].dR*4);
				double dG = ROUND(g_prgbGammaOrg[iRow].dG*4);
				double dB = ROUND(g_prgbGammaOrg[iRow].dB*4);

				saResult[nLoop].PutElement(index, &dR);
				(index[1])++;
				saResult[nLoop].PutElement(index, &dG);
				(index[1])++;
				saResult[nLoop].PutElement(index, &dB);
				(index[1])++;
			}
			else
			{
				saResult[nLoop].PutElement(index, &g_prgbGammaOrg[iRow].dR);
				(index[1])++;
				saResult[nLoop].PutElement(index, &g_prgbGammaOrg[iRow].dG);
				(index[1])++;
				saResult[nLoop].PutElement(index, &g_prgbGammaOrg[iRow].dB);
				(index[1])++;
			}
			saResult[nLoop].PutElement(index, &g_pcmMeasure[iRow].dx);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmMeasure[iRow].dy);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmMeasure[iRow].dY);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbMeasure[iRow].dR);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbMeasure[iRow].dG);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbMeasure[iRow].dB);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_prgbCorrect[iRow].dR);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbCorrect[iRow].dG);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbCorrect[iRow].dB);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pdLvCorrect[iRow]);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_pdGammaIdxS[iRow]);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pdLvS[iRow]);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_pcmTarget[iRow].dx);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmTarget[iRow].dy);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmTarget[iRow].dY);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_prgbTarget[iRow].dR);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbTarget[iRow].dG);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbTarget[iRow].dB);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_pcmEstimateLv[iRow].dx);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmEstimateLv[iRow].dy);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmEstimateLv[iRow].dY);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_prgbEstimateLv[iRow].dR);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbEstimateLv[iRow].dG);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbEstimateLv[iRow].dB);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_pcmEstimate[iRow].dx);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmEstimate[iRow].dy);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_pcmEstimate[iRow].dY);
			(index[1])++;

			saResult[nLoop].PutElement(index, &g_prgbEstimate[iRow].dR);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbEstimate[iRow].dG);
			(index[1])++;
			saResult[nLoop].PutElement(index, &g_prgbEstimate[iRow].dB);
			(index[1])++;

			if (g_nGammaBit == 12)
			{
				double dR = g_prgbGamma[iRow].dR*4;
				double dG = g_prgbGamma[iRow].dG*4;
				double dB = g_prgbGamma[iRow].dB*4;

				saResult[nLoop].PutElement(index, &dR);
				(index[1])++;
				saResult[nLoop].PutElement(index, &dG);
				(index[1])++;
				saResult[nLoop].PutElement(index, &dB);
			}
			else
			{
				saResult[nLoop].PutElement(index, &g_prgbGamma[iRow].dR);
				(index[1])++;
				saResult[nLoop].PutElement(index, &g_prgbGamma[iRow].dG);
				(index[1])++;
				saResult[nLoop].PutElement(index, &g_prgbGamma[iRow].dB);
			}

		}//bIsDump
		else
		{

			dIndex = iRow;
			saResultExt[nLoop].PutElement(index, &dIndex);
			(index[1])++;
			saResultExt[nLoop].PutElement(index, &g_pcmMeasure[iRow].dx);
			(index[1])++;
			saResultExt[nLoop].PutElement(index, &g_pcmMeasure[iRow].dy);
			(index[1])++;
			saResultExt[nLoop].PutElement(index, &g_pcmMeasure[iRow].dY);
			(index[1])++;
			saResultExt[nLoop].PutElement(index, &dT);
			(index[1])++;
			if (g_nGammaBit == 12)
			{
				double dR = g_prgbGamma[iRow].dR*4;
				double dG = g_prgbGamma[iRow].dG*4;
				double dB = g_prgbGamma[iRow].dB*4;

				saResultExt[nLoop].PutElement(index, &dR);
				(index[1])++;
				saResultExt[nLoop].PutElement(index, &dG);
				(index[1])++;
				saResultExt[nLoop].PutElement(index, &dB);
			}
			else
			{
				saResultExt[nLoop].PutElement(index, &g_prgbGamma[iRow].dR);
				(index[1])++;
				saResultExt[nLoop].PutElement(index, &g_prgbGamma[iRow].dG);
				(index[1])++;
				saResultExt[nLoop].PutElement(index, &g_prgbGamma[iRow].dB);
			}
		}
	}
}
// Add by Ren end

// Modify by Ren begin
void CGammaSetupDlg::SetExcelExtreme(int nIndex, BOOL bIsDump)
{
	int nColumnR = __toascii('A');

	Excel_SetValue(0, nColumnR, nIndex, "Max R :", DATA_TYPE_STRING);
	Excel_SetValue(0, nColumnR, nIndex + 1, "Max G :", DATA_TYPE_STRING);
	Excel_SetValue(0, nColumnR, nIndex + 2, "Max B :", DATA_TYPE_STRING);
	if (bIsDump)
	{
		Excel_SetValue(0, nColumnR, nIndex + 3, "Max W :", DATA_TYPE_STRING);
		Excel_SetValue(0, nColumnR, nIndex + 4, "Min W :", DATA_TYPE_STRING);
	}

    //Create the SAFEARRAY.
	char szCell[10];
	double nTotal = GAMMA_LEVEL_TOTAL - 1;
	COleSafeArray saRet;
	DWORD numElements[2];

	//Fill the SAFEARRAY.
	long index[2];
	long iRow;

	if (bIsDump)
	{
		sprintf_s(szCell, "B%d", nIndex);
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)5), COleVariant((short)6)));
		numElements[0]= 5;   //Number of rows in the range.
		numElements[1]= 6;   //Number of columns in the range.
	}
	else
	{
		sprintf_s(szCell, "B%d", nIndex);
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)3)));
		numElements[0]= 3;   //Number of rows in the range.
		numElements[1]= 3;   //Number of columns in the range.
	}
	saRet.Create(VT_R8, 2, numElements);

	if (bIsDump)
	{
		for (iRow = 0; iRow < 3; iRow++)
		{
			index[0] = iRow;
			index[1] = iRow;
			saRet.PutElement(index, &nTotal);
		}

		(index[0])++;
		for (iRow = 0; iRow < 3; iRow++)
		{
			index[1] = iRow;
			saRet.PutElement(index, &nTotal);
		}
	}

	if (!bIsDump)
	{
		index[0] = 3;
		index[1] = -1;
	}
		index[0] = index[0]-3;
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxR->dx);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxR->dy);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxR->dY);

		(index[0])++;
		index[1] = index[1]-2;
		saRet.PutElement(index, &g_pcmMaxG->dx);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxG->dy);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxG->dY);

		(index[0])++;
		index[1] = index[1]-2;
		saRet.PutElement(index, &g_pcmMaxB->dx);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxB->dy);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxB->dY);

	if (bIsDump)
	{
		(index[0])++;
		index[1] = index[1]-2;
		saRet.PutElement(index, &g_pcmMaxW->dx);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxW->dy);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMaxW->dY);

		(index[0])++;
		index[1] = index[1]-2;
		saRet.PutElement(index, &g_pcmMin->dx);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMin->dy);
		(index[1])++;
		saRet.PutElement(index, &g_pcmMin->dY);
	}

	g_pexRange->SetValue2(COleVariant(saRet));

	saRet.Detach();
}
// Modify by Ren end

// Modify by Ren begin
void CGammaSetupDlg::SetExcelMatrix(int nIndex)
{
	int i, j;

	Excel_SetValue(0, __toascii('A'), nIndex, "Matrix", DATA_TYPE_STRING);

    //Create the SAFEARRAY.
	char szCell[10];
	COleSafeArray saRet;
	DWORD numElements[2];

	//Fill the SAFEARRAY.
	long index[2];

	sprintf_s(szCell, "A%d", nIndex+1);
	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)3)));
	numElements[0]= 3;   //Number of rows in the range.
	numElements[1]= 3;   //Number of columns in the range.
	saRet.Create(VT_R8, 2, numElements);
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 3; j++)
		{
			index[0] = j;
			index[1] = i;
			saRet.PutElement(index, &g_dMatrixXYZ2RGB[j][i]);
		}
	}

	g_pexRange->SetValue2(COleVariant(saRet));

	saRet.Detach();
}
// Modify by Ren end

void CGammaSetupDlg::SetExcelMeasureRGB(int nIndex, BOOL bIsDump)
{
    //Create the SAFEARRAY.
	char szCell[16];
	COleSafeArray saResult, saTitle;
	DWORD numElements[2];

	//Fill the SAFEARRAY.
	long index[2];
	long iRow;

	if (bIsDump)
	{
		sprintf_s(szCell, "A%d", nIndex);
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)2), COleVariant((short)10)));
		numElements[0]= 2;   //Number of rows in the range.
		numElements[1]= 10;   //Number of columns in the range.
	}
	else
	{
		sprintf_s(szCell, "I%d", nIndex);
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)2), COleVariant((short)9)));
		numElements[0]= 2;   //Number of rows in the range.
		numElements[1]= 9;   //Number of columns in the range.
	}
	saTitle.Create(VT_BSTR, 2, numElements);

	{
	VARIANT v;
	CString s;
	VariantInit(&v);
	v.vt = VT_BSTR;


	index[1] = 0;
	if (bIsDump)
	{
		index[0] = 1;

		s = "Index";
		v.bstrVal = s.AllocSysString();
		saTitle.PutElement(index, v.bstrVal);
		SysFreeString(v.bstrVal);
		(index[1])++;
	}

	index[0] = 0;
	s = "Panel R";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	index[0] = 1;
	s = "xm";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "ym";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;
	
	s = "Lvm";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	index[0] = 0;
	s = "Panel G";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	index[0] = 1;
	s = "xm";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "ym";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;
	
	s = "Lvm";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	index[0] = 0;
	s = "Panel B";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	index[0] = 1;
	s = "xm";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "ym";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;
	
	s = "Lvm";
	v.bstrVal = s.AllocSysString();
	saTitle.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);

	VariantClear(&v);
	}

	g_pexRange->SetValue2(COleVariant(saTitle));

	if (bIsDump)
	{
		sprintf_s(szCell, "A%d", nIndex+2);
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)10)));
		numElements[0]= 1024;   //Number of rows in the range.
		numElements[1]= 10;   //Number of columns in the range.
	}
	else
	{
		sprintf_s(szCell, "I%d", nIndex+2);
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)9)));
		numElements[0]= 1024;   //Number of rows in the range.
		numElements[1]= 9;   //Number of columns in the range.
	}
	saResult.Create(VT_R8, 2, numElements);

    for(iRow = 0; iRow < GAMMA_LEVEL_TOTAL; iRow++)
	{
		double dIndex;

		index[0] = iRow;
		index[1] = 0;

			if (bIsDump)
			{
				dIndex = iRow;
				saResult.PutElement(index, &dIndex);
				(index[1])++;
			}
			saResult.PutElement(index, &g_pcmMeasureR[iRow].dx);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureR[iRow].dy);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureR[iRow].dY);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureG[iRow].dx);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureG[iRow].dy);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureG[iRow].dY);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureB[iRow].dx);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureB[iRow].dy);
			(index[1])++;
			saResult.PutElement(index, &g_pcmMeasureB[iRow].dY);
	}

	g_pexRange->SetValue2(COleVariant(saResult));

	saResult.Detach();
}

void CGammaSetupDlg::SaveExcelFile(_Workbook* pexBook, BOOL bHasDialog, BOOL bHasPassword)
{
	char szFile[MAX_PATH];

	if (bHasDialog)
	{
		CFileDialog dlg(FALSE, "xls", "Result.xls", OFN_OVERWRITEPROMPT, "Result Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);
		if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

		if(dlg.DoModal() == IDOK)
		{
			sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
			

			CFileFind fFind;
			if (fFind.FindFile(szFile))
			{
				CFile cfp;
				while (!cfp.Open(szFile, CFile::modeWrite) )
				{
					if (IDOK==MessageBox("Please close result file than press OK.","Save file error!!",MB_OKCANCEL))
					{
					}
					else
					{
						AfxMessageBox("Save result fail!!");
						return;
					}
				}
				cfp.Close();
			}

			Excel_SaveFile(pexBook, szFile, bHasPassword);
			if (strcmp(dlg.GetFileTitle(), "Result") != 0)
			{
				char szNewFile[MAX_PATH]="";
				int nPos = strrchr(szFile, '\\') - szFile + 1;
				strncat(szNewFile, szFile, nPos);
				sprintf_s(m_szIntFile, "%s%s.tmp", szNewFile, (LPCTSTR)dlg.GetFileTitle());
			}
		}
	}
	else
	{
		// Modify by Ren begin
		// Check Is File Exist
		CFileFind fFind;

		sprintf_s(m_szIntFile, "%s\\dump.tmp", g_szWorkDir);

		char szBakFile[MAX_PATH];
		sprintf_s(szBakFile, "%s\\dump.bak", g_szWorkDir);

		if (fFind.FindFile(m_szIntFile))
		{
			if (fFind.FindFile(szBakFile))
			{
				while(!DeleteFile(szBakFile))
				{
					if (IDOK==MessageBox("Please close dump.bak file than press OK.","Dump file error!!",MB_OKCANCEL))
					{
					}
					else
					{
						AfxMessageBox("Dump file fail!!");
						return;
					}
				}

				while(!MoveFile(m_szIntFile, szBakFile))
				{
					if (IDOK==MessageBox("Please close dump.tmp file than press OK.","Dump file error!!",MB_OKCANCEL))
					{
					}
					else
					{
						AfxMessageBox("Dump file fail!!");
						return;
					}
				}
			}
			else
			{
				while(!MoveFile(m_szIntFile, szBakFile))
				{
					if (IDOK==MessageBox("Please close dump.tmp file than press OK.","File error!!",MB_OKCANCEL))
					{
					}
					else
					{
						return;
					}
				}
			}
		}
		Excel_SaveFile(pexBook, m_szIntFile, bHasPassword);
		// Modify by Ren end
	}
}


void CGammaSetupDlg::MoveExcelFile()
{
/*
	// Change file name
	char szNewFile[256]="";
	int nPos = strrchr(m_szIntFile, '\\') - m_szIntFile + 1;
	strncat(szNewFile, m_szIntFile, nPos);

	sprintf_s(szNewFile, "%stmp", szNewFile);

	BOOL bRet = MoveFile(m_szIntFile, szNewFile);
*/
	CFileFind fFind;
	char szFile[MAX_PATH];

	sprintf_s(szFile, "%s\\dump.tmp", g_szWorkDir);

	if (fFind.FindFile(szFile))
	{
		MoveFileEx(szFile, m_szIntFile, MOVEFILE_REPLACE_EXISTING);
	}

}


void CGammaSetupDlg::OnSaveSetting() 
{
	char szFile[256];
	CFileDialog dlg(FALSE, "ini", "ColorAdjustTool", OFN_OVERWRITEPROMPT, "Setting Files (*.ini)|*.ini|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveToolSetting(szFile);
	}
}


void CGammaSetupDlg::OnLoadSetting() 
{
	char szFile[256];
	CFileDialog dlg(TRUE, "ini", "ColorAdjustTool", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Setting Files (*.ini)|*.ini|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		LoadToolSetting(szFile);

		g_pMainFrame->m_wndStatusBar.SetPaneText(ID_NUM_TOOL_MODE, (2363 == g_nToolMode)?"Special":"Normal");
		g_pTarget->m_bNeedRefreshAfterLoadSetting = TRUE;

		InitInterval((CComboBox*)GetDlgItem(IDC_COMBO_INTERVAL));
		Invalidate(FALSE);
	}
}


void CGammaSetupDlg::OnChangeDir() 
{
	GetDlgItemText(IDC_STATIC_DIR, g_szWorkDir, sizeof(g_szWorkDir));

	if (GetFolderDialog(this, g_szWorkDir, _T("Select a directory.."), g_szWorkDir))
		SetDlgItemText(IDC_STATIC_DIR, g_szWorkDir);

// 	CFolderDialog folderDlg(_T("Select a directory.."), g_szWorkDir, this);
// 
// 	if(folderDlg.DoModal() == IDOK)
// 	{
// 		strcpy(g_szWorkDir, folderDlg.GetFolderPath());
// 		SetDlgItemText(IDC_STATIC_DIR, g_szWorkDir);
// 	}
}


bool CGammaSetupDlg::GetExcelResult(int nLoop)
{
	int i,j;
	char szFile[256];
	char szCell[10];
	CFileDialog dlg(TRUE, "tmp", "result", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "All Supported Files (*.xls, *.tmp)|*.xls;*.tmp|Dump Files (*.tmp)|*.tmp|Result Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		BOOL bLoadTmp = FALSE;

		if (g_pcmMeasureExcel == NULL) g_pcmMeasureExcel = new CHROMATICITY[1024];

		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		if (strncmp(strrev(szFile), "pmt", 3) == 0) bLoadTmp = TRUE;
		strrev(szFile);

		g_bExcelRunning = TRUE;
		Excel_Init();
		if (bLoadTmp) Excel_OpenWorkBook(&g_pexBook, &g_pexSheets, szFile, "Gamma2008"); // Internal used
		else Excel_OpenWorkBook(&g_pexBook, &g_pexSheets, szFile, NULL);

		g_pexSheet->AttachDispatch(g_pexSheets->GetItem(COleVariant((short)nLoop))); // Get each sheet

		g_pexSheet->Activate(); // Set default sheet while opening file

		if (bLoadTmp) g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E3"), COleVariant("E3")));
		else g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B3"), COleVariant("B3")));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)3)));

	    //Create the SAFEARRAY.
		COleSafeArray saRet;
		saRet = g_pexRange->GetValue2();

		UINT Dim = saRet.GetDim();
		UINT ElementSize = saRet.GetElemSize();

		LONG LBound1, UBound1;
		saRet.GetLBound(1, &LBound1);
		saRet.GetUBound(1, &UBound1);
		LONG LBound2, UBound2;
		saRet.GetLBound(2, &LBound2);
		saRet.GetUBound(2, &UBound2);

		UINT m = UBound1 - LBound1 + 1;
		UINT n = UBound2 - LBound2 + 1;

		double* Array = new double[2*m*n];

		double* pvData = NULL;
		saRet.AccessData((void**)&pvData);
		memcpy(Array, pvData, sizeof(double)*(2*m*n));
		saRet.UnaccessData();

		double Data[3][1024];
		long nItem = 1;
		for (i = 0; i < 3; i++)
		{
			for (j = 0; j < 1024; j++)
			{
				Data[i][j] = Array[nItem];
				nItem = nItem+2;
			}
		}

		for (j = 0; j <1024; j++)
		{
			g_pcmMeasureExcel[j].dx = Data[0][j];
			g_pcmMeasureExcel[j].dy = Data[1][j];
			g_pcmMeasureExcel[j].dY = Data[2][j];
		}

		delete [] Array;

		if (nLoop == 1)
		{
			if (bLoadTmp) sprintf_s(szCell, "E%d", GAMMA_LEVEL_TOTAL + 4);
			else sprintf_s(szCell, "B%d", GAMMA_LEVEL_TOTAL + 4);
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
			g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)5), COleVariant((short)3)));

			saRet = g_pexRange->GetValue2();

			Dim = saRet.GetDim();
			ElementSize = saRet.GetElemSize();

			//LONG LBound1, UBound1;
			saRet.GetLBound(1, &LBound1);
			saRet.GetUBound(1, &UBound1);
			//LONG LBound2, UBound2;
			saRet.GetLBound(2, &LBound2);
			saRet.GetUBound(2, &UBound2);

			m = UBound1 - LBound1 + 1;
			n = UBound2 - LBound2 + 1;

			double* Array = new double[2*m*n];

			pvData = NULL;
			saRet.AccessData((void**)&pvData);
			memcpy(Array, pvData, sizeof(double)*(2*m*n));
			saRet.UnaccessData();

			double Matrix[3][5];
			long nItem = 1;
			for (i = 0; i < 3; i++)
			{
				for (j = 0; j < 5; j++)
				{
					Matrix[i][j] = Array[nItem];
					nItem = nItem+2;
				}
			}

			g_pcmMaxRExcel.dx = Matrix[0][0];
			g_pcmMaxRExcel.dy = Matrix[1][0];
			g_pcmMaxRExcel.dY = Matrix[2][0];
			g_pcmMaxGExcel.dx = Matrix[0][1];
			g_pcmMaxGExcel.dy = Matrix[1][1];
			g_pcmMaxGExcel.dY = Matrix[2][1];
			g_pcmMaxBExcel.dx = Matrix[0][2];
			g_pcmMaxBExcel.dy = Matrix[1][2];
			g_pcmMaxBExcel.dY = Matrix[2][2];
			g_pcmMaxWExcel.dx = Matrix[0][3];
			g_pcmMaxWExcel.dy = Matrix[1][3];
			g_pcmMaxWExcel.dY = Matrix[2][3];
			g_pcmMinExcel.dx = Matrix[0][4];
			g_pcmMinExcel.dy = Matrix[1][4];
			g_pcmMinExcel.dY = Matrix[2][4];
			if (g_pcmMinExcel.dY == 0)
			{
				g_pcmMinExcel.dx = Data[0][0];
				g_pcmMinExcel.dy = Data[1][0];
				g_pcmMinExcel.dY = Data[2][0];
			}
			if (g_pcmMaxWExcel.dY == 0)
			{
				g_pcmMaxWExcel.dx = Data[0][GAMMA_LEVEL_TOTAL-1];
				g_pcmMaxWExcel.dy = Data[1][GAMMA_LEVEL_TOTAL-1];
				g_pcmMaxWExcel.dY = Data[2][GAMMA_LEVEL_TOTAL-1];
			}

			delete [] Array;
		}

		if (nLoop == 1 && g_bIsMeasureRGB == 1)
		{
			if (g_pcmMeasureRExcel == NULL) g_pcmMeasureRExcel = new CHROMATICITY[1024];
			if (g_pcmMeasureGExcel == NULL) g_pcmMeasureGExcel = new CHROMATICITY[1024];
			if (g_pcmMeasureBExcel == NULL) g_pcmMeasureBExcel = new CHROMATICITY[1024];

			// Get Panel RGB
			if (bLoadTmp) sprintf_s(szCell, "B%d", GAMMA_LEVEL_TOTAL + 17);
			else
			{
				char *szVer;
				g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1")));
				szVer = _com_util::ConvertBSTRToString(g_pexRange->GetValue2().bstrVal);
				if (szVer != NULL)
				{
					int nVer = 0;
					sscanf(szVer, "Ver%d", &nVer);
					if (nVer >= 1) sprintf_s(szCell, "I3");
					else sprintf_s(szCell, "H3");
					delete szVer;
				}
				else
					sprintf_s(szCell, "H3");
			}
			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
			g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)9)));

			saRet = g_pexRange->GetValue2();

			Dim = saRet.GetDim();
			ElementSize = saRet.GetElemSize();

			//LONG LBound1, UBound1;
			saRet.GetLBound(1, &LBound1);
			saRet.GetUBound(1, &UBound1);
			//LONG LBound2, UBound2;
			saRet.GetLBound(2, &LBound2);
			saRet.GetUBound(2, &UBound2);

			m = UBound1 - LBound1 + 1;
			n = UBound2 - LBound2 + 1;

			double* Array = new double[2*m*n];

			double* pvData = NULL;
			saRet.AccessData((void**)&pvData);
			memcpy(Array, pvData, sizeof(double)*(2*m*n));
			saRet.UnaccessData();

			double PanelRGB[9][1024];
			long nItem = 1;
			for (i = 0; i < 9; i++)
			{
				for (j = 0; j < 1024; j++)
				{
					PanelRGB[i][j] = Array[nItem];
					nItem = nItem+2;
				}
			}

			for (j = 0; j <1024; j++)
			{
				g_pcmMeasureRExcel[j].dx = PanelRGB[0][j];
				g_pcmMeasureRExcel[j].dy = PanelRGB[1][j];
				g_pcmMeasureRExcel[j].dY = PanelRGB[2][j];
				g_pcmMeasureGExcel[j].dx = PanelRGB[3][j];
				g_pcmMeasureGExcel[j].dy = PanelRGB[4][j];
				g_pcmMeasureGExcel[j].dY = PanelRGB[5][j];
				g_pcmMeasureBExcel[j].dx = PanelRGB[6][j];
				g_pcmMeasureBExcel[j].dy = PanelRGB[7][j];
				g_pcmMeasureBExcel[j].dY = PanelRGB[8][j];
			}

			delete [] Array;
		}

		saRet.Detach();

		Excel_Destroy();
		g_bExcelRunning = FALSE;

		return TRUE;
	}
	else return FALSE;
}

void CGammaSetupDlg::SetExcelResultPattern(Worksheets* pexSheets, CHROMATICITY* pcmMeasure)
{
	int i;
	double dx, dy, dY;
	int nStep = GAMMA_LEVEL_TOTAL / g_nInterval;

	g_pexSheet->AttachDispatch(pexSheets->GetItem(COleVariant((short)1))); // Get each sheet

	COleSafeArray saRet;
	DWORD numElements[2];
	long index[2];

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1), COleVariant((short)5)));
	numElements[0]= 1;   //Number of rows in the range.
	numElements[1]= 5;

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

	s = "xm";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "ym";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "Lvm";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "Tm";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);

	VariantClear(&v);
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A2"), COleVariant("A2")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)256), COleVariant((short)5)));
	numElements[0]= 256;   //Number of rows in the range.
	numElements[1]= 5;   //Number of columns in the range.
	saRet.Create(VT_R8, 2, numElements);

	for (i = 0; i < 256; i++)
	{
		double dIndex;
		double dT;

		dx = pcmMeasure[i].dx;
		dy = pcmMeasure[i].dy;
		dY = pcmMeasure[i].dY;
		dT = pcmMeasure[i].lT;

		index[0] = i;

		index[1] = 0;
		dIndex = i;
		saRet.PutElement(index, &dIndex);
		(index[1])++;

		saRet.PutElement(index, &dx);
		(index[1])++;
		saRet.PutElement(index, &dy);
		(index[1])++;
		saRet.PutElement(index, &dY);
		(index[1])++;
		saRet.PutElement(index, &dT);
	}
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A259"), COleVariant("A259")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)1)));
	numElements[0]= 3;   //Number of rows in the range.
	numElements[1]= 1;

	saRet.Create(VT_BSTR, 2, numElements);

//	VARIANT v;
//	CString s;
	VariantInit(&v);
	v.vt = VT_BSTR;

	index[0] = 0;
	index[1] = 0;

	s = "MaxR";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[0])++;

	s = "MaxG";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[0])++;

	s = "MaxB";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);

	VariantClear(&v);
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B259"), COleVariant("B259")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)3)));
	numElements[0]= 3;   //Number of rows in the range.
	numElements[1]= 3;   //Number of columns in the range.
	saRet.Create(VT_R8, 2, numElements);

	for (i = 0; i < 3; i++)
	{
		if (i == 0)
		{
			dx = g_pcmMeasurePatternR->dx;
			dy = g_pcmMeasurePatternR->dy;
			dY = g_pcmMeasurePatternR->dY;
		}
		else if (i == 1)
		{
			dx = g_pcmMeasurePatternG->dx;
			dy = g_pcmMeasurePatternG->dy;
			dY = g_pcmMeasurePatternG->dY;
		}
		else if (i == 2)
		{
			dx = g_pcmMeasurePatternB->dx;
			dy = g_pcmMeasurePatternB->dy;
			dY = g_pcmMeasurePatternB->dY;
		}

		index[0] = i;
		index[1] = 0;

		saRet.PutElement(index, &dx);
		(index[1])++;
		saRet.PutElement(index, &dy);
		(index[1])++;
		saRet.PutElement(index, &dY);
	}

	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();
}

void CGammaSetupDlg::SaveExcelFilePattern(_Workbook* pexBook)
{
	char szFile[MAX_PATH];
	CFileDialog dlg(FALSE, "xls", "MeasurePattern.xls", OFN_OVERWRITEPROMPT, "Result Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		Excel_SaveFile(pexBook, szFile, FALSE);
	}
}

void CGammaSetupDlg::OnLoadData() 
{
	m_bRebackToolMode = TRUE;
	g_nToolMode	= 2363;
	OnMeasureCorrection();
}

void CGammaSetupDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	UpdateData(TRUE);	
}

void CGammaSetupDlg::OnGammaEnable()
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		g_CFrmConnect->WriteRegByAddr(0x5840c090, (g_CFrmConnect->ReadRegByAddr(0x5840c090)&0xfffffeff)+0);
	}
	else AfxMessageBox("Please connect TV first.");
}

void CGammaSetupDlg::OnGammaDisable()
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		g_CFrmConnect->WriteRegByAddr(0x5840c090, (g_CFrmConnect->ReadRegByAddr(0x5840c090)&0xfffffeff)+0x100);
	}
	else AfxMessageBox("Please connect TV first.");
}
