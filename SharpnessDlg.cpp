/*
*SPDX-FileContributor:  CSharpnessDlg implementation, modify the read/write register address and function.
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

extern CDSSharpnessDlg *g_pDSSharpness;
CSharpnessDlg *g_pSharpness;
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
/////////////////////////////////////////////////////////////////////////////
// CSharpnessDlg dialog


CSharpnessDlg::CSharpnessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSharpnessDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSharpnessDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pSharpness = (CSharpnessDlg *)this;

	memset(m_shrpData, 0, sizeof(m_shrpData));
	m_bCheckSrcMatch = FALSE;
	memset(m_szTip, 0, sizeof(m_szTip));
	memset(&m_dptPosition[SHRP_TYPE_LUMA], 0, sizeof(m_dptPosition[SHRP_TYPE_LUMA]));
	memset(&m_dptPosition[SHRP_TYPE_CHROMA], 0, sizeof(m_dptPosition[SHRP_TYPE_CHROMA]));
	m_bDropTriggerL = FALSE;
	m_bDropTriggerC = FALSE;

	m_nTabSel[SHRP_TYPE_LUMA] = 1;
	m_nTabSel[SHRP_TYPE_CHROMA] = 1;

	m_bSyncSel = TRUE;
	m_bMemc = FALSE;
	m_nTabItemNum = 6;
	m_bSyncSlope = FALSE;
	m_nPreviewLine = 0;
	m_nPreviewPercent = 1;
	m_nResSel = SD_SEL;

	m_nPtSel = 0;
	m_bMouseDown[SHRP_TYPE_LUMA] = m_bMouseDown[SHRP_TYPE_CHROMA] = FALSE;
	m_bPositionLockL = m_bPositionLockC = TRUE;
	m_bPositionShow[SHRP_TYPE_LUMA] = m_bPositionShow[SHRP_TYPE_CHROMA] = TRUE;
	m_bShowRef = TRUE;
	m_bShowPreview = FALSE;
	m_bShowPreviewExt = FALSE;
	m_bShowPreviewFree = TRUE;
	m_bSync = FALSE;
	m_nMinX = 0; m_nMaxX = 255, m_nMinY = 0, m_nMaxY = 160;
	m_nModeSelect = SHARP_NORMAL;

	int i, j, k;
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		for (j=0; j<2; j++)
			for (k = 0; k < m_nTabItemNum; k++)
				InitialValue(i, j, k);

	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].m_nLumaChromaType = SHRP_TYPE_LUMA;
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].m_nLumaChromaType = SHRP_TYPE_CHROMA;

	EnableLimitByResolution(FALSE, FALSE);
	InitialMapSrcIndex(m_bySrcIndex);
	m_nSharpSrcSel = MAP_SRC_DTV_SD;
	m_nSharpSrcIdxSel = m_bySrcIndex[m_nSharpSrcSel];
}

CSharpnessDlg::~CSharpnessDlg()
{
}

void CSharpnessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSharpnessDlg)
	DDX_Control(pDX, IDC_STATIC_DO_ID, m_staticDoID);
	DDX_Control(pDX, IDC_BTN_UNDO, m_btnUnDo);
	DDX_Control(pDX, IDC_BTN_REDO, m_btnReDo);
	DDX_Control(pDX, IDC_TAB_C, m_ctrlTabC);
	DDX_Control(pDX, IDC_TAB_L, m_ctrlTabL);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSharpnessDlg, CDialog)
	//{{AFX_MSG_MAP(CSharpnessDlg)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_L, OnSelchangeTabL)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_C, OnSelchangeTabC)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BTN_SAVE, OnSave)
	ON_BN_CLICKED(IDC_BTN_LOAD, OnLoad)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_SYNC_SLOPE, OnSyncSlope)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PREVIEW_LINE, OnDeltaposSpinPreviewLine)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PREVIEW_PER, OnDeltaposSpinPreviewPer)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_SHARP_SET_INDEX, OnBtnSharpSetIndex)
	ON_BN_CLICKED(IDC_BTN_DPYSHARPNESS_ImportValue, OnBTNDPYSHARPNESSImportValue)
	ON_BN_CLICKED(IDC_BTN_DPYSHARPNESS_ExportValue, OnBTNDPYSHARPNESSExportValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSharpnessDlg message handlers

BOOL CSharpnessDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_SHARP_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_SHARP_SRC_INDEX);
	int i;
	CDialog::OnInitDialog();

	// Enable ToolTips
	EnableToolTips(TRUE);
	m_tt.Create(this);
	m_tt.SetMaxTipWidth(500);
	m_tt.SetDelayTime(1500);
	m_tt.AddTool(this,"", NULL, 0);
	m_tt.Activate(TRUE);

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nSharpSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_bySrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nSharpSrcSel);
	SetDlgItemInt(IDC_EDIT_SHARP_SRC_INDEX, m_bySrcIndex[m_nSharpSrcSel]);

	GetDlgItem(IDC_SHARPNESS_L)->GetWindowRect(&m_rectL);
	m_rectLCenter = m_rectL;
	m_rectLCenter.SetRect(m_rectLCenter.left+25, m_rectLCenter.top, m_rectLCenter.right, m_rectLCenter.bottom-25);
	this->ScreenToClient(&m_rectLCenter);
	this->ScreenToClient(&m_rectL);

	GetDlgItem(IDC_SHARPNESS_C)->GetWindowRect(&m_rectC);
	m_rectCCenter = m_rectC;
	m_rectCCenter.SetRect(m_rectCCenter.left+25, m_rectCCenter.top, m_rectCCenter.right, m_rectCCenter.bottom-25);
	this->ScreenToClient(&m_rectCCenter);
	this->ScreenToClient(&m_rectC);
	
	SetDlgItemInt(IDC_EDIT_DISPLAY_RANGE_MIN, m_nMinX);
	SetDlgItemInt(IDC_EDIT_DISPLAY_RANGE_MAX, m_nMaxX);

	((CButton*)GetDlgItem(IDC_CHECK_SYNC_SEL))->SetCheck(m_bSyncSel);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_PREVIEW_LINE))->SetRange(0, 50);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_PREVIEW_PER))->SetRange(0, 100);
	SetDlgItemInt(IDC_EDIT_PREVIEW_LINE, m_nPreviewLine);
	SetDlgItemInt(IDC_EDIT_PREVIEW_PER, m_nPreviewPercent);

	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].Create(IDD_DIALOG_SHARPNESS_ITEM, this);
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].Create(IDD_DIALOG_SHARPNESS_ITEM, this);

	CreatSharpTab();
	DrawMemDC();
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();

	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_undoQueueSharpness[i].InitialQueue(&m_shrpData[i]);
		m_undoQueueSharpness[i].InitialUI(&m_btnUnDo, &m_btnReDo, &m_staticDoID);
	}
	m_undoQueueSharpness[m_nSharpSrcIdxSel].RefreshUI();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSharpnessDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	DrawCurveAll();

	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CSharpnessDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_SHARP_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_SHARP_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nSharpSrcIdxSel == nSel) break;
				m_nSharpSrcIdxSel = nSel;
				m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
				m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
				m_undoQueueSharpness[m_nSharpSrcIdxSel].RefreshUI();
			}
			else if (nCtrlID == IDC_COMBO_SHARP_SRC)
			{
				m_nSharpSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_SHARP_SRC_INDEX, m_bySrcIndex[m_nSharpSrcSel]);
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
			else if (nCtrlID == IDC_BTN_RESET_L)
			{
				InitialValue(m_nSharpSrcIdxSel, SHRP_TYPE_LUMA, m_nTabSel[SHRP_TYPE_LUMA]);
				m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_BTN_RESET_C)
			{
				InitialValue(m_nSharpSrcIdxSel, SHRP_TYPE_CHROMA, m_nTabSel[SHRP_TYPE_CHROMA]);
				m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_CHECK_SYNC_SEL)
			{
				m_bSyncSel = ((CButton*)GetDlgItem(IDC_CHECK_SYNC_SEL))->GetCheck()?TRUE:FALSE;
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_SHARP_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nSharpSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_SHARP_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CSharpnessDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		if (pMsg->hwnd == GetDlgItem(IDC_EDIT_DISPLAY_RANGE_MIN)->Detach())
		{
			m_nMinX = GetDlgItemInt(IDC_EDIT_DISPLAY_RANGE_MIN);
			Invalidate(FALSE);
			return TRUE;
		}
		else if (pMsg->hwnd == GetDlgItem(IDC_EDIT_DISPLAY_RANGE_MAX)->Detach())
		{
			m_nMaxX = GetDlgItemInt(IDC_EDIT_DISPLAY_RANGE_MAX);

			if (m_nMaxX > 255)
				m_nMaxX = 255;

			if (m_nMaxX <= m_nMinX)
				m_nMaxX = m_nMinX + 1;

			SetDlgItemInt(IDC_EDIT_DISPLAY_RANGE_MAX, m_nMaxX);

			Invalidate(FALSE);
			return TRUE;
		}
	}
	else if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

void CSharpnessDlg::InitialValue(int nSrcIdx, int nLumaChromaType, int nStrength)
{
	SHARPBASE* shrpBase = &m_shrpData[nSrcIdx].shrpBase[nLumaChromaType][nStrength];

	int nSmooth = 0;
	int nSharpness = 0;
	int nTrans2 = 0;
	int nLimit = 4;

	switch (nStrength)
	{
	case 0:  // 0%
		nSmooth = 0;
		nSharpness = 0;
		nTrans2 = 0;
		nLimit = 4;
		break;

	case 1:  // 50%
		nSmooth = 20;
		nSharpness = 64;
		nTrans2 = -8;
		nLimit = 8;
		break;

	case 2:  // 100%
		nSmooth = 100;
		nSharpness = 127;
		nTrans2 = -8;
		nLimit = 63;
		break;

	case 3:
		nSmooth = 0;
		nSharpness = 0;
		nTrans2 = 0;
		nLimit = 4;
		break;

	case 4:
		nSmooth = 2;
		nSharpness = 6;
		nTrans2 = -2;
		nLimit = 8;
		break;

	case 5:
		nSmooth = 20;
		nSharpness = 25;
		nTrans2 = -2;
		nLimit = 63;
		break;

	default:
		return;
	}

	shrpBase->nPx = 40;      // th1
	shrpBase->nPy = 160;     // th2

	// Gain
	shrpBase->nSmooth = nSmooth;
	shrpBase->nSharpness = nSharpness;

	// Slope, scale = 16
	shrpBase->nTrans1 = 16;
	shrpBase->nTrans2 = nTrans2;

	shrpBase->nLimit = nLimit;
	shrpBase->ucLimit[SD_SEL] = nLimit;
	shrpBase->ucLimit[MD_SEL] = nLimit;
	shrpBase->ucLimit[HD_SEL] = nLimit;
	shrpBase->nP3x = shrpBase->nPy + 32;
	if (shrpBase->nP3x > 255)
		shrpBase->nP3x = 255;
	shrpBase->nSmooth2 = shrpBase->nSharpness +
		shrpBase->nTrans2 * (shrpBase->nP3x - shrpBase->nPy) / 16;
	if (shrpBase->nSmooth2 < 0)
		shrpBase->nSmooth2 = 0;
}

void CSharpnessDlg::CreatSharpTab()
{
	int i;
	CRect rect;

	m_nTabItemNum = 3;

	for (i = 0; i < m_nTabItemNum; i++)
	{
		m_ctrlTabL.InsertItem(i, m_nTabItemNum == 6?g_szStrengthEx[i]:g_szStrengthPer[i]);
		m_ctrlTabC.InsertItem(i, m_nTabItemNum == 6?g_szStrengthEx[i]:g_szStrengthPer[i]);
	}

	GetDlgItem(IDC_TAB_L)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabL.AdjustRect(FALSE, &rect);
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].MoveWindow(&rect, FALSE);

	GetDlgItem(IDC_TAB_C)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabC.AdjustRect(FALSE, &rect);
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].MoveWindow(&rect, FALSE);

	m_ctrlTabL.SetCurSel(m_nTabSel[SHRP_TYPE_LUMA]);
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].EnableWindow(TRUE);
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].ShowWindow(SW_SHOW);
	m_ctrlTabC.SetCurSel(m_nTabSel[SHRP_TYPE_CHROMA]);
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].EnableWindow(TRUE);
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].ShowWindow(SW_SHOW);
}

static void NormalizeShrpPoint3(SHARPBASE* shrpBase)
{
	if (shrpBase->nP3x <= shrpBase->nPy || shrpBase->nP3x > 255)
	{
		shrpBase->nP3x = shrpBase->nPy + 32;
		if (shrpBase->nP3x > 255)
			shrpBase->nP3x = 255;
		shrpBase->nSmooth2 = shrpBase->nSharpness +
			shrpBase->nTrans2 * (shrpBase->nP3x - shrpBase->nPy) / 16;
	}

	if (shrpBase->nSmooth2 < 0)
		shrpBase->nSmooth2 = 0;
	if (shrpBase->nSmooth2 > shrpBase->nSharpness)
		shrpBase->nSmooth2 = shrpBase->nSharpness;
}

void CSharpnessDlg::DrawMemDC()
{
//	char szText[32];
	DPOINT dptValue, dptMax, dptMin;
	CPoint pt;
	CRect rect, rectText, rectCenter;
	GetDlgItem(IDC_SHARPNESS_L)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_SHARPNESS_L)->GetDC();
	m_MemDC.DeleteDC();
	m_MemDC.CreateCompatibleDC(pDC);
	m_MemBitmap.DeleteObject();
	m_MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBit = m_MemDC.SelectObject(&m_MemBitmap);
	m_MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0,0,0));
	CPen penGray(PS_SOLID, 1, RGB(192,192,192));
	CPen penGreenDash(PS_DOT, 1, RGB(96,96,96));

	CPen* ppenOld;
	CBrush* pbrushOld;

	ppenOld = m_MemDC.SelectObject(&penSys);
	pbrushOld = m_MemDC.SelectObject(&brushBlack);

	m_MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDC.SelectObject(pbrushOld);
	m_MemDC.SelectObject(ppenOld);

	m_MemDC.SetBkMode(TRANSPARENT);

	// Set Font
	m_MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	rectCenter.SetRect(rect.left+25, rect.top, rect.right, rect.bottom-25);

	// Define Range
	dptMax.x = m_nMaxX;
	dptMin.x = m_nMinX;
	dptMax.y = m_nMaxY;
	dptMin.y = m_nMinY;

	ppenOld = m_MemDC.SelectObject(&penGray);

	dptValue.x = 0;
	dptValue.y = 0;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.MoveTo(pt);
	dptValue.x = dptMax.x;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.LineTo(pt);

	dptValue.x = 0;
	dptValue.y = 0;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.MoveTo(pt);
	dptValue.y = dptMax.y;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.LineTo(pt);

	m_MemDC.SelectObject(ppenOld);


	ppenOld = m_MemDC.SelectObject(&penGreenDash);

	dptValue.x = 0;
	dptValue.y = 32;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.MoveTo(pt);
	dptValue.x = dptMax.x;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.LineTo(pt);

	dptValue.x = 0;
	dptValue.y = 64;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.MoveTo(pt);
	dptValue.x = dptMax.x;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.LineTo(pt);

	dptValue.x = 0;
	dptValue.y = 127;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.MoveTo(pt);
	dptValue.x = dptMax.x;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	m_MemDC.LineTo(pt);

	m_MemDC.SelectObject(ppenOld);

// 	rectText.SetRect(rect.left, rect.bottom-35, rect.left+23, rect.bottom-15);
// 	MemDC.DrawText("0",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)*128/160-10, rect.left+23, (rect.bottom-25)*128/160+10);
	m_MemDC.DrawText("32",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)*96/160-10, rect.left+23, (rect.bottom-25)*96/160+10);
	m_MemDC.DrawText("64",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)*33/160-10, rect.left+23, (rect.bottom-25)*33/160+10);
	m_MemDC.DrawText("127",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//	rectText.SetRect(rect.left, (rect.bottom-25)+2, rect.right, rect.bottom);
//	sprintf(szText, "%d", (int)dptMax.x);
//	MemDC.DrawText(szText,rectText,DT_RIGHT | DT_TOP | DT_SINGLELINE);

	m_MemDC.DrawText(" Gain",rect,DT_LEFT);
	m_MemDC.DrawText("Edge",rect,DT_RIGHT | DT_BOTTOM | DT_SINGLELINE);

	GetDlgItem(IDC_SHARPNESS_L)->ReleaseDC(pDC);
}

void CSharpnessDlg::DrawCurveAll()
{
	DrawCurve(IDC_SHARPNESS_L, m_nTabSel[SHRP_TYPE_LUMA], SHRP_TYPE_LUMA, m_bMouseDown[SHRP_TYPE_LUMA], m_bPositionShow[SHRP_TYPE_LUMA], m_dptPosition[SHRP_TYPE_LUMA]);
	DrawCurve(IDC_SHARPNESS_C, m_nTabSel[SHRP_TYPE_CHROMA], SHRP_TYPE_CHROMA, m_bMouseDown[SHRP_TYPE_CHROMA], m_bPositionShow[SHRP_TYPE_CHROMA], m_dptPosition[SHRP_TYPE_CHROMA]);
}

void CSharpnessDlg::EnableLimitByResolution(BOOL bEnable, BOOL bUpdateUI/*=TRUE*/)
{
	int i, j, k;
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		for (j=0; j<2; j++)
			for (k=0; k<6; k++)
				m_shrpData[i].shrpBase[j][k].ucLimit[3] = bEnable;
			
	if (bUpdateUI)
	{
		m_dlgSharpnessSubItem[TYPE_LUMA].UpdateUI();
		m_dlgSharpnessSubItem[TYPE_CHROMA].UpdateUI();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	}
}


