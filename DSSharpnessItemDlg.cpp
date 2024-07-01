/*
*SPDX-FileContributor:  DSSharpness implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DSSharpnessItemDlg.h"
#include "DSSharpnessDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CDSSharpnessDlg *g_pDSSharpness;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessItemDlg dialog


CDSSharpnessItemDlg::CDSSharpnessItemDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDSSharpnessItemDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDSSharpnessItemDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDSSharpnessItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDSSharpnessItemDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDSSharpnessItemDlg, CDialog)
	//{{AFX_MSG_MAP(CDSSharpnessItemDlg)
	ON_WM_HSCROLL()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DIFF_0, OnSpin)
	ON_WM_VSCROLL()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN_0, OnSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DIFF_1, OnSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN_1, OnSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DIFF_2, OnSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN_2, OnSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DIFF_3, OnSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN_3, OnSpin)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessItemDlg message handlers

BOOL CDSSharpnessItemDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_O_S))->SetScrollRange(0, 255, TRUE); // Over Shoot Limit
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_U_S))->SetScrollRange(0, 255, TRUE); // Over Shoot Limit

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDSSharpnessItemDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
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

BOOL CDSSharpnessItemDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CDSSharpnessItemDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

	DSSHARPBASE *dsshrpBase = &g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel].dsshrp[m_nType][g_pDSSharpness->m_nTabSel[m_nType]];;

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_O_S:
		if (dsshrpBase->ucOSLimit[3])
			dsshrpBase->ucOSLimit[g_pDSSharpness->m_nResSel] = pScrollBar->GetScrollPos();
		else
			dsshrpBase->nOSLimit = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_U_S:
		if (dsshrpBase->ucUSLimit[3])
			dsshrpBase->ucUSLimit[g_pDSSharpness->m_nResSel] = pScrollBar->GetScrollPos();
		else
			dsshrpBase->nUSLimit = pScrollBar->GetScrollPos();
		break;

	default:
		;
	}

	CalcRegToPointAndUpdateUI();

	if (SB_ENDSCROLL == nSBCode)
	{
		g_pDSSharpness->m_undoQueueDSSharp[g_pDSSharpness->m_nDSSharpSrcIdxSel].AddQueue();
		if (g_CFrmConnect->m_bTvConnect & g_pDSSharpness->m_bSync) g_pDSSharpness->SetValue();
	}
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDSSharpnessItemDlg::CalcRegToPointAndUpdateUI(BOOL bEnableFix/*=TRUE*/)
{

	DSSHARPBASE *dsshrpBase = &g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel].dsshrp[m_nType][g_pDSSharpness->m_nTabSel[m_nType]];;

	if (bEnableFix)
	{
		if (dsshrpBase->nFac1 < dsshrpBase->nFac0) dsshrpBase->nFac1 = dsshrpBase->nFac0;
		if (dsshrpBase->nTh1 < dsshrpBase->nTh0) dsshrpBase->nTh1 = dsshrpBase->nTh0;
		if (dsshrpBase->nFac2 > dsshrpBase->nFac1 || dsshrpBase->nSlope1 == 0) dsshrpBase->nFac2 = dsshrpBase->nFac1;
	}

	m_dsshrpPT.npt0.x = dsshrpBase->nTh0;
	m_dsshrpPT.npt0.y = dsshrpBase->nFac0;
	if(dsshrpBase->nSlope0 != 0) m_dsshrpPT.npt1.x = dsshrpBase->nTh0 + 512*(dsshrpBase->nFac1-dsshrpBase->nFac0)/dsshrpBase->nSlope0;
	else m_dsshrpPT.npt1.x = dsshrpBase->nTh0;
	m_dsshrpPT.npt1.y = dsshrpBase->nFac1;
	m_dsshrpPT.npt2.x = dsshrpBase->nTh1;
	m_dsshrpPT.npt2.y = dsshrpBase->nFac1;
	if(dsshrpBase->nSlope1 != 0) m_dsshrpPT.npt3.x = (dsshrpBase->nFac1-dsshrpBase->nFac2)*512/dsshrpBase->nSlope1+dsshrpBase->nTh1;
	else m_dsshrpPT.npt3.x = dsshrpBase->nTh1+32;
	m_dsshrpPT.npt3.y = dsshrpBase->nFac2;

	// Fix outline
	if (m_dsshrpPT.npt1.x < m_dsshrpPT.npt0.x) m_dsshrpPT.npt1.x = m_dsshrpPT.npt0.x;
	if (m_dsshrpPT.npt2.x < m_dsshrpPT.npt1.x) m_dsshrpPT.npt2.x = m_dsshrpPT.npt1.x;
	if (m_dsshrpPT.npt3.x < m_dsshrpPT.npt2.x) m_dsshrpPT.npt3.x = m_dsshrpPT.npt2.x;

	UpdateUI();
}

