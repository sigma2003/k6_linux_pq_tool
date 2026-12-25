// VideoDecoderChromaEnhance.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderChromaEnhance.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CVideoDecoderDlg *g_pVideoDecoder;
extern CFrmConnect* g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderChromaEnhance dialog


CVideoDecoderChromaEnhance::CVideoDecoderChromaEnhance(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderChromaEnhance::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderChromaEnhance)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	AngleLevel_xMin = -10;
	AngleLevel_yMin = -10;
	AngleLevel_xMax = 270;
	AngleLevel_yMax = 270;

	Adaptive_Chroma_Sharpness_Prinary_xMin = -10;
	Adaptive_Chroma_Sharpness_Prinary_yMin = -1; 
	Adaptive_Chroma_Sharpness_Prinary_xMax = 100;
	Adaptive_Chroma_Sharpness_Prinary_yMax = 8;

	Adaptive_Chroma_Sharpness_Secondary_xMin = -10;
	Adaptive_Chroma_Sharpness_Secondary_yMin = -30; 
	Adaptive_Chroma_Sharpness_Secondary_xMax = 100;
	Adaptive_Chroma_Sharpness_Secondary_yMax = 260;
}


void CVideoDecoderChromaEnhance::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderChromaEnhance)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderChromaEnhance, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderChromaEnhance)
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderChromaEnhance message handlers

void CVideoDecoderChromaEnhance::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		UpdateUI(pScrollBar->GetDlgCtrlID(), 0);
	}
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderChromaEnhance::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;

	((CComboBox*)GetDlgItem(IDC_COMBO_ADAPTIVE_CHROMA_SHARPNESS_MODE_2))->SetCurSel(pChromaEnhance->Adaptive_Chroma_Sharpness_Mode2);

	GetDlgItem(IDC_FRAME_ANGLE_LEVEL)->GetWindowRect(&m_Rect_Angle_Level);
	this->ScreenToClient(&m_Rect_Angle_Level);
	GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY)->GetWindowRect(&m_Rect_Adaptive_Chroma_Sharpness_Cb_Primary);
	this->ScreenToClient(&m_Rect_Adaptive_Chroma_Sharpness_Cb_Primary);
	GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY)->GetWindowRect(&m_Rect_Adaptive_Chroma_Sharpness_Cb_Secondary);
	this->ScreenToClient(&m_Rect_Adaptive_Chroma_Sharpness_Cb_Secondary);
	GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY)->GetWindowRect(&m_Rect_Adaptive_Chroma_Sharpness_Cr_Primary);
	this->ScreenToClient(&m_Rect_Adaptive_Chroma_Sharpness_Cr_Primary);
	GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY)->GetWindowRect(&m_Rect_Adaptive_Chroma_Sharpness_Cr_Secondary);
	this->ScreenToClient(&m_Rect_Adaptive_Chroma_Sharpness_Cr_Secondary);
	GetDlgItem(IDC_FRAME_STATUS_L)->GetWindowRect(&m_Rect_Status_L);
	this->ScreenToClient(&m_Rect_Status_L);
	m_bMouseDown = FALSE;

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V))->SetScrollRange(0, 255, TRUE);

	if(g_nChipID >= CHIP_ID_8503)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI))->SetScrollRange(0, 63, TRUE);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC))->SetScrollRange(0, 15, TRUE);
		LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri, 0, 63);
		LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec, 0, 15);
			
	}
	else
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI))->SetScrollRange(0, 255, TRUE);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC))->SetScrollRange(0, 255, TRUE);
		LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri, 0, 255);
		LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec, 0, 255);
	}
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH))->SetScrollRange(0, 15, TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



BOOL CVideoDecoderChromaEnhance::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;

	switch (wNotify)
	{
	case BN_CLICKED:
			if (nCtrlID == 1)// Escape empty screen issue while cursor on EDIT/COMBO control
				return TRUE;
		
			if (nCtrlID == IDC_CHECK_FALSE_COLOR_ELIMINATE_DEBUG || nCtrlID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_ENABLE || nCtrlID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_0 || nCtrlID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_1
				|| nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1 || nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2 ||nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S
				|| nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T || nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S || nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T
				|| nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S || nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T ||  nCtrlID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H
				|| nCtrlID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V || nCtrlID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI ||nCtrlID ==  IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC
				|| nCtrlID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH || nCtrlID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_SWAP)
			{
				UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
			}

			if (nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1 || nCtrlID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2)
			{
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
			}

		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
			
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_1:
				pChromaEnhance->False_Color_Eliminate_Th_1 = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_1);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Th_1);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Th_1, 0, 255);
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
				break;
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_2:
				pChromaEnhance->False_Color_Eliminate_Th_2 = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_2);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Th_2);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Th_2, pChromaEnhance->False_Color_Eliminate_Th_1, 255);
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
				break;
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_S:
				pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_S);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S, 0, 255);
				break;	
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_T:
				pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_T);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T, 0, 255);
				break;	
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_S:
				pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_S);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S, 0, 255);
				break;	
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_T:
				pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_T);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T, 0, 255);
				break;
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_S:
				pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_S);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S, 0, 255);
				break;	
			case IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_T:
				pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_T);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T);
				LIMIT_RANGE(pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T, 0, 255);
				break;
			case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H:
				pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H = GetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H);
				LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H, 0, 255);
				break;
			case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V:
				pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V = GetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V);
				LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V, 0, 255);
				break;
			case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI:
				pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri = GetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri);
				if(g_nChipID >= CHIP_ID_8503)
				{
					LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri, 0, 63);
				}
				else
				{
					LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri, 0, 255);
				}
				break;
			case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC:
				pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec = GetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec);
				if(g_nChipID >= CHIP_ID_8503)
				{
					LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec, 0, 15);
				}
				else
				{
					LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec, 0, 255);
				}
				break;	
			case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_WIDTH:
				pChromaEnhance->Adaptive_Chroma_Sharpness_Width = GetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_WIDTH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Width);
				LIMIT_RANGE(pChromaEnhance->Adaptive_Chroma_Sharpness_Width, 0, 15);
				break;	
		}
		
		if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
		{
			SetValue(nCtrlID, 0);
		}
		break;
	case CBN_SELCHANGE:
		if(nCtrlID == IDC_COMBO_ADAPTIVE_CHROMA_SHARPNESS_MODE_2)
		{			
			UpdateValue(nCtrlID, ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel());
		}
		break;
		
	default:
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}




