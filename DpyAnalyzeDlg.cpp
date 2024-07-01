/*
*SPDX-FileContributor:  DpyAnalyze implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DpyAnalyzeDlg.h"
#include "UserCurveDlg.h"
#include "VirtualPanelDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

LPCTSTR lpDpyStage[] = {
	"DPY_STAGE_PIP",
	"DPY_STAGE_YUV_MATRIX",
	"DPY_STAGE_HIST_EQ",
	"DPY_STAGE_FIL",
	"DPY_STAGE_MATRIX",
	"DPY_STAGE_BORDER",
	"DPY_STAGE_OSD1",
	"DPY_STAGE_OSD2",
	"DPY_STAGE_GAMMA",
	"DPY_STAGE_DITHER"};

static UINT st_nStageCtrlID[5] = {IDC_RICHEDIT_YCC_STAGE_0, IDC_RICHEDIT_YCC_STAGE_1, IDC_RICHEDIT_YCC_STAGE_2, IDC_RICHEDIT_YCC_STAGE_3, IDC_RICHEDIT_YCC_STAGE_4};
extern CVirtualPanelDlg* g_pVirtualPanelDlg;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CDpyAnalyzeDlg dialog


CDpyAnalyzeDlg::CDpyAnalyzeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDpyAnalyzeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDpyAnalyzeDlg)
	m_strStageEdit0 = _T("Stage 0");
	m_strStageEdit1 = _T("Stage 1");
	m_strStageEdit2 = _T("Stage 2");
	m_strStageEdit3 = _T("Stage 3");
	m_strStageEdit4 = _T("Stage 4");
	//}}AFX_DATA_INIT

	memset(&m_dptYPosition, 0, sizeof(m_dptYPosition));
	memset(&m_dptUPosition, 0, sizeof(m_dptUPosition));
	memset(&m_dptVPosition, 0, sizeof(m_dptVPosition));

	for (int i = 0; i < 5; i++)
	{
		m_bYCCStage[i] = FALSE;
		m_bYCCStageShow[i] = TRUE;
		m_bProgress[i] = 0;
		m_nYCCStageNum[i] = i;
	}
	m_bYCCStage[0] = TRUE;
	
	m_bYShowPosition = m_bUShowPosition = m_bVShowPosition = TRUE;
	m_bYLockPosition = m_bULockPosition = m_bVLockPosition = TRUE;
	m_bDrawYScalerWnd = m_bDrawUScalerWnd = m_bDrawVScalerWnd = FALSE;
	m_bDrawLine = TRUE;
	m_bSyncPosition = TRUE;
	m_bDrawPoint = FALSE;
	m_bMouseDown = FALSE;
	m_bIsITU601 = TRUE;
	m_bDrawHSV = FALSE;
	m_bDrawH = TRUE;
	m_nCurSel = 0;
	m_bDrawRGB = FALSE;
	
	m_nYMaxY = 235;
	m_nYMinY = m_nUMinY = m_nVMinY = 16;
	m_nUMaxY = m_nVMaxY = 240;
	m_nMinX = m_nYMinX = m_nUMinX = m_nVMinX = 0;
	m_nMaxX = m_nYMaxX = m_nUMaxX = m_nVMaxX = 1;

	m_nStageMask = 0;
}

CDpyAnalyzeDlg::~CDpyAnalyzeDlg()
{
	ReleaseGetData();
}

void CDpyAnalyzeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDpyAnalyzeDlg)
	DDX_Text(pDX, IDC_RICHEDIT_YCC_STAGE_0, m_strStageEdit0);
	DDX_Text(pDX, IDC_RICHEDIT_YCC_STAGE_1, m_strStageEdit1);
	DDX_Text(pDX, IDC_RICHEDIT_YCC_STAGE_2, m_strStageEdit2);
	DDX_Text(pDX, IDC_RICHEDIT_YCC_STAGE_3, m_strStageEdit3);
	DDX_Text(pDX, IDC_RICHEDIT_YCC_STAGE_4, m_strStageEdit4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDpyAnalyzeDlg, CDialog)
	//{{AFX_MSG_MAP(CDpyAnalyzeDlg)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_GET_DATA, OnGetData)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_Y_MAX, OnSpinyYMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_Y_MIN, OnSpinYMin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_U_MAX, OnSpinUMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_U_MIN, OnSpinUMin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_MAX, OnSpinVMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_MIN, OnSpinVMin)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_Y_MIN_X, OnSpinyYMinX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_Y_MAX_X, OnSpinyYMaxX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_U_MIN_X, OnSpinyUMinX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_U_MAX_X, OnSpinyUMaxX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_V_MIN_X, OnSpinyVMinX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_V_MAX_X, OnSpinyVMaxX)
	ON_NOTIFY(EN_MSGFILTER, IDC_RICHEDIT_YCC_STAGE_0, OnMsgfilterRichedit)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SETCURSOR()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_NOTIFY(EN_MSGFILTER, IDC_RICHEDIT_YCC_STAGE_1, OnMsgfilterRichedit)
	ON_NOTIFY(EN_MSGFILTER, IDC_RICHEDIT_YCC_STAGE_2, OnMsgfilterRichedit)
	ON_NOTIFY(EN_MSGFILTER, IDC_RICHEDIT_YCC_STAGE_3, OnMsgfilterRichedit)
	ON_NOTIFY(EN_MSGFILTER, IDC_RICHEDIT_YCC_STAGE_4, OnMsgfilterRichedit)
	ON_BN_CLICKED(IDC_BTN_VIRTUAL_PANEL, OnVirtualPanel)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDpyAnalyzeDlg message handlers

BOOL CDpyAnalyzeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	g_pVirtualPanelDlg->AttachCallbackWnd(VP_DPY_ANALYZE, GetDataCall, this);
		
	GetDlgItem(IDC_DPY_Y)->GetWindowRect(&m_rectY);
	this->ScreenToClient(&m_rectY);
	GetDlgItem(IDC_DPY_U)->GetWindowRect(&m_rectU);
	this->ScreenToClient(&m_rectU);
	GetDlgItem(IDC_DPY_V)->GetWindowRect(&m_rectV);
	this->ScreenToClient(&m_rectV);

	((CButton*)GetDlgItem(IDC_CHECK_YCC_STAGE_0))->SetCheck(m_bYCCStage[0]);
	((CButton*)GetDlgItem(IDC_CHECK_YCC_STAGE_1))->SetCheck(m_bYCCStage[1]);
	((CButton*)GetDlgItem(IDC_CHECK_YCC_STAGE_2))->SetCheck(m_bYCCStage[2]);
	((CButton*)GetDlgItem(IDC_CHECK_YCC_STAGE_3))->SetCheck(m_bYCCStage[3]);
	((CButton*)GetDlgItem(IDC_CHECK_YCC_STAGE_4))->SetCheck(m_bYCCStage[4]);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_0))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_0))->GetEventMask() | ENM_MOUSEEVENTS);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_1))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_1))->GetEventMask() | ENM_MOUSEEVENTS);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_2))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_2))->GetEventMask() | ENM_MOUSEEVENTS);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_3))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_3))->GetEventMask() | ENM_MOUSEEVENTS);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_4))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_4))->GetEventMask() | ENM_MOUSEEVENTS);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_0))->SetBackgroundColor(FALSE, m_bYCCStageShow[0]?RGB(0, 255, 255):GetSysColor(COLOR_3DFACE));
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_1))->SetBackgroundColor(FALSE, m_bYCCStageShow[1]?RGB(255, 255, 0):GetSysColor(COLOR_3DFACE));
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_2))->SetBackgroundColor(FALSE, m_bYCCStageShow[2]?RGB(0, 255, 0):GetSysColor(COLOR_3DFACE));
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_3))->SetBackgroundColor(FALSE, m_bYCCStageShow[3]?RGB(255, 0, 255):GetSysColor(COLOR_3DFACE));
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_YCC_STAGE_4))->SetBackgroundColor(FALSE, m_bYCCStageShow[4]?RGB(255, 0, 0):GetSysColor(COLOR_3DFACE));

	((CButton*)GetDlgItem(IDC_CHECK_DRAW_LINE))->SetCheck(m_bDrawLine);
	((CButton*)GetDlgItem(IDC_CHECK_DRAW_POINT))->SetCheck(m_bDrawPoint);

	((CButton*)GetDlgItem(IDC_RADIO_REC601))->SetCheck(m_bIsITU601);
	((CButton*)GetDlgItem(IDC_RADIO_REC709))->SetCheck(!m_bIsITU601);

	SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
	SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
	SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
	SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);
	
	SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
	SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
	SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
	SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);
	
	SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
	SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
	SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
	SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);
	
	// CG: The following block was added by the ToolTips component.
	{
		// Create the ToolTip control.
		m_tooltip.Create(this);
		m_tooltip.Activate(TRUE);
		RenewStageTip();
		// TODO: Use one of the following forms to add controls:
		// m_tooltip.AddTool(GetDlgItem(IDC_<name>), <string-table-id>);
		// m_tooltip.AddTool(GetDlgItem(IDC_<name>), "<text>");
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDpyAnalyzeDlg::RenewStageTip()
{
	int i;
	LPCTSTR *lpDpyStageName = lpDpyStage;

	for (i = 0; i < 5; i++)
	{
		m_tooltip.AddTool(GetDlgItem(st_nStageCtrlID[i]), lpDpyStageName[m_nYCCStageNum[i]]);
	}
}

void CDpyAnalyzeDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	DrawY();
	DrawU();
	DrawV();
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CDpyAnalyzeDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int nIndex = 0;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_DRAW_LINE)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_DRAW_LINE))->GetCheck())
					m_bDrawLine = TRUE;
				else
					m_bDrawLine = FALSE;
				DrawY();
				DrawU();
				DrawV();
			}
			else if (nCtrlID == IDC_CHECK_DRAW_POINT)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_DRAW_POINT))->GetCheck())
					m_bDrawPoint = TRUE;
				else
					m_bDrawPoint = FALSE;
				DrawY();
				DrawU();
				DrawV();
			}
			else if (nCtrlID == IDC_RADIO_REC601)
			{
				m_bIsITU601 = TRUE;
				DrawY();
				DrawU();
				DrawV();
			}
			else if (nCtrlID == IDC_RADIO_REC709)
			{
				m_bIsITU601 = FALSE;
				DrawY();
				DrawU();
				DrawV();
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CDpyAnalyzeDlg::PreTranslateMessage(MSG* pMsg) 
{
	// CG: The following block was added by the ToolTips component.
	{
		// Let the ToolTip process this message.
		m_tooltip.RelayEvent(pMsg);
	}
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
		else if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = TRUE;
			if (g_bCursorMove) SetCursor(LoadCursor(NULL,IDC_SIZEALL));
		}
	}
	else if (pMsg->message==WM_KEYUP)
	{
		if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = FALSE;
			if (g_bCursorMove) SetCursor(LoadCursor(NULL,IDC_ARROW));
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}


void CDpyAnalyzeDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;

	if (m_rectY.PtInRect(point))
	{
		if (g_bCtrlDown)
		{
			m_nYMinXOrg = m_nYMinX;
			m_nYMaxXOrg = m_nYMaxX;
			m_nYMinYOrg = m_nYMinY;
			m_nYMaxYOrg = m_nYMaxY;
		
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_dptMove.x = dpoint.x;
			m_dptMove.y = dpoint.y;

			g_bCursorMove = TRUE;
		}
		else if (GetKeyState(VK_MENU)<0)
		{
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_dptScalerStart.x = dpoint.x;
			m_dptScalerStart.y = dpoint.y;

			m_bDrawYScalerWnd = TRUE;
		}

		m_bMouseDown = TRUE;
	}
	else if (m_rectU.PtInRect(point))
	{
		if (g_bCtrlDown)
		{
			m_nUMinXOrg = m_nUMinX;
			m_nUMaxXOrg = m_nUMaxX;
			m_nUMinYOrg = m_nUMinY;
			m_nUMaxYOrg = m_nUMaxY;
		
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_dptMove.x = dpoint.x;
			m_dptMove.y = dpoint.y;

			g_bCursorMove = TRUE;
		}
		else if (GetKeyState(VK_MENU)<0)
		{
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_dptScalerStart.x = dpoint.x;
			m_dptScalerStart.y = dpoint.y;

			m_bDrawUScalerWnd = TRUE;
		}

		m_bMouseDown = TRUE;
	}
	else if (m_rectV.PtInRect(point))
	{
		if (g_bCtrlDown)
		{
			m_nVMinXOrg = m_nVMinX;
			m_nVMaxXOrg = m_nVMaxX;
			m_nVMinYOrg = m_nVMinY;
			m_nVMaxYOrg = m_nVMaxY;
		
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_dptMove.x = dpoint.x;
			m_dptMove.y = dpoint.y;

			g_bCursorMove = TRUE;
		}
		else if (GetKeyState(VK_MENU)<0)
		{
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_dptScalerStart.x = dpoint.x;
			m_dptScalerStart.y = dpoint.y;

			m_bDrawVScalerWnd = TRUE;
		}
		m_bMouseDown = TRUE;
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CDpyAnalyzeDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_rectY.PtInRect(point) && m_bMouseDown)
	{
		if (!g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
			m_bYLockPosition = !m_bYLockPosition;
		else if (!g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			m_nYMinX = ROUND(min(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nYMaxX = ROUND(max(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nYMinY = ROUND(min(m_dptScalerStart.y, m_dptScalerEnd.y));
			m_nYMaxY = ROUND(max(m_dptScalerStart.y, m_dptScalerEnd.y));

			SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
			SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
			SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
			SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);

			m_bDrawYScalerWnd = FALSE;
			DrawY();
		}
	}
	if (m_rectU.PtInRect(point) && m_bMouseDown)
	{
		if (!g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
			m_bULockPosition = !m_bULockPosition;
		else if (!g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			m_nUMinX = ROUND(min(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nUMaxX = ROUND(max(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nUMinY = ROUND(min(m_dptScalerStart.y, m_dptScalerEnd.y));
			m_nUMaxY = ROUND(max(m_dptScalerStart.y, m_dptScalerEnd.y));

			SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
			SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
			SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
			SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);

			m_bDrawUScalerWnd = FALSE;
			DrawU();
		}
	}
	if (m_rectV.PtInRect(point) && m_bMouseDown)
	{
		if (!g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
			m_bVLockPosition = !m_bVLockPosition;
		else if (!g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			m_nVMinX = ROUND(min(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nVMaxX = ROUND(max(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nVMinY = ROUND(min(m_dptScalerStart.y, m_dptScalerEnd.y));
			m_nVMaxY = ROUND(max(m_dptScalerStart.y, m_dptScalerEnd.y));

			SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
			SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
			SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
			SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);

			m_bDrawVScalerWnd = FALSE;
			DrawV();
		}
	}
	m_bMouseDown = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CDpyAnalyzeDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_rectY.PtInRect(point) && (GetKeyState(VK_MENU)<0))
	{
		m_nYMinX = m_nMinX;
		m_nYMaxX = m_nMaxX;
		m_nYMinY = 16;
		m_nYMaxY = 235;

		SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
		SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
		SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
		SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);

		DrawY();
	}
	else if (m_rectU.PtInRect(point) && (GetKeyState(VK_MENU)<0))
	{
		m_nUMinX = m_nMinX;
		m_nUMaxX = m_nMaxX;
		if (!m_bDrawHSV)
		{
			m_nUMinY = 16;
			m_nUMaxY = 240;
		}
		else
		{
			m_nUMinY = 0;
			m_nUMaxY = 112;
		}

		SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
		SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
		SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
		SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);

		DrawU();
	}
	else if (m_rectV.PtInRect(point) && (GetKeyState(VK_MENU)<0))
	{
		m_nVMinX = m_nMinX;
		m_nVMaxX = m_nMaxX;
		if (!m_bDrawHSV)
		{
			m_nVMinY = 16;
			m_nVMaxY = 240;
		}
		else
		{
			m_nVMinY = 0;
			m_nVMaxY = 360;
		}

		SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
		SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
		SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
		SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);

		DrawV();
	}
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CDpyAnalyzeDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;
//	sprintf_s(m_szTip, "");

	if (m_rectY.PtInRect(point))
	{
		if (m_bMouseDown && g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nYMinXOrg;
			dptMax.x = m_nYMaxXOrg;
			dptMin.y = m_nYMinYOrg;
			dptMax.y = m_nYMaxYOrg;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_nYMinX = m_nYMinXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nYMaxX = m_nYMaxXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nYMinY = m_nYMinYOrg - ROUND(dpoint.y-m_dptMove.y);
			m_nYMaxY = m_nYMaxYOrg - ROUND(dpoint.y-m_dptMove.y);

			if (m_nYMinX < m_nMinX)
			{
				m_nYMaxX = m_nYMaxX+(m_nMinX-m_nYMinX);
				m_nYMinX = m_nMinX;
			}
			else if (m_nYMaxX > m_nMaxX)
			{
				m_nYMinX = m_nYMinX-(m_nYMaxX-m_nMaxX);
				m_nYMaxX = m_nMaxX;
			}
			if (m_nYMinY < 0)
			{
				m_nYMaxY = m_nYMaxY+(0-m_nYMinY);
				m_nYMinY = 0;
			}
			else if (m_nYMaxY > 255)
			{
				m_nYMinY = m_nYMinY-(m_nYMaxY-255);
				m_nYMaxY = 255;
			}

			SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
			SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
			SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
			SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);

			DrawY();
		}
		else if (m_bMouseDown && !g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_dptScalerEnd.x = dpoint.x > dptMax.x? dptMax.x:dpoint.x;
			m_dptScalerEnd.x = dpoint.x < dptMin.x? dptMin.x:dpoint.x;
			m_dptScalerEnd.y = dpoint.y > dptMax.y? dptMax.y:dpoint.y;
			m_dptScalerEnd.y = dpoint.y < dptMin.y? dptMin.y:dpoint.y;

			DrawY();
		}
		else
		{
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			if (!m_bYLockPosition)
			{
				m_dptYPosition.x = dpoint.x;
				m_dptYPosition.y = dpoint.y;

				if (m_bSyncPosition)
				{
					m_dptUPosition.x = m_dptVPosition.x = dpoint.x;
					DrawU();
					DrawV();
				}
			}
			DrawY();
//			sprintf_s(m_szTip, "(%d, %.2lf)", ROUND(dpoint.x), (double)ROUND(dpoint.y*4)/4);
		}
		g_bCursorMove = TRUE;
	}
	else if (m_rectU.PtInRect(point))
	{
		if (m_bMouseDown && g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nUMinXOrg;
			dptMax.x = m_nUMaxXOrg;
			dptMin.y = m_nUMinYOrg;
			dptMax.y = m_nUMaxYOrg;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_nUMinX = m_nUMinXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nUMaxX = m_nUMaxXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nUMinY = m_nUMinYOrg - ROUND(dpoint.y-m_dptMove.y);
			m_nUMaxY = m_nUMaxYOrg - ROUND(dpoint.y-m_dptMove.y);

			if (m_nUMinX < m_nMinX)
			{
				m_nUMaxX = m_nUMaxX+(m_nMinX-m_nUMinX);
				m_nUMinX = m_nMinX;
			}
			else if (m_nUMaxX > m_nMaxX)
			{
				m_nUMinX = m_nUMinX-(m_nUMaxX-m_nMaxX);
				m_nUMaxX = m_nMaxX;
			}
			if (m_nUMinY < 0)
			{
				m_nUMaxY = m_nUMaxY+(0-m_nUMinY);
				m_nUMinY = 0;
			}
			else if (m_nUMaxY > 255 && !m_bDrawHSV)
			{
				m_nUMinY = m_nUMinY-(m_nUMaxY-255);
				m_nUMaxY = 255;
			}
			else if (m_nUMaxY > 112 && m_bDrawHSV)
			{
				m_nUMinY = m_nUMinY-(m_nUMaxY-112);
				m_nUMaxY = 112;
			}

			SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
			SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
			SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
			SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);

			DrawU();
		}
		else if (m_bMouseDown && !g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_dptScalerEnd.x = dpoint.x > dptMax.x? dptMax.x:dpoint.x;
			m_dptScalerEnd.x = dpoint.x < dptMin.x? dptMin.x:dpoint.x;
			m_dptScalerEnd.y = dpoint.y > dptMax.y? dptMax.y:dpoint.y;
			m_dptScalerEnd.y = dpoint.y < dptMin.y? dptMin.y:dpoint.y;

			DrawU();
		}
		else
		{
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			if (!m_bULockPosition)
			{
				m_dptUPosition.x = dpoint.x;
				m_dptUPosition.y = dpoint.y;

				if (m_bSyncPosition)
				{
					m_dptYPosition.x = m_dptVPosition.x = dpoint.x;
					DrawY();
					DrawV();
				}
			}
			DrawU();
//			sprintf_s(m_szTip, "(%d, %.2lf)", ROUND(dpoint.x), (double)ROUND(dpoint.y*4)/4);
		}
			
		g_bCursorMove = TRUE;
	}
	else if (m_rectV.PtInRect(point))
	{
		if (m_bMouseDown && g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nVMinXOrg;
			dptMax.x = m_nVMaxXOrg;
			dptMin.y = m_nVMinYOrg;
			dptMax.y = m_nVMaxYOrg;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_nVMinX = m_nVMinXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nVMaxX = m_nVMaxXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nVMinY = m_nVMinYOrg - ROUND(dpoint.y-m_dptMove.y);
			m_nVMaxY = m_nVMaxYOrg - ROUND(dpoint.y-m_dptMove.y);

			if (m_nVMinX < m_nMinX)
			{
				m_nVMaxX = m_nVMaxX+(m_nMinX-m_nVMinX);
				m_nVMinX = m_nMinX;
			}
			else if (m_nVMaxX > m_nMaxX)
			{
				m_nVMinX = m_nVMinX-(m_nVMaxX-m_nMaxX);
				m_nVMaxX = m_nMaxX;
			}
			if (m_nVMinY < 0)
			{
				m_nVMaxY = m_nVMaxY+(0-m_nVMinY);
				m_nVMinY = 0;
			}
			else if (m_nVMaxY > 255)
			{
				m_nVMinY = m_nVMinY-(m_nVMaxY-255);
				m_nVMaxY = 255;
			}
			else if (m_nVMaxY > 112 && m_bDrawHSV)
			{
				m_nVMinY = m_nVMinY-(m_nVMaxY-112);
				m_nVMaxY = 112;
			}

			SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
			SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
			SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
			SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);

			DrawV();
		}
		else if (m_bMouseDown && !g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_dptScalerEnd.x = dpoint.x > dptMax.x? dptMax.x:dpoint.x;
			m_dptScalerEnd.x = dpoint.x < dptMin.x? dptMin.x:dpoint.x;
			m_dptScalerEnd.y = dpoint.y > dptMax.y? dptMax.y:dpoint.y;
			m_dptScalerEnd.y = dpoint.y < dptMin.y? dptMin.y:dpoint.y;

			DrawV();
		}
		else
		{
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			if (!m_bVLockPosition)
			{
				m_dptVPosition.x = dpoint.x;
				m_dptVPosition.y = dpoint.y;

				if (m_bSyncPosition)
				{
					m_dptYPosition.x = m_dptUPosition.x = dpoint.x;
					DrawY();
					DrawU();
				}
			}
			DrawV();
//			sprintf_s(m_szTip, "(%d, %.2lf)", ROUND(dpoint.x), (double)ROUND(dpoint.y*4)/4);
		}
		g_bCursorMove = TRUE;
	}
	else if (!(GetKeyState(VK_MENU)<0))
	{
		m_bMouseDown = FALSE;
		g_bCursorMove = FALSE;
	}
/*
	if (g_bCursorMove)
	{
		//m_tt.AddTool(this,string,&rect,IDC_CONST);
		m_tt.UpdateTipText(m_szTip, this, 0);
		//m_tt.Update();
		m_tt.Activate(TRUE);
	}
	else
		m_tt.Activate(FALSE);
*/
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CDpyAnalyzeDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	if (g_bCtrlDown && g_bCursorMove)
	{
		SetCursor(LoadCursor(NULL,IDC_SIZEALL));
		return TRUE;
	}

	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}

void CDpyAnalyzeDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectY.PtInRect(point))
	{
		int i;
		char szText[32];
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING | m_bDrawRGB?0:MFS_CHECKED,102, "YCbCr Space");
		SubMenu.AppendMenu(MF_STRING | m_bDrawRGB?MFS_CHECKED:0,103, "RGB Space");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | m_bSyncPosition?MFS_CHECKED:0,110, "Sync Position");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING ,111, "Save Data");
		SubMenu.AppendMenu(MF_STRING ,112, "Save All History Data");

		if (!m_DpyDataList.IsEmpty()) SubMenu.AppendMenu(MF_SEPARATOR);
		for (i = 0; i < m_DpyDataList.GetCount(); i++)
		{
			sprintf_s(szText, "History %d", i);
			SubMenu.AppendMenu(MF_STRING | (m_nCurSel == i)?MFS_CHECKED:0,200+i, szText);
		}

		RECT rect;
		GetWindowRect(&rect);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
		if (nSelection < 200)
		{
			switch (nSelection)
			{
			case 102:
				if (m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nYMinY = 16;
					m_nUMaxY = m_nVMaxY = 240;
					m_nUMinY = m_nVMinY = 16;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 103:
				if (!m_bDrawRGB)
				{
					m_nYMaxY = 255;
					m_nYMinY = 0;
					m_nUMaxY = m_nVMaxY = 255;
					m_nUMinY = m_nVMinY = 0;
					m_bDrawRGB = TRUE;
					m_bDrawHSV = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 110:
				m_bSyncPosition = !m_bSyncPosition;
				break;
			case 111:
				SaveDpyData(FALSE);
				break;
			case 112:
				SaveDpyData(TRUE);
				break;
			}
		}
		else
		{
			m_nCurSel = nSelection -= 200;
			UpdateDpyData(nSelection);
		}
	}
	else if (m_rectU.PtInRect(point))
	{
		int i;
		char szText[32];
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		if (m_bDrawRGB)
		{
			SubMenu.AppendMenu(MF_STRING,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED,103, "RGB Space");
		}
		else
		{
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?0:MFS_CHECKED,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?MFS_CHECKED:0,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING,103, "RGB Space");
		}
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | m_bSyncPosition?MFS_CHECKED:0,110, "Sync Position");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING ,111, "Save Data");
		SubMenu.AppendMenu(MF_STRING ,112, "Save All History Data");
		if (!m_DpyDataList.IsEmpty()) SubMenu.AppendMenu(MF_SEPARATOR);
		for (i = 0; i < m_DpyDataList.GetCount(); i++)
		{
			sprintf_s(szText, "History %d", i);
			SubMenu.AppendMenu(MF_STRING | (m_nCurSel == i)?MFS_CHECKED:0,200+i, szText);
		}

		RECT rect;
		GetWindowRect(&rect);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
		if (nSelection < 200)
		{
			switch (nSelection)
			{
			case 101:
				if (m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nUMaxY = m_nVMaxY = 240;
					m_nYMinY = m_nUMinY = m_nVMinY = 16;
					m_bDrawHSV = FALSE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 102:
				if (!m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nYMinY = 16;
					m_nUMaxY = 112;
					m_nUMinY = 0;
					m_nVMaxY = 360;
					m_nVMinY = 0;
					m_bDrawHSV = TRUE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 103:
				if (!m_bDrawRGB)
				{
					m_nYMaxY = m_nUMaxY = m_nVMaxY = 255;
					m_nYMinY = m_nUMinY = m_nVMinY = 0;
					m_bDrawRGB = TRUE;
					m_bDrawHSV = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 110:
				m_bSyncPosition = !m_bSyncPosition;
				break;
			case 111:
				SaveDpyData(FALSE);
				break;
			case 112:
				SaveDpyData(TRUE);
				break;
			}
		}
		else
		{
			m_nCurSel = nSelection -= 200;
			UpdateDpyData(nSelection);
		}
	}
	else if (m_rectV.PtInRect(point))
	{
		int i;
		char szText[32];
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		if (m_bDrawRGB)
		{
			SubMenu.AppendMenu(MF_STRING,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED,103, "RGB Space");
		}
		else
		{
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?0:MFS_CHECKED,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?MFS_CHECKED:0,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING,103, "RGB Space");
		}
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | m_bSyncPosition?MFS_CHECKED:0,110, "Sync Position");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING ,111, "Save Data");
		SubMenu.AppendMenu(MF_STRING ,112, "Save All History Data");
		if (!m_DpyDataList.IsEmpty()) SubMenu.AppendMenu(MF_SEPARATOR);
		for (i = 0; i < m_DpyDataList.GetCount(); i++)
		{
			sprintf_s(szText, "History %d", i);
			SubMenu.AppendMenu(MF_STRING | (m_nCurSel == i)?MFS_CHECKED:0,200+i, szText);
		}

		RECT rect;
		GetWindowRect(&rect);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
		if (nSelection < 200)
		{
			switch (nSelection)
			{
			case 101:
				if (m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nUMaxY = m_nVMaxY = 240;
					m_nYMinY = m_nUMinY = m_nVMinY = 16;
					m_bDrawHSV = FALSE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 102:
				if (!m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nYMinY = 16;
					m_nUMaxY = 112;
					m_nUMinY = 0;
					m_nVMaxY = 360;
					m_nVMinY = 0;
					m_bDrawHSV = TRUE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 103:
				if (!m_bDrawRGB)
				{
					m_nYMaxY = m_nUMaxY = m_nVMaxY = 255;
					m_nYMinY = m_nUMinY = m_nVMinY = 0;
					m_bDrawRGB = TRUE;
					m_bDrawHSV = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 110:
				m_bSyncPosition = !m_bSyncPosition;
				break;
			case 111:
				SaveDpyData(FALSE);
				break;
			case 112:
				SaveDpyData(TRUE);
				break;
			}
		}
		else
		{
			m_nCurSel = nSelection -= 200;
			UpdateDpyData(nSelection);
		}
	}
	
	CDialog::OnRButtonDown(nFlags, point);
}

void CDpyAnalyzeDlg::DPY_ReadPixel(UINT x1, UINT y1, UINT x2, UINT y2, UINT nMark, UINT nStage)
{		
	#define DPY_STAGE_PIP			0 //0~5: YUV
	#define DPY_STAGE_YUV_MATRIX	1
	#define DPY_STAGE_HIST_EQ		2
	#define DPY_STAGE_FIL			3
	#define DPY_STAGE_MATRIX		4 //4~8: RGB
	#define DPY_STAGE_BORDER		5
	#define DPY_STAGE_GAMMA			6
	#define DPY_STAGE_OSD			7
	#define DPY_STAGE_OSD1_330		7
	#define DPY_STAGE_OSD2_330		8
	#define DPY_STAGE_DITHER		8
	#define DPY_STAGE_DITHER_330	9
	
	UINT nWidth,nHeight;
	UINT nValue;
	UINT nEncodeMode,nColorSpace;
	UINT Y,U,V;
	float fY,fU,fV;
	UINT x,y,nCount;
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	
	// free List
	int i;

	nCount = m_YCCStageList[nStage].GetCount();
	for (i = nCount-1; i >= 0; i--)
	{
		ptYUV = (COLORYUVPT*)m_YCCStageList[nStage].GetAt(m_YCCStageList[nStage].FindIndex(i));
		ptRGB = (COLORRGB*)m_RGBStageList[nStage].GetAt(m_RGBStageList[nStage].FindIndex(i));
		m_YCCStageList[nStage].RemoveTail();
		m_RGBStageList[nStage].RemoveTail();
		free(ptYUV);
		free(ptRGB);
	}

	// Initial Progress
	m_bProgress[nStage] = 0;

	// Start Get
	nMark= nMark<=MAX_MARK_COLOR ? nMark : 1;
	nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	
	if( m_nYCCStageNum[nStage]>=DPY_STAGE_PIP && m_nYCCStageNum[nStage]<=DPY_STAGE_FIL )
	{
		nColorSpace= VIP_COLOR_SPACE_YUV444;
	}
	else if( m_nYCCStageNum[nStage]<=DPY_STAGE_DITHER_330 )
	{
		nColorSpace= VIP_COLOR_SPACE_RGB;
	}
	else
	{
		fprintf(stderr, "Wrong dpy stage!\n");
		return;
	}
	
	RegReadWord(0x5840c07c, &nValue);
	nValue= (nValue& (~0xff))|m_nYCCStageNum[nStage];
	if( !RegWriteWord(0x5840c07c, &nValue) )
	{
		fprintf(stderr, "Setting stage has error!\n");
		return;
	}
	
	if( RegReadWord(reg_pnl_hde, &nWidth) && RegReadWord(reg_pnl_hds, &nValue) )
	{
		nWidth&= 0xffff;
		nWidth-= nValue&0xffff;
	}

	if( RegReadWord(reg_pnl_vde, &nHeight) && RegReadWord(reg_pnl_vds, &nValue) )
	{
		nHeight&= 0xffff;
		nHeight-= nValue&0xffff;
	}
	
	fprintf(stderr, "Display window: %d x %d\n", nWidth, nHeight);
	
	for(y=y1; y<=y2 && y<nHeight; y++)
	{
		RegWriteWord(0x5840c074, &y);
		for(x=x1; x<=x2 && x<nWidth; x++)
		{
			RegWriteWord(0x5840c078, &x);
			
			//RegReadWord(0xbe000120, &nValue);
			//if((nValue&0xff)==0)
				//Sleep(500);
			//else
				Sleep(20);

			RegReadWord(0x5840c0f0, &nValue);
			if( nColorSpace==VIP_COLOR_SPACE_YUV444 )
			{
				fY= (nValue>>20) & 0x3ff; //10bit
				fU= (nValue>>10) & 0x3ff; //10bit
				fV= (nValue) & 0x3ff; //10biit
			}
			else
			{
				fY= (nValue) & 0x3ff; //R
				fU= (nValue>>20) & 0x3ff; //G
				fV= (nValue>>10) & 0x3ff; //B				
			}

			fY= fY/4.0; // reduce to 8 bit
			fU= fU/4.0;
			fV= fV/4.0;
			
			//RegReadWord(0xbe000120, &nValue);   //?????
			//TRACE("reg120=%x",nValue);
//			Sleep(1);
			if( nMark!=0 )
			{
				Y= (nMark==1 || nMark==4 ) ? 1 : 0; //r color
				U= (nMark==2 || nMark==4 ) ? 1 : 0; //g color
				V= (nMark==3 || nMark==4 ) ? 1 : 0; //b color
				nValue= (Y<<24)|(U<<16)|(V<<8) | 0x01;
				RegWriteWord(0x5840c0ec, &nValue);
			}

			// Store Value
			ptYUV = new COLORYUVPT;

			ptYUV->nx = x;
			ptYUV->ny = y;

			ptRGB = new COLORRGB;

			if (m_nYCCStageNum[nStage] >= DPY_STAGE_MATRIX)
			{
				ptRGB->dR = (double)fY;
				ptRGB->dG = (double)fU;
				ptRGB->dB = (double)fV;

				ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
			}
			else
			{
				ptYUV->crYUV.dY = (double)fY;
				ptYUV->crYUV.dU = (double)fU;
				ptYUV->crYUV.dV = (double)fV;

				ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);
			}

			m_YCCStageList[nStage].AddTail(ptYUV);
			m_RGBStageList[nStage].AddTail(ptRGB);


			if ( y1 == y2 && x1 == x2 )
			{
				m_bProgress[nStage] = 100;
			}
			else
			{
				if (y1 == y2) m_bProgress[nStage] = (x-x1)*100/(x2-x1);
				else if (x1 == x2) m_bProgress[nStage] = (y-y1)*100/(y2-y1);
			}

			g_pVirtualPanelDlg->SetDpyPercent(nStage, m_nStageMask, m_bProgress[nStage]);
		}
	}
	
	if( nMark!=0 )
	{
		nValue= 0;
		RegWriteWord(0x5840c0ec, &nValue);
	}	
}

