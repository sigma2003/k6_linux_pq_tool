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
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_0))->SetScrollRange(0, 510, TRUE); // Px
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_0))->SetScrollRange(0, 127, TRUE); // Smooth
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_1))->SetScrollRange(1, 63, TRUE); // Trans1
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_1))->SetScrollRange(0, 127, TRUE); // Sharp
	if (g_pSharpness->m_nTabSel[m_nLumaChromaType] < 3)
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_2))->SetScrollRange(0, 255, TRUE); // Py
	else
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_2))->SetScrollRange(0, 127, TRUE); // Py
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_2))->SetScrollRange(0, 127, TRUE); // Sharp
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DIFF_3))->SetScrollRange(0, 1023, TRUE); // x3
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

	if (shrpBase->nSharpness < shrpBase->nSmooth) shrpBase->nSharpness = shrpBase->nSmooth;
	if (shrpBase->nSharpness > shrpBase->nPy) shrpBase->nPy = shrpBase->nSharpness;
	CalcRegToPointAndUpdateUI();

	//if (Connect && nSBCode == SB_ENDSCROLL && g_pSharpness->m_bSync) g_pSharpness->SetValue();
	if (nSBCode == SB_ENDSCROLL) g_pSharpness->m_undoQueueSharpness[g_pSharpness->m_nSharpSrcIdxSel].AddQueue();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CSharpnessItemDlg::CalcPointToReg(int nPoint, BOOL bVertical)
{
	SHARPBASE *shrpBase = &g_pSharpness->m_shrpData[g_pSharpness->m_nSharpSrcIdxSel].shrpBase[m_nLumaChromaType][g_pSharpness->m_nTabSel[m_nLumaChromaType]];
	SHARPBASE shrpBaseTemp;
	memcpy(&shrpBaseTemp, shrpBase, sizeof(SHARPBASE));

	// Common
	
	shrpBaseTemp.nSharpness = ROUND(m_shrpPT.npt1.y);

	// By Point
	switch(nPoint)
	{
	case SEL_POINT_0:
		{
			shrpBaseTemp.nSmooth = ROUND(g_pSharpness->m_nptDrop.y);
			memcpy(&m_shrpPT.npt0, &g_pSharpness->m_nptDrop, sizeof(POINT));

			// decide trans
			
			int nTrans1Start;
			if ((m_shrpPT.npt1.x-m_shrpPT.npt0.x) == 0) nTrans1Start = 0;
			else nTrans1Start = (m_shrpPT.npt1.y-m_shrpPT.npt0.y)*8/(m_shrpPT.npt1.x-m_shrpPT.npt0.x);
			if (nTrans1Start < 1) nTrans1Start = 1;
			if (nTrans1Start > 63) nTrans1Start = 63;
			//
			int nTrans1;
			BOOL bTriggerA = FALSE;
			BOOL bTriggerB = FALSE;
			for (int i = 0; i < 5; i++)
			{
				nTrans1 = nTrans1Start+i;
				if (nTrans1 < 64)
				{
					if (shrpBaseTemp.nTrans2 == 0)
					{
						shrpBaseTemp.nPx = m_shrpPT.npt1.x;
						shrpBaseTemp.nPy = m_shrpPT.npt1.y;
					}
					else
					{
						shrpBaseTemp.nPy = ROUND((shrpBaseTemp.nSharpness+(double)(m_shrpPT.npt2.x-m_shrpPT.npt1.x)*nTrans1/8-
							(double)shrpBaseTemp.nSharpness*nTrans1/shrpBaseTemp.nTrans2)*shrpBaseTemp.nTrans2/(shrpBaseTemp.nTrans2-nTrans1));
						shrpBaseTemp.nPx = ROUND(m_shrpPT.npt2.x-(double)(m_shrpPT.npt2.y-shrpBaseTemp.nPy)*8/shrpBaseTemp.nTrans2);
					}
					if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness)
					{
						shrpBase->nSmooth = shrpBaseTemp.nSmooth;
						shrpBase->nSharpness = shrpBaseTemp.nSharpness;
						shrpBase->nPx = shrpBaseTemp.nPx;
						shrpBase->nPy = shrpBaseTemp.nPy;
						shrpBase->nTrans1 = nTrans1;
						TRACE("A : nPx = %d, nPy = %d, nTrans1 = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans1);
						bTriggerA = TRUE;
						break;
					}

				}
				nTrans1 = nTrans1Start-i;
				if (nTrans1 > 0)
				{
					if (shrpBaseTemp.nTrans2 == 0)
					{
						shrpBaseTemp.nPx = m_shrpPT.npt1.x;
						shrpBaseTemp.nPy = m_shrpPT.npt1.y;
					}
					else
					{
						shrpBaseTemp.nPy = ROUND((shrpBaseTemp.nSharpness+(double)(m_shrpPT.npt2.x-m_shrpPT.npt1.x)*nTrans1/8-
							(double)shrpBaseTemp.nSharpness*nTrans1/shrpBaseTemp.nTrans2)*shrpBaseTemp.nTrans2/(shrpBaseTemp.nTrans2-nTrans1));
						shrpBaseTemp.nPx = ROUND(m_shrpPT.npt2.x-(double)(m_shrpPT.npt2.y-shrpBaseTemp.nPy)*8/shrpBaseTemp.nTrans2);
					}
					if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness)
					{
						shrpBase->nSmooth = shrpBaseTemp.nSmooth;
						shrpBase->nSharpness = shrpBaseTemp.nSharpness;
						shrpBase->nPx = shrpBaseTemp.nPx;
						shrpBase->nPy = shrpBaseTemp.nPy;
						shrpBase->nTrans1 = nTrans1;
						TRACE("B : nPx = %d, nPy = %d, nTrans1 = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans1);
						bTriggerB = TRUE;
						break;
					}			
				}

				if (bTriggerA || bTriggerB)
				{
					TRACE("Trans1Start = %d, shrpBase->nTrans1 = %d\n", nTrans1Start, shrpBase->nTrans1);
					break;
				}
			}
		}
		break;
	case SEL_POINT_1:
		{
			shrpBaseTemp.nSharpness = ROUND(g_pSharpness->m_nptDrop.y);
			memcpy(&m_shrpPT.npt1, &g_pSharpness->m_nptDrop, sizeof(POINT));

			// decide trans
			int nTrans1Start;
			if ((m_shrpPT.npt1.x-m_shrpPT.npt0.x) == 0) nTrans1Start = 0;
			else nTrans1Start = (m_shrpPT.npt1.y-m_shrpPT.npt0.y)*8/(m_shrpPT.npt1.x-m_shrpPT.npt0.x);
			if (nTrans1Start < 1) nTrans1Start = 1;
			if (nTrans1Start > 63) nTrans1Start = 63;
			//
			int nTrans1;
			BOOL bTriggerA = FALSE;
			BOOL bTriggerB = FALSE;
			for (int i = 0; i < 5; i++)
			{
				nTrans1 = nTrans1Start+i;
				if (nTrans1 < 64)
				{
					if (shrpBaseTemp.nTrans2 == 0)
					{
						shrpBaseTemp.nPx = m_shrpPT.npt1.x;
						shrpBaseTemp.nPy = m_shrpPT.npt1.y;
					}
					else
					{
						shrpBaseTemp.nPy = ROUND((shrpBaseTemp.nSmooth+(double)(m_shrpPT.npt2.x-m_shrpPT.npt0.x)*nTrans1/8-
							(double)m_shrpPT.npt2.y*nTrans1/shrpBaseTemp.nTrans2)*shrpBaseTemp.nTrans2/(shrpBaseTemp.nTrans2-nTrans1));
						shrpBaseTemp.nPx = ROUND(m_shrpPT.npt2.x-(double)(m_shrpPT.npt2.y-shrpBaseTemp.nPy)*8/shrpBaseTemp.nTrans2);
					}
					if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness)
					{
						shrpBase->nSmooth = shrpBaseTemp.nSmooth;
						shrpBase->nSharpness = shrpBaseTemp.nSharpness;
						shrpBase->nPx = shrpBaseTemp.nPx;
						shrpBase->nPy = shrpBaseTemp.nPy;
						shrpBase->nTrans1 = nTrans1;
						TRACE("A : nPx = %d, nPy = %d, nTrans1 = %d, nSharp = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans1, shrpBase->nSharpness);
						bTriggerA = TRUE;
						break;
					}
					
				}
				nTrans1 = nTrans1Start-i;
				if (nTrans1 > 0)
				{
					if (shrpBaseTemp.nTrans2 == 0)
					{
						shrpBaseTemp.nPx = m_shrpPT.npt1.x;
						shrpBaseTemp.nPy = m_shrpPT.npt1.y;
					}
					else
					{
						shrpBaseTemp.nPy = ROUND((shrpBaseTemp.nSmooth+(double)(m_shrpPT.npt2.x-m_shrpPT.npt0.x)*nTrans1/8-
							(double)m_shrpPT.npt2.y*nTrans1/shrpBaseTemp.nTrans2)*shrpBaseTemp.nTrans2/(shrpBaseTemp.nTrans2-nTrans1));
						shrpBaseTemp.nPx = ROUND(m_shrpPT.npt2.x-(double)(m_shrpPT.npt2.y-shrpBaseTemp.nPy)*8/shrpBaseTemp.nTrans2);
					}
					if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness)
					{
						shrpBase->nSmooth = shrpBaseTemp.nSmooth;
						shrpBase->nSharpness = shrpBaseTemp.nSharpness;
						shrpBase->nPx = shrpBaseTemp.nPx;
						shrpBase->nPy = shrpBaseTemp.nPy;
						shrpBase->nTrans1 = nTrans1;
						TRACE("B : nPx = %d, nPy = %d, nTrans1 = %d, nSharp = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans1, shrpBase->nSharpness);
						bTriggerB = TRUE;
						break;
					}			
				}
				
				if (bTriggerA || bTriggerB)
				{
					TRACE("Trans1Start = %d, shrpBase->nTrans1 = %d\n", nTrans1Start, shrpBase->nTrans1);
					break;
				}
			}
		}
		break;
	case SEL_POINT_2:
		{
			shrpBaseTemp.nSharpness = ROUND(g_pSharpness->m_nptDrop.y);
			memcpy(&m_shrpPT.npt2, &g_pSharpness->m_nptDrop, sizeof(POINT));

			if (shrpBaseTemp.nTrans2 == 0)
			{
				shrpBaseTemp.nPx = m_shrpPT.npt1.x;
				shrpBaseTemp.nPy = m_shrpPT.npt1.y;
			}
			else
			{
				shrpBaseTemp.nPy = ROUND((m_shrpPT.npt2.y+(double)(m_shrpPT.npt0.x-m_shrpPT.npt2.x)*shrpBaseTemp.nTrans2/8-
					(double)m_shrpPT.npt0.y*shrpBaseTemp.nTrans2/shrpBaseTemp.nTrans1)*shrpBaseTemp.nTrans1/(shrpBaseTemp.nTrans1-shrpBaseTemp.nTrans2));
				shrpBaseTemp.nPx = ROUND(m_shrpPT.npt0.x+(double)(shrpBaseTemp.nPy-m_shrpPT.npt0.y)*8/shrpBaseTemp.nTrans1);
			}
			if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness && shrpBaseTemp.nPy >= shrpBaseTemp.nSmooth)
			{
				shrpBase->nSmooth = shrpBaseTemp.nSmooth;
				shrpBase->nSharpness = m_shrpPT.npt2.y;
				shrpBase->nPx = shrpBaseTemp.nPx;
				shrpBase->nPy = shrpBaseTemp.nPy;
				TRACE("nPx = %d, nPy = %d, nTrans1 = %d, nSharp = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans1, shrpBase->nSharpness);
			}
		}
		break;
	case SEL_POINT_3:
		{
			memcpy(&m_shrpPT.npt3, &g_pSharpness->m_nptDrop, sizeof(POINT));
			
			// decide trans
			int nTrans2Start;
			if ((m_shrpPT.npt3.x-m_shrpPT.npt2.x) == 0) nTrans2Start = 0;
			else nTrans2Start = (m_shrpPT.npt3.y-m_shrpPT.npt2.y)*8/(m_shrpPT.npt3.x-m_shrpPT.npt2.x);
			if (nTrans2Start > 0) nTrans2Start = 0;
			if (nTrans2Start < -64) nTrans2Start = -64;

			int nTrans2;
			BOOL bTriggerA = FALSE;
			BOOL bTriggerB = FALSE;
			for (int i = 0; i < 5; i++)
			{
				nTrans2 = nTrans2Start+i;
				if (nTrans2 < 1)
				{
					shrpBaseTemp.nPy = ROUND((m_shrpPT.npt2.y+(double)(m_shrpPT.npt0.x-m_shrpPT.npt2.x)*nTrans2/8-
						(double)m_shrpPT.npt0.y*nTrans2/shrpBaseTemp.nTrans1)*shrpBaseTemp.nTrans1/(shrpBaseTemp.nTrans1-nTrans2));
					shrpBaseTemp.nPx = ROUND(m_shrpPT.npt0.x+(double)(shrpBaseTemp.nPy-m_shrpPT.npt0.y)*8/shrpBaseTemp.nTrans1);
					if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness)
					{
						shrpBase->nSmooth = shrpBaseTemp.nSmooth;
						shrpBase->nSharpness = m_shrpPT.npt2.y;
						shrpBase->nPx = shrpBaseTemp.nPx;
						shrpBase->nPy = shrpBaseTemp.nPy;
						shrpBase->nTrans2 = nTrans2;
						bTriggerA = TRUE;
						TRACE("A: nPx = %d, nPy = %d, nTrans2 = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans2);
					}
					
				}
				nTrans2 = nTrans2Start-i;
				if (nTrans2 > -65)
				{
					shrpBaseTemp.nPy = (m_shrpPT.npt2.y+(double)(m_shrpPT.npt0.x-m_shrpPT.npt2.x)*nTrans2/8-
						(double)m_shrpPT.npt0.y*nTrans2/shrpBaseTemp.nTrans1)*shrpBaseTemp.nTrans1/(shrpBaseTemp.nTrans1-nTrans2);
					shrpBaseTemp.nPx = (m_shrpPT.npt0.x+(double)(shrpBaseTemp.nPy-m_shrpPT.npt0.y)*8/shrpBaseTemp.nTrans1);
					if (shrpBaseTemp.nPx <= 510 && shrpBaseTemp.nPy <= (bVertical?127:255) && shrpBaseTemp.nPx >= 0 && shrpBaseTemp.nPy >= shrpBaseTemp.nSharpness)
					{
						shrpBase->nSmooth = shrpBaseTemp.nSmooth;
						shrpBase->nSharpness = m_shrpPT.npt2.y;
						shrpBase->nPx = shrpBaseTemp.nPx;
						shrpBase->nPy = shrpBaseTemp.nPy;
						shrpBase->nTrans2 = nTrans2;
						bTriggerB = TRUE;
						TRACE("B: nPx = %d, nPy = %d, nTrans2 = %d\n", shrpBase->nPx, shrpBase->nPy, shrpBase->nTrans2);
					}
				}
				
				if (bTriggerA || bTriggerB)
				{
					TRACE("Trans1Start = %d, shrpBase->nTrans2 = %d\n", nTrans2Start, shrpBase->nTrans2);
					break;
				}
			}

		}
		break;
	}
	if (shrpBase->nSharpness > 127) shrpBase->nSharpness = 127;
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