void CVideoDecoderChromaEnhance::UpdateUI(int nID, int nItem)
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	UINT i21CValue= 0;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1 ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_1 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Th_1, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_1, pChromaEnhance->False_Color_Eliminate_Th_1, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2 ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_2 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Th_2, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_2, pChromaEnhance->False_Color_Eliminate_Th_2, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_S || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_S, pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_T || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_T, pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_S || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_S, pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_T || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_T, pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_S || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_S, pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S, FALSE);
	}

	if (nID == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T ||  nID == IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_T || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T))->SetScrollPos(pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T, TRUE);
		SetDlgItemInt(IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_T, pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T, FALSE);
	}

	if (nID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H ||  nID == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H, TRUE);
		SetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H, pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H, FALSE);
	}

	if (nID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V ||  nID == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V, TRUE);
		SetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V, pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V, FALSE);
	}

	if (nID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI ||  nID == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri, TRUE);
		SetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI, pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri, FALSE);
	}

	if (nID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC ||  nID == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec, TRUE);
		SetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC, pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec, FALSE);
	}

	if (nID == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH ||  nID == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_WIDTH || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH))->SetScrollPos(pChromaEnhance->Adaptive_Chroma_Sharpness_Width, TRUE);
		SetDlgItemInt(IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_WIDTH, pChromaEnhance->Adaptive_Chroma_Sharpness_Width, FALSE);
	}

	
	if (nID == IDC_CHECK_FALSE_COLOR_ELIMINATE_DEBUG || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_FALSE_COLOR_ELIMINATE_DEBUG))->SetCheck((pChromaEnhance->False_Color_Eliminate_Debug));
	}
	
	if (nID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_ENABLE || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_ENABLE))->SetCheck((pChromaEnhance->Adaptive_Chroma_Sharpness_En));
	}

	if (nID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_0 || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_0))->SetCheck((pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_0));
	}

	if (nID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_1 || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_1))->SetCheck((pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_1));
	}

	if (nID == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_SWAP || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_SWAP))->SetCheck((pChromaEnhance->Adaptive_Chroma_Sharpness_Swap));
	}

	if (nID == IDC_EDIT_CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C || nItem == ID_ALL)
	{
		if (g_CFrmConnect->m_bTvConnect)
		{
			i21CValue =  g_CFrmConnect->ReadByteByAddr(HROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C_STATUS_ADDR);
		}
		SetDlgItemInt(IDC_EDIT_CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C, i21CValue, FALSE);
	}

	if (nID == IDC_FRAME_ANGLE_LEVEL || nItem == ID_ALL)
	{
		Draw_Angle_Level_Curve();
	}

	if (nID == IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY || nItem == ID_ALL)
	{
		Draw_Adaptive_Chroma_Sharpness_Cb_Primary_Curve();
	}

	if (nID == IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY || nItem == ID_ALL)
	{
		Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_Curve();
	}

	if (nID == IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY || nItem == ID_ALL)
	{
		Draw_Adaptive_Chroma_Sharpness_Cr_Primary_Curve();
	}

	if (nID == IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY || nItem == ID_ALL)
	{
		Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_Curve();
	}

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;

}
BOOL CVideoDecoderChromaEnhance::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}