void CDpyAnalyzeDlg::OnGetData() 
{
	if (g_bThreadRunning) return;

	GetData();
}

void CDpyAnalyzeDlg::GetData()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	HANDLE hGetData;
	g_bThreadRunning = TRUE;
	hGetData = (HANDLE)_beginthreadex(0 , 0 , CDpyAnalyzeDlg::GetDataThread , (LPVOID)this , 0 , 0);	
	if (hGetData != NULL)
	{
		CloseHandle(hGetData);
	}
}

void CDpyAnalyzeDlg::GetDataFunc()
{
	DPOINT dptTopLeft;

	g_pVirtualPanelDlg->ShowWindow(SW_SHOWNORMAL);
//	if (g_pVirtualPanelDlg->IsWindowVisible())
	{
		UINT nPHStart, nPHEnd, nPVStart, nPVEnd;
		UINT nHHStart, nHHEnd, nHVStart, nHVEnd;

		g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfeffffff));

		nPHStart = g_CFrmConnect->ReadRegByAddr(0x5840c400);
		nPVStart = g_CFrmConnect->ReadRegByAddr(0x5840c404);
		nPHEnd = g_CFrmConnect->ReadRegByAddr(0x5840c408);
		nPVEnd = g_CFrmConnect->ReadRegByAddr(0x5840c40c);

		if (g_pVirtualPanelDlg->m_dptStart.x > g_pVirtualPanelDlg->m_dptEnd.x)
		{
			dptTopLeft.x = g_pVirtualPanelDlg->m_dptEnd.x;
			nHHStart = (unsigned int)(g_pVirtualPanelDlg->m_dptEnd.x/100*(nPHEnd-nPHStart));
			nHHEnd = (unsigned int)(g_pVirtualPanelDlg->m_dptStart.x/100*(nPHEnd-nPHStart));
		}
		else
		{
			dptTopLeft.x = g_pVirtualPanelDlg->m_dptStart.x;
			nHHStart = (unsigned int)(g_pVirtualPanelDlg->m_dptStart.x/100*(nPHEnd-nPHStart));
			nHHEnd = (unsigned int)(g_pVirtualPanelDlg->m_dptEnd.x/100*(nPHEnd-nPHStart));
		}

		if (g_pVirtualPanelDlg->m_dptStart.y > g_pVirtualPanelDlg->m_dptEnd.y)
		{
			dptTopLeft.y = g_pVirtualPanelDlg->m_dptEnd.y;
			nHVStart = (unsigned int)(g_pVirtualPanelDlg->m_dptEnd.y/100*(nPVEnd-nPVStart));
			nHVEnd = (unsigned int)(g_pVirtualPanelDlg->m_dptStart.y/100*(nPVEnd-nPVStart));
		}
		else
		{
			dptTopLeft.y = g_pVirtualPanelDlg->m_dptStart.y;
			nHVStart = (unsigned int)(g_pVirtualPanelDlg->m_dptStart.y/100*(nPVEnd-nPVStart));
			nHVEnd = (unsigned int)(g_pVirtualPanelDlg->m_dptEnd.y/100*(nPVEnd-nPVStart));
		}

		g_bFreezeInput = TRUE;
		FreezeInput();

		DPY_DATA *pDpyData = new DPY_DATA;

		CButton* chkStage[5];
		chkStage[0] = (CButton*)(GetDlgItem(IDC_CHECK_YCC_STAGE_0));
		chkStage[1] = (CButton*)(GetDlgItem(IDC_CHECK_YCC_STAGE_1));
		chkStage[2] = (CButton*)(GetDlgItem(IDC_CHECK_YCC_STAGE_2));
		chkStage[3] = (CButton*)(GetDlgItem(IDC_CHECK_YCC_STAGE_3));
		chkStage[4] = (CButton*)(GetDlgItem(IDC_CHECK_YCC_STAGE_4));

		
		{
			int i, nMinX = m_nMinX, nMaxX = m_nMaxX;

			m_nStageMask = 0;
			for (i = 0; i < 5; i++)
			{
				m_nStageMask += (chkStage[i]->GetCheck()<<i);
			}

			memset(m_bProgress, 0, 5*sizeof(BYTE));
			g_pVirtualPanelDlg->m_bIsGetting = TRUE;
			for (i = 0; i < 5; i++)
			{
				if (chkStage[i]->GetCheck())
				{
					DPY_ReadPixel(nHHStart, nHVStart, nHHEnd, nHVEnd, 0, i);
					pDpyData->bYCCStage[i] = m_bYCCStage[i] = TRUE;
				} else pDpyData->bYCCStage[i] = m_bYCCStage[i] = FALSE;
				pDpyData->nYCCStageNum[i] = m_nYCCStageNum[i];
			}
			g_pVirtualPanelDlg->m_bIsGetting = FALSE;
			g_pVirtualPanelDlg->SetPercent(100);

			pDpyData->bDrawH = m_bDrawH = (DRAW_DIRECT_H == g_pVirtualPanelDlg->GetDrawDirect());

			COLORYUVPT *ptYUV, *ptYUVNew;
			COLORRGB *ptRGB, *ptRGBNew;

			for (i = 0; i < 5; i++)
			{
				if (chkStage[i]->GetCheck())
				{
					ptYUV = (COLORYUVPT *)(m_YCCStageList[i].GetAt(m_YCCStageList[i].FindIndex(0)));
					m_nMinX =  m_bDrawH?ptYUV->nx:ptYUV->ny;
					
					ptYUV = (COLORYUVPT *)(m_YCCStageList[i].GetAt(m_YCCStageList[i].FindIndex(m_YCCStageList[i].GetCount()-1)));
					m_nMaxX = m_bDrawH?ptYUV->nx:ptYUV->ny;

					if (m_nMinX != nMinX || m_nMaxX != nMaxX)
					{
						m_nYMinX = m_nUMinX = m_nVMinX = m_nYMinXOrg = m_nUMinXOrg = m_nVMinXOrg = m_nMinX;
						m_nYMaxX = m_nUMaxX = m_nVMaxX = m_nYMaxXOrg = m_nUMaxXOrg = m_nVMaxXOrg = m_nMaxX;
					}

					break;
				}
			}
			
			for (i = 0; i < 5; i++)
			{
				if (chkStage[i]->GetCheck())
				{
					for (int j = 0; j < m_YCCStageList[i].GetCount(); j++)
					{
						ptYUVNew = new COLORYUVPT;
						ptRGBNew = new COLORRGB;
						ptYUV = (COLORYUVPT *)(m_YCCStageList[i].GetAt(m_YCCStageList[i].FindIndex(j)));
						ptRGB = (COLORRGB *)(m_RGBStageList[i].GetAt(m_RGBStageList[i].FindIndex(j)));
						memcpy(ptYUVNew, ptYUV, sizeof(COLORYUVPT));
						memcpy(ptRGBNew, ptRGB, sizeof(COLORRGB));
						pDpyData->YCCStageList[i].AddTail(ptYUVNew);
						pDpyData->RGBStageList[i].AddTail(ptRGBNew);
					}
				}
			}

			m_DpyDataList.AddTail(pDpyData);
			m_nCurSel = m_DpyDataList.GetCount()-1;

			SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);
			SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
			SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);
			SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
			SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);
			SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);

			DrawY();
			DrawU();
			DrawV();

			if (g_pVirtualPanelDlg->m_bAutoUnFreeze) FreezeInput();
		}

		g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)|0x1000000));
	}
}

