
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NRItemSNRDlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CNoiseReductionNewSub3Dlg *g_pNRSub3;

/////////////////////////////////////////////////////////////////////////////
// CNRItemSNRDlg dialog


CNRItemSNRDlg::CNRItemSNRDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNRItemSNRDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNRItemSNRDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CNRItemSNRDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNRItemSNRDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNRItemSNRDlg, CDialog)
	//{{AFX_MSG_MAP(CNRItemSNRDlg)
	ON_WM_HSCROLL()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_LUMA_SEL, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_LUMA_CHK_MID, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_LUMA_TH1, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_LUMA_TH2, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_LUMA_GAIN1, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_LUMA_GAIN2, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_CHROMA_SEL, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_CHROMA_CHK_MID, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_CHROMA_TH1, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_CHROMA_TH2, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_CHROMA_GAIN1, OnDeltaposSpinSnr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_CHROMA_GAIN2, OnDeltaposSpinSnr)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNRItemSNRDlg message handlers

void CNRItemSNRDlg::InitialValue(BYTE type, BYTE srcndex)
{
	SNR_SET *pSNRSetLuma = &m_SNRSet_Luma[srcndex];
	SNR_SET *pSNRSetChroma = &m_SNRSet_Chroma[srcndex];
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;

	if (type == NR_TAB_CURGET)
	{
		memset(pSNRSetLuma, 0, sizeof(SNR_SET));
		memset(pSNRSetChroma, 0, sizeof(SNR_SET));
	}
	//if (tabSel == SNR_TAB_1)
	{
		pSNRSetLuma->snr_sel = 0;
		pSNRSetLuma->snr_chk_middle_pxl = 0;
		pSNRSetLuma->snr_th[0] = 20;
		pSNRSetLuma->snr_th[1] = 100;
		pSNRSetLuma->snr_gain[0] = 150;
		pSNRSetLuma->snr_gain[1] = 50;
		pSNRSetLuma->snr_slope = 0;

		pSNRSetChroma->snr_sel = 0;
		pSNRSetChroma->snr_chk_middle_pxl = 0;
		pSNRSetChroma->snr_th[0] = 20;
		pSNRSetChroma->snr_th[1] = 100;
		pSNRSetChroma->snr_gain[0] = 150;
		pSNRSetChroma->snr_gain[1] = 50;
		pSNRSetChroma->snr_slope = 0;
	}
	//else if (tabSel == SNR_TAB_2)
	{
	}
}

void CNRItemSNRDlg::CalcSlope(SNR_SET *pSNRSet)
{
	if (pSNRSet->snr_th[1]-pSNRSet->snr_th[0] == 0 || pSNRSet->snr_gain[0]-pSNRSet->snr_gain[1] == 0)
	{
		tmpSlope = 0;
	}
	else
	{
		tmpSlope =((double)pSNRSet->snr_gain[0]-(double)pSNRSet->snr_gain[1])/((double)pSNRSet->snr_th[1]-(double)pSNRSet->snr_th[0]);	
		if (tmpSlope > SNR_SLP_MAXVAL)
			tmpSlope = SNR_SLP_MAXVAL;
	}
	pSNRSet->snr_slope = tmpSlope*64;
}

BYTE CNRItemSNRDlg::GetRangeValue(int nIDC)
{
	BYTE range = 0;

	switch(nIDC)
	{
	case IDC_SPIN_SNR_LUMA_SEL:
	case IDC_SPIN_SNR_CHROMA_SEL:
		range = 3;
		break;
	case IDC_SPIN_SNR_LUMA_CHK_MID:
	case IDC_SPIN_SNR_CHROMA_CHK_MID:
		range = 1;
		break;
	case IDC_SPIN_SNR_LUMA_TH1:
	case IDC_SPIN_SNR_CHROMA_TH1:
	case IDC_SPIN_SNR_LUMA_TH2:
	case IDC_SPIN_SNR_CHROMA_TH2:
		range = 255;
		break;
	case IDC_SPIN_SNR_LUMA_GAIN1:
	case IDC_SPIN_SNR_CHROMA_GAIN1:
		range = 255;
		break;
	case IDC_SPIN_SNR_LUMA_GAIN2:
	case IDC_SPIN_SNR_CHROMA_GAIN2:
		range = 255;
		break;
	default:
		break;
	}

	return range;
}