void CVideoDecoderChromaEnhance::Set_Value_AngleLevel(int nItem)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	UINT tempValue = 0;

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_1_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[0]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_2_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[1]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_3_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[2]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_4_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[3]);
	}
}

void CVideoDecoderChromaEnhance::Set_Value_AdaptiveChromaSharpness_Cb_Primary(int nItem)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	int Cb_Pri_1 = pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0] + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1]<<3) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2] & 0x3)<<6);
	int Cb_Pri_2 = ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2]&0x4)>>2) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3]<<1) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5]<<4) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6]&0x1) <<7);
	int Cb_Pri_3 = ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6]&0x6)>>1) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7]<<2) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8] <<5);


	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[0]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[1]<<4));
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[2]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[3]<<4));
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[5]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[6]<<4));
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[7]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[8]<<4));
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR, Cb_Pri_1);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR, Cb_Pri_2);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR, Cb_Pri_3);
		}
		g_CFrmConnect->WriteByteByAddr(COLOR_CR_FIRST_ADDR, (g_CFrmConnect->ReadByteByAddr(COLOR_CR_FIRST_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[4]);
	}
}

void CVideoDecoderChromaEnhance::Set_Value_AdaptiveChromaSharpness_Cb_Secondary(int nItem)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_1_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[0]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_2_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[1]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_3_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[2]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_4_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[3]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_5_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[5]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_6_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[6]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_7_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[7]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_8_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[8]);
		g_CFrmConnect->WriteByteByAddr(COLOR_CR_SECOND_ADDR2, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[4]);
	}
}

void CVideoDecoderChromaEnhance::Set_Value_AdaptiveChromaSharpness_Cr_Primary(int nItem)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	int Cr_Pri_1 = pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0] + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1]<<3) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2] & 0x3)<<6);
	int Cr_Pri_2 = ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2]&0x4)>>2) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3]<<1) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5]<<4) + ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6]&0x1) <<7);
	int Cr_Pri_3 = ((pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6]&0x6)>>1) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7]<<2) + (pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8] <<5);


	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[0]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[1]<<4));
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[2]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[3]<<4));
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[5]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[6]<<4));
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[7]);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR)&0x8f)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[8]<<4));
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_1_ADDR, Cr_Pri_1);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR, Cr_Pri_2);
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR, Cr_Pri_3);
		}
		g_CFrmConnect->WriteByteByAddr(COLOR_CB_FIRST_ADDR, (g_CFrmConnect->ReadByteByAddr(COLOR_CB_FIRST_ADDR)&0xf8)+pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[4]);
	}
}

void CVideoDecoderChromaEnhance::Set_Value_AdaptiveChromaSharpness_Cr_Secondary(int nItem)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_1_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[0]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_2_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[1]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_3_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[2]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_4_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[3]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_5_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[5]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_6_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[6]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_7_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[7]);
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_8_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[8]);
		g_CFrmConnect->WriteByteByAddr(COLOR_CB_SECOND_ADDR2, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[4]);
	}
}