unsigned __stdcall CDpyAnalyzeDlg::GetDataThread(LPVOID arg)
{
	CDpyAnalyzeDlg* apThis = (CDpyAnalyzeDlg*)arg;
	apThis->GetDataFunc();

	g_bThreadRunning = FALSE;
	return 0;
}

void CDpyAnalyzeDlg::DrawY()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText;
	CDC* pDC=GetDlgItem(IDC_DPY_Y)->GetDC();
	GetDlgItem(IDC_DPY_Y)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	int nCount;
	char szText[256];
	std::string str = "\n\n";

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CPen penGray(PS_SOLID, 1, RGB(96,96,96));
	CPen penGreen(PS_SOLID, 1, RGB(0,255,0));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penYellow(PS_SOLID, 1, RGB(255,255,0));
	CPen penCyan(PS_SOLID, 1, RGB(0,255,255));
	CPen penMagenta(PS_SOLID, 1, RGB(255, 0, 255));
	CBrush brushBlack(RGB(0,0,0));

	CPen penStage[5];
	penStage[0].CreatePen(PS_SOLID, 1, RGB(0,255,255));
	penStage[1].CreatePen(PS_SOLID, 1, RGB(255,255,0));
	penStage[2].CreatePen(PS_SOLID, 1, RGB(0,255,0));
	penStage[3].CreatePen(PS_SOLID, 1, RGB(255,0,255));
	penStage[4].CreatePen(PS_SOLID, 1, RGB(255,0,0));

	COLORREF crStage[5];
	crStage[0] = RGB(0,255,255);
	crStage[1] = RGB(255,255,0);
	crStage[2] = RGB(0,255,0);
	crStage[3] = RGB(255,0,255);
	crStage[4] = RGB(255,0,0);

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw BackGround
	ppenOld = MemDC.SelectObject(&penSys);
	pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Set Font
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetBkColor(RGB(0,0,0));

	dptMax.y = m_nYMaxY;
	dptMin.y = m_nYMinY;
	dptMin.x = m_nYMinX;
	dptMax.x = m_nYMaxX;

	// Draw Reference Line
	ppenOld = MemDC.SelectObject(&penGray);

	int ndY = ROUND((double)(m_nYMaxY - m_nYMinY)/12);
	int ndX = ROUND((double)(m_nYMaxX - m_nYMinX)/9);
	ndY = ndY>0?ndY:1;
	ndX = ndX>0?ndX:1;
	int nYStart = ((m_nYMinY/ndY)+1)*ndY;
	int nXStart = ((m_nYMinX/ndX)+1)*ndX;

	for (j = 0; j <= (m_nYMaxY - m_nYMinY)/ndY; j++)
	{
		dptValue.x = m_nYMinX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nYMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);
	}

	for (j = 0; j <= (m_nYMaxX - m_nYMinX)/ndX; j++)
	{
		dptValue.x = nXStart+(ndX*j);
		dptValue.y = m_nYMinY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = m_nYMaxY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(pt.x-20, rect.bottom-10, pt.x+20, rect.bottom);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.x);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	for (j = 0; j <= (m_nYMaxY - m_nYMinY)/ndY; j++)
	{
		dptValue.x = m_nYMaxX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(ppenOld);

	MemDC.SetBkMode(TRANSPARENT);
	if (!m_bDrawRGB)
		MemDC.DrawText("\nY",rect,DT_CENTER);
	else
		MemDC.DrawText("\nG",rect,DT_CENTER);

	if (m_bYShowPosition)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);

		dptValue.x = ROUND(m_dptYPosition.x);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		char szHistory[32] = {0};
		BOOL bFind = FALSE;
		if (m_nCurSel != m_DpyDataList.GetCount()-1) sprintf_s(szHistory, "History %d : ", m_nCurSel);
		for ( j = 0; j < 5; j++)
		{
			if (m_YCCStageList[j].GetCount() > 0 && m_bYCCStageShow[j] && m_bYCCStage[j])
			{
				ptYUV = (COLORYUVPT *)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(0));
				sprintf_s(szText, "%s %s%s = %d (%s = %d)", str.c_str(), szHistory, m_bDrawH?"H":"V", ROUND(m_dptYPosition.x), m_bDrawH?"V":"H", m_bDrawH?ptYUV->ny:ptYUV->nx);
				bFind = TRUE;
				break;
			}
		}
		if (!bFind) sprintf_s(szText, "%s %s = %d", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptYPosition.x));

		MemDC.SetTextColor(RGB(255,128,0));
		MemDC.DrawText(szText,rect,DT_LEFT);
		str = str + "\n";

		MemDC.SelectObject(ppenOld);
	}

	for ( j = 0; j < 5; j++)
	{
		if (m_YCCStageList[j].GetCount() > 0 && m_bYCCStageShow[j] && m_bYCCStage[j])
		{
			ppenOld = MemDC.SelectObject(&penStage[j]);

			nCount = m_YCCStageList[j].GetCount();

			for (i = 0; i < nCount; i++)
			{
				ptYUV = (COLORYUVPT *)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(i));
				ptRGB = (COLORRGB *)m_RGBStageList[j].GetAt(m_RGBStageList[j].FindIndex(i));
				if (m_nYCCStageNum[j] >= 4)
					ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				else
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);

				if (m_bYShowPosition && ROUND(m_dptYPosition.x) == (m_bDrawH?ptYUV->nx:ptYUV->ny))
				{
					double dValue;
					if (!m_bDrawRGB) dValue = ptYUV->crYUV.dY;
					else dValue = ptRGB->dG;
					sprintf_s(szText, "%s Stage %d = %.2lf", str.c_str(), m_nYCCStageNum[j], dValue);
					MemDC.SetTextColor(crStage[j]);
					MemDC.DrawText(szText,rect,DT_LEFT);
					str = str + "\n";
				}

				dptValue.x = m_bDrawH?ptYUV->nx:ptYUV->ny;
				if (!m_bDrawRGB) dptValue.y = ptYUV->crYUV.dY;
				else dptValue.y = ptRGB->dG;
				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
				if (m_bDrawLine)
				{
					if (i == 0) MemDC.MoveTo(pt);
					else MemDC.LineTo(pt);
				}
				if (m_bDrawPoint)
				{
					MemDC.Ellipse(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);
				}
			}

			MemDC.SelectObject(ppenOld);
		}
	}

	if (m_bDrawYScalerWnd)
	{
		CPoint ptStart, ptEnd;
		CPen penWhite(PS_SOLID, 1, RGB(255,255,255));

		ppenOld = MemDC.SelectObject(&penWhite);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

		TransferValuePoint(&m_dptScalerStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
		TransferValuePoint(&m_dptScalerEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);
	}

	MemDC.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_DPY_Y)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_DPY_Y)->ReleaseDC(pDC);
}

