/*
*SPDX-FileContributor:  TNR item implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NRItemTNRDlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CNoiseReductionNewSub2Dlg *g_pNRSub2;

/////////////////////////////////////////////////////////////////////////////
// CNRItemTNRDlg dialog


CNRItemTNRDlg::CNRItemTNRDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNRItemTNRDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNRItemTNRDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CNRItemTNRDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNRItemTNRDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNRItemTNRDlg, CDialog)
	//{{AFX_MSG_MAP(CNRItemTNRDlg)
	ON_WM_HSCROLL()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_THR0, OnDeltaposSpinThr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC0, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_THR1, OnDeltaposSpinThr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_THR2, OnDeltaposSpinThr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_THR3, OnDeltaposSpinThr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_THR4, OnDeltaposSpinThr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_THR5, OnDeltaposSpinThr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC1, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC2, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC3, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC4, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC5, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_FAC6, OnDeltaposSpinFac)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TNR_MAP_ALPHA_INIT, OnDeltaposSpinAlphaInit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNRItemTNRDlg message handlers

int CNRItemTNRDlg::GetActiveMapIdx()
{
	return m_bIsCurGetPage ? 0 : g_pNoiseReduction->m_nNRMapIdxSel;
}


WORD CNRItemTNRDlg::GetLocalValue(int nIDC)
{
	TNR_SET *pTNRSet = &m_TNRSet[GetActiveMapIdx()];
	DWORD value = 0;

	switch(nIDC)
	{
	case IDC_SPIN_TNR_MAP_THR0:
		value = pTNRSet->tnr_map_thr[0];
		break;
	case IDC_SPIN_TNR_MAP_THR1:
		value = pTNRSet->tnr_map_thr[1];
		break;
	case IDC_SPIN_TNR_MAP_THR2:
		value = pTNRSet->tnr_map_thr[2];
		break;
	case IDC_SPIN_TNR_MAP_THR3:
		value = pTNRSet->tnr_map_thr[3];
		break;
	case IDC_SPIN_TNR_MAP_THR4:
		value = pTNRSet->tnr_map_thr[4];
		break;
	case IDC_SPIN_TNR_MAP_THR5:
		value = pTNRSet->tnr_map_thr[5];
		break;
	case IDC_SPIN_TNR_MAP_FAC0:
		value = pTNRSet->tnr_map_fac[0];
		break;
	case IDC_SPIN_TNR_MAP_FAC1:
		value = pTNRSet->tnr_map_fac[1];
		break;
	case IDC_SPIN_TNR_MAP_FAC2:
		value = pTNRSet->tnr_map_fac[2];
		break;
	case IDC_SPIN_TNR_MAP_FAC3:
		value = pTNRSet->tnr_map_fac[3];
		break;
	case IDC_SPIN_TNR_MAP_FAC4:
		value = pTNRSet->tnr_map_fac[4];
		break;
	case IDC_SPIN_TNR_MAP_FAC5:
		value = pTNRSet->tnr_map_fac[5];
		break;
	case IDC_SPIN_TNR_MAP_FAC6:
		value = pTNRSet->tnr_map_fac[6];
		break;
	case IDC_SPIN_TNR_MAP_ALPHA_INIT:
		value = pTNRSet->alpha_init;
		break;
	default:
		break;
	}

	return value;
}


BOOL CNRItemTNRDlg::UpdateValue(int nIDC, WORD value)
{
	TNR_SET *pTNRSet = &m_TNRSet[GetActiveMapIdx()];
	int index = 0;

	switch(nIDC)
	{
	case IDC_SPIN_TNR_MAP_THR0:
		pTNRSet->tnr_map_thr[0] = value;
		index = 1;
		break;
	case IDC_SPIN_TNR_MAP_THR1:
		pTNRSet->tnr_map_thr[1] = value;
		index = 2;
		break;
	case IDC_SPIN_TNR_MAP_THR2:
		pTNRSet->tnr_map_thr[2] = value;
		index = 3;
		break;
	case IDC_SPIN_TNR_MAP_THR3:
		pTNRSet->tnr_map_thr[3] = value;
		index = 4;
		break;
	case IDC_SPIN_TNR_MAP_THR4:
		pTNRSet->tnr_map_thr[4] = value;
		index = 5;
		break;
	case IDC_SPIN_TNR_MAP_THR5:
		pTNRSet->tnr_map_thr[5] = value;
		index = 6;
		break;
	case IDC_SPIN_TNR_MAP_FAC0:
		pTNRSet->tnr_map_fac[0] = value;
		index = 0;
		break;
	case IDC_SPIN_TNR_MAP_FAC1:
		pTNRSet->tnr_map_fac[1] = value;
		index = 1;
		break;
	case IDC_SPIN_TNR_MAP_FAC2:
		pTNRSet->tnr_map_fac[2] = value;
		index = 2;
		break;
	case IDC_SPIN_TNR_MAP_FAC3:
		pTNRSet->tnr_map_fac[3] = value;
		index = 3;
		break;
	case IDC_SPIN_TNR_MAP_FAC4:
		pTNRSet->tnr_map_fac[4] = value;
		index = 4;
		break;
	case IDC_SPIN_TNR_MAP_FAC5:
		pTNRSet->tnr_map_fac[5] = value;
		index = 5;
		break;
	case IDC_SPIN_TNR_MAP_FAC6:
		pTNRSet->tnr_map_fac[6] = value;
		index = 6;
		break;
	case IDC_SPIN_TNR_MAP_ALPHA_INIT:
		pTNRSet->alpha_init = value;
		index = 0;
		break;
	default:
		return FALSE;
	}

	CalcSlope(pTNRSet);
	if (g_pNRSub2)
	{
		g_pNRSub2->SetModifiedValue(index);
	}

	return TRUE;
}

void CNRItemTNRDlg::SetDlgItem(int nID)
{
	TNR_SET *pTNRSet = &m_TNRSet[GetActiveMapIdx()];
	int tabSel = g_pNoiseReduction->m_nNRTabSel - NR_TAB_SEL_TNR;
	BOOL bShowAlphaInit = (tabSel == TNR_TAB_TNR || tabSel == TNR_TAB_TNRZ);
	if (nID == ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_TNR_MAP_THR0, pTNRSet->tnr_map_thr[0], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_THR1, pTNRSet->tnr_map_thr[1], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_THR2, pTNRSet->tnr_map_thr[2], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_THR3, pTNRSet->tnr_map_thr[3], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_THR4, pTNRSet->tnr_map_thr[4], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_THR5, pTNRSet->tnr_map_thr[5], FALSE);
	}
	if (nID == ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC0, pTNRSet->tnr_map_fac[0], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC1, pTNRSet->tnr_map_fac[1], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC2, pTNRSet->tnr_map_fac[2], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC3, pTNRSet->tnr_map_fac[3], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC4, pTNRSet->tnr_map_fac[4], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC5, pTNRSet->tnr_map_fac[5], FALSE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_FAC6, pTNRSet->tnr_map_fac[6], FALSE);
	}
	if (nID == ID_ALL || nID == ID_SLP)
	{
		SetDlgItemInt(IDC_EDIT_TNR_MAP_SLP0, pTNRSet->tnr_map_slp[0], TRUE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_SLP1, pTNRSet->tnr_map_slp[1], TRUE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_SLP2, pTNRSet->tnr_map_slp[2], TRUE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_SLP3, pTNRSet->tnr_map_slp[3], TRUE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_SLP4, pTNRSet->tnr_map_slp[4], TRUE);
		SetDlgItemInt(IDC_EDIT_TNR_MAP_SLP5, pTNRSet->tnr_map_slp[5], TRUE);
	}
	if (nID == ID_ALL)
	{
		GetDlgItem(IDC_EDIT_TNR_MAP_Alpha_Init)->ShowWindow(bShowAlphaInit ? SW_SHOW : SW_HIDE);
		GetDlgItem(IDC_SPIN_TNR_MAP_ALPHA_INIT)->ShowWindow(bShowAlphaInit ? SW_SHOW : SW_HIDE);
		GetDlgItem(IDC_STATIC_ALPHA_INIT)->ShowWindow(bShowAlphaInit ? SW_SHOW : SW_HIDE);
		if (bShowAlphaInit)
		{
			SetDlgItemInt(IDC_EDIT_TNR_MAP_Alpha_Init, pTNRSet->alpha_init, FALSE);
		}
	}
}

void CNRItemTNRDlg::LimitRange(int &value, int min, int max)
{
	value = (value > max) ? max : ((value < min) ? min : value);
}

BOOL CNRItemTNRDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int value = 0, maxVal = 0, nIDC = 0;

	switch (wNotify)
	{
	case BN_CLICKED:
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
		case IDC_EDIT_TNR_MAP_THR0:
			nIDC = IDC_SPIN_TNR_MAP_THR0;
			maxVal = TNR_THR_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_THR1:
			nIDC = IDC_SPIN_TNR_MAP_THR1;
			maxVal = TNR_THR_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_THR2:
			nIDC = IDC_SPIN_TNR_MAP_THR2;
			maxVal = TNR_THR_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_THR3:
			nIDC = IDC_SPIN_TNR_MAP_THR3;
			maxVal = TNR_THR_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_THR4:
			nIDC = IDC_SPIN_TNR_MAP_THR4;
			maxVal = TNR_THR_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_THR5:
			nIDC = IDC_SPIN_TNR_MAP_THR5;
			maxVal = TNR_THR_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC0:
			nIDC = IDC_SPIN_TNR_MAP_FAC0;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC1:
			nIDC = IDC_SPIN_TNR_MAP_FAC1;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC2:
			nIDC = IDC_SPIN_TNR_MAP_FAC2;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC3:
			nIDC = IDC_SPIN_TNR_MAP_FAC3;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC4:
			nIDC = IDC_SPIN_TNR_MAP_FAC4;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC5:
			nIDC = IDC_SPIN_TNR_MAP_FAC5;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_FAC6:
			nIDC = IDC_SPIN_TNR_MAP_FAC6;
			maxVal = TNR_FAC_MAXVAL;
			break;
		case IDC_EDIT_TNR_MAP_Alpha_Init:
			nIDC = IDC_SPIN_TNR_MAP_ALPHA_INIT;
			maxVal = TNR_ALPHA_INIT_MAX;
			break;
		default:
			break;
		}
		if (nIDC && g_pNRSub2)
		{
			value = GetDlgItemInt(nCtrlID);
			LimitRange(value, 0, maxVal);
			if (GetLocalValue(nIDC) != value && UpdateValue(nIDC, value))
			{
				SetDlgItem(ID_SLP);
				g_pNRSub2->DrawTNRMapCurve();
			}
		}
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNRItemTNRDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CNRItemTNRDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		SetDlgItem(ID_ALL);
		g_pNRSub2->DrawTNRMapCurve();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CNRItemTNRDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_EDIT_TNR_MAP_THR0)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_THR1)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_THR2)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_THR3)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_THR4)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_THR5)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC0)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC1)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC2)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC3)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC4)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC5)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_FAC6)->ModifyStyle(0, ES_NUMBER);
	GetDlgItem(IDC_EDIT_TNR_MAP_Alpha_Init)->ModifyStyle(0, ES_NUMBER);

	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_THR0))->SetRange(0, TNR_THR_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_THR1))->SetRange(0, TNR_THR_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_THR2))->SetRange(0, TNR_THR_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_THR3))->SetRange(0, TNR_THR_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_THR4))->SetRange(0, TNR_THR_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_THR5))->SetRange(0, TNR_THR_MAXVAL);

	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC0))->SetRange(0, TNR_FAC_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC1))->SetRange(0, TNR_FAC_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC2))->SetRange(0, TNR_FAC_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC3))->SetRange(0, TNR_FAC_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC4))->SetRange(0, TNR_FAC_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC5))->SetRange(0, TNR_FAC_MAXVAL);
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TNR_MAP_FAC6))->SetRange(0, TNR_FAC_MAXVAL);

	m_bIsCurGetPage = FALSE;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNRItemTNRDlg::OnDeltaposSpinThr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int value = GetLocalValue(pNMHDR->idFrom)+pNMUpDown->iDelta;

	LimitRange(value, 0, TNR_THR_MAXVAL);
	if (UpdateValue(pNMHDR->idFrom, value))
	{
		SetDlgItem(ID_ALL);
		g_pNRSub2->DrawTNRMapCurve();
	}

	*pResult = 0;
}

void CNRItemTNRDlg::OnDeltaposSpinFac(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int value = GetLocalValue(pNMHDR->idFrom)+pNMUpDown->iDelta;

	LimitRange(value, 0, TNR_FAC_MAXVAL);
	if (UpdateValue(pNMHDR->idFrom, value))
	{
		SetDlgItem(ID_ALL);
		g_pNRSub2->DrawTNRMapCurve();
	}
	
	*pResult = 0;
}

void CNRItemTNRDlg::OnDeltaposSpinAlphaInit(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int value = GetLocalValue(pNMHDR->idFrom) + pNMUpDown->iDelta;

	LimitRange(value, 0, TNR_ALPHA_INIT_MAX);
	if (UpdateValue(pNMHDR->idFrom, value))
	{
		SetDlgItem(ID_ALL);
	}

	*pResult = 0;
}

void CNRItemTNRDlg::InitialValue(BYTE type, BYTE srcndex)
{
	TNR_SET *pTNRSet = &m_TNRSet[srcndex];
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;

	if (type == NR_TAB_CURGET)
	{
		memset(pTNRSet, 0, sizeof(TNR_SET));
	}
	else if (tabSel == TNR_TAB_TNR || tabSel == TNR_TAB_TNRSNR || tabSel == TNR_TAB_TNRC)
	{
		pTNRSet->tnr_map_thr[0] = 16;
		pTNRSet->tnr_map_thr[1] = 32;
		pTNRSet->tnr_map_thr[2] = 48;
		pTNRSet->tnr_map_thr[3] = 64;
		pTNRSet->tnr_map_thr[4] = 80;
		pTNRSet->tnr_map_thr[5] = 96;
		pTNRSet->tnr_map_fac[0] = 8;
		pTNRSet->tnr_map_fac[1] = 19;
		pTNRSet->tnr_map_fac[2] = 34;
		pTNRSet->tnr_map_fac[3] = 49;
		pTNRSet->tnr_map_fac[4] = 60;
		pTNRSet->tnr_map_fac[5] = 68;
		pTNRSet->tnr_map_fac[6] = 80;
	}
	else
	{
		pTNRSet->tnr_map_thr[0] = 12;
		pTNRSet->tnr_map_thr[1] = 24;
		pTNRSet->tnr_map_thr[2] = 32;
		pTNRSet->tnr_map_thr[3] = 48;
		pTNRSet->tnr_map_thr[4] = 64;
		pTNRSet->tnr_map_thr[5] = 82;
		pTNRSet->tnr_map_fac[0] = 0;
		pTNRSet->tnr_map_fac[1] = 27;
		pTNRSet->tnr_map_fac[2] = 40;
		pTNRSet->tnr_map_fac[3] = 55;
		pTNRSet->tnr_map_fac[4] = 68;
		pTNRSet->tnr_map_fac[5] = 77;
		pTNRSet->tnr_map_fac[6] = 90;
	}

	if (tabSel == TNR_TAB_TNR)
	{
		pTNRSet->alpha_init = 20;
	}
	else if (tabSel == TNR_TAB_TNRZ)
	{
		pTNRSet->alpha_init = 4;
	}
}

BYTE CNRItemTNRDlg::GetTNRDiv()
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-1;
	BYTE div = 128;

	div = (tabSel == TNR_TAB_TNRC || tabSel == TNR_TAB_TNRZC) ? 64 : 32;

	return div;
}

void CNRItemTNRDlg::CalcSlope(TNR_SET *pTNRSet)
{
	WORD thrVal, facVal;
	int i;

	for (i=0; i<TNR_MAP_SLP_NUM; i++)
	{
		thrVal = (i > 0) ? (double)pTNRSet->tnr_map_thr[i-1] : 0;
		facVal = (double)pTNRSet->tnr_map_fac[i+1];
		if ((pTNRSet->tnr_map_thr[i]-thrVal <= 0 || facVal-pTNRSet->tnr_map_fac[i] <= 0))
		{
			pTNRSet->tnr_map_slp[i] = 0;
		}
		else
		{
			pTNRSet->tnr_map_slp[i] = ((facVal-pTNRSet->tnr_map_fac[i])*GetTNRDiv())/(pTNRSet->tnr_map_thr[i]-thrVal);
			if (pTNRSet->tnr_map_slp[i] > TNR_SLP_MAXVAL)
				pTNRSet->tnr_map_slp[i] = TNR_SLP_MAXVAL;
		}
	}
}