void CVideoDecoderChromaEnhance::MovePoint(BYTE bFrameId, CPoint point)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;

	if(bFrameId == FRAME_ANGLE_LEVEL)
	{
		CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_ANGLE_LEVEL));
		calcDC.SetCoord(AngleLevel_xMin, AngleLevel_yMin, AngleLevel_xMax, AngleLevel_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int maxvalue = 255;		

		if (m_bMouseDown)
		{
			pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
			if(pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[m_nPtSel]>maxvalue) pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[m_nPtSel]=maxvalue;
			
			UpdateUI(IDC_FRAME_ANGLE_LEVEL, 0);
			Set_Value_AngleLevel(FALSE);
			
		}
	}
	else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY)
	{
		CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY));
		calcDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int maxvalue = 7;		

		if (m_bMouseDown)
		{
			pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
			if(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[m_nPtSel]>maxvalue) pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[m_nPtSel]=maxvalue;
			
			UpdateUI(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY, 0);
			Set_Value_AdaptiveChromaSharpness_Cb_Primary(FALSE);
		}
	}
	else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY)
	{
		CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY));
		calcDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int maxvalue = 255;		

		if (m_bMouseDown)
		{
			pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
			if(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[m_nPtSel]>maxvalue) pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[m_nPtSel]=maxvalue;

			UpdateUI(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY, 0);
			Set_Value_AdaptiveChromaSharpness_Cb_Secondary(FALSE);
		}
	}
	else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY)
	{
		CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY));
		calcDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int maxvalue = 7;		

		if (m_bMouseDown)
		{		
			pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
			if(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[m_nPtSel]>maxvalue) pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[m_nPtSel]=maxvalue;

			UpdateUI(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY, 0);
			Set_Value_AdaptiveChromaSharpness_Cr_Primary(FALSE);
		}
	}
	else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY)
	{
		CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY));
		calcDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int maxvalue = 255;		

		if (m_bMouseDown)
		{
			pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
			if(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[m_nPtSel]>maxvalue) pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[m_nPtSel]=maxvalue;
			UpdateUI(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY, 0);
			Set_Value_AdaptiveChromaSharpness_Cr_Secondary(FALSE);
		}
	}
	

		
}


void CVideoDecoderChromaEnhance::SelectPt(BYTE bFrameId, CPoint point)
{
	int iFrameIDC;
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;

	if(bFrameId == FRAME_ANGLE_LEVEL)
	{
		CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_ANGLE_LEVEL));
		calcDC.SetCoord(AngleLevel_xMin, AngleLevel_yMin, AngleLevel_xMax, AngleLevel_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int dTolerance = 10;
	
		int i;
		for (i = 0; i < 5; i++)
		{
			if (abs(((i+1)*50)-dpoint.x)<dTolerance && abs(pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i]-dpoint.y)<dTolerance)
			{
				m_nPtSel = i;
				m_bMouseDown = TRUE;
				break;
			}
		}
	}
	else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY || bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY)
	{
		if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY)
		{
			iFrameIDC = IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY;
		}
		else
		{
			iFrameIDC = IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY;
		}
		CCalcDCValue calcDC(GetDlgItem(iFrameIDC));
		calcDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int dTolerance = 5;
		
		int i;
		for (i = 0; i < 10; i++)
		{
			if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY)
			{
				if (abs(((i+1)*9)-dpoint.x)<dTolerance && abs(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i]-dpoint.y)<dTolerance)
				{
					m_nPtSel = i;
					m_bMouseDown = TRUE;
					break;
				}
			}
			else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY)
			{
				if (abs(((i+1)*9)-dpoint.x)<dTolerance && abs(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i]-dpoint.y)<dTolerance)
				{
					m_nPtSel = i;
					m_bMouseDown = TRUE;
					break;
				}
			}
		}
	}
	else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY || bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY)
	{
		if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY)
		{
			iFrameIDC = IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY;
		}
		else
		{
			iFrameIDC = IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY;
		}
		CCalcDCValue calcDC(GetDlgItem(iFrameIDC));
		calcDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		int dTolerance = 5;
		
		int i;
		for (i = 0; i < 10; i++)
		{
			if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY)
			{
				if (abs(((i+1)*9)-dpoint.x)<dTolerance && abs(pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i]-dpoint.y)<dTolerance)
				{
					m_nPtSel = i;
					m_bMouseDown = TRUE;
					break;
				}
			}
			else if(bFrameId == FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY)
			{
				if (abs(((i+1)*9)-dpoint.x)<dTolerance && abs(pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i]-dpoint.y)<dTolerance)
				{
					m_nPtSel = i;
					m_bMouseDown = TRUE;
					break;
				}
			}
		}
	}
	
}

void CVideoDecoderChromaEnhance::OnMouseMove(UINT nFlags, CPoint point) 
{
	BYTE bFrameId = FRAME_ANGLE_LEVEL;
	if (m_Rect_Angle_Level.PtInRect(point))
	{
		bFrameId = FRAME_ANGLE_LEVEL;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cb_Primary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cb_Secondary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cr_Primary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cr_Secondary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY;
	}
	MovePoint(bFrameId, point);	
	
	CDialog::OnMouseMove(nFlags, point);
}

