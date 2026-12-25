// VideoDecoderMISC.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderMISC.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CVideoDecoderDlg *g_pVideoDecoder;
extern CFrmConnect* g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderMISC dialog


CVideoDecoderMISC::CVideoDecoderMISC(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderMISC::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderMISC)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderMISC::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderMISC)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderMISC, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderMISC)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderMISC message handlers

BOOL CVideoDecoderMISC::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CVideoDecoderMISC::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

BOOL CVideoDecoderMISC::OnInitDialog() 
{
	CDialog::OnInitDialog();
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	
	((CComboBox*)GetDlgItem(IDC_COMBO_MISC_2D_DOT_SUPRESS_MODE))->SetCurSel(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode);	
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_MISC_2D_DOT_DC))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_MISC_2D_DOT_SAT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_3))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_2))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_3))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	
	//UpdateUI();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderMISC::UpdateUI(int nID, int nItem)
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	BOOL bShow = FALSE;
	
	g_pVideoDecoder->m_bSVDSync = FALSE;

	if (nID == IDC_CHECKMISC_2D_DOT_ENABLE || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECKMISC_2D_DOT_ENABLE))->SetCheck((pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_En));
	}

	if (nID == IDC_CHECK_MISC_2D_DOT_DEBUG || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_MISC_2D_DOT_DEBUG))->SetCheck((pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Debug));
	}

	if (nID == IDC_HSCROLL_MISC_2D_DOT_DC || nID == IDC_EDIT_MISC_2D_DOT_DC || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_HSCROLL_MISC_2D_DOT_DC))->SetScrollPos(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_DC, TRUE);
		SetDlgItemInt(IDC_EDIT_MISC_2D_DOT_DC, pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_DC, FALSE);
	}

	if (nID == IDC_HSCROLL_MISC_2D_DOT_SAT || nID == IDC_EDIT_MISC_2D_DOT_SAT || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_HSCROLL_MISC_2D_DOT_SAT))->SetScrollPos(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Sat, TRUE);
		SetDlgItemInt(IDC_EDIT_MISC_2D_DOT_SAT, pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Sat, FALSE);
	}

	if (nID == IDC_COMBO_MISC_2D_DOT_SUPRESS_MODE || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_MISC_2D_DOT_SUPRESS_MODE))->SetCurSel(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode);
	}
	
	if (nID == IDC_HSCROLL_NOISE_LEVEL_TH_1 || nID == IDC_EDIT_NOISE_LEVEL_TH_1 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_1))->SetScrollPos(pMisc_Control_Ext->Noise_Level_Th_1, TRUE);
		SetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH_1, pMisc_Control_Ext->Noise_Level_Th_1, FALSE);
	}

	if (nID == IDC_HSCROLL_NOISE_LEVEL_TH_2 || nID == IDC_EDIT_NOISE_LEVEL_TH_2 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_2))->SetScrollPos(pMisc_Control_Ext->Noise_Level_Th_2, TRUE);
		SetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH_2, pMisc_Control_Ext->Noise_Level_Th_2, FALSE);
	}

	if (nID == IDC_HSCROLL_NOISE_LEVEL_TH_3 || nID == IDC_EDIT_NOISE_LEVEL_TH_3 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_3))->SetScrollPos(pMisc_Control_Ext->Noise_Level_Th_3, TRUE);
		SetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH_3, pMisc_Control_Ext->Noise_Level_Th_3, FALSE);
	}

    if(g_nChipID == CHIP_ID_8506)
    {
        if (nID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD || nID == IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD, pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold, FALSE);
        }

        if (nID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD || nID == IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD, pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold, FALSE);
        }

        if (nID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD || nID == IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD, pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold, FALSE);
        }

        if (nID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD || nID == IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD, pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold, FALSE);
        }

        if (nID == IDC_HSCROLL_FRAME_CYCLE_TH_1 || nID == IDC_EDIT_FRAME_CYCLE_TH_1 || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_1))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Th_1, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_TH_1, pMisc_Control_Ext->Frame_Cycle_Th_1, FALSE);
        }

        if (nID == IDC_HSCROLL_FRAME_CYCLE_TH_2 || nID == IDC_EDIT_FRAME_CYCLE_TH_2 || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_2))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Th_2, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_TH_2, pMisc_Control_Ext->Frame_Cycle_Th_2, FALSE);
        }

        if (nID == IDC_HSCROLL_FRAME_CYCLE_TH_3 || nID == IDC_EDIT_FRAME_CYCLE_TH_3 || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_3))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Th_3, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_TH_3, pMisc_Control_Ext->Frame_Cycle_Th_3, FALSE);
        }

        if (nID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD || nID == IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD, pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold, FALSE);
        }

        if (nID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD || nID == IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD, pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold, FALSE);
        }

        if (nID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD || nID == IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD, pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold, FALSE);
        }

        if (nID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD || nID == IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD || nItem == ID_ALL)
        {
            ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold, TRUE);
            SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD, pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold, FALSE);
        }
    }
    
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue =  g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		SetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_21C, i21CValue, FALSE);
	}

	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue =  g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		SetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_21C, i21CValue, FALSE);
	}

	Draw_Status_L_Pic();
	Draw_Status_M_Pic();
	Draw_Status_B_Pic();
	Draw_Status_H_Pic();
	Draw_Frame_Cycle_Status_L_Pic();
	Draw_Frame_Cycle_Status_M_Pic();
	Draw_Frame_Cycle_Status_B_Pic();
	Draw_Frame_Cycle_Status_H_Pic();
	g_pVideoDecoder->m_bSVDSync = bSyncTemp;

	if(g_nChipID == CHIP_ID_8506)
	{
		bShow = TRUE;
	}
	else
	{
		bShow = FALSE;
	}
	// function implement since chip 8506
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_NOISE_LEVEL)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_NOISE_STATUS)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_BLACK_FLAG_SETTING_21C)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_BLACK_FLAG_SETTING_L)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_M)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_B)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_H)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_L)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_M)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_B)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_H)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_TH_1)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_TH_2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_TH_3)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_LOW)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_MIDDLE_1)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_MIDDLE_2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_BIG)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_BIG_2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_HUGE)->ShowWindow(bShow);
	GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_1)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_NOISE_LEVEL_TH_1)->ShowWindow(bShow);
	GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_NOISE_LEVEL_TH_2)->ShowWindow(bShow);
	GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_3)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_NOISE_LEVEL_TH_3)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_LOW_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_MIDDLE_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_BIG_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BLACK_FLAG_SETTING_HUGE_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD)->ShowWindow(bShow);

	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_NOISE_LEVEL)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_NOISE_STATUS)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_SETTING_21C)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_L2)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_M2)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_B2)->ShowWindow(bShow);
	GetDlgItem(IDC_FRAME_STATUS_H2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_L)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_M)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_B)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_H)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_TH1)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_TH2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_TH3)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_LOW)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_MIDDLE_1)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_MIDDLE_2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_BIG_1)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_BIG_2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_HUGE)->ShowWindow(bShow);
	GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_1)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_TH_1)->ShowWindow(bShow);
	GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_TH_2)->ShowWindow(bShow);
	GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_3)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_TH_3)->ShowWindow(bShow);
	
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_LOW_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_MIDDLE_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_BIG_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FRAME_CYCLE_SETTING_HUGE_TH)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD)->ShowWindow(bShow);
	
}

