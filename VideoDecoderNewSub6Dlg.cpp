// VideoDecoderNewSub6Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub6Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub6Dlg dialog


CVideoDecoderNewSub6Dlg::CVideoDecoderNewSub6Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub6Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub6Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderNewSub6Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub6Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub6Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub6Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub6Dlg message handlers

void CVideoDecoderNewSub6Dlg::SetNewMode(BYTE newModeOpt)
{
	int curTiming = g_pVideoDecoder->m_nIDTiming;
	N443PAL60_ADJUST *pN443PAL60Adj = &g_pVideoDecoder->m_svdBase.timing[curTiming].N443PAL60Adjust;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode;
	BYTE value = 0;

	if (newModeOpt)//enable
	{
		value = (curTiming == CVD2_AV_PQ_NTSC443 || (curTiming == CVD2_END_TIME_IN+CURRENT_GET && pDebugMode->debug_color_sys == COLOR_SYS_NTSC443)) ? 0xb0 : 0xf0;
	}
	UpdateValue(IDC_RADIO_N443PAL60_NEWMODE_DISABLE, value);
	UpdateUI();
}

BOOL CVideoDecoderNewSub6Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_N443PAL60_NEWMODE_DISABLE)
		{
			SetNewMode(0);
		}
		else if (nCtrlID == IDC_RADIO_N443PAL60_NEWMODE_ENABLE)
		{
			SetNewMode(1);
		}
		break;
	case EN_CHANGE:
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub6Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub6Dlg::UpdateValue(int nIDC, BYTE value)
{
	g_pVideoDecoder->InvalidateOriginalData();
	N443PAL60_ADJUST *pN443PAL60Adj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].N443PAL60Adjust;

	switch(nIDC)
	{
	case IDC_RADIO_N443PAL60_NEWMODE_DISABLE:
		pN443PAL60Adj->new_mode_value = value;
		break;
	case IDC_SCROLLBAR_N443PAL60_COLOR_VAR_TH:
		pN443PAL60Adj->color_var_threshold = value;
		break;
	default:
		return FALSE;
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nIDC, 0);
	}

	return TRUE;
}

void CVideoDecoderNewSub6Dlg::SetValue(int nIDC, int nItem)
{
	N443PAL60_ADJUST *pN443PAL60Adj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].N443PAL60Adjust;

	if (nIDC == IDC_RADIO_N443PAL60_NEWMODE_DISABLE || nItem == ITEM_ALL)
	{
		//g_CFrmConnect->WriteRegByAddr(N443PAL60_NEW_MODE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(N443PAL60_NEW_MODE_ADDR, 0, 7)+pN443PAL60Adj->new_mode_value);
	}
	if (nIDC == IDC_SCROLLBAR_N443PAL60_COLOR_VAR_TH || nItem == ITEM_ALL)
	{
		//g_CFrmConnect->WriteRegByAddr(N443PAL60_COLOR_VAR_THRESHOLD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(N443PAL60_COLOR_VAR_THRESHOLD_ADDR, 0, 7)+pN443PAL60Adj->color_var_threshold);
	}
}

void CVideoDecoderNewSub6Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int nIDC = pScrollBar->GetDlgCtrlID();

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
			break;
	}
	pScrollBar->SetScrollPos(iPos);

	if (UpdateValue(nIDC, pScrollBar->GetScrollPos()))
	{
		UpdateUI();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderNewSub6Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_N443PAL60_COLOR_VAR_TH))->SetScrollRange(0, 255, TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub6Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	int curTiming = g_pVideoDecoder->m_nIDTiming;
	N443PAL60_ADJUST *pN443PAL60Adj = &g_pVideoDecoder->m_svdBase.timing[curTiming].N443PAL60Adjust;
	BYTE colorSys = g_pVideoDecoder->GetColorSys();
	BYTE new_mode_option = 0;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_N443PAL60_COLOR_VAR_TH))->SetScrollPos(pN443PAL60Adj->color_var_threshold, TRUE);
	SetDlgItemInt(IDC_EDIT_N443PAL60_COLOR_VAR_TH, pN443PAL60Adj->color_var_threshold, FALSE);

	if (curTiming == CVD2_AV_PQ_NTSC443 || (curTiming == CVD2_END_TIME_IN+CURRENT_GET && colorSys == COLOR_SYS_NTSC443))
		new_mode_option = (pN443PAL60Adj->new_mode_value == 0xb0) ? 1 : 0;
	else if (curTiming == CVD2_AV_PQ_PAL60 || (curTiming == CVD2_END_TIME_IN+CURRENT_GET && colorSys == COLOR_SYS_PAL60))
		new_mode_option = (pN443PAL60Adj->new_mode_value == 0xf0) ? 1 : 0;
	((CButton*)GetDlgItem(IDC_RADIO_N443PAL60_NEWMODE_DISABLE))->SetCheck(new_mode_option == 0);
	((CButton*)GetDlgItem(IDC_RADIO_N443PAL60_NEWMODE_ENABLE))->SetCheck(new_mode_option == 1);

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}


