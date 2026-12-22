/*
*SPDX-FileContributor:  CSharpnessItemDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "SharpnessItemDlg.h"
#include "SharpnessDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CSharpnessDlg *g_pSharpness;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CSharpnessItemDlg dialog


CSharpnessItemDlg::CSharpnessItemDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSharpnessItemDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSharpnessItemDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSharpnessItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSharpnessItemDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSharpnessItemDlg, CDialog)
	//{{AFX_MSG_MAP(CSharpnessItemDlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSharpnessItemDlg message handlers

BOOL CSharpnessItemDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_0))->SetScrollRange(0, 255, TRUE); // Px
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_0))->SetScrollRange(0, 127, TRUE); // Smooth
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_1))->SetScrollRange(1, 63, TRUE); // Trans1
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_1))->SetScrollRange(0, 127, TRUE); // Sharp
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_2))->SetScrollRange(0, 255, TRUE); // Py
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_2))->SetScrollRange(0, 127, TRUE); // Sharp
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_3))->SetScrollRange(0, 287, TRUE); // x3
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_3))->SetScrollRange(-64, 0, TRUE); // Trans2
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LIMIT))->SetScrollRange(0, 63, TRUE); //Limit
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CSharpnessItemDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_LIMIT_BY_RES)
			{
				g_pSharpness->m_nResSel = ((CComboBox*)GetDlgItem(IDC_COMBO_LIMIT_BY_RES))->GetCurSel();
				g_pSharpness->m_dlgSharpnessSubItem[SHRP_TYPE_LUMA].UpdateUI();
				g_pSharpness->m_dlgSharpnessSubItem[SHRP_TYPE_CHROMA].UpdateUI();
				if (g_CFrmConnect->m_bTvConnect && g_pSharpness->m_bSync) g_pSharpness->SetValue();
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_LIMIT_BY_RES)
			{
				g_pSharpness->EnableLimitByResolution(((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->GetCheck());
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CSharpnessItemDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL IsShrpBaseValid(const SHARPBASE* shrpBase)
{
	int p1x;

	if (shrpBase->nTrans1 <= 0 || shrpBase->nTrans1 > 63 ||
		shrpBase->nTrans2 > 0 || shrpBase->nTrans2 < -64 ||
		shrpBase->nPx < 0 || shrpBase->nPx > 255 ||
		shrpBase->nPy < 0 || shrpBase->nPy >= 255 ||
		shrpBase->nP3x <= shrpBase->nPy || shrpBase->nP3x > 255 ||
		shrpBase->nSmooth2 < 0 ||
		shrpBase->nSmooth2 > shrpBase->nSharpness)
		return FALSE;

	p1x = shrpBase->nPx +
		16 * (shrpBase->nSharpness - shrpBase->nSmooth) / shrpBase->nTrans1;

	return p1x <= shrpBase->nPy;
}

void CSharpnessItemDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
//	char szText[32];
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

	SHARPBASE *shrpBase = &g_pSharpness->m_shrpData[g_pSharpness->m_nSharpSrcIdxSel].shrpBase[m_nLumaChromaType][g_pSharpness->m_nTabSel[m_nLumaChromaType]];
	SHARPBASE oldValue = *shrpBase;

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_DIFF_0:
		shrpBase->nPx = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_0:
		shrpBase->nSmooth = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_DIFF_1:
		shrpBase->nTrans1 = 64 - pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_1:
		shrpBase->nSharpness = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_DIFF_2:
		shrpBase->nPy = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_2:
		shrpBase->nSharpness = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_DIFF_3:
		break;
	case IDC_SCROLLBAR_GAIN_3:
		shrpBase->nTrans2 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_LIMIT:
		if (shrpBase->ucLimit[3])
			shrpBase->ucLimit[g_pSharpness->m_nResSel] = pScrollBar->GetScrollPos();
		else
			shrpBase->nLimit = pScrollBar->GetScrollPos();
		break;

	default:
		;
	}

	if (shrpBase->nSharpness < shrpBase->nSmooth)
		shrpBase->nSharpness = shrpBase->nSmooth;

	const int ctrlId = pScrollBar->GetDlgCtrlID();
	int dx = shrpBase->nP3x - shrpBase->nPy;
	BOOL bValid = (dx > 0);

	if (bValid && ctrlId == IDC_SCROLLBAR_GAIN_3)
	{
		// The slope2 scrollbar moves P3.y, but keeps P3.x fixed.
		shrpBase->nSmooth2 = shrpBase->nSharpness +
			shrpBase->nTrans2 * dx / 16;
	}
	else if (bValid && (ctrlId == IDC_SCROLLBAR_DIFF_2 ||
		ctrlId == IDC_SCROLLBAR_GAIN_1 ||
		ctrlId == IDC_SCROLLBAR_GAIN_2))
	{
		// Changing P2.x / Gain2 keeps P3 in place.
		shrpBase->nTrans2 = (shrpBase->nSmooth2 -
			shrpBase->nSharpness) * 16 / dx;
	}

	if (bValid && !IsShrpBaseValid(shrpBase))
		bValid = FALSE;

	if (!bValid)
		*shrpBase = oldValue;

	CalcRegToPointAndUpdateUI();

	//if (Connect && nSBCode == SB_ENDSCROLL && g_pSharpness->m_bSync) g_pSharpness->SetValue();
	if (nSBCode == SB_ENDSCROLL) g_pSharpness->m_undoQueueSharpness[g_pSharpness->m_nSharpSrcIdxSel].AddQueue();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CSharpnessItemDlg::CalcPointToReg(int nPoint, BOOL bVertical)
{
	SHARPBASE* shrpBase =
		&g_pSharpness->m_shrpData[g_pSharpness->m_nSharpSrcIdxSel]
		.shrpBase[m_nLumaChromaType][
			g_pSharpness->m_nTabSel[m_nLumaChromaType]];
	SHARPBASE temp = *shrpBase;
	const int x = g_pSharpness->m_nptDrop.x;
	const int y = g_pSharpness->m_nptDrop.y;
	int dx1 = 0;

		switch (nPoint)
		{
		case SEL_POINT_0:
			temp.nPx = x;
			temp.nSmooth = y;
		dx1 = m_shrpPT.npt1.x - temp.nPx;
			break;
		case SEL_POINT_1:
			temp.nSharpness = y;
		dx1 = x - temp.nPx;
			break;
		case SEL_POINT_2:
			temp.nPy = x;
			temp.nSharpness = y;
		dx1 = m_shrpPT.npt1.x - temp.nPx;
			break;
		case SEL_POINT_3:
			temp.nP3x = x;
			temp.nSmooth2 = y;
			break;
		default:
			return;
		}

		if (nPoint != SEL_POINT_3)
		{
			if (temp.nSharpness == temp.nSmooth)
				temp.nTrans1 = 16;
		else if (dx1 > 0)
				temp.nTrans1 = ((temp.nSharpness - temp.nSmooth) * 16 + dx1 / 2) / dx1;
			else
				return;

		if (temp.nTrans1 < 1) temp.nTrans1 = 1;
		if (temp.nTrans1 > 63) temp.nTrans1 = 63;
		}

		if (nPoint != SEL_POINT_3)
		{
			int minDx2 = (temp.nSharpness - temp.nSmooth2 + 3) / 4;
			if (minDx2 < 1)
				minDx2 = 1;
			if (temp.nP3x - temp.nPy < minDx2)
				temp.nP3x = temp.nPy + minDx2;
		}
	int dx2 = temp.nP3x - temp.nPy;
	if (dx2 <= 0 || temp.nP3x > 255 || temp.nP3x < 0 ||
		temp.nPy < 0 || temp.nPy >= 255 ||
		temp.nPx < 0 || temp.nPx > 255 ||
		temp.nSmooth < 0 || temp.nSmooth > 127 ||
		temp.nSharpness < temp.nSmooth || temp.nSharpness > 127 ||
		temp.nSmooth2 < 0 || temp.nSmooth2 > temp.nSharpness ||
		temp.nTrans1 < 1 || temp.nTrans1 > 63)
		{
			CalcRegToPointAndUpdateUI();
			return;
		}
	temp.nTrans2 = (temp.nSmooth2 - temp.nSharpness) * 16 / dx2;
	if (temp.nTrans2 > 0 || temp.nTrans2 < -64)
		{
			CalcRegToPointAndUpdateUI();
			return;
		}

	int p1x = temp.nPx +
		16 * (temp.nSharpness - temp.nSmooth) / temp.nTrans1;
	if (p1x > temp.nPy)
		{
		CalcRegToPointAndUpdateUI();
		return;
		}

		*shrpBase = temp;
		CalcRegToPointAndUpdateUI();
}

void CSharpnessItemDlg::CalcRegToPointAndUpdateUI()
{
	char szText[32] = "";

	SHARPBASE *shrpBase = &g_pSharpness->m_shrpData[g_pSharpness->m_nSharpSrcIdxSel].shrpBase[m_nLumaChromaType][g_pSharpness->m_nTabSel[m_nLumaChromaType]];
	SHARPPT *shrpPT = &m_shrpPT;
	g_pSharpness->CalcRegToPoint(shrpBase, shrpPT);

	UpdateUI();
}

void CSharpnessItemDlg::UpdateUI()
{
	SHARPBASE *shrpBase = &g_pSharpness->m_shrpData[g_pSharpness->m_nSharpSrcIdxSel].shrpBase[m_nLumaChromaType][g_pSharpness->m_nTabSel[m_nLumaChromaType]];
	SHARPPT *shrpPT = &m_shrpPT;

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_0))->SetScrollPos(shrpBase->nPx);
	SetDlgItemInt(IDC_EDIT_DIFF_0, shrpPT->npt0.x);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_0))->SetScrollPos(shrpBase->nSmooth);
	SetDlgItemInt(IDC_EDIT_GAIN_0, shrpPT->npt0.y);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_1))->SetScrollPos(64 - shrpBase->nTrans1);
	SetDlgItemInt(IDC_EDIT_DIFF_1, shrpPT->npt1.x);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_1))->SetScrollPos(shrpBase->nSharpness);
	SetDlgItemInt(IDC_EDIT_GAIN_1, shrpPT->npt1.y);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_2))->SetScrollPos(shrpBase->nPy);
	SetDlgItemInt(IDC_EDIT_DIFF_2, shrpPT->npt2.x);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_2))->SetScrollPos(shrpBase->nSharpness);
	SetDlgItemInt(IDC_EDIT_GAIN_2, shrpPT->npt2.y);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_3))->SetScrollPos(shrpPT->npt3.x);
	SetDlgItemInt(IDC_EDIT_DIFF_3, shrpPT->npt3.x);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_3))->SetScrollPos(shrpBase->nTrans2);
	SetDlgItemInt(IDC_EDIT_GAIN_3, shrpPT->npt3.y);
	if (shrpBase->ucLimit[3])
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LIMIT))->SetScrollPos(shrpBase->ucLimit[g_pSharpness->m_nResSel]);
		SetDlgItemInt(IDC_EDIT_LIMIT, shrpBase->ucLimit[g_pSharpness->m_nResSel]);
	}
	else
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LIMIT))->SetScrollPos(shrpBase->nLimit);
		SetDlgItemInt(IDC_EDIT_LIMIT, shrpBase->nLimit);
	}
	
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_3))->EnableWindow(FALSE);
	
	((CButton*)GetDlgItem(IDC_CHECK_LIMIT_BY_RES))->SetCheck(shrpBase->ucLimit[3]);
	GetDlgItem(IDC_COMBO_LIMIT_BY_RES)->EnableWindow(shrpBase->ucLimit[3]);
	((CComboBox*)GetDlgItem(IDC_COMBO_LIMIT_BY_RES))->SetCurSel(g_pSharpness->m_nResSel);
	
	g_pSharpness->DrawCurve(SHRP_TYPE_LUMA == m_nLumaChromaType?IDC_SHARPNESS_L:IDC_SHARPNESS_C, 
		g_pSharpness->m_nTabSel[m_nLumaChromaType], 
		m_nLumaChromaType, 
		g_pSharpness->m_bMouseDown[m_nLumaChromaType], 
		g_pSharpness->m_bPositionShow[m_nLumaChromaType],
		g_pSharpness->m_dptPosition[m_nLumaChromaType]);
}