BOOL CVideoDecoderMISC::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;

	switch (wNotify)
	{
	case BN_CLICKED:
			if (nCtrlID == 1)// Escape empty screen issue while cursor on EDIT/COMBO control
				return TRUE;
		
			if (nCtrlID == IDC_CHECKMISC_2D_DOT_ENABLE || nCtrlID == IDC_CHECK_MISC_2D_DOT_DEBUG || nCtrlID == IDC_HSCROLL_NOISE_LEVEL_TH_1 || nCtrlID == IDC_HSCROLL_NOISE_LEVEL_TH_2
				 || nCtrlID == IDC_HSCROLL_NOISE_LEVEL_TH_3 || nCtrlID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD || nCtrlID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD
			       || nCtrlID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD || nCtrlID == IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD || nCtrlID == IDC_HSCROLL_FRAME_CYCLE_TH_1
			        || nCtrlID == IDC_HSCROLL_FRAME_CYCLE_TH_2 || nCtrlID == IDC_HSCROLL_FRAME_CYCLE_TH_3 || nCtrlID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD || nCtrlID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD
			         || nCtrlID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD || nCtrlID == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD)
			{
				UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
			}
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
			case IDC_EDIT_NOISE_LEVEL_TH_1:
					pMisc_Control_Ext->Noise_Level_Th_1 = GetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH_1);
					((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_1))->SetScrollPos(pMisc_Control_Ext->Noise_Level_Th_1);
					LIMIT_RANGE(pMisc_Control_Ext->Noise_Level_Th_1, 0, 255);
					Draw_Status_L_Pic();
					Draw_Status_M_Pic();
					Draw_Status_B_Pic();
					Draw_Status_H_Pic();
					break;
			case IDC_EDIT_NOISE_LEVEL_TH_2:
					pMisc_Control_Ext->Noise_Level_Th_2 = GetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH_2);
					((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_2))->SetScrollPos(pMisc_Control_Ext->Noise_Level_Th_2);
					LIMIT_RANGE(pMisc_Control_Ext->Noise_Level_Th_2, 0, 255);
					Draw_Status_L_Pic();
					Draw_Status_M_Pic();
					Draw_Status_B_Pic();
					Draw_Status_H_Pic();
					break;		
			case IDC_EDIT_NOISE_LEVEL_TH_3:
					pMisc_Control_Ext->Noise_Level_Th_3 = GetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH_3);
					((CScrollBar*)GetDlgItem(IDC_HSCROLL_NOISE_LEVEL_TH_3))->SetScrollPos(pMisc_Control_Ext->Noise_Level_Th_3);
					LIMIT_RANGE(pMisc_Control_Ext->Noise_Level_Th_3, 0, 255);
					Draw_Status_L_Pic();
					Draw_Status_M_Pic();
					Draw_Status_B_Pic();
					Draw_Status_H_Pic();
					break;
			case IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD:
					pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold = GetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold, 0, 255);
					break;		
			case IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD:
					pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold = GetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold, 0, 255);
					break;
			case IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD:
					pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold = GetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold, 0, 255);
					break;
			case IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD:
					pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold = GetDlgItemInt(IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold, 0, 255);
					break;
			case IDC_EDIT_FRAME_CYCLE_TH_1:
					pMisc_Control_Ext->Frame_Cycle_Th_1 = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_TH_1);
					((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_1))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Th_1);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Th_1, 0, 255);
					Draw_Frame_Cycle_Status_L_Pic();
					Draw_Frame_Cycle_Status_M_Pic();
					Draw_Frame_Cycle_Status_B_Pic();
					Draw_Frame_Cycle_Status_H_Pic();
					break;
			case IDC_EDIT_FRAME_CYCLE_TH_2:
					pMisc_Control_Ext->Frame_Cycle_Th_2 = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_TH_2);
					((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_2))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Th_2);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Th_2, 0, 127);
					Draw_Frame_Cycle_Status_L_Pic();
					Draw_Frame_Cycle_Status_M_Pic();
					Draw_Frame_Cycle_Status_B_Pic();
					Draw_Frame_Cycle_Status_H_Pic();
					break;		
			case IDC_EDIT_FRAME_CYCLE_TH_3:
					pMisc_Control_Ext->Frame_Cycle_Th_3 = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_TH_3);
					((CScrollBar*)GetDlgItem(IDC_HSCROLL_FRAME_CYCLE_TH_3))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Th_3);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Th_3, 0, 255);
					Draw_Frame_Cycle_Status_L_Pic();
					Draw_Frame_Cycle_Status_M_Pic();
					Draw_Frame_Cycle_Status_B_Pic();
					Draw_Frame_Cycle_Status_H_Pic();
					break;
			case IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD:
					pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold, 0, 127);
					break;		
			case IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD:
					pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold, 0, 255);
					break;
			case IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD:
					pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold, 0, 255);
					break;
			case IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD:
					pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold = GetDlgItemInt(IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD);
					((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD))->SetScrollPos(pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold);
					LIMIT_RANGE(pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold, 0, 255);
					break;					
		}
	case CBN_SELCHANGE:
		if(nCtrlID == IDC_COMBO_MISC_2D_DOT_SUPRESS_MODE)
		{			
			UpdateValue(nCtrlID, ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel());
		}
		break;
	default:
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}


