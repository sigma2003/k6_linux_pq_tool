/*
*SPDX-FileContributor:  Hor sharpness implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "DSSharpnessDlg.h"
#include "SharpnessDlg.h"
#include "HSharpnessDlg.h"
#include "SLRSharpnessDlg.h"
#include "PeakingDlg.h"
#include "PeakingDlg.h"
#include "PreDCTI.h"
#include "PreDLTI.h"
#include "PostDCTI.h"
#include "PostDLTI.h"
#include "Post2DSharpness.h"
#include "PEAK_LTI.h"
#include "PEAK_LTI_CB.h"
#include "PEAK_LTI_CR.h"
#include "DPYTopSharpnessDlg.h"

extern CDSSharpnessDlg *g_pDSSharpness;
extern CSharpnessDlg *g_pSharpness;
CHSharpnessDlg *g_pHSharpness;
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
/////////////////////////////////////////////////////////////////////////////
// CHSharpnessDlg dialog


CHSharpnessDlg::CHSharpnessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHSharpnessDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHSharpnessDlg)
	m_nShowMode = H_SHARP_SHOW_MODE_GAIN_CURVE;
	//}}AFX_DATA_INIT

	g_pHSharpness = (CHSharpnessDlg *)this;

	memset(&m_dptPosition, 0, sizeof(m_dptPosition));

	m_bSyncSel = TRUE;
	m_nTabItemNum = 3;
	m_nTabSel[TYPE_LUMA] = m_nTabSel[TYPE_CHROMA] = H_SHARP_TAB_SEL_50_PER;
	m_bCheckSrcMatch = FALSE;

	m_bShowRef = TRUE;
	m_bShowPreview = m_bShowPreviewExt = m_bShowPreviewFree = FALSE;

	m_bMouseDown[TYPE_LUMA] = m_bMouseDown[TYPE_CHROMA] = m_bMouseDownDark = FALSE;
	m_bPositionLock[TYPE_LUMA] = m_bPositionLock[TYPE_CHROMA] = TRUE;
	m_bPositionShow[TYPE_LUMA] = m_bPositionShow[TYPE_CHROMA] = TRUE;
	m_bSync = FALSE;

	m_nPtSel = 0;
	m_nMaxRange = 1023;
	m_nModeSelect = SHARP_NORMAL;
	m_bPreventDraw = TRUE;
	m_nResSel = SD_SEL;

	int i, j;

	m_dlgHSharpSubItem[TYPE_LUMA].m_nType = TYPE_LUMA;
	m_dlgHSharpSubItem[TYPE_CHROMA].m_nType = TYPE_CHROMA;

	for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
	{
		for (i=0; i<3; i++)
		{
			InitialSharpValue(i, j, TYPE_LUMA);
			InitialSharpValue(i, j, TYPE_CHROMA);
		}
		InitialSharpDarkValue(j);
 	}

	EnableLimitByResolution(FALSE, FALSE);
	InitialMapSrcIndex(m_bySrcIndex);
	m_nHSharpSrcSel = MAP_SRC_DTV_SD;
	m_nHSharpSrcIdxSel = m_bySrcIndex[m_nHSharpSrcSel];
}

CHSharpnessDlg::~CHSharpnessDlg()
{

}


void CHSharpnessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHSharpnessDlg)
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


BEGIN_MESSAGE_MAP(CHSharpnessDlg, CDialog)
	//{{AFX_MSG_MAP(CHSharpnessDlg)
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
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET_GAIN, OnResetGain)
	ON_BN_CLICKED(IDC_RADIO_SHOW_GAIN_CURVE, OnRadioShowMode)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_RESET_DARK, OnResetDark)
	ON_BN_CLICKED(IDC_BTN_REDO_DARK, OnRedoDark)
	ON_BN_CLICKED(IDC_BTN_UNDO_DARK, OnUndoDark)
	ON_BN_CLICKED(IDC_RADIO_SHOW_DARK_MAP, OnRadioShowMode)
	ON_BN_CLICKED(IDC_BTN_HSHARP_SET_INDEX, OnBtnHsharpSetIndex)
	ON_BN_CLICKED(IDC_BTN_HSHARPNESS_ExportValue, OnBTNHSHARPNESSExportValue)
	ON_BN_CLICKED(IDC_BTN_HSHARPNESS_ImportValue, OnBTNHSHARPNESSImportValue)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHSharpnessDlg message handlers

BOOL CHSharpnessDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_HSHARP_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_HSHARP_SRC_INDEX);
	int i;

	CDialog::OnInitDialog();

	// Enable ToolTips
	EnableToolTips(TRUE);

	GetDlgItem(IDC_SHARPNESS_L)->GetWindowRect(&m_rect[TYPE_LUMA]);
	this->ScreenToClient(&m_rect[TYPE_LUMA]);
	GetDlgItem(IDC_SHARPNESS_C)->GetWindowRect(&m_rect[TYPE_CHROMA]);
	this->ScreenToClient(&m_rect[TYPE_CHROMA]);
	GetDlgItem(IDC_SHARPNESS_DARK)->GetWindowRect(&m_rectDark);
	this->ScreenToClient(&m_rectDark);

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nHSharpSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_bySrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nHSharpSrcSel);
	SetDlgItemInt(IDC_EDIT_HSHARP_SRC_INDEX, m_bySrcIndex[m_nHSharpSrcSel]);

 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DPY_RANGE))->SetScrollRange(300, 1023, TRUE);
 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DPY_RANGE))->SetScrollPos(m_nMaxRange);
	SetDlgItemInt(IDC_EDIT_DPY_RANGE, m_nMaxRange);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC_SEL))->SetCheck(m_bSyncSel);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);

	CreatSharpTab();
	m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	m_dlgHSharpDarkSubItem.UpdateUI();
	UpdateUI();

	SetShowMode();
	CalcDrawValueRange();
	
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_undoQueueHSharp[i].InitialQueue(&m_hshrpData[i]);
		m_undoQueueHSharp[i].InitialUI(&m_btnUnDo, &m_btnReDo, &m_staticDoID);
		m_undoQueueHSharpDark[i].InitialQueue(&m_hshrpdkData[i]);
		m_undoQueueHSharpDark[i].InitialUI(&m_btnUnDoDark, &m_btnReDoDark, &m_staticDoIDDark);
	}
	m_undoQueueHSharp[m_nHSharpSrcIdxSel].RefreshUI();
	m_undoQueueHSharpDark[m_nHSharpSrcIdxSel].RefreshUI();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHSharpnessDlg::InitialSharpDarkValue(int nSrc)
{
	m_hshrpdkData[nSrc].bEnable = FALSE;
	m_hshrpdkData[nSrc].nTh[0] = 200;
	m_hshrpdkData[nSrc].nTh[1] = 400;
	m_hshrpdkData[nSrc].nTh[2] = 600;
	m_hshrpdkData[nSrc].nTh[3] = 800;
	m_hshrpdkData[nSrc].nFac[0] = 50;
	m_hshrpdkData[nSrc].nFac[1] = 250;
	m_hshrpdkData[nSrc].nFac[2] = 775;
	m_hshrpdkData[nSrc].nFac[3] = 975;
	m_hshrpdkData[nSrc].nSlope[0] = 4;
	m_hshrpdkData[nSrc].nSlope[1] = 16;
	m_hshrpdkData[nSrc].nSlope[2] = 42;
	m_hshrpdkData[nSrc].nSlope[3] = 16;
	m_hshrpdkData[nSrc].nSlope[4] = 4;
}

void CHSharpnessDlg::InitialSharpValue(int nStregth, int nSrc, int nType)
{
	if (nStregth == 0)
	{
		m_hshrpData[nSrc].hshrp[nType][nStregth].nTh0 = 40;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nTh1 = 600;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac0 = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac1 = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac2 = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nSlope0 = 47;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nSlope1 = 20;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nOSLimit = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nUSLimit = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[SD_SEL] = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[MD_SEL] = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[HD_SEL] = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[SD_SEL] = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[MD_SEL] = 0;
		m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[HD_SEL] = 0;
	}
	else if (nStregth == 1)
	{
		m_hshrpData[nSrc].hshrp[nType][nStregth].nTh0 = 40;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nTh1 = 600;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac0 = 24;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac1 = 48;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac2 = 36;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nSlope0 = 47;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nSlope1 = 20;
		if (nType == TYPE_LUMA)
		{
			m_hshrpData[nSrc].hshrp[nType][nStregth].nOSLimit = 64;
			m_hshrpData[nSrc].hshrp[nType][nStregth].nUSLimit = 128;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[SD_SEL] = 64;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[MD_SEL] = 64;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[HD_SEL] = 64;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[SD_SEL] = 128;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[MD_SEL] = 128;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[HD_SEL] = 128;
		}
		else
		{
			m_hshrpData[nSrc].hshrp[nType][nStregth].nOSLimit = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].nUSLimit = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[SD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[MD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[HD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[SD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[MD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[HD_SEL] = 0;
		}
	}
	else if (nStregth == 2)
	{
		m_hshrpData[nSrc].hshrp[nType][nStregth].nTh0 = 40;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nTh1 = 600;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac0 = 36;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac1 = 64;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nFac2 = 48;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nSlope0 = 47;
		m_hshrpData[nSrc].hshrp[nType][nStregth].nSlope1 = 20;
		if (nType == TYPE_LUMA)
		{
			m_hshrpData[nSrc].hshrp[nType][nStregth].nOSLimit = 96;
			m_hshrpData[nSrc].hshrp[nType][nStregth].nUSLimit = 160;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[SD_SEL] = 96;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[MD_SEL] = 96;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[HD_SEL] = 96;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[SD_SEL] = 160;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[MD_SEL] = 160;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[HD_SEL] = 160;
		}
		else
		{
			m_hshrpData[nSrc].hshrp[nType][nStregth].nOSLimit = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].nUSLimit = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[SD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[MD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucOSLimit[HD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[SD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[MD_SEL] = 0;
			m_hshrpData[nSrc].hshrp[nType][nStregth].ucUSLimit[HD_SEL] = 0;
		}
	}
}

BOOL CHSharpnessDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_HSHARP_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_HSHARP_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nHSharpSrcIdxSel == nSel) break;
				m_nHSharpSrcIdxSel = nSel;
				m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
				m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
				m_dlgHSharpDarkSubItem.UpdateUI();
				DrawCurveAll();
				DrawDarkCurve();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
				m_undoQueueHSharp[nSel].RefreshUI();
				m_undoQueueHSharpDark[nSel].RefreshUI();
			}
			else if (nCtrlID == IDC_COMBO_HSHARP_SRC)
			{
				m_nHSharpSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_HSHARP_SRC_INDEX, m_bySrcIndex[m_nHSharpSrcSel]);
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
			else if (nCtrlID == IDC_RADIO_DS_SD_L)
			{
				m_nResSel = SD_SEL;
				m_dlgHSharpSubItem[TYPE_LUMA].UpdateUI();
				m_dlgHSharpSubItem[TYPE_CHROMA].UpdateUI();
				UpdateUI();
				DrawCurveAll();
			}
			else if (nCtrlID == IDC_RADIO_DS_MD_L)
			{
				m_nResSel = MD_SEL;
				m_dlgHSharpSubItem[TYPE_LUMA].UpdateUI();
				m_dlgHSharpSubItem[TYPE_CHROMA].UpdateUI();
				UpdateUI();
				DrawCurveAll();
			}
			else if (nCtrlID == IDC_RADIO_DS_HD_L)
			{
				m_nResSel = HD_SEL;
				m_dlgHSharpSubItem[TYPE_LUMA].UpdateUI();
				m_dlgHSharpSubItem[TYPE_CHROMA].UpdateUI();
				UpdateUI();
				DrawCurveAll();
			}
			else if (nCtrlID == IDC_CHECK_LIMIT_BY_RES)
			{
				EnableLimitByResolution(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());				
				GetDlgItem(IDC_RADIO_DS_SD_L)->EnableWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());
				GetDlgItem(IDC_RADIO_DS_SD_L)->ShowWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck()?SW_SHOW:SW_HIDE);
				GetDlgItem(IDC_RADIO_DS_MD_L)->EnableWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());
				GetDlgItem(IDC_RADIO_DS_MD_L)->ShowWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck()?SW_SHOW:SW_HIDE);
				GetDlgItem(IDC_RADIO_DS_HD_L)->EnableWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());
				GetDlgItem(IDC_RADIO_DS_HD_L)->ShowWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck()?SW_SHOW:SW_HIDE);
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_HSHARP_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nHSharpSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_HSHARP_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
	}	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CHSharpnessDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else	
	return CDialog::PreTranslateMessage(pMsg);
}

void CHSharpnessDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	m_bPreventDraw = FALSE;
	DrawCurveAll();
	DrawDarkCurve();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CHSharpnessDlg::CreatSharpTab()
{
	UINT i;
	CRect rect;

	m_dlgHSharpSubItem[TYPE_LUMA].Create(IDD_DIALOG_H_SHARPNESS_ITEM, &m_ctrlTabL);
	m_dlgHSharpSubItem[TYPE_CHROMA].Create(IDD_DIALOG_H_SHARPNESS_ITEM, &m_ctrlTabC);

	m_dlgHSharpDarkSubItem.Create(IDD_DIALOG_H_SHARPNESS_DARK_ITEM, this);

	for (i = 0; i < m_nTabItemNum; i++)
	{
		m_ctrlTabL.InsertItem(i, g_szStrengthPer[i]);
		m_ctrlTabC.InsertItem(i, g_szStrengthPer[i]);
	}

	GetDlgItem(IDC_TAB_L)->GetWindowRect(&rect);
	m_ctrlTabL.ScreenToClient(&rect);
	m_ctrlTabL.AdjustRect(FALSE, &rect);
	m_dlgHSharpSubItem[TYPE_LUMA].MoveWindow(&rect, FALSE);

	GetDlgItem(IDC_TAB_C)->GetWindowRect(&rect);
	m_ctrlTabC.ScreenToClient(&rect);
	m_ctrlTabC.AdjustRect(FALSE, &rect);
	m_dlgHSharpSubItem[TYPE_CHROMA].MoveWindow(&rect, FALSE);

	GetDlgItem(IDC_TAB_L)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabL.AdjustRect(FALSE, &rect);
	m_dlgHSharpDarkSubItem.MoveWindow(&rect, FALSE);

	m_ctrlTabL.SetCurSel(m_nTabSel[TYPE_LUMA]);
	m_dlgHSharpSubItem[TYPE_LUMA].EnableWindow(TRUE);
	m_dlgHSharpSubItem[TYPE_LUMA].ShowWindow(SW_SHOW);
	m_ctrlTabC.SetCurSel(m_nTabSel[TYPE_CHROMA]);
	m_dlgHSharpSubItem[TYPE_CHROMA].EnableWindow(TRUE);
	m_dlgHSharpSubItem[TYPE_CHROMA].ShowWindow(SW_SHOW);
}

void CHSharpnessDlg::EnableLimitByResolution(BOOL bEnable, BOOL bUpdateUI/*=TRUE*/)
{
	int i, j, k;
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		for (j=0; j<2; j++)
			for (k=0; k<3; k++)
				m_hshrpData[i].hshrp[j][k].ucOSLimit[3] = m_hshrpData[i].hshrp[j][k].ucUSLimit[3] = bEnable;
			
	if (bUpdateUI)
	{
		m_dlgHSharpSubItem[TYPE_LUMA].UpdateUI();
		m_dlgHSharpSubItem[TYPE_CHROMA].UpdateUI();
		UpdateUI();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	}
}