void CSharpnessDlg::DecideCurvePath(SHARPBASE* shrpBase, CRect& rectCenter, DPOINT& dptMax, DPOINT& dptMin, GraphicsPath& path)
{
	SHARPPT shrpPT;
	CalcRegToPoint(shrpBase, &shrpPT);

	DPOINT curve[6];
	int count = 0;
	const double maxX = dptMax.x;

	curve[count].x = 0;
	curve[count++].y = shrpPT.npt0.y;

	curve[count].x = shrpPT.npt0.x;
	curve[count++].y = shrpPT.npt0.y;

	curve[count].x = shrpPT.npt1.x;
	curve[count++].y = shrpPT.npt1.y;

	curve[count].x = shrpPT.npt2.x;
	curve[count++].y = shrpPT.npt2.y;

	if (shrpPT.npt3.x <= maxX)
	{
		curve[count].x = shrpPT.npt3.x;
		curve[count++].y = shrpPT.npt3.y;

				curve[count].x = maxX;
		curve[count++].y = shrpPT.npt3.y;
		}
	else if (shrpPT.npt3.x > shrpPT.npt2.x &&
		shrpPT.npt2.x < maxX)
		{
			curve[count].x = maxX;
		curve[count++].y = shrpPT.npt2.y +
			(maxX - shrpPT.npt2.x) *
			(double)(shrpPT.npt3.y - shrpPT.npt2.y) /
			(shrpPT.npt3.x - shrpPT.npt2.x);
	}

	for (int i = 1; i < count; i++)
	{
		CPoint p0, p1;
		TransferValuePoint(&curve[i - 1], dptMin, dptMax,
			&p0, rectCenter, VALUE_TO_POINT);
		TransferValuePoint(&curve[i], dptMin, dptMax,
			&p1, rectCenter, VALUE_TO_POINT);
		path.AddLine(p0.x, p0.y, p1.x, p1.y);
	}
}