BOOL CVideoDecoderMISC::UpdateValue(int nIDC, BYTE value)
{
	g_pVideoDecoder->InvalidateOriginalData();
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;

	switch(nIDC)
	{
		case IDC_CHECKMISC_2D_DOT_ENABLE:
			pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_En = value;
			break;
		case IDC_CHECK_MISC_2D_DOT_DEBUG:
			pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Debug = value;
			break;	
		case IDC_HSCROLL_MISC_2D_DOT_DC:
		case IDC_EDIT_MISC_2D_DOT_DC:	
			pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_DC = value;
			break;
		case IDC_HSCROLL_MISC_2D_DOT_SAT:
		case IDC_EDIT_MISC_2D_DOT_SAT:	
			pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Sat = value;
			break;
		case IDC_COMBO_MISC_2D_DOT_SUPRESS_MODE:
			pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode = value;
			break;
		case IDC_HSCROLL_NOISE_LEVEL_TH_1:
		case IDC_EDIT_NOISE_LEVEL_TH_1:	
			pMisc_Control_Ext->Noise_Level_Th_1 = value;
			break;
		case IDC_HSCROLL_NOISE_LEVEL_TH_2:
		case IDC_EDIT_NOISE_LEVEL_TH_2:	
			pMisc_Control_Ext->Noise_Level_Th_2 = value;
			break;
		case IDC_HSCROLL_NOISE_LEVEL_TH_3:
		case IDC_EDIT_NOISE_LEVEL_TH_3:	
			pMisc_Control_Ext->Noise_Level_Th_3 = value;
			break;
		case IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD:
		case IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD:	
			pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold = value;
			break;
		case IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD:
		case IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD:	
			pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold = value;
			break;
		case IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD:
		case IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD:	
			pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold = value;
			break;
		case IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD:
		case IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD:	
			pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold = value;
			break;
		case IDC_HSCROLL_FRAME_CYCLE_TH_1:
		case IDC_EDIT_FRAME_CYCLE_TH_1:	
			pMisc_Control_Ext->Frame_Cycle_Th_1 = value;
			break;
		case IDC_HSCROLL_FRAME_CYCLE_TH_2:
		case IDC_EDIT_FRAME_CYCLE_TH_2:	
			pMisc_Control_Ext->Frame_Cycle_Th_2 = value;
			break;
		case IDC_HSCROLL_FRAME_CYCLE_TH_3:
		case IDC_EDIT_FRAME_CYCLE_TH_3:	
			pMisc_Control_Ext->Frame_Cycle_Th_3 = value;
			break;
		case IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD:
		case IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD:	
			pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold = value;
			break;
		case IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD:
		case IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD:	
			pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold = value;
			break;
		case IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD:
		case IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD:	
			pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold = value;
			break;
		case IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD:
		case IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD:	
			pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold = value;
			break;			
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nIDC, 0);
	}
	
	return TRUE;
}