void CVideoDecoderChromaEnhance::OnLButtonDown(UINT nFlags, CPoint point) 
{
	BYTE bFrameId = FRAME_ANGLE_LEVEL;
	if (m_Rect_Angle_Level.PtInRect(point))
	{
		bFrameId = FRAME_ANGLE_LEVEL;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cb_Primary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cb_Secondary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cr_Primary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY;
	}
	else if(m_Rect_Adaptive_Chroma_Sharpness_Cr_Secondary.PtInRect(point))
	{
		bFrameId = FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY;
	}
	
	SelectPt(bFrameId, point);
	CDialog::OnLButtonDown(nFlags, point);
}

void CVideoDecoderChromaEnhance::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDown = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}


void CVideoDecoderChromaEnhance::Draw_Angle_Level_BG(CMemDCEx &MemDC)
{
	
	CRect rectText;
	MemDC.SetCoord(AngleLevel_xMin, AngleLevel_yMin, AngleLevel_xMax, AngleLevel_yMax);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 0, 250, PS_SOLID, 2, RGB(96,96,96));
	MemDC.DrawValueColorLine(0, 0, 250, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;
	for(i=0;i<=255;i+=50)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 255, PS_SOLID, 2, RGB(96,96,96));
		
	}
	MemDC.DrawValueColorLine( 0,255,  250, 255, PS_SOLID, 2, RGB(96,96,96));	
}

void CVideoDecoderChromaEnhance::Draw_Angle_Level_Curve()
{
	int i;
	CString strText;
	CPoint pt;
	char szText_x[100];
	CRect rectText;
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_ANGLE_LEVEL));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(AngleLevel_xMin, AngleLevel_yMin, AngleLevel_xMax, AngleLevel_yMax);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	Draw_Angle_Level_BG(MemDC);
	
	for (i = 0; i <=4; i++)
	{
		if(i<4) //not show last point 
			MemDC.EllipseValueEx((i+1)*50, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);

		if(i==0)
		{
			MemDC.DrawValueColorLine(0, 0, (i+1)*50, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		if(i) 
		{
			MemDC.DrawValueColorLine(i*50, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i-1], (i+1)*50, pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i], PS_SOLID, 2, RGB(0,120,120));
		}

		switch(i)
		{
		case 0:
			sprintf(szText_x, "55c");
			break;
		case 1:
			sprintf(szText_x, "55d");
			break;
		case 2:
			sprintf(szText_x, "55e");
			break;
		case 3:
			sprintf(szText_x, "55f");
			break;
		}
		if(i<4) //not show last point 
		{
			//text	
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*50-32), -22+pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i]), MemDC.ValueToPoint(((i+1)*50+1)+20, 10+pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i]+20));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf(szText_x, "%d",pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i]);

			rectText.SetRect(MemDC.ValueToPoint(((i+1)*50-20), -20+pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i]), MemDC.ValueToPoint(((i+1)*50+20), pChromaEnhance->Adaptive_Chroma_Sharpness_Angle_Level[i]+60));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		}
		
	}//for
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cb_Primary_BG(CMemDCEx &MemDC)
{
	CRect rectText;
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 90, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;

	for(i=0;i<100;i+=9)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 7, PS_SOLID, 2, RGB(96,96,96));
		
	}
	MemDC.DrawValueColorLine( 0,7,  90, 7, PS_SOLID, 2, RGB(96,96,96));	
}


