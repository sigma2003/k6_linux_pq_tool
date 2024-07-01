/*
*SPDX-FileContributor:  NRitem implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NRItemDlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CNRItemDlg dialog


CNRItemDlg::CNRItemDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNRItemDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNRItemDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	for (int i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
	{
		memset((void*)&m_NRSet[i], 0, sizeof(NRSET));
	}
}


void CNRItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNRItemDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNRItemDlg, CDialog)
	//{{AFX_MSG_MAP(CNRItemDlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNRItemDlg message handlers

BOOL CNRItemDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_L_C))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_L_S))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_C_C))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_C_S))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_C_H))->SetScrollRange(0, 23, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_S_H))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_C_V))->SetScrollRange(0, 23, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_S_V))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_C_C))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_C_S))->SetScrollRange(0, 15, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_UL_TH))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_UL_TH_H))->SetScrollRange(0, 23, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_UL_TH_V))->SetScrollRange(0, 23, TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CNRItemDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_UL_EN)
			{
				NRSET *nrSet = &m_NRSet[g_pNoiseReduction->m_nNRMapIdxSel];
				nrSet->bTNR_UL_Enable = nrSet->bSNR_UL_Enable = ((CButton*)GetDlgItem(IDC_CHECK_UL_EN))->GetCheck();
				//if (g_pNoiseReduction->m_bNRSync)
				//{
				//	g_pNoiseReduction->m_dlgNRSub1.SetValue(ID_NR_PAGE, IDC_CHECK_TNR_UL_EN);
				//	g_pNoiseReduction->m_dlgNRSub1.SetValue(ID_NR_PAGE, IDC_CHECK_SNR_UL_EN);
				//}
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNRItemDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CNRItemDlg::SetDlgItem()
{
	char szText[32];

	NRSET *nrSet = &m_NRSet[g_pNoiseReduction->m_nNRMapIdxSel];

	sprintf(szText, "%d", nrSet->nTNR_L_C);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_L_C))->SetScrollPos(nrSet->nTNR_L_C);
	SetDlgItemText(IDC_EDIT_TNR_L_C, szText);
	sprintf(szText, "%d", nrSet->nTNR_L_S);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_L_S))->SetScrollPos(nrSet->nTNR_L_S);
	SetDlgItemText(IDC_EDIT_TNR_L_S, szText);
	sprintf(szText, "%d", nrSet->nTNR_C_C);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_C_C))->SetScrollPos(nrSet->nTNR_C_C);
	SetDlgItemText(IDC_EDIT_TNR_C_C, szText);
	sprintf(szText, "%d", nrSet->nTNR_C_S);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_C_S))->SetScrollPos(nrSet->nTNR_C_S);
	SetDlgItemText(IDC_EDIT_TNR_C_S, szText);

	sprintf(szText, "%d", nrSet->nSNR_L_C_H);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_C_H))->SetScrollPos(nrSet->nSNR_L_C_H);
	SetDlgItemText(IDC_EDIT_SNR_L_C_H, szText);
	sprintf(szText, "%d", nrSet->nSNR_L_S_H);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_S_H))->SetScrollPos(nrSet->nSNR_L_S_H);
	SetDlgItemText(IDC_EDIT_SNR_L_S_H, szText);
	sprintf(szText, "%d", nrSet->nSNR_L_C_V);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_C_V))->SetScrollPos(nrSet->nSNR_L_C_V);
	SetDlgItemText(IDC_EDIT_SNR_L_C_V, szText);
	sprintf(szText, "%d", nrSet->nSNR_L_S_V);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_L_S_V))->SetScrollPos(nrSet->nSNR_L_S_V);
	SetDlgItemText(IDC_EDIT_SNR_L_S_V, szText);

	sprintf(szText, "%d", nrSet->nSNR_C_C);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_C_C))->SetScrollPos(nrSet->nSNR_C_C);
	SetDlgItemText(IDC_EDIT_SNR_C_C, szText);
	sprintf(szText, "%d", nrSet->nSNR_C_S);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_C_S))->SetScrollPos(nrSet->nSNR_C_S);
	SetDlgItemText(IDC_EDIT_SNR_C_S, szText);

	((CButton*)GetDlgItem(IDC_CHECK_UL_EN))->SetCheck(nrSet->bSNR_UL_Enable && nrSet->bTNR_UL_Enable);

	// TNR Ultra Low
// 	((CButton*)GetDlgItem(IDC_CHECK_TNR_UL_EN))->SetCheck(nrSet->bTNR_UL_Enable);
// 	sprintf(szText, "%d", nrSet->nTNR_UL_TH);
// 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TNR_UL_TH))->SetScrollPos(nrSet->nTNR_UL_TH);
// 	SetDlgItemText(IDC_EDIT_TNR_UL_TH, szText);

	// SNR Ultra Low
// 	((CButton*)GetDlgItem(IDC_CHECK_SNR_UL_EN))->SetCheck(nrSet->bSNR_UL_Enable);
// 	sprintf(szText, "%d", nrSet->nSNR_UL_TH_H);
// 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_UL_TH_H))->SetScrollPos(nrSet->nSNR_UL_TH_H);
// 	SetDlgItemText(IDC_EDIT_SNR_UL_TH_H, szText);
// 	sprintf(szText, "%d", nrSet->nSNR_UL_TH_V);
// 	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_UL_TH_V))->SetScrollPos(nrSet->nSNR_UL_TH_V);
// 	SetDlgItemText(IDC_EDIT_SNR_UL_TH_V, szText);
}

void CNRItemDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

	NRSET *nrSet = &m_NRSet[g_pNoiseReduction->m_nNRMapIdxSel];

	switch(iID)
	{
	case IDC_SCROLLBAR_TNR_L_C:
		nrSet->nTNR_L_C = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_TNR_L_S:
		nrSet->nTNR_L_S = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_TNR_C_C:
		nrSet->nTNR_C_C = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_TNR_C_S:
		nrSet->nTNR_C_S = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_L_C_H:
		nrSet->nSNR_L_C_H = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_L_S_H:
		nrSet->nSNR_L_S_H = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_L_C_V:
		nrSet->nSNR_L_C_V = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_L_S_V:
		nrSet->nSNR_L_S_V = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_C_C:
		nrSet->nSNR_C_C = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_C_S:
		nrSet->nSNR_C_S = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_TNR_UL_TH:
		nrSet->nTNR_UL_TH = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_UL_TH_H:
		nrSet->nSNR_UL_TH_H = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SNR_UL_TH_V:
		nrSet->nSNR_UL_TH_V = pScrollBar->GetScrollPos();
		break;
	default:
		;
	}

	SetDlgItem();
	if (g_CFrmConnect->m_bTvConnect && nSBCode == SB_ENDSCROLL && g_pNoiseReduction->m_bNRSync) g_pNoiseReduction->m_dlgNRSub1.SetValue(0, iID);
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CNRItemDlg::InitialValue(int nStrength, int i)
{

	if (nStrength == 0)
	{
		m_NRSet[i].nTNR_L_C = m_NRSet[i].nTNR_L_S = m_NRSet[i].nTNR_C_C = m_NRSet[i].nTNR_C_S = 4;
		m_NRSet[i].nSNR_L_C_H = m_NRSet[i].nSNR_L_S_H = m_NRSet[i].nSNR_L_C_V = m_NRSet[i].nSNR_L_S_V = m_NRSet[i].nSNR_C_C = m_NRSet[i].nSNR_C_S = 4;
	}
	else if (nStrength == 1)
	{
		m_NRSet[i].nTNR_L_C = m_NRSet[i].nTNR_L_S = m_NRSet[i].nTNR_C_C = m_NRSet[i].nTNR_C_S = 8;
		m_NRSet[i].nSNR_L_C_H = m_NRSet[i].nSNR_L_S_H = m_NRSet[i].nSNR_L_C_V = m_NRSet[i].nSNR_L_S_V = m_NRSet[i].nSNR_C_C = m_NRSet[i].nSNR_C_S = 8;
	}
	else if (nStrength == 2)
	{
		m_NRSet[i].nTNR_L_C = m_NRSet[i].nTNR_L_S = m_NRSet[i].nTNR_C_C = m_NRSet[i].nTNR_C_S = 12;
		m_NRSet[i].nSNR_L_C_H = m_NRSet[i].nSNR_L_S_H = m_NRSet[i].nSNR_L_C_V = m_NRSet[i].nSNR_L_S_V = m_NRSet[i].nSNR_C_C = m_NRSet[i].nSNR_C_S = 12;
	}
	else if (nStrength == 3)
	{
		m_NRSet[i].nTNR_L_C = m_NRSet[i].nTNR_L_S = m_NRSet[i].nTNR_C_C = m_NRSet[i].nTNR_C_S = 0;
		m_NRSet[i].nSNR_L_C_H = m_NRSet[i].nSNR_L_S_H = m_NRSet[i].nSNR_L_C_V = m_NRSet[i].nSNR_L_S_V = m_NRSet[i].nSNR_C_C = m_NRSet[i].nSNR_C_S = 0;
	}
	m_NRSet[i].bTNR_UL_Enable = FALSE;
	m_NRSet[i].bSNR_UL_Enable = FALSE;
	m_NRSet[i].nTNR_UL_TH = m_NRSet[i].nTNR_L_C + 2;
	m_NRSet[i].nSNR_UL_TH_H = m_NRSet[i].nSNR_L_C_H + 2;
	m_NRSet[i].nSNR_UL_TH_V = m_NRSet[i].nSNR_L_C_V + 2;
}

void CNRItemDlg::SetUltraLowItemEnable(BOOL bEnable)
{
	int nID[] = {	IDC_CHECK_UL_EN, IDC_STATIC_UL,
					//IDC_CHECK_TNR_UL_EN, IDC_STATIC_TNR_UL_TH, IDC_SCROLLBAR_TNR_UL_TH, IDC_EDIT_TNR_UL_TH,
					//IDC_CHECK_SNR_UL_EN, IDC_STATIC_SNR_UL_TH_H, IDC_SCROLLBAR_SNR_UL_TH_H, IDC_EDIT_SNR_UL_TH_H, 
					//IDC_STATIC_SNR_UL_TH_V, IDC_SCROLLBAR_SNR_UL_TH_V, IDC_EDIT_SNR_UL_TH_V	
	};

	int i;
	for (i = 0; i < sizeof(nID)/sizeof(nID[0]); i++)
	{
		GetDlgItem(nID[i])->EnableWindow(bEnable);
		GetDlgItem(nID[i])->ShowWindow(bEnable?SW_SHOW:SW_HIDE);
	}
}

void CNRItemDlg::ShowOldUI(BOOL bEnable) // for 330 CVT
{
	int nID[] = {	
		IDC_STATIC_TNR_L_C, IDC_SCROLLBAR_TNR_L_C, IDC_EDIT_TNR_L_C,
		IDC_STATIC_TNR_C_C, IDC_SCROLLBAR_TNR_C_C, IDC_EDIT_TNR_C_C,
		IDC_STATIC_SNR_L_C_H, IDC_SCROLLBAR_SNR_L_C_H, IDC_EDIT_SNR_L_C_H,
		IDC_STATIC_SNR_L_C_V, IDC_SCROLLBAR_SNR_L_C_V, IDC_EDIT_SNR_L_C_V,
		IDC_STATIC_SNR_L_S_V, IDC_SCROLLBAR_SNR_L_S_V, IDC_EDIT_SNR_L_S_V,
		IDC_STATIC_SNR_C_C, IDC_SCROLLBAR_SNR_C_C, IDC_EDIT_SNR_C_C,
	};
	
	int i;
	for (i = 0; i < sizeof(nID)/sizeof(nID[0]); i++)
	{
		GetDlgItem(nID[i])->EnableWindow(bEnable);
		GetDlgItem(nID[i])->ShowWindow(bEnable?SW_SHOW:SW_HIDE);
	}
}