void CSharpnessDlg::DrawCurve(UINT nID, UINT nCurTabSel, int nLumaChromaType, BOOL bDrawDropLine, BOOL bDrawPositionLine, DPOINT &dptPosition)
{
	int i;
	char szText[256];
	CPoint pt, ptStart, ptEnd;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC=GetDlgItem(nID)->GetDC();
	GetDlgItem(nID)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);
	graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);

	CPen penWhite(PS_SOLID, 2, RGB(255,255,255));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penGrayDot(PS_DOT, 1, RGB(128,128,128));
	CBrush brushWhite(RGB(255,255,255));

	Color cr[3], crDrop[3], crDark[3], crPreview[2], crPreviewExt[2], crPreviewFree;
	crDark[0] = Color(255, 192, 0, 192);
	crDark[1] = Color(255, 0, 192, 192);
	crDark[2] = Color(255, 192, 192, 0);
	cr[0] = Color(255, 255, 0, 255);
	cr[1] = Color(255, 0, 255, 255);
	cr[2] = Color(255, 255, 255, 0);
	crDrop[0] = Color(255, 160, 64, 160);
	crDrop[1] = Color(255, 64, 160, 160);
	crDrop[2] = Color(255, 160, 160, 64);
	crPreview[0] = Color(255, 192, 0, 0);
	crPreview[1] = Color(255, 0, 192, 0);
	crPreviewExt[0] = Color(255, 128, 0, 0);
	crPreviewExt[1] = Color(255, 0, 128, 0);
	crPreviewFree = Color(255, 128, 128, 128);

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw entire region
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDC, 0, 0, SRCCOPY);

	MemDC.SetBkMode(TRANSPARENT);

	// Set Font
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	MemDC.SetTextColor(RGB(192, 192, 192));
	rectText.SetRect(rect.left, rect.top, rect.right, rect.bottom);
	sprintf_s(szText, "\n%s Sharpness Gain\n( %s - %s )", nID == IDC_SHARPNESS_L?"Luma":"Chroma" , g_szMapSrcIdx[m_nSharpSrcIdxSel], g_szStrengthEx[nCurTabSel]);
	MemDC.DrawText(szText,rectText,DT_CENTER);

	rectCenter.SetRect(rect.left+25, rect.top, rect.right, rect.bottom-25);

	// Define Range
	dptMax.x = m_nMaxX;
	dptMin.x = m_nMinX;
	dptMax.y = m_nMaxY;
	dptMin.y = m_nMinY;

	SHARPBASE *shrpBase;
	SHARPPT *shrpPT;

	// Draw Reference
	if (m_bShowRef)
	for (i = 0; i < m_nTabItemNum; i++)
	{
		if (nCurTabSel > 2 && i < 3) continue;
		else if (nCurTabSel < 3 && i > 2) continue;
		if (nCurTabSel == i) continue;
		shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][i];

		Pen pen(crDark[i%3], 1);
		REAL dashvalue[] = { 8, 3 };
		pen.SetDashPattern(dashvalue, 2);
		GraphicsPath path;
		DecideCurvePath(shrpBase, rectCenter, dptMax, dptMin, path);
		graphics.DrawPath(&pen, &path);
	}

	// Draw 25%/75%
	SHARPBASE shrpPreview;
	if (m_bShowPreview)
	for (i = 0; i < 2; i++)
	{
		if (nCurTabSel < 3)
		{
			if (i == 0) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][0], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][1], &shrpPreview, 25);
			else if (i == 1) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][1], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][2], &shrpPreview, 25);
		}
		else if (nCurTabSel > 2)
		{
			if (i == 0) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][3], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][4], &shrpPreview, 25);
			else if (i == 1) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][4], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][5], &shrpPreview, 25);
		}

		Pen pen(crPreview[i], 1);
		pen.SetDashStyle(DashStyleDashDot);
		GraphicsPath path;
		DecideCurvePath(&shrpPreview, rectCenter, dptMax, dptMin, path);
		graphics.DrawPath(&pen, &path);
	}

	// Draw 49%/99%
	if (m_bShowPreviewExt)
	for (i = 0; i < 2; i++)
	{
		if (nCurTabSel < 3)
		{
			if (i == 0) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][0], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][1], &shrpPreview, 49);
			else if (i == 1) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][1], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][2], &shrpPreview, 49);
		}
		else if (nCurTabSel > 2)
		{
			if (i == 0) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][3], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][4], &shrpPreview, 49);
			else if (i == 1) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][4], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][5], &shrpPreview, 49);
		}

		Pen pen(crPreviewExt[i], 1);
		pen.SetDashStyle(DashStyleDashDot);
		GraphicsPath path;
		DecideCurvePath(&shrpPreview, rectCenter, dptMax, dptMin, path);
		graphics.DrawPath(&pen, &path);
	}

	// Draw Free preview
	if (m_bShowPreviewFree && m_nPreviewLine > 0)
	{
		for (i = 0; i < m_nPreviewLine; i++)
		{
			if ((m_nPreviewPercent+i)<0 || (m_nPreviewPercent+i)>100) continue;
			if (nCurTabSel < 3)
			{
				if ((m_nPreviewPercent+i)<50) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][0], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][1], &shrpPreview, m_nPreviewPercent+i);
				else CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][1], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][2], &shrpPreview, (m_nPreviewPercent+i)-50);
			}
			else if (nCurTabSel > 2)
			{
				if ((m_nPreviewPercent+i)<50) CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][3], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][4], &shrpPreview, m_nPreviewPercent+i);
				else CalcPreview(&m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][4], &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][5], &shrpPreview, (m_nPreviewPercent+i)-50);
			}

			Pen pen(crPreviewFree, 1);
			pen.SetDashStyle(DashStyleDashDot);
			GraphicsPath path;
			DecideCurvePath(&shrpPreview, rectCenter, dptMax, dptMin, path);
			graphics.DrawPath(&pen, &path);
		}
	}

	// Draw Curve
	shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[nLumaChromaType][nCurTabSel];
	shrpPT = &m_dlgSharpnessSubItem[nLumaChromaType].m_shrpPT;

	ppenOld = MemDC.SelectObject(&penWhite);
	pbrushOld = MemDC.SelectObject(&brushWhite);
	Pen pen(cr[nCurTabSel%3], 2);

	dptValue.x = 0;
	dptValue.y = shrpPT->npt0.y;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	ptStart = pt;
	dptValue.x = shrpPT->npt0.x;
	dptValue.y = shrpPT->npt0.y;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	ptEnd = pt;
	if (shrpPT->npt0.x >= 0) graphics.DrawLine(&pen, ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
	ptStart = pt;
	MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
	rectText.SetRect(pt.x+2, pt.y, pt.x+20, pt.y+20);
	MemDC.DrawText("P0",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	
	dptValue.x = shrpPT->npt1.x;
	dptValue.y = shrpPT->npt1.y;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	ptEnd = pt;
	graphics.DrawLine(&pen, ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
	ptStart = pt;
	MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
	rectText.SetRect(pt.x-20, pt.y-20, pt.x-2, pt.y);
	MemDC.DrawText("P1",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	
	dptValue.x = shrpPT->npt2.x;
	dptValue.y = shrpPT->npt2.y;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	ptEnd = pt;
	graphics.DrawLine(&pen, ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
	ptStart = pt;
	MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
	
	rectText.SetRect(pt.x+2, pt.y-20, pt.x+20, pt.y);
	MemDC.DrawText("P2",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	
	dptValue.x = shrpPT->npt3.x;
	dptValue.y = shrpPT->npt3.y;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	ptEnd = pt;
	graphics.DrawLine(&pen, ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
	ptStart = pt;
	MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
	rectText.SetRect(pt.x-20, pt.y, pt.x-2, pt.y+20);
	MemDC.DrawText("P3",rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	if (shrpPT->npt3.x < m_nMaxX)
	{
				dptValue.x = m_nMaxX;
		dptValue.y = shrpPT->npt3.y;
		TransferValuePoint(&dptValue, dptMin, dptMax,
			&pt, rectCenter, VALUE_TO_POINT);
		graphics.DrawLine(&pen, ptStart.x, ptStart.y, pt.x, pt.y);
		ptStart = pt;
	}

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Draw Drop Line
	if (bDrawDropLine)
	{
		Pen penDrop(crDrop[nCurTabSel%3], 2);
		penDrop.SetDashStyle(DashStyleDot);
		switch(m_nPtSel)
		{
		case SEL_POINT_0:
			dptValue.x = shrpPT->npt0.x;
			dptValue.y = shrpPT->npt0.y;
			break;
		case SEL_POINT_1:
			dptValue.x = shrpPT->npt1.x;
			dptValue.y = shrpPT->npt1.y;
			break;
		case SEL_POINT_2:
			dptValue.x = shrpPT->npt2.x;
			dptValue.y = shrpPT->npt2.y;
			break;
		case SEL_POINT_3:
			dptValue.x = shrpPT->npt3.x;
			dptValue.y = shrpPT->npt3.y;
			break;
		}
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		ptStart = pt;
		dptValue.x = m_nptDrop.x;
		dptValue.y = m_nptDrop.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		ptEnd = pt;
		graphics.DrawLine(&penDrop, ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
		
		MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
	}

	// Draw Position Line
	if (bDrawPositionLine)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);
		dptValue.x = ROUND(dptPosition.x);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.LineTo(pt);
		MemDC.SetTextColor(RGB(255,128,0));
		rectText.SetRect(pt.x-20, pt.y+2, pt.x+20, pt.y+30);
		sprintf_s(szText, "%d", ROUND(dptPosition.x));
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_SINGLELINE);
		MemDC.SelectObject(ppenOld);
	}

	if (m_nMinX < 0)
	{
		ppenOld = MemDC.SelectObject(&penGrayDot);
		dptValue.x = 0;
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.LineTo(pt);
		MemDC.SetTextColor(RGB(128,128,128));
		rectText.SetRect(pt.x-20, pt.y+2, pt.x+20, pt.y+30);
		sprintf_s(szText, "%d", 0);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_SINGLELINE);
		MemDC.SelectObject(ppenOld);
	}
	if (m_nMaxX > 1023)
	{
		ppenOld = MemDC.SelectObject(&penGrayDot);
		dptValue.x = 1023;
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.LineTo(pt);
		MemDC.SetTextColor(RGB(128,128,128));
		rectText.SetRect(pt.x-20, pt.y+2, pt.x+20, pt.y+30);
		sprintf_s(szText, "%d", 1023);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_SINGLELINE);
		MemDC.SelectObject(ppenOld);
	}

	// Draw Text
	std::string str = "";

	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	rectText.SetRect(rectCenter.left-10, rect.bottom-23, rectCenter.left+10, rect.bottom);
	sprintf_s(szText, "%d", (int)dptMin.x);
	MemDC.DrawText(szText,rectText,DT_CENTER | DT_TOP | DT_SINGLELINE);
	rectText.SetRect(rect.left, (rect.bottom-25)+2, rect.right, rect.bottom);
	sprintf_s(szText, "%d", (int)dptMax.x);
	MemDC.DrawText(szText,rectText,DT_RIGHT | DT_TOP | DT_SINGLELINE);

	if (m_bShowRef)
	{
		MemDC.SetTextColor(RGB(255,0,255));
		sprintf_s(szText, "%s  0%%", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
		MemDC.SetTextColor(RGB(0,255,255));
		sprintf_s(szText, "%s  50%%", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
		MemDC.SetTextColor(RGB(255,255,0));
		sprintf_s(szText, "%s  100%%", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
	}
	if (m_bShowPreview)
	{
		MemDC.SetTextColor(RGB(255,0,0));
		sprintf_s(szText, "%s  25%% (Preview)", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
		MemDC.SetTextColor(RGB(0,255,0));
		sprintf_s(szText, "%s  75%% (Preview)", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
	}
	if (m_bShowPreviewExt)
	{
		MemDC.SetTextColor(RGB(128,0,0));
		sprintf_s(szText, "%s  49%% (Preview)", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
		MemDC.SetTextColor(RGB(0,128,0));
		sprintf_s(szText, "%s  99%% (Preview)", str.c_str());
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
	}
	if (m_bShowPreviewFree && m_nPreviewLine > 0)
	{
		MemDC.SetTextColor(RGB(128,128,128));
		sprintf_s(szText, "%s  %d%%-%d%% (Preview)", str.c_str(), m_nPreviewPercent, m_nPreviewPercent+m_nPreviewLine-1);
		MemDC.DrawText(szText,rectCenter,DT_LEFT);
		str = str+"\n";
	}

	GetDlgItem(nID)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(nID)->ReleaseDC(pDC);
}

BOOL CSharpnessDlg::PointSel(SHARPBASE *shrpBase, SHARPPT *shrpPT, CRect &rectCenter, CPoint &point)
{
	DPOINT dpoint, dptMin, dptMax;
	sprintf_s(m_szTip, "");
	CRect rectPT;
	int nTolerance = 100;
	BOOL bRet = FALSE;
	
	dptMax.x = m_nMaxX;
	dptMax.y = m_nMaxY;
	dptMin.x = m_nMinX;
	dptMin.y = m_nMinY;

	TransferValuePoint(&dpoint, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);
 	m_nptDropStart.x = dpoint.x;
 	m_nptDropStart.y = dpoint.y;
	double dDistancePower[4];
	dDistancePower[0] = CalcPointDistancePower((double)shrpPT->npt0.x, (double)shrpPT->npt0.y, dpoint.x, dpoint.y);
	dDistancePower[1] = CalcPointDistancePower((double)shrpPT->npt1.x, (double)shrpPT->npt1.y, dpoint.x, dpoint.y);
	dDistancePower[2] = CalcPointDistancePower((double)shrpPT->npt2.x, (double)shrpPT->npt2.y, dpoint.x, dpoint.y);
	dDistancePower[3] = CalcPointDistancePower((double)shrpPT->npt3.x, (double)shrpPT->npt3.y, dpoint.x, dpoint.y);
	int nMinIndex = FindMinIndex(dDistancePower, 4);
	BOOL bP1OnP2 = shrpPT->npt1.x == shrpPT->npt2.x && shrpPT->npt1.y == shrpPT->npt2.y;
	BOOL bP0OnP1 = shrpPT->npt0.x == shrpPT->npt1.x && shrpPT->npt0.y == shrpPT->npt1.y;


	if (bP1OnP2 &&
		(nMinIndex == SEL_POINT_1 || (nMinIndex == SEL_POINT_0 && bP0OnP1)) &&
		(dpoint.x >= shrpPT->npt2.x || dpoint.y >= shrpPT->npt2.y))
		nMinIndex = SEL_POINT_2;
	
	if (dDistancePower[nMinIndex] <= nTolerance*nTolerance)
	{
		m_nPtSel = nMinIndex;
		switch(nMinIndex)
		{
		case 0:
			sprintf_s(m_szTip, "(%d, %d)", shrpPT->npt0.x, shrpPT->npt0.y);
			break;
		case 1:
			sprintf_s(m_szTip, "(%d, %d)", shrpPT->npt1.x, shrpPT->npt1.y);
			break;
		case 2:
			sprintf_s(m_szTip, "(%d, %d)", shrpPT->npt2.x, shrpPT->npt2.y);
			break;
		case 3:
			sprintf_s(m_szTip, "(%d, %d)", shrpPT->npt3.x, shrpPT->npt3.y);
			memcpy(&m_shrpTemp, shrpBase, sizeof(SHARPBASE));
			break;
		}
		bRet = TRUE;
	}
	m_tt.UpdateTipText(m_szTip, this, 0);
	m_tt.Activate(TRUE);

	return bRet;
}

void CSharpnessDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectL.PtInRect(point))
	{
		SHARPBASE *shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA]];
		SHARPPT *shrpPT = &m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].m_shrpPT;
		CalcRegToPoint(shrpBase, shrpPT);
		m_bMouseDown[SHRP_TYPE_LUMA] = PointSel(shrpBase, shrpPT, m_rectLCenter, point);
	}
	else if (m_rectC.PtInRect(point))
	{
		SHARPBASE *shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA]];
		SHARPPT *shrpPT = &m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].m_shrpPT;
		CalcRegToPoint(shrpBase, shrpPT);
		m_bMouseDown[SHRP_TYPE_CHROMA] = PointSel(shrpBase, shrpPT, m_rectCCenter, point);
	}

	m_bDropTriggerL = FALSE;
	m_bDropTriggerC = FALSE;

	CDialog::OnLButtonDown(nFlags, point);
}

void CSharpnessDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	sprintf_s(m_szTip, "");
	if (m_rectL.PtInRect(point))
	{
		if (m_bMouseDown[SHRP_TYPE_LUMA] && m_bDropTriggerL)
		{
			SHARPPT *shrpPT = &m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].m_shrpPT;
			m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcPointToReg(m_nPtSel, m_ctrlTabL.GetCurSel()/3);
			if(g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		}
		else if (!m_bMouseDown[SHRP_TYPE_LUMA]) m_bPositionLockL = !m_bPositionLockL;
	}
	else if (m_rectC.PtInRect(point))
	{
		if (m_bMouseDown[SHRP_TYPE_CHROMA] && m_bDropTriggerC)
		{
			SHARPPT *shrpPT = &m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].m_shrpPT;
			m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcPointToReg(m_nPtSel, m_ctrlTabC.GetCurSel()/3);
			if(g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		}
		else if (!m_bMouseDown[SHRP_TYPE_CHROMA]) m_bPositionLockC = !m_bPositionLockC;
	}
	if (m_bMouseDown[SHRP_TYPE_LUMA] || m_bMouseDown[SHRP_TYPE_CHROMA]) m_undoQueueSharpness[m_nSharpSrcIdxSel].AddQueue();
	m_bDropTriggerL = m_bDropTriggerC = m_bMouseDown[SHRP_TYPE_LUMA] = m_bMouseDown[SHRP_TYPE_CHROMA] = FALSE;
	DrawCurveAll();
	
	m_tt.UpdateTipText(m_szTip, this, 0);
	m_tt.Activate(TRUE);
	CDialog::OnLButtonUp(nFlags, point);
}