void CHSharpnessDlg::UpdateUI()
{
	((CButton*)GetDlgItem(IDC_RADIO_DS_SD_L))->SetCheck(m_nResSel==SD_SEL);
	((CButton*)GetDlgItem(IDC_RADIO_DS_MD_L))->SetCheck(m_nResSel==MD_SEL);
	((CButton*)GetDlgItem(IDC_RADIO_DS_HD_L))->SetCheck(m_nResSel==HD_SEL);

	((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->SetCheck(m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][1].ucOSLimit[3]);
}

void CHSharpnessDlg::SetShowMode()
{
	BOOL bShowGainCurve = (H_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode);

	m_ctrlTabL.ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	m_ctrlTabC.ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_SHARPNESS_L)->ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_SHARPNESS_C)->ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);

	m_dlgHSharpDarkSubItem.ShowWindow(bShowGainCurve?SW_HIDE:SW_SHOW);
	GetDlgItem(IDC_SHARPNESS_DARK)->ShowWindow(bShowGainCurve?SW_HIDE:SW_SHOW);

	int nCtrlID[] = {
		IDC_CHECK_LIMIT_BY_RES,
		IDC_STATIC_RATIO_L_BY, IDC_RADIO_DS_SD_L, IDC_RADIO_DS_MD_L, IDC_RADIO_DS_HD_L,
	};
	
	for (int i = 0; i < sizeof(nCtrlID)/sizeof(int); i++)
	{
		if(i<2)
		{
			GetDlgItem(nCtrlID[i])->EnableWindow(bShowGainCurve);
			GetDlgItem(nCtrlID[i])->ShowWindow(bShowGainCurve?SW_SHOW:SW_HIDE);
		}
		else
		{
			GetDlgItem(nCtrlID[i])->EnableWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());
			GetDlgItem(nCtrlID[i])->ShowWindow(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck()?SW_SHOW:SW_HIDE);	
		}

	}
}