BYTE CNRItemSNRDlg::GetLocalValue(int nIDC)
{
	SNR_SET *pSNRSetLuma = &m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
	BYTE value = 0;

	switch(nIDC)
	{
	case IDC_SPIN_SNR_LUMA_SEL:
		value = pSNRSetLuma->snr_sel;
		break;
	case IDC_SPIN_SNR_LUMA_CHK_MID:
		value = pSNRSetLuma->snr_chk_middle_pxl;
		break;
	case IDC_SPIN_SNR_LUMA_TH1:
		value = pSNRSetLuma->snr_th[0];
		break;
	case IDC_SPIN_SNR_LUMA_TH2:
		value = pSNRSetLuma->snr_th[1];
		break;
	case IDC_SPIN_SNR_LUMA_GAIN1:
		value = pSNRSetLuma->snr_gain[0];
		break;
	case IDC_SPIN_SNR_LUMA_GAIN2:
		value = pSNRSetLuma->snr_gain[1];
		break;
	case IDC_SPIN_SNR_CHROMA_SEL:
		value = pSNRSetChroma->snr_sel;
		break;
	case IDC_SPIN_SNR_CHROMA_CHK_MID:
		value = pSNRSetChroma->snr_chk_middle_pxl;
		break;
	case IDC_SPIN_SNR_CHROMA_TH1:
		value = pSNRSetChroma->snr_th[0];
		break;
	case IDC_SPIN_SNR_CHROMA_TH2:
		value = pSNRSetChroma->snr_th[1];
		break;
	case IDC_SPIN_SNR_CHROMA_GAIN1:
		value = pSNRSetChroma->snr_gain[0];
		break;
	case IDC_SPIN_SNR_CHROMA_GAIN2:
		value = pSNRSetChroma->snr_gain[1];
		break;
	default:
		break;
	}

	return value;
}

BOOL CNRItemSNRDlg::UpdateValue(int nIDC, WORD value)
{
	SNR_SET *pSNRSetLuma = &m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
	BOOL bLuma = FALSE;
	int index = nIDC;

	switch(nIDC)
	{
	case IDC_SPIN_SNR_LUMA_SEL:
		pSNRSetLuma->snr_sel = value;
		bLuma = TRUE;
		break;
	case IDC_SPIN_SNR_LUMA_CHK_MID:
		pSNRSetLuma->snr_chk_middle_pxl = value;
		bLuma = TRUE;
		break;
	case IDC_SPIN_SNR_LUMA_TH1:
		pSNRSetLuma->snr_th[0] = value;
		bLuma = TRUE;
		index = 0;
		break;
	case IDC_SPIN_SNR_LUMA_TH2:
		pSNRSetLuma->snr_th[1] = value;
		bLuma = TRUE;
		break;
	case IDC_SPIN_SNR_LUMA_GAIN1:
		pSNRSetLuma->snr_gain[0] = value;
		bLuma = TRUE;
		index = 0;
		break;
	case IDC_SPIN_SNR_LUMA_GAIN2:
		pSNRSetLuma->snr_gain[1] = value;
		bLuma = TRUE;
		index = 1;
		break;
	case IDC_SPIN_SNR_CHROMA_SEL:
		pSNRSetChroma->snr_sel = value;
		break;
	case IDC_SPIN_SNR_CHROMA_CHK_MID:
		pSNRSetChroma->snr_chk_middle_pxl = value;
		break;
	case IDC_SPIN_SNR_CHROMA_TH1:
		pSNRSetChroma->snr_th[0] = value;
		index = 0;
		break;
	case IDC_SPIN_SNR_CHROMA_TH2:
		pSNRSetChroma->snr_th[1] = value;
		break;
	case IDC_SPIN_SNR_CHROMA_GAIN1:
		pSNRSetChroma->snr_gain[0] = value;
		index = 0;
		break;
	case IDC_SPIN_SNR_CHROMA_GAIN2:
		pSNRSetChroma->snr_gain[1] = value;
		index = 1;
		break;
	default:
		return FALSE;
	}

	CalcSlope(pSNRSetLuma);
	CalcSlope(pSNRSetChroma);
	if (g_pNRSub3)
	{
		g_pNRSub3->SetModifiedValue(index, bLuma);
	}

	return TRUE;
}