BOOL CSharpnessDlg::MovePoint(SHARPPT *shrpPT, CRect &rectCenter, CPoint &point)
{
	BOOL bRet = FALSE;
	DPOINT dpoint, dptMin, dptMax;
	sprintf_s(m_szTip, "");

	dptMax.x = m_nMaxX;
	dptMax.y = m_nMaxY;
	dptMin.x = m_nMinX;
	dptMin.y = m_nMinY;
	
	TransferValuePoint(&dpoint, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);

	switch(m_nPtSel)
	{
	case SEL_POINT_0:
		if (ROUND(dpoint.x) < shrpPT->npt1.x && ROUND(dpoint.y) > 0 && ROUND(dpoint.y) < shrpPT->npt1.y)
		{
			m_nptDrop.x = ROUND(dpoint.x);
			m_nptDrop.y = ROUND(dpoint.y);
			bRet = (m_nptDrop.x != shrpPT->npt0.x) || (m_nptDrop.y != shrpPT->npt0.y);
			if (bRet) sprintf_s(m_szTip, "P0(%d, %d)", m_nptDrop.x, m_nptDrop.y);
		}
		break;
	case SEL_POINT_1:				
		if (ROUND(dpoint.x) > shrpPT->npt0.x && ROUND(dpoint.x) < shrpPT->npt2.x && ROUND(dpoint.y) > shrpPT->npt0.y)
		{
			m_nptDrop.x = ROUND(dpoint.x);
			m_nptDrop.y = ROUND(dpoint.y);
			bRet = (m_nptDrop.x != shrpPT->npt1.x) || (m_nptDrop.y != shrpPT->npt1.y);
			if (bRet) sprintf_s(m_szTip, "P1(%d, %d)", m_nptDrop.x, m_nptDrop.y);
		}
		break;
	case SEL_POINT_2:
		if (ROUND(dpoint.x) > shrpPT->npt1.x && ROUND(dpoint.y) > shrpPT->npt0.y)
		{
			m_nptDrop.x = ROUND(dpoint.x);
			m_nptDrop.y = ROUND(dpoint.y);
			bRet = (m_nptDrop.x != shrpPT->npt2.x) || (m_nptDrop.y != shrpPT->npt2.y);
			if (bRet) sprintf_s(m_szTip, "P2(%d, %d)", m_nptDrop.x, m_nptDrop.y);
		}
		break;
	case SEL_POINT_3:
	{
		int x = ROUND(dpoint.x);
		int y = ROUND(dpoint.y);

		if (x > shrpPT->npt2.x &&
			x <= 255 &&
			y >= 0 &&
			y <= shrpPT->npt2.y)
		{
			m_nptDrop.x = x;
			m_nptDrop.y = y;

			bRet =
				(x != shrpPT->npt3.x) ||
				(y != shrpPT->npt3.y);

			if (bRet)
			{
				sprintf_s(m_szTip, "P3(%d, %d)", x, y);
			}
		}
		break;
	}
		break;
	default:
		;
	}
	return bRet;
}

void CSharpnessDlg::MovePosition(CRect &rectCenter, CPoint &point, DPOINT &dptPosition)
{
	DPOINT dpoint, dptMin, dptMax;
	sprintf_s(m_szTip, "");
	
	dptMax.x = m_nMaxX;
	dptMax.y = m_nMaxY;
	dptMin.x = m_nMinX;
	dptMin.y = m_nMinY;
	
	TransferValuePoint(&dpoint, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);

	dptPosition.x = dpoint.x;
	dptPosition.y = dpoint.y;
	if (dptPosition.x > dptMax.x) dptPosition.x = dptMax.x;
	else if (dptPosition.x < dptMin.x) dptPosition.x = dptMin.x;
	if (dptPosition.y > dptMax.y) dptPosition.y = dptMax.y;
	else if (dptPosition.y < dptMin.y) dptPosition.y = dptMin.y;
}

void CSharpnessDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectL.PtInRect(point))
	{
		if (m_bMouseDown[SHRP_TYPE_LUMA])
		{
			SHARPPT *shrpPT = &m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].m_shrpPT;
			BOOL bMoved = MovePoint(shrpPT, m_rectLCenter, point);
			m_bDropTriggerL |= bMoved;
			if (bMoved)
			{
				m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcPointToReg(
					m_nPtSel, m_ctrlTabL.GetCurSel() / 3);
			}
		}
		else if (!m_bPositionLockL && m_bPositionShow[SHRP_TYPE_LUMA])
		{
			MovePosition(m_rectLCenter, point, m_dptPosition[SHRP_TYPE_LUMA]);
			DrawCurve(IDC_SHARPNESS_L, m_ctrlTabL.GetCurSel(), SHRP_TYPE_LUMA, m_bMouseDown[SHRP_TYPE_LUMA], m_bPositionShow[SHRP_TYPE_LUMA], m_dptPosition[SHRP_TYPE_LUMA]);
		}
	}
	else if (m_rectC.PtInRect(point))
	{
		if (m_bMouseDown[SHRP_TYPE_CHROMA])
		{
			SHARPPT *shrpPT = &m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].m_shrpPT;
			BOOL bMoved = MovePoint(shrpPT, m_rectCCenter, point);
			m_bDropTriggerC |= bMoved;
			if (bMoved)
			{
				m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcPointToReg(
					SEL_POINT_3, m_ctrlTabC.GetCurSel() / 3);
			}
		}
		else if (!m_bPositionLockC && m_bPositionShow[SHRP_TYPE_CHROMA])
		{
			MovePosition(m_rectCCenter, point, m_dptPosition[SHRP_TYPE_CHROMA]);
			DrawCurve(IDC_SHARPNESS_C, m_ctrlTabC.GetCurSel(), SHRP_TYPE_CHROMA, m_bMouseDown[SHRP_TYPE_CHROMA], m_bPositionShow[SHRP_TYPE_CHROMA], m_dptPosition[SHRP_TYPE_CHROMA]);
		}
		m_tt.UpdateTipText(m_szTip, this, 0);
		m_tt.Activate(TRUE);
	}
	m_tt.UpdateTipText(m_szTip, this, 0);
	m_tt.Activate(TRUE);
	
	CDialog::OnMouseMove(nFlags, point);
}
void CSharpnessDlg::SetValue()
{
	SHARPBASE *shrpBase;
	int nLimitTemp;
	// Set H Luma
	shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA]%3];
	nLimitTemp = shrpBase->ucLimit[3]?shrpBase->ucLimit[m_nResSel]:shrpBase->nLimit;
	shrpOrig.hl_trans1 = shrpBase->nTrans1;
	shrpOrig.hl_trans2 = (shrpBase->nTrans2 < 0) ? -shrpBase->nTrans2 : shrpBase->nTrans2;
	shrpOrig.hl_smooth = shrpBase->nSmooth;
	shrpOrig.hl_sharp = shrpBase->nSharpness;
	shrpOrig.hl_limit = nLimitTemp;
	shrpOrig.hl_pivotx = shrpBase->nPx;
	shrpOrig.hl_pivoty = shrpBase->nPy;
	shrpOrig.hl_smooth2 = shrpBase->nSmooth2;
	shrpOrig.hl_p3x = shrpBase->nP3x;
	// Set H Chroma
	shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA]%3];
	shrpOrig.hc_trans1 = shrpBase->nTrans1;
	shrpOrig.hc_trans2 = (shrpBase->nTrans2 < 0) ? -shrpBase->nTrans2 : shrpBase->nTrans2;
	shrpOrig.hc_smooth = shrpBase->nSmooth;
	shrpOrig.hc_sharp = shrpBase->nSharpness;
	shrpOrig.hc_limit = shrpBase->nLimit;
	shrpOrig.hc_pivotx = shrpBase->nPx;
	shrpOrig.hc_pivoty = shrpBase->nPy;
	shrpOrig.hc_smooth2 = shrpBase->nSmooth2;
	shrpOrig.hc_p3x = shrpBase->nP3x;

	BOOL bRet = g_CFrmConnect->WriteTuningModule(E_DPYSharpness,BSL_CMD_WRITE_TUNING_MODULE, &shrpOrig, sizeof(shrpOrig));
	if (!bRet)
	{
		AfxMessageBox("Write DPYSharpness parameter Failed!");
	}
	else 
	{
		AfxMessageBox("Write DPYSharpness parameter Successed!");
	}

	/*SHARPBASE* shrpLuma = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA] % 3];
	SHARPBASE* shrpChroma = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA] % 3];

	// Luma: 0x5840C418[31:24], preserve [23:0].
	DWORD regLuma = g_CFrmConnect->ReadRegByAddr(0x5840C418);
	regLuma = (regLuma & 0x00FFFFFFUL) | ((static_cast<DWORD>(shrpLuma->nSmooth2) & 0xFFUL) << 24);
	g_CFrmConnect->WriteRegByAddr(0x5840C418, regLuma);

	// Chroma: 0x5840C41C[15:8], preserve [31:16] and [7:0].
	DWORD regChroma = g_CFrmConnect->ReadRegByAddr(0x5840C41C);
	regChroma = (regChroma & 0xFFFF00FFUL) | ((static_cast<DWORD>(shrpChroma->nSmooth2) & 0xFFUL) << 8);
	g_CFrmConnect->WriteRegByAddr(0x5840C41C, regChroma);*/
}

void CSharpnessDlg::GetValue()
{
	UINT nHFactor = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor);
	UINT nH6WFactor = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w);
	UINT nWidthSRC = 0, nHeightSRC = 0;
	BOOL bInterlace= (g_CFrmConnect->ReadRegByAddr(reg_vdi_6000) & 0x8)?TRUE:FALSE;
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}
	nHeightSRC *= (bInterlace+1);


	if(((nHFactor*nH6WFactor*100)>>22)>90)
		m_nResSel = HD_SEL;
	else if (nHeightSRC >= 1000)
		m_nResSel = HD_SEL;
	else if (nHeightSRC >= 700)
		m_nResSel = MD_SEL;
	else
		m_nResSel = SD_SEL;

	INT nRet = g_CFrmConnect->ReadTuningModule(E_DPYSharpness, BSL_CMD_READ_TUNING_MODULE, &shrpOrig, sizeof(shrpOrig));
	if (nRet != sizeof(shrpOrig))
	{
		AfxMessageBox("Read DPYSharpness parameter Failed!");
	}
	else
	{
		SHARPBASE *shrpBase;
		SHARPBASE oldLuma,oldChroma;
		BOOL bCurveInvalid = FALSE;
		// Get H Luma
		shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA]%3];
		oldLuma = *shrpBase;
		shrpBase->nTrans1 = shrpOrig.hl_trans1;
		shrpBase->nTrans2 = (shrpOrig.hl_trans2 > 0) ? -(int)shrpOrig.hl_trans2 : (int)shrpOrig.hl_trans2;
		shrpBase->nSmooth = shrpOrig.hl_smooth;
		shrpBase->nSharpness = shrpOrig.hl_sharp;
		shrpBase->nLimit = shrpOrig.hl_limit;
		shrpBase->nPx = shrpOrig.hl_pivotx;
		shrpBase->nPy = shrpOrig.hl_pivoty;
		shrpBase->nP3x = shrpOrig.hl_p3x;
		shrpBase->nSmooth2 = shrpOrig.hl_smooth2;
		NormalizeShrpPoint3(shrpBase);

		if (!IsShrpBaseValid(shrpBase))
		{
			*shrpBase = oldLuma;
			bCurveInvalid = TRUE;
		}

		if (shrpBase->ucLimit[3])
			shrpBase->ucLimit[m_nResSel] = shrpOrig.hl_limit;
		else
			shrpBase->nLimit = shrpOrig.hl_limit;

		// Get H Chroma
		shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA]%3];
		oldChroma = *shrpBase;
		shrpBase->nTrans1 = shrpOrig.hc_trans1;
		shrpBase->nTrans2 = (shrpOrig.hc_trans2 > 0) ? -(int)shrpOrig.hc_trans2 : (int)shrpOrig.hc_trans2;
		shrpBase->nSmooth = shrpOrig.hc_smooth;
		shrpBase->nSharpness = shrpOrig.hc_sharp;
		shrpBase->nLimit = shrpOrig.hc_limit;
		shrpBase->nPx = shrpOrig.hc_pivotx;
		shrpBase->nPy = shrpOrig.hc_pivoty;
		shrpBase->nP3x = shrpOrig.hc_p3x;
		shrpBase->nSmooth2 = shrpOrig.hc_smooth2;
		NormalizeShrpPoint3(shrpBase);

		if (!IsShrpBaseValid(shrpBase))
		{
			*shrpBase = oldChroma;
			bCurveInvalid = TRUE;
		}

		if (bCurveInvalid)
			AfxMessageBox("TV sharpness curve is invalid for this tool, kept current UI values.");

		if (shrpBase->ucLimit[3])
			shrpBase->ucLimit[m_nResSel] = shrpOrig.hc_limit;
		else
			shrpBase->nLimit = shrpOrig.hc_limit;

		m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
		m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	}
}
/*
void CSharpnessDlg::GetValue()
{
	UINT nHFactor = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor);
	UINT nH6WFactor = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w);
	UINT nWidthSRC = 0, nHeightSRC = 0;
	BOOL bInterlace= (g_CFrmConnect->ReadRegByAddr(reg_vdi_6000) & 0x8)?TRUE:FALSE;
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}
	nHeightSRC *= (bInterlace+1);


	if(((nHFactor*nH6WFactor*100)>>22)>90)
		m_nResSel = HD_SEL;
	else if (nHeightSRC >= 1000)
		m_nResSel = HD_SEL;
	else if (nHeightSRC >= 700)
		m_nResSel = MD_SEL;
	else
		m_nResSel = SD_SEL;

	SHARPBASE *shrpBase;
	unsigned long ulTemp;

	// Luma H
	shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA]%3];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810c804);
	shrpBase->nPx = 2*(ulTemp&0xff);
	shrpBase->nPy = (ulTemp>>8)&0xff;
	shrpBase->nSmooth = (ulTemp>>16)&0xff;
	shrpBase->nSharpness = (ulTemp>>24)&0xff;
	shrpBase->nTrans1 =g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hl_trans1)&0x3fff;
	shrpBase->nTrans2 = HandleSlp(g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hl_trans2)&0x3fff, FALSE);
	if (shrpBase->ucLimit[3])
		shrpBase->ucLimit[m_nResSel] = g_CFrmConnect->ReadByteByAddr(reg_dpy_filter_hl_limit)&0x3f;
	else
		shrpBase->nLimit = g_CFrmConnect->ReadByteByAddr(reg_dpy_filter_hl_limit)&0x3f;

	// Chroma H
	shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA]%3];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5810c80b);
	shrpBase->nPx = 2*(ulTemp&0xff);
	shrpBase->nPy = (ulTemp>>8)&0xff;
	shrpBase->nSmooth = (ulTemp>>16)&0xff;
	shrpBase->nSharpness = (ulTemp>>24)&0xff;
	shrpBase->nTrans1 = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hc_trans1)&0x3fff;
	shrpBase->nTrans2 = HandleSlp(g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hc_trans2)&0x3fff, FALSE);

	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
}
*/