void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cb_Primary_Curve()
{
	int i;
	CString strText;
	CPoint pt;
	char szText_x[100];
	CRect rectText;
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	Draw_Adaptive_Chroma_Sharpness_Cb_Primary_BG(MemDC);
	
	for (i = 0; i<=9; i++)
	{
		if(i<9) //not show last point 
			MemDC.EllipseValueEx((i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		
		if(i==0)
		{
			MemDC.DrawValueColorLine(0, 0, (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		if(i) 
		{
			MemDC.DrawValueColorLine(i*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i-1], (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		switch(i)
		{
		case 0:
			sprintf(szText_x, "a");
			break;
		case 1:
			sprintf(szText_x, "b");
			break;
		case 2:
			sprintf(szText_x, "c");
			break;
		case 3:
			sprintf(szText_x, "d");
			break;	
		case 4:
			sprintf(szText_x, "e");
			break;
		case 5:
			sprintf(szText_x, "f");
			break;
		case 6:
			sprintf(szText_x, "g");
			break;
		case 7:
			sprintf(szText_x, "h");
			break;
		case 8:
			sprintf(szText_x, "i");
			break;	
		case 9:
			sprintf(szText_x, "j");
			break;
			
		}
		if(i<9) //not show last point 
		{
			//text	
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-5), pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i]-5), MemDC.ValueToPoint(((i+1)*9+5), pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i]+5));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf(szText_x, "%d",pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i]);

			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-2), pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i]), MemDC.ValueToPoint(((i+1)*9+3), pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Primary[i]+1));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		}
	
	}//for
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_BG(CMemDCEx &MemDC)
{
	CRect rectText;
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 90, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;

	for(i=0;i<100;i+=9)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 255, PS_SOLID, 2, RGB(96,96,96));
		
	}
	MemDC.DrawValueColorLine( 0,255,  90, 255, PS_SOLID, 2, RGB(96,96,96));	
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_Curve()
{
	
//	if (m_bPreventDraw) return;
	int i;
	CString strText;
	CPoint pt;
	char szText_x[100];
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	CRect rectText;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_BG(MemDC);
	
	for (i = 0; i<=9; i++)
	{
		if(i<9) //not show last point 
			MemDC.EllipseValueEx((i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		
		if(i==0)
		{
			MemDC.DrawValueColorLine(0, 0, (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		if(i) 
		{
			MemDC.DrawValueColorLine(i*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i-1], (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		switch(i)
		{
		case 0:
			sprintf(szText_x, "54b");
			break;
		case 1:
			sprintf(szText_x, "54c");
			break;
		case 2:
			sprintf(szText_x, "54d");
			break;
		case 3:
			sprintf(szText_x, "54e");
			break;
		case 4:
			sprintf(szText_x, "1C4");
			break;	
		case 5:
			sprintf(szText_x, "54f");
			break;
		case 6:
			sprintf(szText_x, "550");
			break;
		case 7:
			sprintf(szText_x, "551");
			break;
		case 8:
			sprintf(szText_x, "552");
			break;	
			
		}
		if(i<9) //not show last point 
		{
			//text	
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-5), -24), MemDC.ValueToPoint(((i+1)*9+5), -4));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf(szText_x, "%d",pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i]);

			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-7), pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i]+9), MemDC.ValueToPoint(((i+1)*9+3), pChromaEnhance->Adaptive_Chroma_Sharpness_Cb_Secondary[i]+30));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		}
		
	}//for
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cr_Primary_BG(CMemDCEx &MemDC)
{
	CRect rectText;
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 90, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;

	for(i=0;i<100;i+=9)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 7, PS_SOLID, 2, RGB(96,96,96));
		
	}
	MemDC.DrawValueColorLine( 0,7,  90, 7, PS_SOLID, 2, RGB(96,96,96));
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cr_Primary_Curve()
{
	
//	if (m_bPreventDraw) return;
	int i;
	CString strText;
	CPoint pt;
	char szText_x[100];
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	CRect rectText;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	Draw_Adaptive_Chroma_Sharpness_Cr_Primary_BG(MemDC);
	
	for (i = 0; i<=9; i++)
	{
		if(i<9) //not show last point 
			MemDC.EllipseValueEx((i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		
		if(i==0)
		{
			MemDC.DrawValueColorLine(0, 0, (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		if(i) 
		{
			MemDC.DrawValueColorLine(i*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i-1], (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		switch(i)
		{
		case 0:
			sprintf(szText_x, "a");
			break;
		case 1:
			sprintf(szText_x, "b");
			break;
		case 2:
			sprintf(szText_x, "c");
			break;
		case 3:
			sprintf(szText_x, "d");
			break;
		case 4:
			sprintf(szText_x, "e");
			break;
		case 5:
			sprintf(szText_x, "f");
			break;
		case 6:
			sprintf(szText_x, "g");
			break;
		case 7:
			sprintf(szText_x, "h");
			break;
		case 8:
			sprintf(szText_x, "i");
			break;
		case 9:
			sprintf(szText_x, "j");
			break;	
			
		}
		if(i<9) //not show last point 
		{
			//text	
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-5), pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i]-5), MemDC.ValueToPoint(((i+1)*9+5), pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i]+5));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf(szText_x, "%d",pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i]);

			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-2), pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i]), MemDC.ValueToPoint(((i+1)*9+3), pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Primary[i]+1));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		}
		
	}//for
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_BG(CMemDCEx &MemDC)
{
	CRect rectText;
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 90, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;

	for(i=0;i<100;i+=9)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 255, PS_SOLID, 2, RGB(96,96,96));
		
	}
	MemDC.DrawValueColorLine( 0,255,  90, 255, PS_SOLID, 2, RGB(96,96,96));	
}