void CHSharpnessDlg::CalcDrawValueRange()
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

void CHSharpnessDlg::DrawBG(CMemDCEx &mdc)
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

void CHSharpnessDlg::DrawGainLine(CMemDCEx &mdc, HSHARPPT *dsshrpPT, Graphics &graphics, Pen &pen)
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

void CHSharpnessDlg::DrawCurve(int nType)
{
	if (m_nShowMode != H_SHARP_SHOW_MODE_GAIN_CURVE) return;
	UINT i;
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

	strText.Format("\n%s Sharpness Gain\n( %s - %s )", (TYPE_LUMA == nType)?"Luma":"Chroma", g_szMapSrcIdx[m_nHSharpSrcIdxSel], g_szStrengthPer[m_nTabSel[TYPE_LUMA]]);
	MemDC.DrawColorText(strText,MemDC.m_rect,DT_CENTER, RGB(192, 192, 192));

	HSHARPPT dsshrpPoint;
	HSHARPPT *dsshrpPT = &dsshrpPoint;

	// Draw Reference
	if (m_bShowRef)
	for (i = 0; i < m_nTabItemNum; i++)
	{
		if (m_nTabSel[nType] == i) continue;
		Pen pen(crDark[i%3], 1);
		REAL dashvalue[] = { 8, 3 };
		pen.SetDashPattern(dashvalue, 2);
		CalcPoint(&m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][i], dsshrpPT);
		DrawGainLine(MemDC, dsshrpPT, graphics, pen);
	}

	// Draw 25%/75%
	HSHARPPT dsshrpPreview;
	if (m_bShowPreview)
		for (i = 0; i < 2; i++)
		{
			Pen pen(crPreview[i], 1);
			pen.SetDashStyle(DashStyleDashDot);
			CalcPreview(&m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][i], &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][i+1], &dsshrpPreview, 25);
			DrawGainLine(MemDC, &dsshrpPreview, graphics, pen);
		}

	// Draw 49%/99%
	if (m_bShowPreviewExt)
		for (i = 0; i < 2; i++)	
		{
			Pen pen(crPreviewExt[i], 1);	
			pen.SetDashStyle(DashStyleDashDot);	
			CalcPreview(&m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][i], &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][i+1], &dsshrpPreview, 49);	
			DrawGainLine(MemDC, &dsshrpPreview, graphics, pen);
		}

	// Draw Curve
	dsshrpPT = &m_dlgHSharpSubItem[nType].m_hshrpPT;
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

void CHSharpnessDlg::DrawCurveAll()
{
	if (m_bPreventDraw) return;
	DrawCurve(TYPE_LUMA);
	DrawCurve(TYPE_CHROMA);
}

void CHSharpnessDlg::DrawBGDrak(CMemDCEx &mdc, HSHARPDKBASE *dsshrpdkBase)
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

void CHSharpnessDlg::DrawDarkCurve()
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
	HSHARPDKBASE *hshrpdkBase = &m_hshrpdkData[m_nHSharpSrcIdxSel];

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
void CHSharpnessDlg::SetValue()
{
	HSHARPBASE *hshrpBase;

	// Write H Luma
	hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nFac0 = hshrpBase->nFac0;
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nFac1 = hshrpBase->nFac1;
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nFac2 = hshrpBase->nFac2;
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nTh0 = hshrpBase->nTh0;
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nTh1 = hshrpBase->nTh1;
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nSlope0 = hshrpBase->nSlope0;
	m_hshrpSingleData.hSharpParam[TYPE_LUMA].nSlope1 = hshrpBase->nSlope1;
	if (hshrpBase->ucUSLimit[3])
	{
		m_hshrpSingleData.hSharpParam[TYPE_LUMA].oversht = hshrpBase->ucOSLimit[m_nResSel];
		m_hshrpSingleData.hSharpParam[TYPE_LUMA].undersht = hshrpBase->ucUSLimit[m_nResSel];
	}
	else
	{
		m_hshrpSingleData.hSharpParam[TYPE_LUMA].oversht = hshrpBase->nOSLimit;
		m_hshrpSingleData.hSharpParam[TYPE_LUMA].undersht = hshrpBase->nUSLimit;
	}

	// Write H Chroma
	hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nFac0 = hshrpBase->nFac0;
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nFac1 = hshrpBase->nFac1;
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nFac2 = hshrpBase->nFac2;
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nTh0 = hshrpBase->nTh0;
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nTh1 = hshrpBase->nTh1;
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nSlope0 = hshrpBase->nSlope0;
	m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nSlope1 = hshrpBase->nSlope1;
	if (hshrpBase->ucUSLimit[3])
	{
		m_hshrpSingleData.hSharpParam[TYPE_CHROMA].oversht = hshrpBase->ucOSLimit[m_nResSel];
		m_hshrpSingleData.hSharpParam[TYPE_CHROMA].undersht = hshrpBase->ucUSLimit[m_nResSel];
	}
	else
	{
		m_hshrpSingleData.hSharpParam[TYPE_CHROMA].oversht = hshrpBase->nOSLimit;
		m_hshrpSingleData.hSharpParam[TYPE_CHROMA].undersht = hshrpBase->nUSLimit;
	}

	//Write Dark param
	memcpy(&(m_hshrpSingleData.hDarkParam),&m_hshrpdkData[m_nHSharpSrcIdxSel],sizeof(HSHARPDKBASE));

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HorSharpness,BSL_CMD_WRITE_TUNING_MODULE, &m_hshrpSingleData, sizeof(m_hshrpSingleData));
	if (!bRet)
	{
		AfxMessageBox("Write HorSharpness parameter Failed!");
	}
	else 
	{
		AfxMessageBox("Write HorSharpness parameter Successed!");
	}
}