void CSharpnessDlg::OnSelchangeTabL(NMHDR* pNMHDR, LRESULT* pResult) 
{
	m_nTabSel[SHRP_TYPE_LUMA] = m_ctrlTabL.GetCurSel();
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	
	if (m_bSyncSel)
	{
		m_ctrlTabC.SetCurSel(m_nTabSel[SHRP_TYPE_LUMA]);
		m_nTabSel[SHRP_TYPE_CHROMA] = m_nTabSel[SHRP_TYPE_LUMA];
		m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	}
	
	if(g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	
	*pResult = 0;
}

void CSharpnessDlg::OnSelchangeTabC(NMHDR* pNMHDR, LRESULT* pResult) 
{	
	m_nTabSel[SHRP_TYPE_CHROMA] = m_ctrlTabC.GetCurSel();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	
	if (m_bSyncSel)
	{
		m_ctrlTabL.SetCurSel(m_nTabSel[SHRP_TYPE_CHROMA]);
		m_nTabSel[SHRP_TYPE_LUMA] = m_nTabSel[SHRP_TYPE_CHROMA];
		m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	}

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();

	*pResult = 0;
}

void CSharpnessDlg::OnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	int i;
	SHRP_DATA *shrpDataCurSrc, *shrpDataTarget;

	shrpDataCurSrc = &m_shrpData[m_nSharpSrcIdxSel];
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		shrpDataTarget = &m_shrpData[i];
		memcpy(shrpDataTarget, shrpDataCurSrc, sizeof(SHRP_DATA));
		if (i != m_nSharpSrcIdxSel) m_undoQueueSharpness[i].AddQueue();
	}
}

void CSharpnessDlg::OnSetValue() 
{
	if (g_bThreadRunning) return;

 	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nSharpSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	SetValue();
}

void CSharpnessDlg::OnGetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nSharpSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	GetValue();
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	m_undoQueueSharpness[m_nSharpSrcIdxSel].AddQueue();
}

void CSharpnessDlg::OnSave() 
{
	//int i;
	char szFile[MAX_PATH];
	CFileDialog dlg(FALSE, "spd", "SharpnessData", OFN_OVERWRITEPROMPT, "Sharpness Data Files (*.spd)|*.spd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		FILE *fp;

		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		fp = fopen(szFile, "w");
		if (fp != NULL)
		{
			SHARPBASE* shrpBase;

			// Horizontal
			// Luma
			shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA]%3];
			fprintf(fp, "VIP_reg_dpy_filter_hl_pivotx=%d\n", shrpBase->nPx);
			fprintf(fp, "VIP_reg_dpy_filter_hl_pivoty=%d\n", shrpBase->nPy);
			fprintf(fp, "VIP_reg_dpy_filter_hl_smooth=%d\n", shrpBase->nSmooth);
			fprintf(fp, "VIP_reg_dpy_filter_hl_sharp=%d\n", shrpBase->nSharpness);
			fprintf(fp, "VIP_reg_dpy_filter_hl_trans1=%d\n", shrpBase->nTrans1);
			fprintf(fp, "VIP_reg_dpy_filter_hl_trans2=%d\n", shrpBase->nTrans2);
			if (shrpBase->ucLimit[3])
			{
				fprintf(fp, "VIP_reg_dpy_filter_hl_limit_sd=%d\n", shrpBase->ucLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_dpy_filter_hl_limit_md=%d\n", shrpBase->ucLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_dpy_filter_hl_limit_hd=%d\n", shrpBase->ucLimit[HD_SEL]);
			}
			else
				fprintf(fp, "VIP_reg_dpy_filter_hl_limit=%d\n", shrpBase->nLimit);

			// Chroma
			shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA]%3];
			fprintf(fp, "VIP_reg_dpy_filter_hc_pivotx=%d\n", shrpBase->nPx);
			fprintf(fp, "VIP_reg_dpy_filter_hc_pivoty=%d\n", shrpBase->nPy);
			fprintf(fp, "VIP_reg_dpy_filter_hc_smooth=%d\n", shrpBase->nSmooth);
			fprintf(fp, "VIP_reg_dpy_filter_hc_sharp=%d\n", shrpBase->nSharpness);
			fprintf(fp, "VIP_reg_dpy_filter_hc_trans1=%d\n", shrpBase->nTrans1);
			fprintf(fp, "VIP_reg_dpy_filter_hc_trans2=%d\n", shrpBase->nTrans2);
			if (shrpBase->ucLimit[3])
			{
				fprintf(fp, "VIP_reg_dpy_filter_hc_limit_sd=%d\n", shrpBase->ucLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_dpy_filter_hc_limit_md=%d\n", shrpBase->ucLimit[HD_SEL]);
				fprintf(fp, "VIP_reg_dpy_filter_hc_limit_hd=%d\n", shrpBase->ucLimit[HD_SEL]);
			}
			else
				fprintf(fp, "VIP_reg_dpy_filter_hc_limit=%d\n", shrpBase->nLimit);

			fclose(fp);
		}
	}
	
}

void CSharpnessDlg::OnLoad() 
{
	char szTitle[256] = "";
	char szContent[256] = "";
	char szLine[256] = "";
	char szTemp[256] = "";
	int nValue;

	char szFile[MAX_PATH];
	CFileDialog dlg(TRUE, "spd", "SharpnessData", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Sharpness Data Files (*.spd)|*.spd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		FILE *fp;

		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		fp = fopen(szFile, "r");
		if (fp != NULL)
		{
			SHARPBASE* shrpBaseL = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_LUMA][m_nTabSel[SHRP_TYPE_LUMA]];
			SHARPBASE* shrpBaseC = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[SHRP_TYPE_CHROMA][m_nTabSel[SHRP_TYPE_CHROMA]];

			while (feof(fp) == 0)
			{
				//fscanf(fp, "%[^\n]\n", &szLine);
				fgets(szLine, 256, fp);
				sscanf(szLine, "%[^ \t=] = %[^=\t\n]", szTitle, szContent);
				nValue = _tcstoul(szContent, 0,(szContent[1]=='x')?16:10);

				if (m_ctrlTabL.GetCurSel() < 3)
				{
					if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_pivotx") == 0)
						shrpBaseL->nPx = nValue;				
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_pivoty") == 0)
						shrpBaseL->nPy = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_smooth") == 0)
						shrpBaseL->nSmooth = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_sharp") == 0)
						shrpBaseL->nSharpness = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_trans1") == 0)
						shrpBaseL->nTrans1 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_trans2") == 0)
						shrpBaseL->nTrans2 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_limit") == 0)
					{
						shrpBaseL->nLimit = nValue;
						if (shrpBaseL->ucLimit[3])
							shrpBaseL->ucLimit[SD_SEL] = shrpBaseL->ucLimit[MD_SEL] = shrpBaseL->ucLimit[HD_SEL] = nValue;
					}
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_limit_sd") == 0)
						shrpBaseL->ucLimit[SD_SEL] = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_limit_md") == 0)
						shrpBaseL->ucLimit[MD_SEL] = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hl_limit_hd") == 0)
						shrpBaseL->ucLimit[HD_SEL] = nValue;

					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_pivotx") == 0)
						shrpBaseC->nPx = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_pivoty") == 0)
						shrpBaseC->nPy = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_smooth") == 0)
						shrpBaseC->nSmooth = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_sharp") == 0)
						shrpBaseC->nSharpness = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_trans1") == 0)
						shrpBaseC->nTrans1 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_trans2") == 0)
						shrpBaseC->nTrans2 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_limit") == 0)
					{
						shrpBaseC->nLimit = nValue;
						if (shrpBaseC->ucLimit[3])
							shrpBaseC->ucLimit[SD_SEL] = shrpBaseC->ucLimit[MD_SEL] = shrpBaseC->ucLimit[HD_SEL] = nValue;
					}
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_limit_sd") == 0)
						shrpBaseC->ucLimit[SD_SEL] = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_limit_md") == 0)
						shrpBaseC->ucLimit[MD_SEL] = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_hc_limit_hd") == 0)
						shrpBaseC->ucLimit[HD_SEL] = nValue;
				}
				else
				{
					if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_pivotx") == 0)
						shrpBaseL->nPx = nValue;				
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_pivoty") == 0)
						shrpBaseL->nPy = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_smooth") == 0)
						shrpBaseL->nSmooth = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_sharp") == 0)
						shrpBaseL->nSharpness = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_trans1") == 0)
						shrpBaseL->nTrans1 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_trans2") == 0)
						shrpBaseL->nTrans2 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vl_limit") == 0)
						shrpBaseL->nLimit = nValue;

					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_pivotx") == 0)
						shrpBaseC->nPx = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_pivoty") == 0)
						shrpBaseC->nPy = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_smooth") == 0)
						shrpBaseC->nSmooth = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_sharp") == 0)
						shrpBaseC->nSharpness = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_trans1") == 0)
						shrpBaseC->nTrans1 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_trans2") == 0)
						shrpBaseC->nTrans2 = nValue;
					else if (strcmp(szTitle, "VIP_reg_dpy_filter_vc_limit") == 0)
						shrpBaseC->nLimit = nValue;
				}
			}
			fclose(fp);

			SHARPBASE* loaded[2] = { shrpBaseL, shrpBaseC };
			for (int i = 0; i < 2; ++i)
			{
				loaded[i]->nP3x = loaded[i]->nPy + 32;
				if (loaded[i]->nP3x > 255) loaded[i]->nP3x = 255;
				loaded[i]->nSmooth2 = loaded[i]->nSharpness +
					loaded[i]->nTrans2 * (loaded[i]->nP3x - loaded[i]->nPy) / 16;
				if (loaded[i]->nSmooth2 < 0) loaded[i]->nSmooth2 = 0;
			}

			m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
			m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();

			m_undoQueueSharpness[m_nSharpSrcIdxSel].AddQueue();
		}
	}
	
}