void CVideoDecoderMISC::SetValue(int nIDC, int nItem)
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;

	// 2D Dot Supress Mode
	//Enable
	if (nIDC == IDC_CHECKMISC_2D_DOT_ENABLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_EN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_EN_ADDR)&0xdf)+(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_En<<5));
	}
	//Debug
	if (nIDC == IDC_CHECK_MISC_2D_DOT_DEBUG || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_DEBUG_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_DEBUG_ADDR)&0xf0)+(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Debug ? 0x0c : 0));
		g_CFrmConnect->WriteByteByAddr(MISCEXT_DEBUG2_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_DEBUG2_ADDR)&0x07)+(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Debug ? 0xa8 : 0));
	}
	
	if (nIDC == IDC_HSCROLL_MISC_2D_DOT_DC || nItem == IDC_EDIT_MISC_2D_DOT_DC || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR)&0xf0)+pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_DC);
	}
	if (nIDC == IDC_HSCROLL_MISC_2D_DOT_SAT || nItem == IDC_EDIT_MISC_2D_DOT_SAT || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_SAT_ADDR, pMisc_Control_Ext->b2D_Dot_Supress_Mode_Range_Sat);
	}
	//Mode
	if (nIDC == IDC_COMBO_MISC_2D_DOT_SUPRESS_MODE || nItem == ITEM_ALL)
	{
		if(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode < 5)
		{
			g_CFrmConnect->WriteByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR)&0x0f)+(pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode<<4));
		}
		else if((pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode >= 5) && (pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode < 8))
		{
			g_CFrmConnect->WriteByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR)&0x0f)+((pMisc_Control_Ext->b2D_Dot_Supress_Mode_Mode+5)<<4));
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR)&0x0f)+(0xf<<4));
		}
	}

	if (nIDC == IDC_HSCROLL_NOISE_LEVEL_TH_1 || nItem == IDC_EDIT_NOISE_LEVEL_TH_1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH1_ADDR, pMisc_Control_Ext->Noise_Level_Th_1);
	}

	if (nIDC == IDC_HSCROLL_NOISE_LEVEL_TH_2 || nItem == IDC_EDIT_NOISE_LEVEL_TH_2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH2_ADDR, pMisc_Control_Ext->Noise_Level_Th_2);
	}

	if (nIDC == IDC_HSCROLL_NOISE_LEVEL_TH_3 || nItem == IDC_EDIT_NOISE_LEVEL_TH_3 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH3_ADDR, pMisc_Control_Ext->Noise_Level_Th_3);
	}

       if(g_nChipID == CHIP_ID_8506)
	{
		if (nIDC == IDC_SCROLLBAR_BLACK_FLAG_SETTING_LOW_THRESHOLD || nItem == IDC_EDIT_BLACK_FLAG_SETTING_LOW_THRESHOLD || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_LOW_THRESHOLD_ADDR, pMisc_Control_Ext->Black_Flag_Setting_Low_Threshold);
		}

		if (nIDC == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_LOW_THRESHOLD || nItem == IDC_EDIT_FRAME_CYCLE_SETTING_LOW_THRESHOLD || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_LOW_THRESHOLD_ADDR, (g_CFrmConnect->ReadByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_LOW_THRESHOLD_ADDR)&0x80)+(pMisc_Control_Ext->Frame_Cycle_Setting_Low_Threshold));
		}

            if (nIDC == IDC_SCROLLBAR_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD || nItem == IDC_EDIT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD_ADDR, pMisc_Control_Ext->Black_Flag_Setting_Middle_Threshold);
            }

            if (nIDC == IDC_SCROLLBAR_BLACK_FLAG_SETTING_BIG_THRESHOLD || nItem == IDC_EDIT_BLACK_FLAG_SETTING_BIG_THRESHOLD || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_BIG_THRESHOLD_ADDR, pMisc_Control_Ext->Black_Flag_Setting_Big_Threshold);
            }

            if (nIDC == IDC_SCROLLBAR_BLACK_FLAG_SETTING_HUGE_THRESHOLD || nItem == IDC_EDIT_BLACK_FLAG_SETTING_HUGE_THRESHOLD || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_BLACK_FLAG_SETTING_HUGE_THRESHOLD_ADDR, pMisc_Control_Ext->Black_Flag_Setting_Huge_Threshold);
            }

            if (nIDC == IDC_HSCROLL_FRAME_CYCLE_TH_1 || nItem == IDC_EDIT_FRAME_CYCLE_TH_1 || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH1_ADDR, pMisc_Control_Ext->Frame_Cycle_Th_1);
            }

            if (nIDC == IDC_HSCROLL_FRAME_CYCLE_TH_2 || nItem == IDC_EDIT_FRAME_CYCLE_TH_2 || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH2_ADDR, pMisc_Control_Ext->Frame_Cycle_Th_2);
            }

            if (nIDC == IDC_HSCROLL_FRAME_CYCLE_TH_3 || nItem == IDC_EDIT_FRAME_CYCLE_TH_3 || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH3_ADDR, pMisc_Control_Ext->Frame_Cycle_Th_3);
            }

            if (nIDC == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD || nItem == IDC_EDIT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD_ADDR, pMisc_Control_Ext->Frame_Cycle_Setting_Middle_Threshold);
            }

            if (nIDC == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_BIG_THRESHOLD || nItem == IDC_EDIT_FRAME_CYCLE_SETTING_BIG_THRESHOLD || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_BIG_THRESHOLD_ADDR, pMisc_Control_Ext->Frame_Cycle_Setting_Big_Threshold);
            }

            if (nIDC == IDC_SCROLLBAR_FRAME_CYCLE_SETTING_HUGE_THRESHOLD || nItem == IDC_EDIT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD || nItem == ITEM_ALL)
            {
                g_CFrmConnect->WriteByteByAddr(MISCEXT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD_ADDR, pMisc_Control_Ext->Frame_Cycle_Setting_Huge_Threshold);
            }
      }
}


