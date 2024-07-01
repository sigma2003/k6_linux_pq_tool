/*
*SPDX-FileContributor:  NRITEMMPEG implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NRItemMpegDlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CNRItemMpegDlg dialog


CNRItemMpegDlg::CNRItemMpegDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNRItemMpegDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNRItemMpegDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	for (int i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
	{
		memset((void*)&m_MpegNRSet[i], 0, sizeof(MPEGNRSET));
	}
}


void CNRItemMpegDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNRItemMpegDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNRItemMpegDlg, CDialog)
	//{{AFX_MSG_MAP(CNRItemMpegDlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNRItemMpegDlg message handlers

BOOL CNRItemMpegDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_B_NR_C))->SetScrollRange(0, 9, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_B_NR_S))->SetScrollRange(0, 9, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_M_NR_C))->SetScrollRange(0, 9, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_M_NR_S))->SetScrollRange(0, 9, TRUE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CNRItemMpegDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNRItemMpegDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CNRItemMpegDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

	MPEGNRSET *nrSet = &m_MpegNRSet[g_pNoiseReduction->m_nNRMapIdxSel];

	switch(iID)
	{
	case IDC_SCROLLBAR_B_NR_C:
		nrSet->nB_NR_C = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_B_NR_S:
		nrSet->nB_NR_S = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_M_NR_C:
		nrSet->nM_NR_C = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_M_NR_S:
		nrSet->nM_NR_S = pScrollBar->GetScrollPos();
		break;
	default:
		;
	}

	if (g_CFrmConnect->m_bTvConnect && nSBCode == SB_ENDSCROLL && g_pNoiseReduction->m_bNRSync) g_pNoiseReduction->m_dlgNRSub1.SetValue(ID_MNR_PAGE, iID);
	SetDlgItem();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CNRItemMpegDlg::SetDlgItem()
{
	char szText[32];

	MPEGNRSET *nrSet = &m_MpegNRSet[g_pNoiseReduction->m_nNRMapIdxSel];

	sprintf(szText, "%d", nrSet->nB_NR_C);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_B_NR_C))->SetScrollPos(nrSet->nB_NR_C);
	SetDlgItemText(IDC_EDIT_B_NR_C, szText);
	sprintf(szText, "%d", nrSet->nB_NR_S);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_B_NR_S))->SetScrollPos(nrSet->nB_NR_S);
	SetDlgItemText(IDC_EDIT_B_NR_S, szText);
	sprintf(szText, "%d", nrSet->nM_NR_C);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_M_NR_C))->SetScrollPos(nrSet->nM_NR_C);
	SetDlgItemText(IDC_EDIT_M_NR_C, szText);
	sprintf(szText, "%d", nrSet->nM_NR_S);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_M_NR_S))->SetScrollPos(nrSet->nM_NR_S);
	SetDlgItemText(IDC_EDIT_M_NR_S, szText);
}

void CNRItemMpegDlg::InitialValue(int nStrength, int i)
{

	if (nStrength == 0)
	{
		m_MpegNRSet[i].nB_NR_C = m_MpegNRSet[i].nB_NR_S = m_MpegNRSet[i].nM_NR_C = m_MpegNRSet[i].nM_NR_S = 2;
	}
	else if (nStrength == 1)
	{
		m_MpegNRSet[i].nB_NR_C = m_MpegNRSet[i].nB_NR_S = m_MpegNRSet[i].nM_NR_C = m_MpegNRSet[i].nM_NR_S = 5;
	}
	else if (nStrength == 2)
	{
		m_MpegNRSet[i].nB_NR_C = m_MpegNRSet[i].nB_NR_S = m_MpegNRSet[i].nM_NR_C = m_MpegNRSet[i].nM_NR_S = 8;
	}
	else if (nStrength == 3)
	{
		m_MpegNRSet[i].nB_NR_C = m_MpegNRSet[i].nB_NR_S = m_MpegNRSet[i].nM_NR_C = m_MpegNRSet[i].nM_NR_S = 0;
	}
}