LRESULT CSharpnessDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == WM_LBUTTONDOWN || message == WM_MOUSEMOVE)
		{
			MSG msg;
			msg.hwnd=m_hWnd;
			msg.message=message;
			msg.wParam=wParam;
			msg.lParam=lParam;
			m_tt.RelayEvent(&msg);
		}

	return CDialog::WindowProc(message, wParam, lParam);
}

void CSharpnessDlg::CalcPreview(SHARPBASE* shrpBaseIn1, SHARPBASE* shrpBaseIn2, SHARPBASE* shrpBaseOut, int nPercent)
{
	int nRatio = 63*nPercent/50;
	shrpBaseOut->nSharpness = shrpBaseIn1->nSharpness+(shrpBaseIn2->nSharpness-shrpBaseIn1->nSharpness)*nRatio/63;
	shrpBaseOut->nSmooth = shrpBaseIn1->nSmooth+(shrpBaseIn2->nSmooth-shrpBaseIn1->nSmooth)*nRatio/63;
	shrpBaseOut->nTrans1 = shrpBaseIn1->nTrans1+(shrpBaseIn2->nTrans1-shrpBaseIn1->nTrans1)*nRatio/63;
	shrpBaseOut->nTrans2 = shrpBaseIn1->nTrans2 + (shrpBaseIn2->nTrans2 - shrpBaseIn1->nTrans2) * nRatio / 63;
	shrpBaseOut->nPx = shrpBaseIn1->nPx+(shrpBaseIn2->nPx-shrpBaseIn1->nPx)*nRatio/63;
	shrpBaseOut->nPy = shrpBaseIn1->nPy+(shrpBaseIn2->nPy-shrpBaseIn1->nPy)*nRatio/63;
	shrpBaseOut->nP3x = shrpBaseIn1->nP3x +
		(shrpBaseIn2->nP3x - shrpBaseIn1->nP3x) * nRatio / 63;
	shrpBaseOut->nSmooth2 = shrpBaseIn1->nSmooth2 +
		(shrpBaseIn2->nSmooth2 - shrpBaseIn1->nSmooth2) * nRatio / 63;
	if (shrpBaseOut->nP3x > shrpBaseOut->nPy)
		shrpBaseOut->nTrans2 = (shrpBaseOut->nSmooth2 -
			shrpBaseOut->nSharpness) * 16 /
			(shrpBaseOut->nP3x - shrpBaseOut->nPy);
}

void CSharpnessDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectL.PtInRect(point) || m_rectC.PtInRect(point))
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

void CSharpnessDlg::OnUndo() 
{
	SHRP_DATA *pshrpData;

	BOOL bEnable = m_shrpData[m_nSharpSrcIdxSel].shrpBase[TYPE_LUMA][1].ucLimit[3];
	m_undoQueueSharpness[m_nSharpSrcIdxSel].GetUndo(&pshrpData);
	EnableLimitByResolution(bEnable, FALSE);

	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	if(g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CSharpnessDlg::OnRedo() 
{
	SHRP_DATA *pshrpData;

	BOOL bEnable = m_shrpData[m_nSharpSrcIdxSel].shrpBase[TYPE_LUMA][1].ucLimit[3];
	m_undoQueueSharpness[m_nSharpSrcIdxSel].GetRedo(&pshrpData);
	EnableLimitByResolution(bEnable, FALSE);

	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	if(g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CSharpnessDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	for(int i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		m_undoQueueSharpness[i].UninitialUI();

	m_tt.DestroyWindow();
	SetTableToMemc(m_bMemc);
}

void CSharpnessDlg::CalcRegToPoint(IN SHARPBASE* shrpBase,OUT SHARPPT* shrpPT)
{
	memset(shrpPT, 0, sizeof(SHARPPT));

	// P0: Rising start
	shrpPT->npt0.x = shrpBase->nPx;
	shrpPT->npt0.y = shrpBase->nSmooth;

	// P1: Rising end
	shrpPT->npt1.x = shrpBase->nPx;

	if (shrpBase->nTrans1 > 0)
	{
		shrpPT->npt1.x += 16 * (shrpBase->nSharpness - shrpBase->nSmooth) / shrpBase->nTrans1;
	}

	shrpPT->npt1.y = shrpBase->nSharpness;

	// P2: Falling start
	shrpPT->npt2.x = shrpBase->nPy;
	shrpPT->npt2.y = shrpBase->nSharpness;

	// P3: Fixed +32 Edge
	shrpPT->npt3.x = shrpBase->nP3x;
	shrpPT->npt3.y = shrpBase->nSmooth2;
}

void CSharpnessDlg::OnSyncSlope() 
{
	if (!m_bSyncSel)
	{
		AfxMessageBox("You must enable \"Sync Selection\"!!");
		return;
	}

	int i, j;

	for (i = 0; i < m_nTabItemNum; i++)
	{
		for (j = 0; j < 2; j++)
		{
			SHARPBASE* shrpBase = &m_shrpData[m_nSharpSrcIdxSel].shrpBase[j][i];
			shrpBase->nTrans1 = m_shrpData[m_nSharpSrcIdxSel].shrpBase[j][m_nTabSel[j]].nTrans1;
			shrpBase->nTrans2 = m_shrpData[m_nSharpSrcIdxSel].shrpBase[j][m_nTabSel[j]].nTrans2;
			shrpBase->nSmooth2 = shrpBase->nSharpness + shrpBase->nTrans2 *
				(shrpBase->nP3x - shrpBase->nPy) / 16;
			if (shrpBase->nSmooth2 < 0) shrpBase->nSmooth2 = 0;
		}
	}
	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
}

void CSharpnessDlg::OnDeltaposSpinPreviewLine(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	m_nPreviewLine = GetDlgItemInt(IDC_EDIT_PREVIEW_LINE);
	DrawCurveAll();
	
	*pResult = 0;
}

void CSharpnessDlg::OnDeltaposSpinPreviewPer(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	m_nPreviewPercent = GetDlgItemInt(IDC_EDIT_PREVIEW_PER);
	DrawCurveAll();
	
	*pResult = 0;
}

void CSharpnessDlg::OnApplyTo() 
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
				if (i == m_nSharpSrcIdxSel) continue;
				memcpy(&m_shrpData[i], &m_shrpData[m_nSharpSrcIdxSel], sizeof(SHRP_DATA));
				m_undoQueueSharpness[i].AddQueue();
			}
		}
		else
		{
			memcpy(&m_shrpData[nIndex], &m_shrpData[m_nSharpSrcIdxSel], sizeof(SHRP_DATA));
			m_undoQueueSharpness[nIndex].AddQueue();
		}
	}
}

void CSharpnessDlg::OnBtnSharpSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_SHARP_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_SHARP_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nSharpSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nSharpSrcSel);
}


int CSharpnessDlg::HandleSlp(int slp, BOOL bSetHW)
{
	int slpVal = slp;

	if (bSetHW)
	{
		if (slp < 0)
		{
			slp = -slp;
			slp |= (1<<13);
		}
	}
	else if (slp>>13 & 1)
	{
		slp = ((~(slp))&0x3fff)+1;
		slp = 0-slp;
	}


	return slp;
}

CString CSharpnessDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CSharpnessDlg::OnBTNDPYSHARPNESSImportValue() 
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
			g_pSharpness->ImportXml(memc_node, tabidx, i);            //dpy_sharpness
			g_pSLRSharpness->ImportXml(memc_node, tabidx, i);		 //slr_sharpness
		}
		tab_node = tab_node.next_sibling();
	}
	
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_SHARP_SRC);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nSharpSrcSel);
	m_nSharpSrcIdxSel = m_bySrcIndex[m_nSharpSrcSel];

	m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].CalcRegToPointAndUpdateUI();
	m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].CalcRegToPointAndUpdateUI();
	AfxMessageBox(_T("Import Sharpness Parameter Successed!"));
}

void CSharpnessDlg::OnBTNDPYSHARPNESSExportValue() 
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
			g_pSharpness->ExportXml(memc_node, tabidx, i);            //dpy_sharpness
			g_pHSharpness->ExportXml(memc_node, tabidx);           //Hor_sharpness
			g_pSLRSharpness->ExportXml(memc_node, tabidx, i);        //slR_sharpness
			g_pPeaking->ExportXml(memc_node, tabidx);              //dpy_peaking
			gDpyTop->ExportXml(memc_node, tabidx);              //dpy_top
		}
	}
	//Save Xml file
	AfxMessageBox(_T("Export Sharpness Parameter Successed!"));
    doc.save_file(dlg.GetPathName());
}