void CDpyAnalyzeDlg::DrawU()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText;
	CDC* pDC=GetDlgItem(IDC_DPY_U)->GetDC();
	GetDlgItem(IDC_DPY_U)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	int nCount;
	char szText[256];
	std::string str = "\n\n";

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CPen penGray(PS_SOLID, 1, RGB(96,96,96));
	CPen penGrayDash(PS_DASH, 1, RGB(96,96,96));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penGreen(PS_SOLID, 1, RGB(0,255,0));
	CPen penCyan(PS_SOLID, 1, RGB(0,255,255));
	CPen penYellow(PS_SOLID, 1, RGB(255,255,0));
	CPen penMagenta(PS_SOLID, 1, RGB(255, 0, 255));
	CBrush brushBlack(RGB(0,0,0));

	CPen penStage[5];
	penStage[0].CreatePen(PS_SOLID, 1, RGB(0,255,255));
	penStage[1].CreatePen(PS_SOLID, 1, RGB(255,255,0));
	penStage[2].CreatePen(PS_SOLID, 1, RGB(0,255,0));
	penStage[3].CreatePen(PS_SOLID, 1, RGB(255,0,255));
	penStage[4].CreatePen(PS_SOLID, 1, RGB(255,0,0));

	COLORREF crStage[5];
	crStage[0] = RGB(0,255,255);
	crStage[1] = RGB(255,255,0);
	crStage[2] = RGB(0,255,0);
	crStage[3] = RGB(255,0,255);
	crStage[4] = RGB(255,0,0);

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw BackGround
	ppenOld = MemDC.SelectObject(&penSys);
	pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Set Font
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetBkColor(RGB(0,0,0));

	dptMax.y = m_nUMaxY;
	dptMin.y = m_nUMinY;
	dptMin.x = m_nUMinX;
	dptMax.x = m_nUMaxX;

	// Draw Reference Line
	ppenOld = MemDC.SelectObject(&penGray);

	int ndY = ROUND((double)(m_nUMaxY - m_nUMinY)/6);
	int ndX = ROUND((double)(m_nUMaxX - m_nUMinX)/6);
	ndY = ndY>0?ndY:1;
	ndX = ndX>0?ndX:1;
	int nYStart = ((m_nUMinY/ndY)+1)*ndY;
	int nXStart = ((m_nUMinX/ndX)+1)*ndX;

	for (j = 0; j <= (m_nUMaxY - m_nUMinY)/ndY; j++)
	{
		dptValue.x = m_nUMinX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nUMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);
	}

	for (j = 0; j <= (m_nUMaxX - m_nUMinX)/ndX; j++)
	{
		dptValue.x = nXStart+(ndX*j);
		dptValue.y = m_nUMinY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = m_nUMaxY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(pt.x-20, rect.bottom-10, pt.x+20, rect.bottom);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.x);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	for (j = 0; j <= (m_nUMaxY - m_nUMinY)/ndY; j++)
	{
		dptValue.x = m_nUMaxX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	if (!m_bDrawHSV)
	{
		ppenOld = MemDC.SelectObject(&penGrayDash);

		dptValue.x = m_nUMinX;
		dptValue.y = 128;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nUMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(ppenOld);

	MemDC.SetBkMode(TRANSPARENT);

	if (!m_bDrawHSV)
	{
		if (!m_bDrawRGB)
			MemDC.DrawText("\nCb",rect,DT_CENTER);
		else
			MemDC.DrawText("\nB",rect,DT_CENTER);
	}
	else MemDC.DrawText("\nSaturation",rect,DT_CENTER);

	if (m_bUShowPosition)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);

		dptValue.x = ROUND(m_dptUPosition.x);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		BOOL bFind = FALSE;
		for ( j = 0; j < 5; j++)
		{
			if (m_YCCStageList[j].GetCount() > 0 && m_bYCCStageShow[j] && m_bYCCStage[j])
			{
				ptYUV = (COLORYUVPT *)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(0));
				sprintf_s(szText, "%s %s = %d (%s = %d)", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptUPosition.x), m_bDrawH?"V":"H", m_bDrawH?ptYUV->ny:ptYUV->nx);
				bFind = TRUE;
				break;
			}
		}
		if (!bFind) sprintf_s(szText, "%s %s = %d", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptUPosition.x));

		MemDC.SetTextColor(RGB(255,128,0));
		MemDC.DrawText(szText,rect,DT_LEFT);
		str = str + "\n";

		MemDC.SelectObject(ppenOld);
	}

	double dRange; //, dAngle;

	for ( j = 0; j < 5; j++)
	{
		if (m_YCCStageList[j].GetCount() > 0 && m_bYCCStageShow[j] && m_bYCCStage[j])
		{
			ppenOld = MemDC.SelectObject(&penStage[j]);

			nCount = m_YCCStageList[j].GetCount();

			for (i = 0; i < nCount; i++)
			{
				ptYUV = (COLORYUVPT *)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(i));
				ptRGB = (COLORRGB *)m_RGBStageList[j].GetAt(m_RGBStageList[j].FindIndex(i));
				if (m_nYCCStageNum[j] >= 4)
					ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				else
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);

				if (m_bDrawHSV)
				{
					dRange = sqrt((ptYUV->crYUV.dU-128)*(ptYUV->crYUV.dU-128)+(ptYUV->crYUV.dV-128)*(ptYUV->crYUV.dV-128));
					//dAngle = atan2((ptYUV->crYUV.dV-128), (ptYUV->crYUV.dU-128));
					//dAngle = dAngle < 0? (dAngle+360):dAngle;
				}

				if (m_bUShowPosition && ROUND(m_dptUPosition.x) == (m_bDrawH?ptYUV->nx:ptYUV->ny))
				{
					double dValue;
					if (!m_bDrawRGB) dValue = m_bDrawHSV? dRange : ptYUV->crYUV.dU;
					else dValue = m_bDrawHSV? dRange : ptRGB->dB;
					sprintf_s(szText, "%s Stage %d = %.2lf", str.c_str(), m_nYCCStageNum[j], dValue);
					MemDC.SetTextColor(crStage[j]);
					MemDC.DrawText(szText,rect,DT_LEFT);
					str = str + "\n";
				}

				dptValue.x = m_bDrawH?ptYUV->nx:ptYUV->ny;
				if (!m_bDrawRGB) dptValue.y = m_bDrawHSV? dRange : ptYUV->crYUV.dU;
				else dptValue.y = m_bDrawHSV? dRange : ptRGB->dB;
				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
				if (m_bDrawLine)
				{
					if (i == 0) MemDC.MoveTo(pt);
					else MemDC.LineTo(pt);
				}
				if (m_bDrawPoint)
				{
					MemDC.Ellipse(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);
				}
			}

			MemDC.SelectObject(ppenOld);
		}
	}

	if (m_bDrawUScalerWnd)
	{
		CPoint ptStart, ptEnd;
		CPen penWhite(PS_SOLID, 1, RGB(255,255,255));

		ppenOld = MemDC.SelectObject(&penWhite);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

		TransferValuePoint(&m_dptScalerStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
		TransferValuePoint(&m_dptScalerEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);
	}

	MemDC.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_DPY_U)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_DPY_U)->ReleaseDC(pDC);
}