void CVideoDecoderMISC::Draw_Status_L_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_BLACK_FLAG_SETTING_L));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if(i21CValue <= pMisc_Control_Ext->Noise_Level_Th_1) //L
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


void CVideoDecoderMISC::Draw_Status_M_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_M));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if((i21CValue > pMisc_Control_Ext->Noise_Level_Th_1) && (i21CValue <= pMisc_Control_Ext->Noise_Level_Th_2)) 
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


void CVideoDecoderMISC::Draw_Status_B_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_B));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if((i21CValue > pMisc_Control_Ext->Noise_Level_Th_2) && (i21CValue <= pMisc_Control_Ext->Noise_Level_Th_3)) 
		{
			//MemDC.FillSolidRect(0,0,100, 100,RGB(0,191,255));
			MemDC.FillSolidRect(0,0,100, 100,RGB(255, 255, 0));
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


void CVideoDecoderMISC::Draw_Status_H_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_H));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if(i21CValue > pMisc_Control_Ext->Noise_Level_Th_3 && i21CValue > pMisc_Control_Ext->Noise_Level_Th_2) 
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


void CVideoDecoderMISC::Draw_Frame_Cycle_Status_L_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_L2));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if(i21CValue <= pMisc_Control_Ext->Frame_Cycle_Th_1) //L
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


