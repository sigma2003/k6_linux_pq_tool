/*
*SPDX-FileContributor:  DCC sub1 implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UserCurveDlg.h"
#include "DCSceneDetSub1Dlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFrmConnect *g_CFrmConnect;
extern CUserCurveDlg *g_pUserCurve;
extern CDynamicContrastSceneDetectDlg *g_pDCSceneDetectDlg;
/////////////////////////////////////////////////////////////////////////////
// CDCSceneDetSub1Dlg dialog


CDCSceneDetSub1Dlg::CDCSceneDetSub1Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDCSceneDetSub1Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDCSceneDetSub1Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDCSceneDetSub1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDCSceneDetSub1Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDCSceneDetSub1Dlg, CDialog)
	//{{AFX_MSG_MAP(CDCSceneDetSub1Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDCSceneDetSub1Dlg message handlers

BOOL CDCSceneDetSub1Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_CONTRAST_LV))->SetScrollRange(0, 512, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_CHROMA_LV))->SetScrollRange(0, 512, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE3))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE4))->SetScrollRange(0, 255, TRUE);


	UpdateUI();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDCSceneDetSub1Dlg::UpdateUI()
{
	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_CONTRAST_LV))->SetScrollPos(pGeneral_config->contrast_lv);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_CHROMA_LV))->SetScrollPos(pGeneral_config->chroma_lv);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE1))->SetScrollPos(pGeneral_config->static_alpha_0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE2))->SetScrollPos(pGeneral_config->static_alpha_1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE3))->SetScrollPos(pGeneral_config->static_alpha_2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE4))->SetScrollPos(pGeneral_config->static_alpha_3);

	
	SetDlgItemInt(IDC_EDIT_DC_SEBCEDET_CONTRAST_LV, pGeneral_config->contrast_lv);
	SetDlgItemInt(IDC_EDIT_DC_SEBCEDET_CHROMA_LV, pGeneral_config->chroma_lv);
	SetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE1, pGeneral_config->static_alpha_0);
	SetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE2, pGeneral_config->static_alpha_1);
	SetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE3, pGeneral_config->static_alpha_2);
	SetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE4, pGeneral_config->static_alpha_3);
}

BOOL CDCSceneDetSub1Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDCSceneDetSub1Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);
	
	switch (wNotify)
	{
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		break;
	case EN_CHANGE:

		switch(nCtrlID)
		{
			case IDC_EDIT_DC_SEBCEDET_CONTRAST_LV:
				pGeneral_config->contrast_lv = GetDlgItemInt(IDC_EDIT_DC_SEBCEDET_CONTRAST_LV);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_CONTRAST_LV))->SetScrollPos(pGeneral_config->contrast_lv);
				LIMIT_RANGE(pGeneral_config->contrast_lv, 0, 512);
				if(g_pUserCurve->dlc_sync == TRUE)
				{
					SetParam();
				}
				break;
			case IDC_EDIT_DC_SEBCEDET_CHROMA_LV:
				pGeneral_config->chroma_lv = GetDlgItemInt(IDC_EDIT_DC_SEBCEDET_CHROMA_LV);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_CHROMA_LV))->SetScrollPos(pGeneral_config->chroma_lv);
				LIMIT_RANGE(pGeneral_config->chroma_lv, 0, 512);
				if(g_pUserCurve->dlc_sync == TRUE)
				{
					SetParam();
				}
				break;
			case IDC_EDIT_DC_SEBCEDET_ALPHA_MODE1:
				pGeneral_config->static_alpha_0 = GetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE1);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE1))->SetScrollPos(pGeneral_config->static_alpha_0);
				LIMIT_RANGE(pGeneral_config->static_alpha_0, 0, 255);
				if(g_pUserCurve->dlc_sync == TRUE)
				{
					SetParam();
				}
				break;
			case IDC_EDIT_DC_SEBCEDET_ALPHA_MODE2:
				pGeneral_config->static_alpha_1 = GetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE2);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE2))->SetScrollPos(pGeneral_config->static_alpha_1);
				LIMIT_RANGE(pGeneral_config->static_alpha_1, 0, 255)
				if(g_pUserCurve->dlc_sync == TRUE)
				{
					SetParam();
				}
				break;
			case IDC_EDIT_DC_SEBCEDET_ALPHA_MODE3:
				pGeneral_config->static_alpha_2 = GetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE3);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE3))->SetScrollPos(pGeneral_config->static_alpha_2);
				LIMIT_RANGE(pGeneral_config->static_alpha_2, 0, 255)
				if(g_pUserCurve->dlc_sync == TRUE)
				{
					SetParam();
				}
				break;
			case IDC_EDIT_DC_SEBCEDET_ALPHA_MODE4:
				pGeneral_config->static_alpha_3 = GetDlgItemInt(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE4);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE4))->SetScrollPos(pGeneral_config->static_alpha_3);
				LIMIT_RANGE(pGeneral_config->static_alpha_3, 0, 255)
				if(g_pUserCurve->dlc_sync == TRUE)
				{
					SetParam();
				}
				break;

			default:

				break;
		}

		break;
	
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void CDCSceneDetSub1Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	char szText[32] = "";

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

	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);
	
	switch(pScrollBar->GetDlgCtrlID())
	{
		case IDC_SCROLLBAR_DC_SEBCEDET_CONTRAST_LV:
			pGeneral_config->contrast_lv = pScrollBar->GetScrollPos();
			sprintf_s(szText, "%d", pGeneral_config->contrast_lv);
			SetDlgItemText(IDC_EDIT_DC_SEBCEDET_CONTRAST_LV, szText);
			
			break;
		case IDC_SCROLLBAR_DC_SEBCEDET_CHROMA_LV:
			pGeneral_config->chroma_lv = pScrollBar->GetScrollPos();
			sprintf_s(szText, "%d", pGeneral_config->chroma_lv);
			SetDlgItemText(IDC_EDIT_DC_SEBCEDET_CHROMA_LV, szText);
			break;

		case IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE1:
			pGeneral_config->static_alpha_0 = pScrollBar->GetScrollPos();
			sprintf_s(szText, "%d", pGeneral_config->static_alpha_0);
			SetDlgItemText(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE1, szText);
			
			break;
		case IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE2:
			pGeneral_config->static_alpha_1= pScrollBar->GetScrollPos();
			sprintf_s(szText, "%d", pGeneral_config->static_alpha_1);
			SetDlgItemText(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE2, szText);
			break;
		case IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE3:
			pGeneral_config->static_alpha_2= pScrollBar->GetScrollPos();
			sprintf_s(szText, "%d", pGeneral_config->static_alpha_2);
			SetDlgItemText(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE3, szText);
			
			break;
		case IDC_SCROLLBAR_DC_SEBCEDET_ALPHA_MODE4:
			pGeneral_config->static_alpha_3= pScrollBar->GetScrollPos();
			sprintf_s(szText, "%d", pGeneral_config->static_alpha_3);
			SetDlgItemText(IDC_EDIT_DC_SEBCEDET_ALPHA_MODE4, szText);
			break;		
	}

	UpdateUI();

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDCSceneDetSub1Dlg::SetParam()
{
	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DCC_Param, BSL_CMD_WRITE_TUNING_MODULE, pGeneral_config, sizeof(general_cfg));
	if (!bRet)
		AfxMessageBox("Set DCC Param Fail!", MB_ICONERROR);
	else
		AfxMessageBox("Set DCC Param Succeed!");
}