void CDpyAnalyzeDlg::DrawV()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText;
	CDC* pDC=GetDlgItem(IDC_DPY_V)->GetDC();
	GetDlgItem(IDC_DPY_V)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	int nCount;
	char szText[256];
	std::string str = "\n\n";

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CPen penGray(PS_SOLID, 1, RGB(96,96,96));
	CPen penGrayDash(PS_DASH, 1, RGB(96,96,96));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penGreen(PS_SOLID, 1, RGB(0,255,0));
	CPen penCyan(PS_SOLID, 1, RGB(0,255,255));
	CPen penYellow(PS_SOLID, 1, RGB(255,255,0));
	CPen penMagenta(PS_SOLID, 1, RGB(255, 0, 255));
	CBrush brushBlack(RGB(0,0,0));

	CPen penStage[5];
	penStage[0].CreatePen(PS_SOLID, 1, RGB(0,255,255));
	penStage[1].CreatePen(PS_SOLID, 1, RGB(255,255,0));
	penStage[2].CreatePen(PS_SOLID, 1, RGB(0,255,0));
	penStage[3].CreatePen(PS_SOLID, 1, RGB(255,0,255));
	penStage[4].CreatePen(PS_SOLID, 1, RGB(255,0,0));

	COLORREF crStage[5];
	crStage[0] = RGB(0,255,255);
	crStage[1] = RGB(255,255,0);
	crStage[2] = RGB(0,255,0);
	crStage[3] = RGB(255,0,255);
	crStage[4] = RGB(255,0,0);

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw BackGround
	ppenOld = MemDC.SelectObject(&penSys);
	pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Set Font
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));		
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetBkColor(RGB(0,0,0));

	dptMax.y = m_nVMaxY;
	dptMin.y = m_nVMinY;
	dptMin.x = m_nVMinX;
	dptMax.x = m_nVMaxX;

	// Draw Reference Line
	ppenOld = MemDC.SelectObject(&penGray);

	int ndY = ROUND((double)(m_nVMaxY - m_nVMinY)/6);
	int ndX = ROUND((double)(m_nVMaxX - m_nVMinX)/6);
	ndY = ndY>0?ndY:1;
	ndX = ndX>0?ndX:1;
	int nYStart = ((m_nVMinY/ndY)+1)*ndY;
	int nXStart = ((m_nVMinX/ndX)+1)*ndX;

	for (j = 0; j <= (m_nVMaxY - m_nVMinY)/ndY; j++)
	{
		dptValue.x = m_nVMinX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nVMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);
	}

	for (j = 0; j <= (m_nVMaxX - m_nVMinX)/ndX; j++)
	{
		dptValue.x = nXStart+(ndX*j);
		dptValue.y = m_nVMinY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = m_nVMaxY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(pt.x-20, rect.bottom-10, pt.x+20, rect.bottom);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.x);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	for (j = 0; j <= (m_nVMaxY - m_nVMinY)/ndY; j++)
	{
		dptValue.x = m_nVMaxX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	if (!m_bDrawHSV)
	{
		ppenOld = MemDC.SelectObject(&penGrayDash);

		dptValue.x = m_nVMinX;
		dptValue.y = 128;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nVMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(ppenOld);

	MemDC.SetBkMode(TRANSPARENT);

	if (!m_bDrawHSV)
	{
		if (!m_bDrawRGB)
			MemDC.DrawText("\nCr",rect,DT_CENTER);
		else
			MemDC.DrawText("\nR",rect,DT_CENTER);
	}
	else MemDC.DrawText("\nHue",rect,DT_CENTER);

	if (m_bVShowPosition)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);

		dptValue.x = ROUND(m_dptVPosition.x);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		BOOL bFind = FALSE;
		for ( j = 0; j < 5; j++)
		{
			if (m_YCCStageList[j].GetCount() > 0 && m_bYCCStageShow[j] && m_bYCCStage[j])
			{
				ptYUV = (COLORYUVPT *)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(0));
				sprintf_s(szText, "%s %s = %d (%s = %d)", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptVPosition.x), m_bDrawH?"V":"H", m_bDrawH?ptYUV->ny:ptYUV->nx);
				bFind = TRUE;
				break;
			}
		}
		if (!bFind) sprintf_s(szText, "%s %s = %d", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptVPosition.x));

		MemDC.SetTextColor(RGB(255,128,0));
		MemDC.DrawText(szText,rect,DT_LEFT);
		str = str + "\n";

		MemDC.SelectObject(ppenOld);
	}

	double dAngle; //, dRange;

	for ( j = 0; j < 5; j++)
	{
		if (m_YCCStageList[j].GetCount() > 0 && m_bYCCStageShow[j] && m_bYCCStage[j])
		{
			ppenOld = MemDC.SelectObject(&penStage[j]);

			nCount = m_YCCStageList[j].GetCount();

			for (i = 0; i < nCount; i++)
			{
				ptYUV = (COLORYUVPT *)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(i));
				ptRGB = (COLORRGB *)m_RGBStageList[j].GetAt(m_RGBStageList[j].FindIndex(i));
				if (m_nYCCStageNum[j] >= 4)
					ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				else
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);

				if (m_bDrawHSV)
				{
					//dRange = sqrt((ptYUV->crYUV.dU-128)*(ptYUV->crYUV.dU-128)+(ptYUV->crYUV.dV-128)*(ptYUV->crYUV.dV-128));
					dAngle = atan2((ptYUV->crYUV.dV-128), (ptYUV->crYUV.dU-128));
					dAngle = dAngle < 0 ? (dAngle/PI*180)+360 : dAngle/PI*180;
				}

				if (m_bVShowPosition && ROUND(m_dptVPosition.x) == (m_bDrawH?ptYUV->nx:ptYUV->ny))
				{
					double dValue;
					if (!m_bDrawRGB) dValue = m_bDrawHSV? dAngle : ptYUV->crYUV.dV;
					else dValue = m_bDrawHSV? dAngle : ptRGB->dR;
					sprintf_s(szText, "%s Stage %d = %.2lf", str.c_str(), m_nYCCStageNum[j], dValue);
					MemDC.SetTextColor(crStage[j]);
					MemDC.DrawText(szText,rect,DT_LEFT);
					str = str + "\n";
				}

				dptValue.x = m_bDrawH?ptYUV->nx:ptYUV->ny;
				if (!m_bDrawRGB) dptValue.y = m_bDrawHSV? dAngle : ptYUV->crYUV.dV;
				else dptValue.y = m_bDrawHSV? dAngle : ptRGB->dR;
				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
				if (m_bDrawLine)
				{
					if (i == 0) MemDC.MoveTo(pt);
					else MemDC.LineTo(pt);
				}
				if (m_bDrawPoint)
				{
					MemDC.Ellipse(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);
				}
			}

			MemDC.SelectObject(ppenOld);
		}
	}

	if (m_bDrawVScalerWnd)
	{
		CPoint ptStart, ptEnd;
		CPen penWhite(PS_SOLID, 1, RGB(255,255,255));

		ppenOld = MemDC.SelectObject(&penWhite);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

		TransferValuePoint(&m_dptScalerStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
		TransferValuePoint(&m_dptScalerEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);
	}

	MemDC.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_DPY_V)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_DPY_V)->ReleaseDC(pDC);
}