void CVideoDecoderMISC::Draw_Frame_Cycle_Status_M_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_M2));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if((i21CValue > pMisc_Control_Ext->Frame_Cycle_Th_1) && (i21CValue <= pMisc_Control_Ext->Frame_Cycle_Th_2)) 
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


void CVideoDecoderMISC::Draw_Frame_Cycle_Status_B_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_B2));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if((i21CValue > pMisc_Control_Ext->Frame_Cycle_Th_2) && (i21CValue <= pMisc_Control_Ext->Frame_Cycle_Th_3)) 
		{
			//MemDC.FillSolidRect(0,0,100, 100,RGB(0,191,255));
			MemDC.FillSolidRect(0,0,100, 100,RGB(255, 255, 0));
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


void CVideoDecoderMISC::Draw_Frame_Cycle_Status_H_Pic()
{
	MISC_CONTROL_EXT *pMisc_Control_Ext = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].MiscControlExt;
	int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_H2));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue = g_CFrmConnect->ReadByteByAddr(MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR);
		if(i21CValue > pMisc_Control_Ext->Frame_Cycle_Th_3 && i21CValue > pMisc_Control_Ext->Frame_Cycle_Th_2) 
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


void CVideoDecoderMISC::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	Draw_Status_L_Pic();
	Draw_Status_M_Pic();
	Draw_Status_B_Pic();
	Draw_Status_H_Pic();
	Draw_Frame_Cycle_Status_L_Pic();
	Draw_Frame_Cycle_Status_M_Pic();
	Draw_Frame_Cycle_Status_B_Pic();
	Draw_Frame_Cycle_Status_H_Pic();
	// Do not call CDialog::OnPaint() for painting messages
}