void CDSSharpnessItemDlg::UpdateUI()
{
	int nLimitTemp;

	DSSHARPBASE *dsshrpBase = &g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel].dsshrp[m_nType][g_pDSSharpness->m_nTabSel[m_nType]];

	SetDlgItemInt(IDC_EDIT_DIFF_0, m_dsshrpPT.npt0.x);
	SetDlgItemInt(IDC_EDIT_GAIN_0, m_dsshrpPT.npt0.y);
	SetDlgItemInt(IDC_EDIT_DIFF_1, m_dsshrpPT.npt1.x);
	SetDlgItemInt(IDC_EDIT_GAIN_1, m_dsshrpPT.npt1.y);
	SetDlgItemInt(IDC_EDIT_DIFF_2, m_dsshrpPT.npt2.x);
	SetDlgItemInt(IDC_EDIT_GAIN_2, m_dsshrpPT.npt2.y);
	SetDlgItemInt(IDC_EDIT_DIFF_3, m_dsshrpPT.npt3.x);
	SetDlgItemInt(IDC_EDIT_GAIN_3, m_dsshrpPT.npt3.y);

	nLimitTemp = dsshrpBase->ucOSLimit[3]?dsshrpBase->ucOSLimit[g_pDSSharpness->m_nResSel]:dsshrpBase->nOSLimit;
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_O_S))->SetScrollPos(nLimitTemp);
	SetDlgItemInt(IDC_EDIT_O_S, nLimitTemp);
	nLimitTemp = dsshrpBase->ucUSLimit[3]?dsshrpBase->ucUSLimit[g_pDSSharpness->m_nResSel]:dsshrpBase->nUSLimit;
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_U_S))->SetScrollPos(nLimitTemp);
	SetDlgItemInt(IDC_EDIT_U_S, nLimitTemp);

	if (TYPE_LUMA == m_nType) g_pDSSharpness->DrawCurve(TYPE_LUMA);
	else g_pDSSharpness->DrawCurve(TYPE_CHROMA);
}

void CDSSharpnessItemDlg::OnSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	DSSHARPBASE *dsshrpBase = &g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel].dsshrp[m_nType][g_pDSSharpness->m_nTabSel[m_nType]];;
/*
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_DIFF_0))->SetRange(0, 1023); // th0
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_GAIN_0))->SetRange(0, 127); // fac0
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_DIFF_1))->SetRange(0, 4095); // slope0
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_GAIN_1))->SetRange(0, 127); // fac1
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_DIFF_2))->SetRange(0, 1023); // th1
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_GAIN_2))->SetRange(0, 127); // fac1
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_DIFF_3))->SetRange(0, 1023); // x3
	((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_GAIN_3))->SetRange(0, 4095); // slope1
*/

	switch(pNMHDR->idFrom)
	{
	case IDC_SPIN_DIFF_0:
		dsshrpBase->nTh0 -= pNMUpDown->iDelta;
		if (dsshrpBase->nTh0 < 0) dsshrpBase->nTh0 = 0;
		if (dsshrpBase->nTh0 > 1023) dsshrpBase->nTh0 = 1023;
		break;
	case IDC_SPIN_GAIN_0:
		dsshrpBase->nFac0 -= pNMUpDown->iDelta;
		if (dsshrpBase->nFac0 < 0) dsshrpBase->nFac0 = 0;
		if (dsshrpBase->nFac0 > 127) dsshrpBase->nFac0 = 127;
		break;
	case IDC_SPIN_DIFF_1:
		dsshrpBase->nSlope0 += pNMUpDown->iDelta;
		if (dsshrpBase->nSlope0 < 0) dsshrpBase->nSlope0 = 0;
		if (dsshrpBase->nSlope0 > 4095) dsshrpBase->nSlope0 = 4095;
		break;
	case IDC_SPIN_GAIN_1:
		dsshrpBase->nFac1 -= pNMUpDown->iDelta;
		if (dsshrpBase->nFac1 < 0) dsshrpBase->nFac1 = 0;
		if (dsshrpBase->nFac1 > 127) dsshrpBase->nFac1 = 127;
		break;
	case IDC_SPIN_DIFF_2:
		dsshrpBase->nTh1 -= pNMUpDown->iDelta;
		if (dsshrpBase->nTh1 < 0) dsshrpBase->nTh1 = 0;
		if (dsshrpBase->nTh1 > 1023) dsshrpBase->nTh1 = 1023;
		break;
	case IDC_SPIN_GAIN_2:
		dsshrpBase->nFac1 -= pNMUpDown->iDelta;
		if (dsshrpBase->nFac1 < 0) dsshrpBase->nFac1 = 0;
		if (dsshrpBase->nFac1 > 127) dsshrpBase->nFac1 = 127;
		break;
	case IDC_SPIN_DIFF_3:
		dsshrpBase->nSlope1 += pNMUpDown->iDelta;
		if (dsshrpBase->nSlope1 < 0) dsshrpBase->nSlope1 = 0;
		if (dsshrpBase->nSlope1 > 4095) dsshrpBase->nSlope1 = 4095;
		break;
	case IDC_SPIN_GAIN_3:
		dsshrpBase->nFac2 -= pNMUpDown->iDelta;
		if (dsshrpBase->nFac2 < 0) dsshrpBase->nFac2 = 0;
		if (dsshrpBase->nFac2 > 127) dsshrpBase->nFac2 = 127;
		break;
	}
	
	CalcRegToPointAndUpdateUI();

	*pResult = 0;
}

void CDSSharpnessItemDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	switch(nSBCode)
	{
	case SB_ENDSCROLL:
		g_pDSSharpness->m_undoQueueDSSharp[g_pDSSharpness->m_nDSSharpSrcIdxSel].AddQueue();
		if (g_CFrmConnect->m_bTvConnect & g_pDSSharpness->m_bSync) g_pDSSharpness->SetValue();
		break;
	default:
		;
	}

	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CDSSharpnessItemDlg::OnDestroy() 
{
	CDialog::OnDestroy();

}