void CVideoDecoderChromaEnhance::Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_Curve()
{
	
//	if (m_bPreventDraw) return;
	int i;
	CString strText;
	CPoint pt;
	char szText_x[100];
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	CRect rectText;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_BG(MemDC);
	
	for (i = 0; i<=9; i++)
	{
		if(i<9) //not show last point 
			MemDC.EllipseValueEx((i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		
		if(i==0)
		{
			MemDC.DrawValueColorLine(0, 0, (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		if(i) 
		{
			MemDC.DrawValueColorLine(i*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i-1], (i+1)*9, pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i], PS_SOLID, 2, RGB(0,120,120));
		}
		
		switch(i)
		{
		case 0:
			sprintf(szText_x, "553");
			break;
		case 1:
			sprintf(szText_x, "554");
			break;
		case 2:
			sprintf(szText_x, "555");
			break;
		case 3:
			sprintf(szText_x, "556");
			break;
		case 4:
			sprintf(szText_x, "171");
			break;	
		case 5:
			sprintf(szText_x, "557");
			break;
		case 6:
			sprintf(szText_x, "558");
			break;
		case 7:
			sprintf(szText_x, "559");
			break;
		case 8:
			sprintf(szText_x, "55a");
			break;	
			
		}
		if(i<9) //not show last point 
		{
			//text	
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-5), -24), MemDC.ValueToPoint(((i+1)*9+5), -4));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf(szText_x, "%d",pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i]);

			rectText.SetRect(MemDC.ValueToPoint(((i+1)*9-7), pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i]+9), MemDC.ValueToPoint(((i+1)*9+3), pChromaEnhance->Adaptive_Chroma_Sharpness_Cr_Secondary[i]+30));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		}
		
	}//for
}

void CVideoDecoderChromaEnhance::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw_Angle_Level_Curve();
	Draw_Adaptive_Chroma_Sharpness_Cb_Primary_Curve();
	Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_Curve();
	Draw_Adaptive_Chroma_Sharpness_Cr_Primary_Curve();
	Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_Curve();
	Draw_Status_L_Pic();
	Draw_Status_M_Pic();
	Draw_Status_H_Pic();
	
	
	// Do not call CDialog::OnPaint() for painting messages
}


BOOL CVideoDecoderChromaEnhance::UpdateValue(int nIDC, BYTE value)
{
	g_pVideoDecoder->InvalidateOriginalData();
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;

	switch(nIDC)
	{
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_1:
			pChromaEnhance->False_Color_Eliminate_Th_1 = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_2:	
			pChromaEnhance->False_Color_Eliminate_Th_2 = value;
			break;
		case IDC_CHECK_FALSE_COLOR_ELIMINATE_DEBUG:
			pChromaEnhance->False_Color_Eliminate_Debug = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_S:	
			pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_T:	
			pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_S:	
			pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_T:	
			pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_S:	
			pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S = value;
			break;
		case IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T:
		case IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_T:	
			pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T = value;
			break;
		case IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_SWAP:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Swap = value;
			break;
		case IDC_COMBO_ADAPTIVE_CHROMA_SHARPNESS_MODE_2:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Mode2 = value;
			break;	
		case IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_ENABLE:
			pChromaEnhance->Adaptive_Chroma_Sharpness_En = value;
			break;
		case IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_0:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_0 = value; 
			break;
		case IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_1:	
			pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_1 = value;
			break;
		case IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H:
		case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H = value;
			break;
		case IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V:
		case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V = value;
			break;
		case IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI:
		case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri = value;
			break;
		case IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC:
		case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec = value;
			break;
		case IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH:
		case IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_WIDTH:
			pChromaEnhance->Adaptive_Chroma_Sharpness_Width = value;
			break;
		
		
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nIDC, 0);
	}

	return TRUE;
}