/*
void CHSharpnessDlg::SetValue()
{

	HSHARPBASE *hshrpBase;
	UINT nOverShoot = 0;

	// Write H Luma
	hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
	g_CFrmConnect->WriteRegByAddr(0x5810db10, (g_CFrmConnect->ReadRegByAddr(0x5810d310)&0xff000000)+((hshrpBase->nFac2&0x7f)<<16)+((hshrpBase->nFac1&0x7f)<<8)+((hshrpBase->nFac0)&0x7f));
	g_CFrmConnect->WriteRegByAddr(0x5810db20, ((hshrpBase->nTh0)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810db24, ((hshrpBase->nTh1)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810db28, ((hshrpBase->nSlope0)&0x1fff));
	g_CFrmConnect->WriteRegByAddr(0x5810db2c, ((hshrpBase->nSlope1)&0x1fff));

	if (hshrpBase->ucUSLimit[3])
		nOverShoot = (hshrpBase->ucUSLimit[m_nResSel]<<16) + hshrpBase->ucOSLimit[m_nResSel];
	else
		nOverShoot = ((hshrpBase->nUSLimit&0xff)<<16) + (hshrpBase->nOSLimit&0xff);

	// Write H Chroma
	hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
	g_CFrmConnect->WriteRegByAddr(0x5810dc10, (g_CFrmConnect->ReadRegByAddr(0x5810d410)&0xff000000)+((hshrpBase->nFac2&0x7f)<<16)+((hshrpBase->nFac1&0x7f)<<8)+((hshrpBase->nFac0)&0x7f));
	g_CFrmConnect->WriteRegByAddr(0x5810dc20, ((hshrpBase->nTh0)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810dc24, ((hshrpBase->nTh1)&0x3ff));
	g_CFrmConnect->WriteRegByAddr(0x5810dc28, ((hshrpBase->nSlope0)&0x1fff));
	g_CFrmConnect->WriteRegByAddr(0x5810dc2c, ((hshrpBase->nSlope1)&0x1fff));

	if (hshrpBase->ucUSLimit[3])
		nOverShoot = nOverShoot+(hshrpBase->ucUSLimit[m_nResSel]<<24)+(hshrpBase->ucOSLimit[m_nResSel]<<8);
	else
		nOverShoot = nOverShoot+((hshrpBase->nUSLimit&0xff)<<24)+((hshrpBase->nOSLimit&0xff)<<8);
	// Write OverShoot/UnderShoot
	g_CFrmConnect->WriteRegByAddr(0x5810db04, nOverShoot);

	HSHARPDKBASE *hshrpdkBase;
	hshrpdkBase = &m_hshrpdkData[m_nHSharpSrcIdxSel];

	g_CFrmConnect->WriteByteByAddr(reg_slr_hor_dark_sharp_en, hshrpdkBase->bEnable);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_th0, hshrpdkBase->nTh[0]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_th1, hshrpdkBase->nTh[1]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_th2, hshrpdkBase->nTh[2]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_th3, hshrpdkBase->nTh[3]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_fac0, hshrpdkBase->nFac[0]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_fac1, hshrpdkBase->nFac[1]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_fac2, hshrpdkBase->nFac[2]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_fac3, hshrpdkBase->nFac[3]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_slope0, hshrpdkBase->nSlope[0]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_slope1, hshrpdkBase->nSlope[1]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_slope2, hshrpdkBase->nSlope[2]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_slope3, hshrpdkBase->nSlope[3]);
	g_CFrmConnect->WriteRegByAddr(reg_slr_hor_dark_sharp_slope4, hshrpdkBase->nSlope[4]);

	DrawCurveAll();
}
void CHSharpnessDlg::GetValue()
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


	HSHARPBASE *hshrpBase;
	unsigned long ulTemp;

	// Luma
	hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db10);
	hshrpBase->nFac0 = ulTemp&0x7f;
	hshrpBase->nFac1 = (ulTemp>>8)&0x7f;
	hshrpBase->nFac2 = (ulTemp>>16)&0x7f;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db20);
	hshrpBase->nTh0 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db24);
	hshrpBase->nTh1 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db28);
	hshrpBase->nSlope0 = ulTemp&0x1fff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db2c);
	hshrpBase->nSlope1 = ulTemp&0x1fff;

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db04);
	if (hshrpBase->ucOSLimit[3])
	{
		hshrpBase->ucOSLimit[m_nResSel] = ulTemp&0xff;
		hshrpBase->ucUSLimit[m_nResSel] = (ulTemp>>16)&0xff;
	}
	else
	{
		hshrpBase->nOSLimit = ulTemp&0xff;
		hshrpBase->nUSLimit = (ulTemp>>16)&0xff;
	}

	m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();

	// Chroma H
	hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810dc10);
	hshrpBase->nFac0 = ulTemp&0x7f;
	hshrpBase->nFac1 = (ulTemp>>8)&0x7f;
	hshrpBase->nFac2 = (ulTemp>>16)&0x7f;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810dc20);
	hshrpBase->nTh0 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810dc24);
	hshrpBase->nTh1 = ulTemp&0x3ff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810dc28);
	hshrpBase->nSlope0 = ulTemp&0x1fff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810dc2c);
	hshrpBase->nSlope1 = ulTemp&0x1fff;

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810db04);
	if (hshrpBase->ucOSLimit[3])
	{
		hshrpBase->ucOSLimit[m_nResSel] = (ulTemp>>8)&0xff;
		hshrpBase->ucUSLimit[m_nResSel] = (ulTemp>>24)&0xff;
	}
	else
	{
		hshrpBase->nOSLimit = (ulTemp>>8)&0xff;
		hshrpBase->nUSLimit = (ulTemp>>24)&0xff;
	}

	m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();
	DrawCurveAll();

	HSHARPDKBASE *hshrpdkBase;
	hshrpdkBase = &m_hshrpdkData[m_nHSharpSrcIdxSel];

	hshrpdkBase->bEnable = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_en)&0x1;
	hshrpdkBase->nTh[0] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_th0)&0x3ff;
	hshrpdkBase->nTh[1] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_th1)&0x3ff;
	hshrpdkBase->nTh[2] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_th2)&0x3ff;
	hshrpdkBase->nTh[3] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_th3)&0x3ff;
	hshrpdkBase->nFac[0] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_fac0)&0x3ff;
	hshrpdkBase->nFac[1] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_fac1)&0x3ff;
	hshrpdkBase->nFac[2] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_fac2)&0x3ff;
	hshrpdkBase->nFac[3] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_fac3)&0x3ff;
	hshrpdkBase->nSlope[0] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_slope0)&0xff;
	hshrpdkBase->nSlope[1] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_slope1)&0xff;
	hshrpdkBase->nSlope[2] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_slope2)&0xff;
	hshrpdkBase->nSlope[3] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_slope3)&0xff;
	hshrpdkBase->nSlope[4] = g_CFrmConnect->ReadRegByAddr(reg_slr_hor_dark_sharp_slope4)&0xff;

	m_dlgHSharpDarkSubItem.UpdateUI();
	DrawDarkCurve();
}
*/
void CHSharpnessDlg::GetValue()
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

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HorSharpness, BSL_CMD_READ_TUNING_MODULE, &m_hshrpSingleData, sizeof(m_hshrpSingleData));
	if (nRet != sizeof(m_hshrpSingleData))
	{
		AfxMessageBox("Read HorSharpness parameter Failed!");
	}
	else
	{
		HSHARPBASE *hshrpBase;

		// Luma
		hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];

		hshrpBase->nFac0 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nFac0;
		hshrpBase->nFac1 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nFac1;
		hshrpBase->nFac2 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nFac2;
		hshrpBase->nTh0 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nTh0;
		hshrpBase->nTh1 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nTh1;
		hshrpBase->nSlope0 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nSlope0;
		hshrpBase->nSlope1 = m_hshrpSingleData.hSharpParam[TYPE_LUMA].nSlope1;
		if (hshrpBase->ucUSLimit[3])
		{
			hshrpBase->ucOSLimit[m_nResSel] = m_hshrpSingleData.hSharpParam[TYPE_LUMA].oversht;
			hshrpBase->ucUSLimit[m_nResSel] = m_hshrpSingleData.hSharpParam[TYPE_LUMA].undersht;
		}
		else
		{
			hshrpBase->nOSLimit = m_hshrpSingleData.hSharpParam[TYPE_LUMA].oversht;
			hshrpBase->nUSLimit = m_hshrpSingleData.hSharpParam[TYPE_LUMA].undersht;
		}

		m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();

		// Chroma H
		hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];

		hshrpBase->nFac0 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nFac0;
		hshrpBase->nFac1 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nFac1;
		hshrpBase->nFac2 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nFac2;
		hshrpBase->nTh0 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nTh0;
		hshrpBase->nTh1 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nTh1;
		hshrpBase->nSlope0 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nSlope0;
		hshrpBase->nSlope1 = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].nSlope1;
		if (hshrpBase->ucUSLimit[3])
		{
			hshrpBase->ucOSLimit[m_nResSel] = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].oversht;
			hshrpBase->ucUSLimit[m_nResSel] = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].undersht;
		}
		else
		{
			hshrpBase->nOSLimit = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].oversht;
			hshrpBase->nUSLimit = m_hshrpSingleData.hSharpParam[TYPE_CHROMA].undersht;
		}

		m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		UpdateUI();
		DrawCurveAll();


		HSHARPDKBASE *hshrpdkBase;
		hshrpdkBase = &m_hshrpdkData[m_nHSharpSrcIdxSel];

		//Dark param
		memcpy(&m_hshrpdkData[m_nHSharpSrcIdxSel],&(m_hshrpSingleData.hDarkParam),sizeof(HSHARPDKBASE));
		m_dlgHSharpDarkSubItem.UpdateUI();
		DrawDarkCurve();
		AfxMessageBox("Read HorSharpness parameter Successed!");
	}
}
void CHSharpnessDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