void CNRItemSNRDlg::SetDlgItem(int nID)
{
	SNR_SET *pSNRSetLuma = &m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];

	if (nID == ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_SEL, pSNRSetLuma->snr_sel, FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_CHK_MID, pSNRSetLuma->snr_chk_middle_pxl, FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_TH1, pSNRSetLuma->snr_th[0], FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_TH2, pSNRSetLuma->snr_th[1], FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_GAIN1, pSNRSetLuma->snr_gain[0], FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_GAIN2, pSNRSetLuma->snr_gain[1], FALSE);
	}
	if (nID == ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_SEL, pSNRSetChroma->snr_sel, FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_CHK_MID, pSNRSetChroma->snr_chk_middle_pxl, FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_TH1, pSNRSetChroma->snr_th[0], FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_TH2, pSNRSetChroma->snr_th[1], FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_GAIN1, pSNRSetChroma->snr_gain[0], FALSE);
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_GAIN2, pSNRSetChroma->snr_gain[1], FALSE);
	}
	if (nID == ID_ALL || nID == ID_SLP)
	{
		SetDlgItemInt(IDC_EDIT_SNR_LUMA_SLOPE, pSNRSetLuma->snr_slope, TRUE);
		SetDlgItemInt(IDC_EDIT_SNR_CHROMA_SLOPE, pSNRSetChroma->snr_slope, TRUE);
	}
}

void CNRItemSNRDlg::LimitRange(int &value, int min, int max)
{
	value = (value > max) ? max : ((value < min) ? min : value);
}

BOOL CNRItemSNRDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int value = 0, nIDC = 0;

	switch (wNotify)
	{
	case BN_CLICKED:
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
		case IDC_EDIT_SNR_LUMA_SEL:
			nIDC = IDC_SPIN_SNR_LUMA_SEL;
			break;
		case IDC_EDIT_SNR_LUMA_CHK_MID:
			nIDC = IDC_SPIN_SNR_LUMA_CHK_MID;
			break;
		case IDC_EDIT_SNR_LUMA_TH1:
			nIDC = IDC_SPIN_SNR_LUMA_TH1;
			break;
		case IDC_EDIT_SNR_LUMA_TH2:
			nIDC = IDC_SPIN_SNR_LUMA_TH2;
			break;
		case IDC_EDIT_SNR_LUMA_GAIN1:
			nIDC = IDC_SPIN_SNR_LUMA_GAIN1;
			break;
		case IDC_EDIT_SNR_LUMA_GAIN2:
			nIDC = IDC_SPIN_SNR_LUMA_GAIN2;
			break;
		case IDC_EDIT_SNR_CHROMA_SEL:
			nIDC = IDC_SPIN_SNR_CHROMA_SEL;
			break;
		case IDC_EDIT_SNR_CHROMA_CHK_MID:
			nIDC = IDC_SPIN_SNR_CHROMA_CHK_MID;
			break;
		case IDC_EDIT_SNR_CHROMA_TH1:
			nIDC = IDC_SPIN_SNR_CHROMA_TH1;
			break;
		case IDC_EDIT_SNR_CHROMA_TH2:
			nIDC = IDC_SPIN_SNR_CHROMA_TH2;
			break;
		case IDC_EDIT_SNR_CHROMA_GAIN1:
			nIDC = IDC_SPIN_SNR_CHROMA_GAIN1;
			break;
		case IDC_EDIT_SNR_CHROMA_GAIN2:
			nIDC = IDC_SPIN_SNR_CHROMA_GAIN2;
			break;
		default:
			break;
		}
		if (nIDC && g_pNRSub3)
		{
			value = GetDlgItemInt(nCtrlID);
			LimitRange(value, 0, GetRangeValue(nIDC));
			if (GetLocalValue(nIDC) != value && UpdateValue(nIDC, value))
			{
				SetDlgItem(ID_SLP);
				g_pNRSub3->DrawSNRMapCurve();
			}
		}
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNRItemSNRDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CNRItemSNRDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		g_pNRSub3->DrawSNRMapCurve();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CNRItemSNRDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	int nIDC;

	nIDC = IDC_SPIN_SNR_LUMA_SEL;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_LUMA_CHK_MID;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_LUMA_TH1;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_LUMA_TH2;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_LUMA_GAIN1;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_LUMA_GAIN2;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));

	nIDC = IDC_SPIN_SNR_CHROMA_SEL;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_CHROMA_CHK_MID;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_CHROMA_TH1;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_CHROMA_TH2;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_CHROMA_GAIN1;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_SNR_CHROMA_GAIN2;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNRItemSNRDlg::OnDeltaposSpinSnr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int value = GetLocalValue(pNMHDR->idFrom)+pNMUpDown->iDelta;

	LimitRange(value, 0, GetRangeValue(pNMHDR->idFrom));
	if (UpdateValue(pNMHDR->idFrom, value))
	{
		SetDlgItem(ID_ALL);
		g_pNRSub3->DrawSNRMapCurve();
	}

	*pResult = 0;
}