void CVideoDecoderChromaEnhance::SetValue(int nIDC, int nItem)
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;

	//False Color Eliminate
	//Th	
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_1 || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_TH_1_ADDR, pChromaEnhance->False_Color_Eliminate_Th_1);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_TH_2 || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_TH_2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_TH_2_ADDR,pChromaEnhance->False_Color_Eliminate_Th_2);
	}
	
	//Debug
	if (nIDC == IDC_CHECK_FALSE_COLOR_ELIMINATE_DEBUG || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_1_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_1_ADDR)&0x07)+(pChromaEnhance->False_Color_Eliminate_Debug ? 0xa8 : 0 ));
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_2_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_2_ADDR)&0xf0)+pChromaEnhance->False_Color_Eliminate_Debug ? 0xe : 0 );
	}
	
	//Low Sat
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_S || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_S || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_LOW_SAT_S_ADDR, pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_S);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_LOW_SAT_T || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_LOW_SAT_T || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_LOW_SAT_T_ADDR, pChromaEnhance->False_Color_Eliminate_Range_Low_Sat_T);
	}
	
	//Mid Sat
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_S || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_S || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_MID_SAT_S_ADDR, pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_S);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_MID_SAT_T || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_MID_SAT_T || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_MID_SAT_T_ADDR, pChromaEnhance->False_Color_Eliminate_Range_Mid_Sat_T);
	}
	
	//High Sat
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_S || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_S || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_HIGH_SAT_S_ADDR, pChromaEnhance->False_Color_Eliminate_Range_High_Sat_S);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_ELIMINATE_HIGH_SAT_T || nIDC == IDC_EDIT_FALSE_COLOR_ELIMINATE_HIGH_SAT_T || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_HIGH_SAT_T_ADDR, pChromaEnhance->False_Color_Eliminate_Range_High_Sat_T);
	}

	//Adaptive Chroma Sharpness
	//Enable
	if (nIDC == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_ENABLE  || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ENABLE_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ENABLE_ADDR)&0xef)+(pChromaEnhance->Adaptive_Chroma_Sharpness_En<<4));
	}
	
	//Mode
	if (nIDC == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_SWAP  || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_MISC_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_MISC_ADDR)&0xef)+((pChromaEnhance->Adaptive_Chroma_Sharpness_Swap)<<4));
	}	
	if (nIDC == IDC_COMBO_ADAPTIVE_CHROMA_SHARPNESS_MODE_2  || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_MISC_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_MISC_ADDR)&0xf0)+pChromaEnhance->Adaptive_Chroma_Sharpness_Mode2);
	}
	
	//Debug CTI 
	if (nIDC == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_0  || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR)&0xfe)+pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_0);
	}
	if (nIDC == IDC_CHECK_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR)&0xfd)+(pChromaEnhance->Adaptive_Chroma_Sharpness_Debug_CTI_1<<1));
	}

	//Range
	if (nIDC == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H || nIDC == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Range_H);
	}
	if (nIDC == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V || nIDC == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Range_V);
	}
	
	//Delay
	if (nIDC == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI || nIDC == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI_ADDR) & 0xc0)+pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri);
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Pri);
		}
	}
	if (nIDC == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC || nIDC == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC_ADDR)&0xf0)+pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec);
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC_ADDR, pChromaEnhance->Adaptive_Chroma_Sharpness_Delay_Sec);
		}
	}

	//Width
	if (nIDC == IDC_SCROLLBAR_ADAPTIVE_CHROMA_SHARPNESS_WIDTH || nIDC == IDC_EDIT_ADAPTIVE_CHROMA_SHARPNESS_WIDTH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_WIDTH_ADDR, (g_CFrmConnect->ReadByteByAddr(CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_WIDTH_ADDR)&0xf0)+pChromaEnhance->Adaptive_Chroma_Sharpness_Width);
	}

	if(nItem == ITEM_ALL)
	{
		Set_Value_AngleLevel(nItem);
		Set_Value_AdaptiveChromaSharpness_Cb_Primary(nItem);
		Set_Value_AdaptiveChromaSharpness_Cb_Secondary(nItem);
		Set_Value_AdaptiveChromaSharpness_Cb_Secondary(nItem);
		Set_Value_AdaptiveChromaSharpness_Cr_Primary(nItem);
		Set_Value_AdaptiveChromaSharpness_Cr_Secondary(nItem);
	}

}

void CVideoDecoderChromaEnhance::Draw_Status_L_Pic()
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_L));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(HROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C_STATUS_ADDR);
		if(i21CValue <= pChromaEnhance->False_Color_Eliminate_Th_1) //L
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,255,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderChromaEnhance::Draw_Status_M_Pic()
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_M));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(HROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C_STATUS_ADDR);
		if((i21CValue > pChromaEnhance->False_Color_Eliminate_Th_1) && (i21CValue < pChromaEnhance->False_Color_Eliminate_Th_2)) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,191,255));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderChromaEnhance::Draw_Status_H_Pic()
{
	CHROMA_ENHANCE *pChromaEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].ChromaEnhance;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_H));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(HROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C_STATUS_ADDR);
		if(i21CValue >= pChromaEnhance->False_Color_Eliminate_Th_2 && pChromaEnhance->False_Color_Eliminate_Th_2!=0) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,60,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}


void CVideoDecoderChromaEnhance::OpenHideItem()
{
	bOpenHideItem = TRUE;
	UpdateUI(0 , ID_ALL);
}