void CHSharpnessDlg::OnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	int i;
	HSHRP_DATA *hshrpDataCurSrc, *hshrpDataTarget;
	HSHRP_DARK_DATA *hshrpdkDataCurSrc, *hshrpdkDataTarget;
	
	hshrpDataCurSrc = &m_hshrpData[m_nHSharpSrcIdxSel];
	hshrpdkDataCurSrc = &m_hshrpdkData[m_nHSharpSrcIdxSel];
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		hshrpDataTarget = &m_hshrpData[i];
		memcpy(hshrpDataTarget, hshrpDataCurSrc, sizeof(HSHRP_DATA));
		hshrpdkDataTarget = &m_hshrpdkData[i];
		memcpy(hshrpdkDataTarget, hshrpdkDataCurSrc, sizeof(HSHRP_DARK_DATA));
		if (i != m_nHSharpSrcIdxSel)
		{
			m_undoQueueHSharp[i].AddQueue();
			m_undoQueueHSharpDark[i].AddQueue();
		}
	}
}

void CHSharpnessDlg::OnSelchangeTabL(NMHDR* pNMHDR, LRESULT* pResult) 
{
	m_nTabSel[TYPE_LUMA] = m_ctrlTabL.GetCurSel();
	m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	
	if (m_bSyncSel)
	{
		m_ctrlTabC.SetCurSel(m_nTabSel[TYPE_LUMA]);
		m_nTabSel[TYPE_CHROMA] = m_nTabSel[TYPE_LUMA];
		m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	}

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();

	*pResult = 0;
}

void CHSharpnessDlg::OnSelchangeTabC(NMHDR* pNMHDR, LRESULT* pResult) 
{
	m_nTabSel[TYPE_CHROMA] = m_ctrlTabC.GetCurSel();
	m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		
	if (m_bSyncSel)
	{
		m_ctrlTabL.SetCurSel(m_nTabSel[TYPE_CHROMA]);
		m_nTabSel[TYPE_LUMA] = m_nTabSel[TYPE_CHROMA];
		m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	}
			
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();

	*pResult = 0;
}

void CHSharpnessDlg::OnSetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nHSharpSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	SetValue();
}

void CHSharpnessDlg::OnGetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nHSharpSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	GetValue();
	m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
	m_undoQueueHSharpDark[m_nHSharpSrcIdxSel].AddQueue();
}

void CHSharpnessDlg::CalcPoint(IN HSHARPBASE* dsshrpBase, OUT HSHARPPT* dsshrpPT)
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

void CHSharpnessDlg::CalcPreview(HSHARPBASE* dsshrpBaseIn1, HSHARPBASE* dsshrpBaseIn2, HSHARPPT* dsshrpPTOut, int nPercent)
{
	HSHARPBASE dsshrpBase;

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

void CHSharpnessDlg::CalcData()
{
	UINT i, j, k;
	HSHARPBASE* dsshrpBase;

	for (i=0; i<m_nTabItemNum; i++)
	{
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			for (k=0; k<2; k++)
			{
				dsshrpBase = &m_hshrpData[j].hshrp[k][i];
			}
		}
	}
}

void CHSharpnessDlg::CalcMove(HSHARPBASE *dsshrpBase, int nType, DPOINT* pdpoint) 
{
	HSHARPPT* dsshrpPT = &m_dlgHSharpSubItem[nType].m_hshrpPT;

	switch(m_nPtSel)
	{
	case 0:
		dsshrpBase->nTh0 = ROUND(pdpoint->x);
		if (dsshrpBase->nTh0 < 0) dsshrpBase->nTh0 = 0;
		else if (dsshrpBase->nTh0 > 1023) dsshrpBase->nTh0 = 1023;
		dsshrpBase->nFac0 = ROUND(pdpoint->y);
		if (dsshrpBase->nFac0 < 0) dsshrpBase->nFac0 = 0;
		else if (dsshrpBase->nFac0 > 127) dsshrpBase->nFac0 = 127;

		m_dlgHSharpSubItem[nType].CalcRegToPointAndUpdateUI();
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

			m_dlgHSharpSubItem[nType].CalcRegToPointAndUpdateUI();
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
					
			m_dlgHSharpSubItem[nType].CalcRegToPointAndUpdateUI();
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

			m_dlgHSharpSubItem[nType].CalcRegToPointAndUpdateUI();
		}
		break;
	default:
		;
	}
}