void CDpyAnalyzeDlg::OnSpinyYMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMaxY = m_nYMaxY-pNMUpDown->iDelta;
	if (m_nYMaxY > 255) m_nYMaxY = 255;
	if (m_nYMaxY <= m_nYMinY) m_nYMaxY = m_nYMinY+1;
	sprintf_s(szText, "%d", m_nYMaxY);
	SetDlgItemText(IDC_STATIC_Y_MAX, szText);

	DrawY();
	
	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinYMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMinY = m_nYMinY-pNMUpDown->iDelta;
	if (m_nYMinY < 0) m_nYMinY = 0;
	if (m_nYMinY >= m_nYMaxY) m_nYMinY = m_nYMaxY-1;
	sprintf_s(szText, "%d", m_nYMinY);
	SetDlgItemText(IDC_STATIC_Y_MIN, szText);

	DrawY();
	
	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinUMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMaxY = m_nUMaxY-pNMUpDown->iDelta;
	if (m_nUMaxY > 255) m_nUMaxY = 255;
	if (m_nUMaxY <= m_nUMinY) m_nUMaxY = m_nUMinY+1;
	sprintf_s(szText, "%d", m_nUMaxY);
	SetDlgItemText(IDC_STATIC_U_MAX, szText);

	DrawU();
	
	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinUMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMinY = m_nUMinY-pNMUpDown->iDelta;
	if (m_nUMinY < 0) m_nUMinY = 0;
	if (m_nUMinY >= m_nUMaxY) m_nUMinY = m_nUMaxY-1;
	sprintf_s(szText, "%d", m_nUMinY);
	SetDlgItemText(IDC_STATIC_U_MIN, szText);

	DrawU();

	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinVMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMaxY = m_nVMaxY-pNMUpDown->iDelta;
	if (m_nVMaxY > 255) m_nVMaxY = 255;
	if (m_nVMaxY <= m_nVMinY) m_nVMaxY = m_nVMinY+1;
	sprintf_s(szText, "%d", m_nVMaxY);
	SetDlgItemText(IDC_STATIC_V_MAX, szText);

	DrawV();

	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinVMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMinY = m_nVMinY-pNMUpDown->iDelta;
	if (m_nVMinY < 0) m_nVMinY = 0;
	if (m_nVMinY >= m_nVMaxY) m_nVMinY = m_nVMaxY-1;
	sprintf_s(szText, "%d", m_nVMinY);
	SetDlgItemText(IDC_STATIC_V_MIN, szText);

	DrawV();
	
	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinyYMinX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMinX = m_nYMinX-pNMUpDown->iDelta;
	if (m_nYMinX < m_nMinX) m_nYMinX = m_nMinX;
	if (m_nYMinX >= m_nYMaxX) m_nYMinX = m_nYMaxX-1;
	sprintf_s(szText, "%d", m_nYMinX);
	SetDlgItemText(IDC_STATIC_Y_MIN_X, szText);

	DrawY();

	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinyYMaxX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMaxX = m_nYMaxX-pNMUpDown->iDelta;
	if (m_nYMaxX > m_nMaxX) m_nYMaxX = m_nMaxX;
	if (m_nYMaxX <= m_nYMinX) m_nYMaxX = m_nYMinX+1;
	sprintf_s(szText, "%d", m_nYMaxX);
	SetDlgItemText(IDC_STATIC_Y_MAX_X, szText);

	DrawY();

	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinyUMinX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMinX = m_nUMinX-pNMUpDown->iDelta;
	if (m_nUMinX < m_nMinX) m_nUMinX = m_nMinX;
	if (m_nUMinX >= m_nUMaxX) m_nUMinX = m_nUMaxX-1;
	sprintf_s(szText, "%d", m_nUMinX);
	SetDlgItemText(IDC_STATIC_U_MIN_X, szText);

	DrawU();
	
	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinyUMaxX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMaxX = m_nUMaxX-pNMUpDown->iDelta;
	if (m_nUMaxX > m_nMaxX) m_nUMaxX = m_nMaxX;
	if (m_nUMaxX <= m_nUMinX) m_nUMaxX = m_nUMinX+1;
	sprintf_s(szText, "%d", m_nUMaxX);
	SetDlgItemText(IDC_STATIC_U_MAX_X, szText);

	DrawU();

	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinyVMinX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMinX = m_nVMinX-pNMUpDown->iDelta;
	if (m_nVMinX < m_nMinX) m_nVMinX = m_nMinX;
	if (m_nVMinX >= m_nVMaxX) m_nVMinX = m_nVMaxX-1;
	sprintf_s(szText, "%d", m_nVMinX);
	SetDlgItemText(IDC_STATIC_V_MIN_X, szText);

	DrawV();

	*pResult = 0;
}

void CDpyAnalyzeDlg::OnSpinyVMaxX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMaxX = m_nVMaxX-pNMUpDown->iDelta;
	if (m_nVMaxX > m_nMaxX) m_nVMaxX = m_nMaxX;
	if (m_nVMaxX <= m_nVMinX) m_nVMaxX = m_nVMinX+1;
	sprintf_s(szText, "%d", m_nVMaxX);
	SetDlgItemText(IDC_STATIC_V_MAX_X, szText);

	DrawV();
	
	*pResult = 0;
}

void CDpyAnalyzeDlg::OnMsgfilterRichedit(NMHDR* pNMHDR, LRESULT* pResult) 
{
	MSGFILTER *pMsgFilter = reinterpret_cast<MSGFILTER *>(pNMHDR);
	// TODO: The control will not send this notification unless you override the
	// CDialog::OnInitDialog() function to send the EM_SETEVENTMASK message
	// to the control with either the ENM_KEYEVENTS or ENM_MOUSEEVENTS flag 
	// ORed into the lParam mask.

	int i;
	
	
	if (pMsgFilter->wParam == MK_LBUTTON && pMsgFilter->msg == WM_LBUTTONDOWN)
	{
		COLORREF crStage[5] = {	RGB(0, 255, 255), RGB(255, 255, 0), RGB(0, 255, 0), RGB(255, 0, 255), RGB(255, 0, 0) };
		CRichEditCtrl* reStage[5];
		int nStage = -1; 

		for (i = 0; i < 5; i++)
		{
			reStage[i] = (CRichEditCtrl*)GetDlgItem(st_nStageCtrlID[i]);
			if (pMsgFilter->nmhdr.idFrom == st_nStageCtrlID[i]) nStage = i;
		}

		if (nStage >= 0)
		{
			m_bYCCStageShow[nStage] = !m_bYCCStageShow[nStage];
			reStage[nStage]->SetBackgroundColor(FALSE, m_bYCCStageShow[nStage]?crStage[nStage]:GetSysColor(COLOR_3DFACE));
			DrawY();
			DrawU();
			DrawV();
		}
	}
	else if (pMsgFilter->wParam == MK_RBUTTON && pMsgFilter->msg == WM_RBUTTONDOWN)
	{
		int nStage = -1; 

		for (i = 0; i < 5; i++)
		{
			if (pMsgFilter->nmhdr.idFrom == st_nStageCtrlID[i])
			{
				nStage = i;
				break;
			}
		}

		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		char szText[32];

		for (i = 0; i < 10; i++)
		{
			sprintf_s(szText, "Stage %d", i);
			SubMenu.AppendMenu(MF_STRING | (m_nYCCStageNum[nStage] == i?MFS_CHECKED:0), 100+i, szText);
		}

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

		if (nSelection >= 100)
		{
			char szText[32];
			m_nYCCStageNum[nStage] = nSelection-100;
			sprintf_s(szText, "Stage %d", m_nYCCStageNum[nStage]);
			SetDlgItemText(pMsgFilter->nmhdr.idFrom, szText);
			RenewStageTip();
		}
	}

	((CRichEditCtrl*)GetDlgItem(pMsgFilter->nmhdr.idFrom))->HideCaret();

	*pResult = 0;
}

LRESULT CDpyAnalyzeDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
/*
	switch(message)
	{
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_MBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MOUSEMOVE:
		{
			MSG msg;
			msg.hwnd=m_hWnd;
			msg.message=message;
			msg.wParam=wParam;
			msg.lParam=lParam;
			m_tt.RelayEvent(&msg);
		}
		break;
	default:
		break;
	}
*/
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDpyAnalyzeDlg::UpdateDpyData(int nIndex)
{
	int i, j, nCount, nMinX = m_nMinX, nMaxX = m_nMaxX;
	DPY_DATA *pDpyData = (DPY_DATA*)m_DpyDataList.GetAt(m_DpyDataList.FindIndex(nIndex));
	COLORYUVPT *ptYUV, *ptYUVNew;
	COLORRGB *ptRGB, *ptRGBNew;

	for (j = 0; j < 5; j++)
	{
		nCount = m_YCCStageList[j].GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			ptYUV = (COLORYUVPT*)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(i));
			ptRGB = (COLORRGB*)m_RGBStageList[j].GetAt(m_RGBStageList[j].FindIndex(i));
			m_YCCStageList[j].RemoveTail();
			m_RGBStageList[j].RemoveTail();
			free(ptYUV);
			free(ptRGB);
		}
	}

	for (i = 0; i < 5; i++)
	{
		for (int j = 0; j < pDpyData->YCCStageList[i].GetCount(); j++)
		{
			ptYUVNew = new COLORYUVPT;
			ptRGBNew = new COLORRGB;
			ptYUV = (COLORYUVPT *)(pDpyData->YCCStageList[i].GetAt(pDpyData->YCCStageList[i].FindIndex(j)));
			ptRGB = (COLORRGB *)(pDpyData->RGBStageList[i].GetAt(pDpyData->RGBStageList[i].FindIndex(j)));
			memcpy(ptYUVNew, ptYUV, sizeof(COLORYUVPT));
			memcpy(ptRGBNew, ptRGB, sizeof(COLORRGB));
			m_YCCStageList[i].AddTail(ptYUVNew);
			m_RGBStageList[i].AddTail(ptRGBNew);
		}
		m_nYCCStageNum[i] = pDpyData->nYCCStageNum[i];
	}

	for (i = 0; i < 5; i++)
	{
		if (pDpyData->bYCCStage[i])
		{
			ptYUV = (COLORYUVPT *)(pDpyData->YCCStageList[i].GetHead());
			m_nMinX = pDpyData->bDrawH?ptYUV->nx:ptYUV->ny;
			
			ptYUV = (COLORYUVPT *)(pDpyData->YCCStageList[i].GetTail());
			m_nMaxX = pDpyData->bDrawH?ptYUV->nx:ptYUV->ny;

			if (m_nMinX != nMinX || m_nMaxX != nMaxX)
			{
				m_nYMinX = m_nUMinX = m_nVMinX = m_nYMinXOrg = m_nUMinXOrg = m_nVMinXOrg = m_nMinX;
				m_nYMaxX = m_nUMaxX = m_nVMaxX = m_nYMaxXOrg = m_nUMaxXOrg = m_nVMaxXOrg = m_nMaxX;
			}
			break;
		}
	}

	SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);
	SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
	SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);
	SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
	SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);
	SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);

	char szText[32];
	sprintf_s(szText, "Stage %d", m_nYCCStageNum[0]);
	SetDlgItemText(IDC_RICHEDIT_YCC_STAGE_0, szText);
	sprintf_s(szText, "Stage %d", m_nYCCStageNum[1]);
	SetDlgItemText(IDC_RICHEDIT_YCC_STAGE_1, szText);
	sprintf_s(szText, "Stage %d", m_nYCCStageNum[2]);
	SetDlgItemText(IDC_RICHEDIT_YCC_STAGE_2, szText);
	sprintf_s(szText, "Stage %d", m_nYCCStageNum[3]);
	SetDlgItemText(IDC_RICHEDIT_YCC_STAGE_3, szText);
	sprintf_s(szText, "Stage %d", m_nYCCStageNum[4]);
	SetDlgItemText(IDC_RICHEDIT_YCC_STAGE_4, szText);

	DrawY();
	DrawU();
	DrawV();
}