void CSharpnessDlg::ExportXml(xml_node tab_node, int tabidx, bool bmemc)
{
	if (!bmemc) {
		memcpy(&m_shrpData[tabidx], &m_shrpData_No_Memc[tabidx], sizeof(SHRP_DATA));
	}
	else {
		memcpy(&m_shrpData[tabidx], &m_shrpData_Memc[tabidx], sizeof(SHRP_DATA));
	}

	xml_node dpy_sharpness = tab_node.append_child("mode");
	dpy_sharpness.append_attribute("Name") = "dpy_sharpness";

	for(int modeidx = 0; modeidx < 3; modeidx++)
	{
		xml_node config = dpy_sharpness.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();
		
		xml_node hl_trans1 = config.append_child("param");
		hl_trans1.append_attribute("Name") = "hl_trans1";
		hl_trans1.append_attribute("DecValue") = g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nTrans1;

		xml_node hl_trans2 = config.append_child("param");
		hl_trans2.append_attribute("Name") = "hl_trans2";
		hl_trans2.append_attribute("DecValue") =  abs(g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nTrans2);

		xml_node hl_smooth = config.append_child("param");
		hl_smooth.append_attribute("Name") = "hl_smooth";
		hl_smooth.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nSmooth;

		xml_node hl_sharp = config.append_child("param");
		hl_sharp.append_attribute("Name") = "hl_sharp";
		hl_sharp.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nSharpness;

		if(g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].ucLimit[3])
		{
			xml_node hl_limit = config.append_child("param");
			hl_limit.append_attribute("Name") = "hl_limit";
			hl_limit.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].ucLimit[m_nResSel];
		}
		else
		{
			xml_node hl_limit = config.append_child("param");
			hl_limit.append_attribute("Name") = "hl_limit";
			hl_limit.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nLimit;
		}

		xml_node hl_pivotx = config.append_child("param");
		hl_pivotx.append_attribute("Name") = "hl_pivotx";
		hl_pivotx.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nPx;

		xml_node hl_pivoty = config.append_child("param");
		hl_pivoty.append_attribute("Name") = "hl_pivoty";
		hl_pivoty.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nPy;
		
		xml_node hc_trans1 = config.append_child("param");
		hc_trans1.append_attribute("Name") =  "hc_trans1";
		hc_trans1.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nTrans1;
		
		xml_node hc_trans2 = config.append_child("param");
		hc_trans2.append_attribute("Name") = "hc_trans2";
		hc_trans2.append_attribute("DecValue") = abs(g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nTrans2);

		xml_node hc_smooth = config.append_child("param");
		hc_smooth.append_attribute("Name") = "hc_smooth";
		hc_smooth.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nSmooth;
		
		xml_node hc_sharp = config.append_child("param");
		hc_sharp.append_attribute("Name") = "hc_sharp";
		hc_sharp.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nSharpness;
		
		if(g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].ucLimit[3])
		{
			xml_node hc_limit = config.append_child("param");
			hc_limit.append_attribute("Name") =  "hc_limit";
			hc_limit.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].ucLimit[m_nResSel];
		}
		else
		{
			xml_node hc_limit = config.append_child("param");
			hc_limit.append_attribute("Name") = "hc_limit";
			hc_limit.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nLimit;
		}
		
		xml_node hc_pivotx = config.append_child("param");
		hc_pivotx.append_attribute("Name") = "hc_pivotx";
		hc_pivotx.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nPx;

		xml_node hc_pivoty = config.append_child("param");
		hc_pivoty.append_attribute("Name") = "hc_pivoty";
		hc_pivoty.append_attribute("DecValue") =  g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nPy;


		xml_node hl_smooth2 = config.append_child("param");
		hl_smooth2.append_attribute("Name") = "hl_smooth2";
		hl_smooth2.append_attribute("DecValue") = g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nSmooth2;

		// Luma P3 Edge
		xml_node hl_p3x = config.append_child("param");
		hl_p3x.append_attribute("Name") = "hl_p3x";
		hl_p3x.append_attribute("DecValue") = g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nP3x;

		// Chroma Smooth2 (Gain3)
		xml_node hc_smooth2 = config.append_child("param");
		hc_smooth2.append_attribute("Name") = "hc_smooth2";
		hc_smooth2.append_attribute("DecValue") = g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nSmooth2;

		// Chroma P3 Edge
		xml_node hc_p3x = config.append_child("param");
		hc_p3x.append_attribute("Name") = "hc_p3x";
		hc_p3x.append_attribute("DecValue") = g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nP3x;
	}
	if (bmemc && tabidx == MAP_SRCINDEX_MAX_NUM - 1) {
		SetMemcToTable(m_bMemc);
	}
}

void CSharpnessDlg::ImportXml(xml_node tab_node, int tabidx, bool bmemc)
{ 
	xml_node dpy_sharpness = tab_node.find_child_by_attribute("mode", "Name", "dpy_sharpness");

	for(int modeidx = 0; modeidx < 3; modeidx++)
	{
		xml_node config = (modeidx == 0) ? dpy_sharpness.first_child(): config.next_sibling();
		
		xml_node paramnode = config.first_child();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nTrans1 = atoi(paramnode.attribute("DecValue").value());//hl_trans1
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nTrans2 = -abs(atoi(paramnode.attribute("DecValue").value()));
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nSmooth = atoi(paramnode.attribute("DecValue").value());//hl_smooth
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nSharpness = atoi(paramnode.attribute("DecValue").value());//hl_sharp
		
		if(g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].ucLimit[3])
		{
			paramnode = paramnode.next_sibling();
			g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].ucLimit[m_nResSel] = atoi(paramnode.attribute("DecValue").value());//hl_limit
		}
		else
		{
			paramnode = paramnode.next_sibling();
			g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nLimit = atoi(paramnode.attribute("DecValue").value());//hl_limit
		}
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nPx = atoi(paramnode.attribute("DecValue").value());//hl_pivotx
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nPy = atoi(paramnode.attribute("DecValue").value());//hl_pivoty

		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nTrans1 = atoi(paramnode.attribute("DecValue").value());//hc_trans1
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nTrans2 = -abs(atoi(paramnode.attribute("DecValue").value()));//hc_trans2
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nSmooth = atoi(paramnode.attribute("DecValue").value());//hc_smooth
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nSharpness = atoi(paramnode.attribute("DecValue").value());//hc_sharp
		
		if(g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].ucLimit[3])
		{
			paramnode = paramnode.next_sibling();
			g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].ucLimit[m_nResSel] = atoi(paramnode.attribute("DecValue").value());//hc_limit
		}
		else
		{
			paramnode = paramnode.next_sibling();
			g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nLimit = atoi(paramnode.attribute("DecValue").value());//hc_limit
		}
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nPx = atoi(paramnode.attribute("DecValue").value());//hc_pivotx
		
		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nPy = atoi(paramnode.attribute("DecValue").value());	//hc_pivoty

		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nSmooth2 = atoi(paramnode.attribute("DecValue").value()); // hl_smooth2

		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[0][modeidx].nP3x = atoi(paramnode.attribute("DecValue").value()); // hl_p3x

		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nSmooth2 = atoi(paramnode.attribute("DecValue").value()); // hc_smooth2

		paramnode = paramnode.next_sibling();
		g_pSharpness->m_shrpData[tabidx].shrpBase[1][modeidx].nP3x = atoi(paramnode.attribute("DecValue").value()); // hc_p3x
	}	


	const char* modeNames[3] = {"weak", "medium", "strong"};
	for (int strength = 0; strength < 3; strength++)
	{
		xml_node cfg = dpy_sharpness.find_child_by_attribute(
			"config", "mode", modeNames[strength]);
		if (!cfg)
			continue;

		bool oldXml = !cfg.find_child_by_attribute("param", "Name", "hl_smooth2") ||
			!cfg.find_child_by_attribute("param", "Name", "hl_p3x") ||
			!cfg.find_child_by_attribute("param", "Name", "hc_smooth2") ||
			!cfg.find_child_by_attribute("param", "Name", "hc_p3x");

		for (int channel = 0; channel < 2; channel++)
		{
			SHARPBASE* b = &m_shrpData[tabidx].shrpBase[channel][strength];

			// Old PivotX/Y values cannot be used as new Threshold1/2.
			if (oldXml)
			{
				b->nPx = 40;
				b->nPy = 160;
				b->nP3x = 192;
			}

			// Gain1 <= Gain2, within hardware range.
			if (b->nSmooth < 0) b->nSmooth = 0;
			if (b->nSmooth > 127) b->nSmooth = 127;
			if (b->nSharpness < b->nSmooth)
				b->nSharpness = b->nSmooth;
			if (b->nSharpness > 127) b->nSharpness = 127;

			// Must allow P0 < P1 < P2 < P3 on the editing canvas.
			if (b->nPx < 0 || b->nPx > 253 ||
				b->nPy <= b->nPx + 1 || b->nPy >= 255)
			{
				b->nPx = 40;
				b->nPy = 160;
			}

			if (b->nTrans1 <= 0 || b->nTrans1 > 63 ||
				b->nSharpness == b->nSmooth)
				b->nTrans1 = 16;

			int rise = (b->nSharpness - b->nSmooth) * 16;
			int span = b->nPy - b->nPx;
			int minSlope = rise / span + 1;
			if (minSlope > 63)
			{
				b->nPx = 40;
				b->nPy = 160;
				minSlope = rise / 120 + 1;
			}
			if (b->nTrans1 < minSlope)
				b->nTrans1 = minSlope;

			if (b->nP3x <= b->nPy || b->nP3x > 255)
			{
				b->nP3x = b->nPy + 32;
				if (b->nP3x > 255) b->nP3x = 255;
			}

			if (oldXml)
			{
				if (b->nTrans2 > 0) b->nTrans2 = 0;
				if (b->nTrans2 < -64) b->nTrans2 = -64;
				b->nSmooth2 = b->nSharpness +
					b->nTrans2 * (b->nP3x - b->nPy) / 16;
			}

			if (b->nSmooth2 < 0) b->nSmooth2 = 0;
			if (oldXml && b->nSmooth2 < b->nSmooth)
				b->nSmooth2 = b->nSmooth;
			if (b->nSmooth2 > b->nSharpness)
				b->nSmooth2 = b->nSharpness;

			int dx = b->nP3x - b->nPy;
			int minGain3 = b->nSharpness - 64 * dx / 16;
			if (b->nSmooth2 < minGain3)
				b->nSmooth2 = minGain3;
			b->nTrans2 = (b->nSmooth2 - b->nSharpness) * 16 / dx;
		}
	}

	if (!bmemc) {
		memcpy(&m_shrpData_No_Memc[tabidx], &m_shrpData[tabidx], sizeof(SHRP_DATA));
	}
	else {
		memcpy(&m_shrpData_Memc[tabidx], &m_shrpData[tabidx], sizeof(SHRP_DATA));
		if (tabidx == MAP_SRCINDEX_MAX_NUM - 1) {
			SetMemcToTable(m_bMemc);
		}
	}
}

void CSharpnessDlg::SetTableToMemc(bool bmemc) {
	if (!bmemc) {
		memcpy(&m_shrpData_No_Memc, &m_shrpData, sizeof(SHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
	else {
		memcpy(&m_shrpData_Memc, &m_shrpData, sizeof(SHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
}

void CSharpnessDlg::SetMemcToTable(bool bmemc) {
	if (!bmemc) {
		memcpy(&m_shrpData, &m_shrpData_No_Memc, sizeof(SHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
	else {
		memcpy(&m_shrpData, &m_shrpData_Memc, sizeof(SHRP_DATA[MAP_SRCINDEX_MAX_NUM]));
	}
}