void CHSharpnessDlg::MovePointDark(CPoint point)
{
	if (m_nShowMode != H_SHARP_SHOW_MODE_DARK_MAP) return;
	CCalcDCValue calcDC(GetDlgItem(IDC_SHARPNESS_DARK));
	calcDC.SetCoord(m_rectDrawValueRangeDark.left, m_rectDrawValueRangeDark.top, m_rectDrawValueRangeDark.right, m_rectDrawValueRangeDark.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	if (m_bMouseDownDark)
	{
		HSHARPDKBASE *dsshrpdkBase = &m_hshrpdkData[m_nHSharpSrcIdxSel];
		dsshrpdkBase->nTh[m_nPtSel] = max(0, min(ROUND(dpoint.x), 1023));
		dsshrpdkBase->nFac[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
		m_dlgHSharpDarkSubItem.CalcSlope(m_nPtSel);
		m_dlgHSharpDarkSubItem.UpdateUI();
	}
}

void CHSharpnessDlg::MovePoint(CPoint point, int nType)
{
	if (m_nShowMode != H_SHARP_SHOW_MODE_GAIN_CURVE) return;
	CCalcDCValue calcDC((TYPE_LUMA == nType)?GetDlgItem(IDC_SHARPNESS_L):GetDlgItem(IDC_SHARPNESS_C));
	calcDC.SetCoord(m_rectDrawValueRange.left, m_rectDrawValueRange.top, m_rectDrawValueRange.right, m_rectDrawValueRange.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	if (m_bMouseDown[nType])
	{
		HSHARPBASE *hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][m_nTabSel[nType]];
		CalcMove(hshrpBase, nType, &dpoint);
	}
	else if (!m_bPositionLock[nType] && m_bPositionShow[nType])
	{
		m_dptPosition[nType].x  = max(0, min(m_rectDrawValueRangeDark.right, dpoint.x));
		m_dptPosition[nType].y = dpoint.y;
		
		DrawCurve(nType);
	}
}

void CHSharpnessDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (H_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode)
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

void CHSharpnessDlg::SelectPtDark(CPoint point)
{
	if (m_nShowMode != H_SHARP_SHOW_MODE_DARK_MAP) return;
	CCalcDCValue calcDC(GetDlgItem(IDC_SHARPNESS_DARK));
	calcDC.SetCoord(m_rectDrawValueRangeDark.left, m_rectDrawValueRangeDark.top, m_rectDrawValueRangeDark.right, m_rectDrawValueRangeDark.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);

	int dTolerance = 10;
	
	HSHARPDKBASE *dsshrpdkBase = &m_hshrpdkData[m_nHSharpSrcIdxSel];
	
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

void CHSharpnessDlg::SelectPt(CPoint point, int nType)
{
	if (m_nShowMode != H_SHARP_SHOW_MODE_GAIN_CURVE) return;
	CCalcDCValue calcDC((TYPE_LUMA == nType)?GetDlgItem(IDC_SHARPNESS_L):GetDlgItem(IDC_SHARPNESS_C));
	calcDC.SetCoord(m_rectDrawValueRange.left, m_rectDrawValueRange.top, m_rectDrawValueRange.right, m_rectDrawValueRange.bottom);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;

	HSHARPBASE *dsshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[nType][m_nTabSel[nType]];
	HSHARPPT *dsshrpPT = &m_dlgHSharpSubItem[nType].m_hshrpPT;
	
	int nPtx[4] = {dsshrpPT->npt0.x, dsshrpPT->npt1.x, dsshrpPT->npt2.x, dsshrpPT->npt3.x};
	int nPty[4] = {dsshrpPT->npt0.y, dsshrpPT->npt1.y, dsshrpPT->npt2.y, dsshrpPT->npt3.y};

	int i;
	for (i = 0; i < 4; i++)
	{
		if (abs(nPtx[i]-dpoint.x)<dTolerance && abs(nPty[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown[nType] = TRUE;
			if (3 == i) memcpy(&m_dsshrpTemp, dsshrpBase, sizeof(HSHARPBASE));
			break;
		}
	}
}

void CHSharpnessDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (H_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode)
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

void CHSharpnessDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (H_SHARP_SHOW_MODE_GAIN_CURVE == m_nShowMode)
	{
		if (m_bMouseDown[TYPE_LUMA] || m_bMouseDown[TYPE_CHROMA])
		{
			m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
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
				m_undoQueueHSharpDark[m_nHSharpSrcIdxSel].AddQueue();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}	
		}
	}

	m_bMouseDown[TYPE_LUMA] = m_bMouseDown[TYPE_CHROMA] = m_bMouseDownDark = FALSE;
	DrawCurveAll();
	DrawDarkCurve();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CHSharpnessDlg::OnRButtonDown(UINT nFlags, CPoint point) 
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

void CHSharpnessDlg::OnSave() 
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
			HSHARPBASE* hshrpBase;
			
			// Luma
			hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
			fprintf(fp, "VIP_reg_slr_hor_sharp_fac0=%d\n", hshrpBase->nFac0);
			fprintf(fp, "VIP_reg_slr_hor_sharp_fac1=%d\n", hshrpBase->nFac1);
			fprintf(fp, "VIP_reg_slr_hor_sharp_fac2=%d\n", hshrpBase->nFac2);
			fprintf(fp, "VIP_reg_slr_hor_sharp_th_0=%d\n", hshrpBase->nTh0);
			fprintf(fp, "VIP_reg_slr_hor_sharp_th_1=%d\n", hshrpBase->nTh1);
			fprintf(fp, "VIP_reg_slr_hor_sharp_slope_0=%d\n", hshrpBase->nSlope0);
			fprintf(fp, "VIP_reg_slr_hor_sharp_slope_1=%d\n", hshrpBase->nSlope1);
			if (hshrpBase->ucOSLimit[3])
			{
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_ylmt_sd=%d\n", hshrpBase->ucOSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_ylmt_sd=%d\n", hshrpBase->ucUSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_ylmt_md=%d\n", hshrpBase->ucOSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_ylmt_md=%d\n", hshrpBase->ucUSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_ylmt_hd=%d\n", hshrpBase->ucOSLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_ylmt_hd=%d\n", hshrpBase->ucUSLimit[HD_SEL]);
			}
			else
			{
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_ylmt=%d\n", hshrpBase->nOSLimit);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_ylmt=%d\n", hshrpBase->nUSLimit);
			}
			
			// Chroma
			hshrpBase = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];
			fprintf(fp, "VIP_reg_slr_hor_sharp_fac0_c=%d\n", hshrpBase->nFac0);
			fprintf(fp, "VIP_reg_slr_hor_sharp_fac1_c=%d\n", hshrpBase->nFac1);
			fprintf(fp, "VIP_reg_slr_hor_sharp_fac2_c=%d\n", hshrpBase->nFac2);
			fprintf(fp, "VIP_reg_slr_hor_sharp_th_0_c=%d\n", hshrpBase->nTh0);
			fprintf(fp, "VIP_reg_slr_hor_sharp_th_1_c=%d\n", hshrpBase->nTh1);
			fprintf(fp, "VIP_reg_slr_hor_sharp_slope_0_c=%d\n", hshrpBase->nSlope0);
			fprintf(fp, "VIP_reg_slr_hor_sharp_slope_1_c=%d\n", hshrpBase->nSlope1);
			if (hshrpBase->ucOSLimit[3])
			{
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_clmt_sd=%d\n", hshrpBase->ucOSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_clmt_sd=%d\n", hshrpBase->ucUSLimit[SD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_clmt_md=%d\n", hshrpBase->ucOSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_clmt_md=%d\n", hshrpBase->ucUSLimit[MD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_clmt_hd=%d\n", hshrpBase->ucOSLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_clmt_hd=%d\n", hshrpBase->ucUSLimit[HD_SEL]);
			}
			else
			{
				fprintf(fp, "VIP_reg_slr_hor_sharp_oversht_clmt=%d\n", hshrpBase->nOSLimit);
				fprintf(fp, "VIP_reg_slr_hor_sharp_undersht_clmt=%d\n", hshrpBase->nUSLimit);
			}
			
			fclose(fp);
		}
	}	
}

void CHSharpnessDlg::OnLoad() 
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
			HSHARPBASE* dsshrpBaseL = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][m_nTabSel[TYPE_LUMA]];
			HSHARPBASE* dsshrpBaseC = &m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_CHROMA][m_nTabSel[TYPE_CHROMA]];

			while (feof(fp) == 0)
			{
				//fscanf(fp, "%[^\n]\n", &szLine);
				fgets(szLine, 256, fp);
				sscanf(szLine, "%[^ \t=] = %[^=\t\n]", szTitle, szContent);
				nValue = _tcstoul(szContent, 0,(szContent[1]=='x')?16:10);


				if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_fac0") == 0)	
					dsshrpBaseL->nFac0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_fac1") == 0)	
					dsshrpBaseL->nFac1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_fac2") == 0)	
					dsshrpBaseL->nFac2 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_th_0") == 0)	
					dsshrpBaseL->nTh0 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_th_1") == 0)	
					dsshrpBaseL->nTh1 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_slope_0") == 0)	
					dsshrpBaseL->nSlope0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_slope_1") == 0)	
					dsshrpBaseL->nSlope1 = nValue;	
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_ylmt") == 0)	
				{
					dsshrpBaseL->nOSLimit = nValue;
					if (dsshrpBaseL->ucOSLimit[3])
						dsshrpBaseL->ucOSLimit[SD_SEL] = dsshrpBaseL->ucOSLimit[MD_SEL] = dsshrpBaseL->ucOSLimit[HD_SEL] = dsshrpBaseL->nOSLimit;
				}	
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_ylmt") == 0)	
				{	
					dsshrpBaseL->nUSLimit = nValue;	
					
					if (dsshrpBaseL->ucUSLimit[3])
						dsshrpBaseL->ucUSLimit[SD_SEL] = dsshrpBaseL->ucUSLimit[MD_SEL] = dsshrpBaseL->ucUSLimit[HD_SEL] = dsshrpBaseL->nUSLimit;
				}
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_ylmt_sd") == 0)	
					dsshrpBaseL->ucOSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_ylmt_md") == 0)	
					dsshrpBaseL->ucOSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_ylmt_hd") == 0)	
					dsshrpBaseL->ucOSLimit[HD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_ylmt_sd") == 0)	
					dsshrpBaseL->ucUSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_ylmt_md") == 0)	
					dsshrpBaseL->ucUSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_ylmt_hd") == 0)	
					dsshrpBaseL->ucUSLimit[HD_SEL] = nValue;

				if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_fac0_c") == 0)	
					dsshrpBaseC->nFac0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_fac1_c") == 0)	
					dsshrpBaseC->nFac1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_fac2_c") == 0)	
					dsshrpBaseC->nFac2 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_th_0_c") == 0)	
					dsshrpBaseC->nTh0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_th_1_c") == 0)	
					dsshrpBaseC->nTh1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_slope_0_c") == 0)	
					dsshrpBaseC->nSlope0 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_slope_1_c") == 0)	
					dsshrpBaseC->nSlope1 = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_ylmt_c") == 0)	
				{	
					dsshrpBaseC->nOSLimit = nValue;
					
					if (dsshrpBaseC->ucOSLimit[3])
						dsshrpBaseC->ucOSLimit[SD_SEL] = dsshrpBaseC->ucOSLimit[MD_SEL] = dsshrpBaseC->ucOSLimit[HD_SEL] = dsshrpBaseC->nOSLimit;
				}	
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_ylmt_c") == 0)	
				{	
					dsshrpBaseC->nUSLimit = nValue;
					
					if (dsshrpBaseC->ucUSLimit[3])
						dsshrpBaseC->ucUSLimit[SD_SEL] = dsshrpBaseC->ucUSLimit[MD_SEL] = dsshrpBaseC->ucUSLimit[HD_SEL] = dsshrpBaseC->nUSLimit;
				}
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_clmt_sd") == 0)	
					dsshrpBaseC->ucOSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_clmt_md") == 0)	
					dsshrpBaseC->ucOSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_oversht_clmt_hd") == 0)	
					dsshrpBaseC->ucOSLimit[HD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_clmt_sd") == 0)	
					dsshrpBaseC->ucUSLimit[SD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_clmt_md") == 0)	
					dsshrpBaseC->ucUSLimit[MD_SEL] = nValue;
				else if (strcmp(szTitle, "VIP_reg_slr_hor_sharp_undersht_clmt_hd") == 0)	
					dsshrpBaseC->ucUSLimit[HD_SEL] = nValue;
			}
			fclose(fp);


			m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI(FALSE);
			m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI(FALSE);
			m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
		}
	}
}