void CDpyAnalyzeDlg::ReleaseGetData()
{
	// free List
	int i, j, k, nCount = 0;
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	
	for (j = 0; j < 5; j++)
	{
		nCount = m_YCCStageList[j].GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			ptYUV = (COLORYUVPT*)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(i));
			ptRGB = (COLORRGB*)m_RGBStageList[j].GetAt(m_RGBStageList[j].FindIndex(i));
			m_YCCStageList[j].RemoveTail();
			m_RGBStageList[j].RemoveTail();
			free(ptYUV);
			free(ptRGB);
		}
	}
	
	DPY_DATA *pDpyData;
	POSITION pos = m_DpyDataList.FindIndex(0);
	for (k = 0; k < m_DpyDataList.GetCount(); k++)
	{
		pDpyData = (DPY_DATA*)m_DpyDataList.GetNext(pos);
		
		for (j = 0; j < 5; j++)
		{
			nCount = pDpyData->YCCStageList[j].GetCount();
			for (i = nCount-1; i >= 0; i--)
			{
				ptYUV = (COLORYUVPT*)pDpyData->YCCStageList[j].GetAt(pDpyData->YCCStageList[j].FindIndex(i));
				ptRGB = (COLORRGB*)pDpyData->RGBStageList[j].GetAt(pDpyData->RGBStageList[j].FindIndex(i));
				pDpyData->YCCStageList[j].RemoveTail();
				pDpyData->RGBStageList[j].RemoveTail();
				free(ptYUV);
				free(ptRGB);
			}
		}
		
		free(pDpyData);
	}
	m_DpyDataList.RemoveAll();
}

void CDpyAnalyzeDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	UpdateData(TRUE);

	m_tooltip.DestroyWindow();
	if (::IsWindow(g_pVirtualPanelDlg->m_hWnd)) g_pVirtualPanelDlg->ShowWindow(SW_HIDE);
}

void CDpyAnalyzeDlg::SaveDpyData(BOOL bSaveAll)
{
	CFileDialog dlg(FALSE, "txt", "DpyData.txt", OFN_OVERWRITEPROMPT, "DPY Data Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		FILE *fp;

		char szFile[MAX_PATH];
		int i, j, k, nCount = 0;
		COLORYUVPT *ptYUV;
		COLORRGB *ptRGB;
		char szSatge[9][32] = { "Stage 0", "Stage 1", "Stage 2", "Stage 3", "Stage 4", "Stage 5", "Stage 6", "Stage 7", "Stage 8" };

		if (!bSaveAll)
		{
			
			sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
			fp = fopen(szFile, "w");
			if (fp == NULL) { AfxMessageBox("Open File Fail!"); return; }

			fprintf(fp, "\t\t%s%s%s%s%s%s%s%s%s%s\n", 
				m_bYCCStage[0]?szSatge[m_nYCCStageNum[0]]:"", m_bYCCStage[0]?"\t\t\t\t\t\t":"",
				m_bYCCStage[1]?szSatge[m_nYCCStageNum[1]]:"", m_bYCCStage[1]?"\t\t\t\t\t\t":"",
				m_bYCCStage[2]?szSatge[m_nYCCStageNum[2]]:"", m_bYCCStage[2]?"\t\t\t\t\t\t":"",
				m_bYCCStage[3]?szSatge[m_nYCCStageNum[3]]:"", m_bYCCStage[3]?"\t\t\t\t\t\t":"",
				m_bYCCStage[4]?szSatge[m_nYCCStageNum[4]]:"", m_bYCCStage[4]?"\t\t\t\t\t\t":"");

			for (j = 0; j < 5; j++)
			{
				if (!m_bYCCStage[j]) continue;
				nCount = m_YCCStageList[j].GetCount();
				break;
			}

			BOOL bFirst = TRUE;
			for (i = 0; i < nCount; i++)
			{
				if (i == 0)
				{
					for (j = 0; j < 5; j++)
					{
						if (!m_bYCCStage[j]) continue;
						if (bFirst)
						{
							fprintf(fp, "%s\t%s\tY\tU\tV\tR\tG\tB", m_bDrawH?"Horizontal":"Vertical", m_bDrawH?"Vertical":"Horizontal");
							bFirst = FALSE;
						}
						else
						{
							fprintf(fp, "\tY\tU\tV\tR\tG\tB");
						}
					}
					fprintf(fp, "\n");
				}

				bFirst = TRUE;
				for (j = 0; j < 5; j++)
				{
					if (!m_bYCCStage[j]) continue;
					ptYUV = (COLORYUVPT*)m_YCCStageList[j].GetAt(m_YCCStageList[j].FindIndex(i));
					ptRGB = (COLORRGB*)m_RGBStageList[j].GetAt(m_RGBStageList[j].FindIndex(i));

					if (bFirst)
					{
						fprintf(fp, "%d\t%d\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", ptYUV->nx, ptYUV->ny, ptYUV->crYUV.dY, ptYUV->crYUV.dU, ptYUV->crYUV.dV, ptRGB->dR, ptRGB->dG, ptRGB->dB);
						bFirst = FALSE;
					}
					else
					{
						fprintf(fp, "\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", ptYUV->crYUV.dY, ptYUV->crYUV.dU, ptYUV->crYUV.dV, ptRGB->dR, ptRGB->dG, ptRGB->dB);
					}
				}
				fprintf(fp, "\n");
			}
			fclose(fp);
		}
		else
		{
			CString szName = dlg.GetPathName();
			DPY_DATA *pDpyData;

			UINT nFile = m_DpyDataList.GetCount();
			POSITION pos = m_DpyDataList.FindIndex(0);
			for (k = 0; k < nFile; k++)
			{
				pDpyData = (DPY_DATA*)m_DpyDataList.GetNext(pos);
				sprintf_s(szFile, "%s%d.txt", (LPCTSTR)szName.Left(szName.Find(".txt")), k);

				fp = fopen(szFile, "w");
				if (fp == NULL) { AfxMessageBox("Open File Fail!"); return; }

				fprintf(fp, "\t\t%s%s%s%s%s%s%s%s%s%s\n", 
					pDpyData->bYCCStage[0]?szSatge[pDpyData->nYCCStageNum[0]]:"", pDpyData->bYCCStage[0]?"\t\t\t\t\t\t":"",
					pDpyData->bYCCStage[1]?szSatge[pDpyData->nYCCStageNum[1]]:"", pDpyData->bYCCStage[1]?"\t\t\t\t\t\t":"",
					pDpyData->bYCCStage[2]?szSatge[pDpyData->nYCCStageNum[2]]:"", pDpyData->bYCCStage[2]?"\t\t\t\t\t\t":"",
					pDpyData->bYCCStage[3]?szSatge[pDpyData->nYCCStageNum[3]]:"", pDpyData->bYCCStage[3]?"\t\t\t\t\t\t":"",
					pDpyData->bYCCStage[4]?szSatge[pDpyData->nYCCStageNum[4]]:"", pDpyData->bYCCStage[4]?"\t\t\t\t\t\t":"");

				for (j = 0; j < 5; j++)
				{
					if (!pDpyData->bYCCStage[j]) continue;
					nCount = pDpyData->YCCStageList[j].GetCount();
					break;
				}

				BOOL bFirst = TRUE;
				for (i = 0; i < nCount; i++)
				{
					if (i == 0)
					{
						for (j = 0; j < 5; j++)
						{
							if (!pDpyData->bYCCStage[j]) continue;
							if (bFirst)
							{
								fprintf(fp, "%s\t%s\tY\tU\tV\tR\tG\tB", pDpyData->bDrawH?"Horizontal":"Vertical", pDpyData->bDrawH?"Vertical":"Horizontal");
								bFirst = FALSE;
							}
							else
							{
								fprintf(fp, "\tY\tU\tV\tR\tG\tB");
							}
						}
						fprintf(fp, "\n");
					}

					bFirst = TRUE;
					for (j = 0; j < 5; j++)
					{
						if (!pDpyData->bYCCStage[j]) continue;
						ptYUV = (COLORYUVPT*)pDpyData->YCCStageList[j].GetAt(pDpyData->YCCStageList[j].FindIndex(i));
						ptRGB = (COLORRGB*)pDpyData->RGBStageList[j].GetAt(pDpyData->RGBStageList[j].FindIndex(i));
						if (bFirst)
						{
							fprintf(fp, "%d\t%d\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", ptYUV->nx, ptYUV->ny, ptYUV->crYUV.dY, ptYUV->crYUV.dU, ptYUV->crYUV.dV, ptRGB->dR, ptRGB->dG, ptRGB->dB);
							bFirst = FALSE;
						}
						else
						{
							fprintf(fp, "\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", ptYUV->crYUV.dY, ptYUV->crYUV.dU, ptYUV->crYUV.dV, ptRGB->dR, ptRGB->dG, ptRGB->dB);
						}
					}
					fprintf(fp, "\n");
				}
				fclose(fp);
			}

		}
	}
}

void CDpyAnalyzeDlg::OnVirtualPanel() 
{
	g_pVirtualPanelDlg->ShowWindow(!g_pVirtualPanelDlg->IsWindowVisible());
	g_pVirtualPanelDlg->EnableBorder(g_pVirtualPanelDlg->IsWindowVisible());
}

void CALLBACK CDpyAnalyzeDlg::GetDataCall(CWnd* pParentWnd)
{
	CDpyAnalyzeDlg* pThis = (CDpyAnalyzeDlg*)pParentWnd;
	pThis->GetData();
}