void CHSharpnessDlg::OnUndo() 
{
	HSHRP_DATA *pdsshprData;

	BOOL bEnable = m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][1].ucOSLimit[3];
	m_undoQueueHSharp[m_nHSharpSrcIdxSel].GetUndo(&pdsshprData);
	EnableLimitByResolution(bEnable, FALSE);
	
 	m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
 	m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();
	
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CHSharpnessDlg::OnRedo() 
{
	HSHRP_DATA *pdsshprData;

	BOOL bEnable = m_hshrpData[m_nHSharpSrcIdxSel].hshrp[TYPE_LUMA][1].ucOSLimit[3];
	m_undoQueueHSharp[m_nHSharpSrcIdxSel].GetRedo(&pdsshprData);
	EnableLimitByResolution(bEnable, FALSE);

	m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
 	m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CHSharpnessDlg::OnApplyTo() 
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
				if (i == m_nHSharpSrcIdxSel) continue;
				memcpy(&m_hshrpData[i], &m_hshrpData[m_nHSharpSrcIdxSel], sizeof(HSHRP_DATA));
				m_undoQueueHSharp[i].AddQueue();
				memcpy(&m_hshrpdkData[i], &m_hshrpdkData[m_nHSharpSrcIdxSel], sizeof(HSHRP_DARK_DATA));
				m_undoQueueHSharpDark[i].AddQueue();
			}
		}
		else
		{
			memcpy(&m_hshrpData[nIndex], &m_hshrpData[m_nHSharpSrcIdxSel], sizeof(HSHRP_DATA));
			m_undoQueueHSharp[nIndex].AddQueue();
			memcpy(&m_hshrpdkData[nIndex], &m_hshrpdkData[m_nHSharpSrcIdxSel], sizeof(HSHRP_DARK_DATA));
			m_undoQueueHSharpDark[nIndex].AddQueue();
		}
	}
}

void CHSharpnessDlg::OnResetGain() 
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
		InitialSharpValue(m_nTabSel[TYPE_LUMA], m_nHSharpSrcIdxSel, TYPE_LUMA);
		m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
		m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_LUMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
		
	case 101:
		InitialSharpValue(m_nTabSel[TYPE_CHROMA], m_nHSharpSrcIdxSel, TYPE_CHROMA);
		m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
		m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_CHROMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	case 200:
		for (i = 0; i < 3; i++)
			InitialSharpValue(i, m_nHSharpSrcIdxSel, TYPE_LUMA);
		m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
		m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_LUMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	case 201:
		for (i = 0; i < 3; i++)
			InitialSharpValue(i, m_nHSharpSrcIdxSel, TYPE_CHROMA);
		m_undoQueueHSharp[m_nHSharpSrcIdxSel].AddQueue();
		m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
		DrawCurve(TYPE_CHROMA);
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		break;
	}
}

void CHSharpnessDlg::OnRadioShowMode() 
{
	UpdateData(TRUE);
	SetShowMode();
}

void CHSharpnessDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	for(int i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		m_undoQueueHSharp[i].UninitialUI();
}

void CHSharpnessDlg::OnResetDark() 
{
	InitialSharpDarkValue(m_nHSharpSrcIdxSel);
	m_undoQueueHSharpDark[m_nHSharpSrcIdxSel].AddQueue();
	m_dlgHSharpDarkSubItem.UpdateUI();
	DrawDarkCurve();
}

void CHSharpnessDlg::OnUndoDark() 
{
	HSHRP_DARK_DATA *phsharpdkData;
	
	m_undoQueueHSharpDark[m_nHSharpSrcIdxSel].GetUndo(&phsharpdkData);
	
	m_dlgHSharpDarkSubItem.UpdateUI();
	
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CHSharpnessDlg::OnRedoDark() 
{
	HSHRP_DARK_DATA *phsharpdkData;
	
	m_undoQueueHSharpDark[m_nHSharpSrcIdxSel].GetRedo(&phsharpdkData);
	
	m_dlgHSharpDarkSubItem.UpdateUI();
	
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CHSharpnessDlg::OnBtnHsharpSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_HSHARP_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_HSHARP_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nHSharpSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nHSharpSrcSel);
}

CString CHSharpnessDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CHSharpnessDlg::OnBTNHSHARPNESSImportValue() 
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
        AfxMessageBox(_T("Import Sharpness Parameter Failed!"));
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
			g_pSharpness->ImportXml(memc_node, tabidx, i);            //dpy_sharpness
			g_pSLRSharpness->ImportXml(memc_node, tabidx, i);		 //slr_sharpness
		}
		tab_node = tab_node.next_sibling();
	}
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_HSHARP_SRC);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nHSharpSrcSel);
	m_nHSharpSrcIdxSel = m_bySrcIndex[m_nHSharpSrcSel];

	CComboBox* pComboSrcIndex = (CComboBox*)GetDlgItem(IDC_COMBO_HSHARP_SRC_INDEX);
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nHSharpSrcIdxSel);
	SetDlgItemInt(IDC_EDIT_HSHARP_SRC_INDEX, m_bySrcIndex[m_nHSharpSrcSel]);

	m_dlgHSharpSubItem[TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgHSharpSubItem[TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	UpdateUI();
	DrawCurveAll();
	m_dlgHSharpDarkSubItem.UpdateUI();
	DrawDarkCurve();
	AfxMessageBox(_T("Import Sharpness Parameter Successed!"));
}

void CHSharpnessDlg::OnBTNHSHARPNESSExportValue() 
{
	CFileDialog dlg(FALSE, _T("xml"), _T("Sharpness.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("HSharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Export Sharpness Parameter Failed!"));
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
			g_pSharpness->ExportXml(memc_node, tabidx, i);           //dpy_sharpness
			g_pHSharpness->ExportXml(memc_node, tabidx);           //Hor_sharpness
			g_pSLRSharpness->ExportXml(memc_node, tabidx, i);        //slR_sharpness
			g_pPeaking->ExportXml(memc_node, tabidx);              //dpy_peaking
			gDpyTop->ExportXml(memc_node, tabidx);              //dpy_top
		}
	}
   
    AfxMessageBox(_T("Export Sharpness Parameter Successed!"));
    //Save Xml file
    doc.save_file(dlg.GetPathName());
}

void CHSharpnessDlg::ExportXml(xml_node tab_node, int tabidx)
{
	//hor_sharpness
	xml_node hor_sharpness = tab_node.append_child("mode");//ds_sharpness
	hor_sharpness.append_attribute("Name") = "hor_sharpness";

	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		xml_node config = hor_sharpness.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();

		for(int typeidx = 0; typeidx < 2; typeidx++)
		{
			xml_node channel = config.append_child("channel");
			channel.append_attribute("type") = ((typeidx == 0) ? "luma":"chroma");

			xml_node fac_0 = channel.append_child("param");
			fac_0.append_attribute("Name") = "fac_0";
			fac_0.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nFac0;

			xml_node fac_1 = channel.append_child("param");
			fac_1.append_attribute("Name") = "fac_1";
			fac_1.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nFac1;

			xml_node fac_2 = channel.append_child("param");
			fac_2.append_attribute("Name") = "fac_2";
			fac_2.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nFac2;

			xml_node th_0 = channel.append_child("param");
			th_0.append_attribute("Name") = "th_0";
			th_0.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nTh0;

			xml_node th_1 = channel.append_child("param");
			th_1.append_attribute("Name") = "th_1";
			th_1.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nTh1;

			xml_node slp_0 = channel.append_child("param");
			slp_0.append_attribute("Name") = "slp_0";
			slp_0.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nSlope0;

			xml_node slp_1 = channel.append_child("param");
			slp_1.append_attribute("Name") = "slp_1";
			slp_1.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nSlope1;

			xml_node oversht = channel.append_child("param");
			oversht.append_attribute("Name") = "oversht";
			xml_node undersht = channel.append_child("param");
			undersht.append_attribute("Name") = "undersht";
			if(g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].ucOSLimit[3])
			{
				oversht.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].ucOSLimit[m_nResSel];
				undersht.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].ucUSLimit[m_nResSel];
			}
			else
			{
				oversht.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nOSLimit;
				undersht.append_attribute("DecValue") = g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nUSLimit;
			}
		}
	}

	//hor_dark_sharp
	xml_node hor_dark_sharp = hor_sharpness.append_child("config");
	hor_dark_sharp.append_attribute("mode") = "hor_dark_sharp";

	xml_node enable = hor_dark_sharp.append_child("param");
	enable.append_attribute("Name") = "enable";
	enable.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].bEnable;

	xml_node th_0 = hor_dark_sharp.append_child("param");
	th_0.append_attribute("Name") = "th_0";
	th_0.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nTh[0];

	xml_node th_1 = hor_dark_sharp.append_child("param");
	th_1.append_attribute("Name") = "th_1";
	th_1.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nTh[1];

	xml_node th_2 = hor_dark_sharp.append_child("param");
	th_2.append_attribute("Name") = "th_2";
	th_2.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nTh[2];

	xml_node th_3 = hor_dark_sharp.append_child("param");
	th_3.append_attribute("Name") = "th_3";
	th_3.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nTh[3];

	xml_node fac_0 = hor_dark_sharp.append_child("param");
	fac_0.append_attribute("Name") = "fac_0";
	fac_0.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nFac[0];

	xml_node fac_1 = hor_dark_sharp.append_child("param");
	fac_1.append_attribute("Name") = "fac_1";
	fac_1.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nFac[1];

	xml_node fac_2 = hor_dark_sharp.append_child("param");
	fac_2.append_attribute("Name") = "fac_2";
	fac_2.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nFac[2];

	xml_node fac_3 = hor_dark_sharp.append_child("param");
	fac_3.append_attribute("Name") = "fac_3";
	fac_3.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nFac[3];

	xml_node slp_0 = hor_dark_sharp.append_child("param");
	slp_0.append_attribute("Name") = "slp_0";
	slp_0.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nSlope[0];

	xml_node slp_1 = hor_dark_sharp.append_child("param");
	slp_1.append_attribute("Name") = "slp_1";
	slp_1.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nSlope[1];

	xml_node slp_2 = hor_dark_sharp.append_child("param");
	slp_2.append_attribute("Name") = "slp_2";
	slp_2.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nSlope[2];

	xml_node slp_3 = hor_dark_sharp.append_child("param");
	slp_3.append_attribute("Name") = "slp_3";
	slp_3.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nSlope[3];

	xml_node slp_4 = hor_dark_sharp.append_child("param");
	slp_4.append_attribute("Name") = "slp_4";
	slp_4.append_attribute("DecValue") = g_pHSharpness->m_hshrpdkData[tabidx].nSlope[4];
		
}

void CHSharpnessDlg::ImportXml(xml_node tab_node, int tabidx)
{

	xml_node hor_sharpness = tab_node.find_child_by_attribute("mode", "Name", "hor_sharpness");
	
	for(int modeidx = 0; modeidx < 3; modeidx++)
	{
		xml_node config = (modeidx == 0) ? hor_sharpness.first_child() : config.next_sibling();
		
		for(int typeidx = 0; typeidx < 2; typeidx++)
		{
			xml_node channel = (typeidx == 0) ? config.first_child() : channel.next_sibling();
			
			xml_node paramnode = channel.first_child();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nFac0 = atoi(paramnode.attribute("DecValue").value());//fac_0
			
			paramnode = paramnode.next_sibling();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nFac1 = atoi(paramnode.attribute("DecValue").value());
			
			paramnode = paramnode.next_sibling();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nFac2 = atoi(paramnode.attribute("DecValue").value());
			
			paramnode = paramnode.next_sibling();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nTh0 = atoi(paramnode.attribute("DecValue").value());//th_0
			
			paramnode = paramnode.next_sibling();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nTh1 = atoi(paramnode.attribute("DecValue").value());
			
			paramnode = paramnode.next_sibling();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0
			
			paramnode = paramnode.next_sibling();
			g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nSlope1 = atoi(paramnode.attribute("DecValue").value());
			
			if(g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].ucOSLimit[3])
			{
				paramnode = paramnode.next_sibling();
				g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].ucOSLimit[m_nResSel] = atoi(paramnode.attribute("DecValue").value());//oversht
				
				paramnode = paramnode.next_sibling();
				g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].ucUSLimit[m_nResSel] = atoi(paramnode.attribute("DecValue").value());//undersht
			}
			else
			{
				paramnode = paramnode.next_sibling();
				g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nOSLimit = atoi(paramnode.attribute("DecValue").value());//oversht
				
				paramnode = paramnode.next_sibling();
				g_pHSharpness->m_hshrpData[tabidx].hshrp[typeidx][modeidx].nUSLimit = atoi(paramnode.attribute("DecValue").value());//undersht
			}

		}
	}
	
	//hor_dark_sharp
	xml_node hor_dark_sharp = hor_sharpness.find_child_by_attribute("config", "mode", "hor_dark_sharp");
	
	xml_node paramnode = hor_dark_sharp.first_child();
	g_pHSharpness->m_hshrpdkData[tabidx].bEnable = atoi(paramnode.attribute("DecValue").value());//enable
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nTh[0] = atoi(paramnode.attribute("DecValue").value());//th_0
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nTh[1] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nTh[2] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nTh[3] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nFac[0] = atoi(paramnode.attribute("DecValue").value());//fac_0
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nFac[1] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nFac[2] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nFac[3] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nSlope[0] = atoi(paramnode.attribute("DecValue").value());//slp_0
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nSlope[1] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nSlope[2] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nSlope[3] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	g_pHSharpness->m_hshrpdkData[tabidx].nSlope[4] = atoi(paramnode.attribute("DecValue").value());//slp_4

}



