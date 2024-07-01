/*
*SPDX-FileContributor:  GammaManual implementation, add xml import and export.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ProgressDlg.h"
#include "FineTuneDlg.h"
#include "GammaManualDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CProgressDlg *g_pProgressDlg;
extern CFineTuneDlg *m_pFineTune;
/////////////////////////////////////////////////////////////////////////////
// CGammaManualDlg dialog

CGammaManualDlg::CGammaManualDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaManualDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaManualDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_bRectInitialed = FALSE;
	m_nRegionMinX = 0;
	m_nRegionMinY = 0;
	m_nRegionMaxX = 1023;
	m_nRegionMaxY = (g_nGammaBit == 12)?4092:1023;
	m_dScaler = 2;
	m_bMouseDown = FALSE;
	memset(&m_dptCursor, 0, sizeof(m_dptCursor));
	memset(m_bPointEnableR, 0, sizeof(m_bPointEnableR));
	memset(m_bPointEnableG, 0, sizeof(m_bPointEnableG));
	memset(m_bPointEnableB, 0, sizeof(m_bPointEnableB));
	m_nCurveSelect = B_CURVE;
	m_nPointSelect = -1;
	m_bDropPointFlag = FALSE;
	m_nDoCount = 0;
	m_bModifiedX = FALSE;
	m_bModifiedY = FALSE;
	m_bMouseMoved = FALSE;
	m_bSync = FALSE;
	m_nModeSel = MODE_FULL_MANUAL;
	m_bPointInitialed = FALSE;

	int i;
	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		m_prgbGammaImport[i].dR = m_prgbGammaImport[i].dG = m_prgbGammaImport[i].dB = i;//((double)(i*i)/1023);

	InitialQueue();
}

CGammaManualDlg::~CGammaManualDlg()
{
	FreeDropList();
	RemoveAllQueue();
}

void CGammaManualDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaManualDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGammaManualDlg, CDialog)
	//{{AFX_MSG_MAP(CGammaManualDlg)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDBLCLK()
	ON_COMMAND(ID_R_SEL, OnRSel)
	ON_COMMAND(ID_G_SEL, OnGSel)
	ON_COMMAND(ID_B_SEL, OnBSel)
	ON_COMMAND(ID_W_SEL, OnWSel)
	ON_COMMAND(ID_VIEW_12, OnView12)
	ON_COMMAND(ID_VIEW_1X, OnView1x)
	ON_COMMAND(ID_VIEW_2X, OnView2x)
	ON_COMMAND(ID_VIEW_4X, OnView4x)
	ON_COMMAND(ID_UNDO, OnUndo)
	ON_COMMAND(ID_REDO, OnRedo)
	ON_COMMAND(ID_SYNC, OnSync)
	ON_COMMAND(ID_NEW, OnNew)
	ON_COMMAND(ID_OPEN, OnOpen)
	ON_COMMAND(ID_SAVE, OnSave)
	ON_COMMAND(ID_SET, OnSet)
	ON_COMMAND(ID_SAVE_GAMMA, OnSaveGamma)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaManualDlg message handlers

BOOL CGammaManualDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_pwndToolBar = new CToolBarCtrlEx;
	if (!m_pwndToolBar->CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_TOOLTIPS) ||
		!m_pwndToolBar->LoadToolBar(IDR_MANUAL_GAMMA))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}
	
	m_pwndToolBar->ShowWindow(SW_SHOW);
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
	RefreshToolBar();

	CRect rect;
	GetClientRect(&rect);
	GetDlgItem(IDC_GAMMA)->GetWindowRect(&m_rectGamma);
	ScreenToClient(m_rectGamma);
	m_cxBoderSizeLeftTop.cx = m_rectGamma.left;
	m_cxBoderSizeLeftTop.cy = m_rectGamma.top;
	m_cxBoderSizeRightBottom.cx = rect.right-m_rectGamma.right;
	m_cxBoderSizeRightBottom.cy = rect.bottom-m_rectGamma.bottom;
	
	m_bRectInitialed = TRUE;

	SetQueBtn();

// 	TRACE("Dialog Ledt=%d, Top=%d, Right=%d, Bottom=%d\n", m_rectDialog.left, m_rectDialog.top, m_rectDialog.right, m_rectDialog.bottom);
// 	TRACE("Gamma Ledt=%d, Top=%d, Right=%d, Bottom=%d\n", m_rectGamma.left, m_rectGamma.top, m_rectGamma.right, m_rectGamma.bottom);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CGammaManualDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		break;
	case EN_CHANGE:
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void CGammaManualDlg::ShiftPointX(int nCurveSel, int &nPointSel, int nOffset)
{
	POSITION pos, posPre, posCur, posNext;
	int i, nCount;
	CFoldPoint *ptDrop, *ptDropPre, *ptDropNext;
	BOOL bModified = FALSE;

	if (nCurveSel == R_CURVE)
	{
		nCount = m_DropPtListR.GetCount();
		posCur = pos = m_DropPtListR.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = posCur;
			posCur = pos;
			ptDrop = (CFoldPoint*)m_DropPtListR.GetNext(pos);
			posNext = pos;
			if (ptDrop->X == nPointSel)
			{
				if (ptDrop->X > 0 && ptDrop->X < GAMMA_LEVEL_TOTAL)
				{
					ptDropPre = (CFoldPoint*)m_DropPtListR.GetAt(posPre);
					ptDropNext = (CFoldPoint*)m_DropPtListR.GetAt(posNext);

					int nShiftRes = INT(ptDrop->X+nOffset);
					if (nShiftRes > ptDropPre->X && nShiftRes < ptDropNext->X)
					{
						m_bPointEnableR[nPointSel] = FALSE;
						ptDrop->X = nShiftRes;
						ptDrop->Y = m_prgbGamma[nShiftRes].dR;
						m_bPointEnableR[nShiftRes] = TRUE;
						bModified = TRUE;
					}
				}
				break;
			}
		}
	}
	else if (nCurveSel == G_CURVE)
	{
		nCount = m_DropPtListG.GetCount();
		posCur = pos = m_DropPtListG.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = posCur;
			posCur = pos;
			ptDrop = (CFoldPoint*)m_DropPtListG.GetNext(pos);
			posNext = pos;
			if (ptDrop->X == nPointSel)
			{
				if (ptDrop->X > 0 && ptDrop->X < GAMMA_LEVEL_TOTAL)
				{
					ptDropPre = (CFoldPoint*)m_DropPtListG.GetAt(posPre);
					ptDropNext = (CFoldPoint*)m_DropPtListG.GetAt(posNext);
					
					int nShiftRes = INT(ptDrop->X+nOffset);
					if (nShiftRes > ptDropPre->X && nShiftRes < ptDropNext->X)
					{
						m_bPointEnableG[nPointSel] = FALSE;
						ptDrop->X = nShiftRes;
						ptDrop->Y = m_prgbGamma[nShiftRes].dG;
						m_bPointEnableG[nShiftRes] = TRUE;
						bModified = TRUE;
					}
				}
				break;
			}
		}
	}
	else if (nCurveSel == B_CURVE)
	{
		nCount = m_DropPtListB.GetCount();
		posCur = pos = m_DropPtListB.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = posCur;
			posCur = pos;
			ptDrop = (CFoldPoint*)m_DropPtListB.GetNext(pos);
			posNext = pos;
			if (ptDrop->X == nPointSel)
			{
				if (ptDrop->X > 0 && ptDrop->X < GAMMA_LEVEL_TOTAL)
				{
					ptDropPre = (CFoldPoint*)m_DropPtListB.GetAt(posPre);
					ptDropNext = (CFoldPoint*)m_DropPtListB.GetAt(posNext);
					
					int nShiftRes = INT(ptDrop->X+nOffset);
					if (nShiftRes > ptDropPre->X && nShiftRes < ptDropNext->X)
					{
						m_bPointEnableB[nPointSel] = FALSE;
						ptDrop->X = nShiftRes;
						ptDrop->Y = m_prgbGamma[nShiftRes].dB;
						m_bPointEnableB[nShiftRes] = TRUE;
						bModified = TRUE;
					}
				}
				break;
			}
		}
	}
	else if (nCurveSel == W_CURVE)
	{
		CFoldPoint *ptDropRed, *ptDropGreen, *ptDropBlue;
		BOOL bTriggerR = FALSE, bTriggerG = FALSE, bTriggerB = FALSE;

		// Check R
		nCount = m_DropPtListR.GetCount();
		posCur = pos = m_DropPtListR.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = posCur;
			posCur = pos;
			ptDropRed = (CFoldPoint*)m_DropPtListR.GetNext(pos);
			posNext = pos;
			if (ptDropRed->X == nPointSel)
			{
				if (ptDropRed->X > 0 && ptDropRed->X < GAMMA_LEVEL_TOTAL)
				{
					ptDropPre = (CFoldPoint*)m_DropPtListR.GetAt(posPre);
					ptDropNext = (CFoldPoint*)m_DropPtListR.GetAt(posNext);
					
					int nShiftRes = INT(ptDropRed->X+nOffset);
					if (nShiftRes > ptDropPre->X && nShiftRes < ptDropNext->X)
						bTriggerR = TRUE;
				}
				break;
			}
		}

		// Check G
		nCount = m_DropPtListG.GetCount();
		posCur = pos = m_DropPtListG.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = posCur;
			posCur = pos;
			ptDropGreen = (CFoldPoint*)m_DropPtListG.GetNext(pos);
			posNext = pos;
			if (ptDropGreen->X == nPointSel)
			{
				if (ptDropGreen->X > 0 && ptDropGreen->X < GAMMA_LEVEL_TOTAL)
				{
					ptDropPre = (CFoldPoint*)m_DropPtListG.GetAt(posPre);
					ptDropNext = (CFoldPoint*)m_DropPtListG.GetAt(posNext);
					
					int nShiftRes = INT(ptDropGreen->X+nOffset);
					if (nShiftRes > ptDropPre->X && nShiftRes < ptDropNext->X)
						bTriggerG = TRUE;
				}
				break;
			}
		}

		// Check B
		nCount = m_DropPtListB.GetCount();
		posCur = pos = m_DropPtListB.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = posCur;
			posCur = pos;
			ptDropBlue = (CFoldPoint*)m_DropPtListB.GetNext(pos);
			posNext = pos;
			if (ptDropBlue->X == nPointSel)
			{
				if (ptDropBlue->X > 0 && ptDropBlue->X < GAMMA_LEVEL_TOTAL)
				{
					ptDropPre = (CFoldPoint*)m_DropPtListB.GetAt(posPre);
					ptDropNext = (CFoldPoint*)m_DropPtListB.GetAt(posNext);
					
					int nShiftRes = INT(ptDropBlue->X+nOffset);
					if (nShiftRes > ptDropPre->X && nShiftRes < ptDropNext->X)
						bTriggerB = TRUE;
				}
				break;
			}
		}

		if (bTriggerR && bTriggerG && bTriggerB)
		{
			int nShiftRes = nPointSel+nOffset;
			m_bPointEnableR[nPointSel] = FALSE;
			ptDropRed->X = nShiftRes;
			ptDropRed->Y = m_prgbGamma[nShiftRes].dR;
			m_bPointEnableR[nShiftRes] = TRUE;

			m_bPointEnableG[nPointSel] = FALSE;
			ptDropGreen->X = nShiftRes;
			ptDropGreen->Y = m_prgbGamma[nShiftRes].dG;
			m_bPointEnableG[nShiftRes] = TRUE;

			m_bPointEnableB[nPointSel] = FALSE;
			ptDropBlue->X = nShiftRes;
			ptDropBlue->Y = m_prgbGamma[nShiftRes].dB;
			m_bPointEnableB[nShiftRes] = TRUE;

			bModified = TRUE;
		}
	}

	if (bModified)
	{
		nPointSel += nOffset;
		m_bModifiedX = TRUE;
	}

	CalcCurve();
	DrawGamma();
}

void CGammaManualDlg::ShiftPointY(int nCurveSel, int nOffset)
{
	if (m_nPointSelect < 0 || m_nPointSelect >= GAMMA_LEVEL_TOTAL) return;

	switch(nCurveSel)
	{
	case R_CURVE:
		{
			CFoldPoint *dptDrop;
			dptDrop = (CFoldPoint *)m_DropPtListR.GetAt(m_posPointR);
			dptDrop->Y += nOffset*((g_nGammaBit == 12)?0.25:1);
			CalcCurve();
		}
		break;
	case G_CURVE:
		{
			CFoldPoint *dptDrop;
			dptDrop = (CFoldPoint *)m_DropPtListG.GetAt(m_posPointG);
			dptDrop->Y += nOffset*((g_nGammaBit == 12)?0.25:1);
			CalcCurve();
		}
		break;
	case B_CURVE:
		{
			CFoldPoint *dptDrop;
			dptDrop = (CFoldPoint *)m_DropPtListB.GetAt(m_posPointB);
			dptDrop->Y += nOffset*((g_nGammaBit == 12)?0.25:1);
			CalcCurve();
		}
		break;
	case W_CURVE:
		{
			CFoldPoint *dptDrop;
			dptDrop = (CFoldPoint *)m_DropPtListR.GetAt(m_posPointR);
			dptDrop->Y += nOffset*((g_nGammaBit == 12)?0.25:1);
			
			dptDrop = (CFoldPoint *)m_DropPtListG.GetAt(m_posPointG);
			dptDrop->Y += nOffset*((g_nGammaBit == 12)?0.25:1);
			
			dptDrop = (CFoldPoint *)m_DropPtListB.GetAt(m_posPointB);
			dptDrop->Y += nOffset*((g_nGammaBit == 12)?0.25:1);
			CalcCurve();
		}
		break;
	}

	m_bModifiedY = TRUE;

	DrawGamma();
}

BOOL CGammaManualDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_CHAR)
	{
		//TRACE("WM_CHAR triggered!!\n");
		if (pMsg->wParam==',' || pMsg->wParam=='<')
		{
			if (m_nCurQueSel != 0) Undo();
		}
		else if (pMsg->wParam=='.' || pMsg->wParam=='>')
		{
			if (m_nCurQueSel != m_GammaPtDataList.GetCount()-1 && !m_GammaPtDataList.IsEmpty()) Redo();
		}
	}
	else if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_DELETE)
			DeletePoint(m_nCurveSelect, m_nPointSelect);
		else if (pMsg->wParam==VK_ESCAPE) 
			return TRUE;
		else if (pMsg->wParam==VK_LEFT)
		{
			ShiftPointX(m_nCurveSelect, m_nPointSelect, -1);
		}
		else if (pMsg->wParam==VK_RIGHT)
		{
			ShiftPointX(m_nCurveSelect, m_nPointSelect, 1);
		}
		else if (pMsg->wParam==VK_UP)
		{
			ShiftPointY(m_nCurveSelect, 1);
		}
		else if (pMsg->wParam==VK_DOWN)
		{
			ShiftPointY(m_nCurveSelect, -1);
		}
		else if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = TRUE;
		}
	}
	else if(pMsg->message==WM_KEYUP)
	{
		if (pMsg->wParam==VK_LEFT || pMsg->wParam==VK_RIGHT)
		{
			if (m_bModifiedX)
			{
				AddQueue();
				m_bModifiedX = FALSE;
			}
		}
		else if (pMsg->wParam==VK_UP || pMsg->wParam==VK_DOWN)
		{
			if (m_bModifiedY)
			{
				AddQueue();
				m_bModifiedY = FALSE;
			}
		}
		else if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = FALSE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CGammaManualDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	DrawGamma();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CGammaManualDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	if (m_bRectInitialed)
	{
		CRect rect;
		GetClientRect(&rect);
		rect.SetRect(rect.left+m_cxBoderSizeLeftTop.cx, rect.top+m_cxBoderSizeLeftTop.cy, rect.right-m_cxBoderSizeRightBottom.cx, rect.bottom-m_cxBoderSizeRightBottom.cy);
		GetDlgItem(IDC_GAMMA)->MoveWindow(&rect, FALSE);
		GetDlgItem(IDC_GAMMA)->GetWindowRect(&m_rectGamma);
		ScreenToClient(m_rectGamma);
		Invalidate(TRUE);
	}
}

void CGammaManualDlg::InitialPoint()
{
	CFoldPoint *dptDrop;

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListR.AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1023;
	dptDrop->Y = 1023;
	m_DropPtListR.AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListG.AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1023;
	dptDrop->Y = 1023;
	m_DropPtListG.AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListB.AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1023;
	dptDrop->Y = 1023;
	m_DropPtListB.AddTail(dptDrop);

	CalcCurve();
	m_bPointInitialed = TRUE;
}

void CGammaManualDlg::TransferRatioCurve(COLORRGB *prgbGammaRef, COLORRGB *prgbGammaRatio, COLORRGB *prgbGammaOut)
{
	int i, nLevelLow, nLevelHigh;
	double dDiffValue;

	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
	{
		// Calc R
		nLevelLow = (int)prgbGammaRatio[i].dR;
		nLevelHigh = (int)(prgbGammaRatio[i].dR+0.999);

		dDiffValue = prgbGammaRef[nLevelHigh].dR - prgbGammaRef[nLevelLow].dR;
		prgbGammaOut[i].dR = (prgbGammaRatio[i].dR-nLevelLow)*dDiffValue+prgbGammaRef[nLevelLow].dR;

		// Calc G
		nLevelLow = (int)prgbGammaRatio[i].dG;
		nLevelHigh = (int)(prgbGammaRatio[i].dG+0.999);
		
		dDiffValue = prgbGammaRef[nLevelHigh].dG - prgbGammaRef[nLevelLow].dG;
		prgbGammaOut[i].dG = (prgbGammaRatio[i].dG-nLevelLow)*dDiffValue+prgbGammaRef[nLevelLow].dG;

		// Calc B
		nLevelLow = (int)prgbGammaRatio[i].dB;
		nLevelHigh = (int)(prgbGammaRatio[i].dB+0.999);
		
		dDiffValue = prgbGammaRef[nLevelHigh].dB - prgbGammaRef[nLevelLow].dB;
		prgbGammaOut[i].dB = (prgbGammaRatio[i].dB-nLevelLow)*dDiffValue+prgbGammaRef[nLevelLow].dB;
	}
}

void CGammaManualDlg::CalcCurve()
{
	int i;
	POSITION pos;
	CFoldPointList GammaPtList;
	CFoldPoint *dptGamma;

	// Calc R Curve
	SPLineContinueGamma(&m_DropPtListR,&GammaPtList);
	pos=GammaPtList.FindIndex(0);
	int nTListCount = GammaPtList.GetCount();
	for (i = 0; i < nTListCount; i++)
	{
		dptGamma=GammaPtList.GetNext(pos);
		m_prgbGamma[(int)dptGamma->X].dR = dptGamma->Y;
		if (m_prgbGamma[(int)dptGamma->X].dR < 0) m_prgbGamma[(int)dptGamma->X].dR = 0;
		else if (m_prgbGamma[(int)dptGamma->X].dR > GAMMA_LEVEL_TOTAL-1) m_prgbGamma[(int)dptGamma->X].dR = GAMMA_LEVEL_TOTAL-1;
		free(dptGamma);
	}
	GammaPtList.RemoveAll();

	// Calc G Curve
	SPLineContinueGamma(&m_DropPtListG,&GammaPtList);
	pos=GammaPtList.FindIndex(0);
	nTListCount = GammaPtList.GetCount();
	for (i = 0; i < nTListCount; i++)
	{
		dptGamma=GammaPtList.GetNext(pos);
		m_prgbGamma[(int)dptGamma->X].dG = dptGamma->Y;
		if (m_prgbGamma[(int)dptGamma->X].dG < 0) m_prgbGamma[(int)dptGamma->X].dG = 0;
		else if (m_prgbGamma[(int)dptGamma->X].dG > GAMMA_LEVEL_TOTAL-1) m_prgbGamma[(int)dptGamma->X].dG = GAMMA_LEVEL_TOTAL-1;
		free(dptGamma);
	}
	GammaPtList.RemoveAll();

	// Calc B Curve
	SPLineContinueGamma(&m_DropPtListB,&GammaPtList);
	pos=GammaPtList.FindIndex(0);
	nTListCount = GammaPtList.GetCount();
	for (i = 0; i < nTListCount; i++)
	{
		dptGamma=GammaPtList.GetNext(pos);
		m_prgbGamma[(int)dptGamma->X].dB = dptGamma->Y;
		if (m_prgbGamma[(int)dptGamma->X].dB < 0) m_prgbGamma[(int)dptGamma->X].dB = 0;
		else if (m_prgbGamma[(int)dptGamma->X].dB > GAMMA_LEVEL_TOTAL-1) m_prgbGamma[(int)dptGamma->X].dB = GAMMA_LEVEL_TOTAL-1;
		free(dptGamma);
	}
	GammaPtList.RemoveAll();

	if (m_nModeSel == MODE_RATIO_MANUAL)
	{
		TransferRatioCurve(m_prgbGammaImport, m_prgbGamma, m_prgbGammaRatioOut);
	}
}

void CGammaManualDlg::FreeDropList()
{
	int i;
	POSITION pos;
	CFoldPoint *dptDrop;

	pos=m_DropPtListR.FindIndex(0);
	for (i = 0; i < m_DropPtListR.GetCount(); i++)
	{
		dptDrop=m_DropPtListR.GetNext(pos);
		free(dptDrop);
	}
	m_DropPtListR.RemoveAll();

	pos=m_DropPtListG.FindIndex(0);
	for (i = 0; i < m_DropPtListG.GetCount(); i++)
	{
		dptDrop=m_DropPtListG.GetNext(pos);
		free(dptDrop);
	}
	m_DropPtListG.RemoveAll();

	pos=m_DropPtListB.FindIndex(0);
	for (i = 0; i < m_DropPtListB.GetCount(); i++)
	{
		dptDrop=m_DropPtListB.GetNext(pos);
		free(dptDrop);
	}
	m_DropPtListB.RemoveAll();
}

void CGammaManualDlg::DrawGamma() 
{
#define LINE_NUM_BASE	16
	int i;
	CPoint pt;
	DPOINT dptStart, dptValue, dptMax, dptMin;
	char szText[256];

	CRect rect, rectCenter, rectText;
	CDC* pDC=GetDlgItem(IDC_GAMMA)->GetDC();
	GetDlgItem(IDC_GAMMA)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	COLORREF crFontDefault = MemDC.GetTextColor();

	CPen penDarkGray(PS_SOLID, 2, RGB(32, 32, 32));
	CPen penDarkRed(PS_SOLID, 2, RGB(192, 0, 0));
	CPen penDarkGreen(PS_SOLID, 2, RGB(0, 192, 0));
	CPen penDarkBlue(PS_SOLID, 2, RGB(0, 0, 192));
	CPen penGrayLine(PS_SOLID, 1, RGB(192, 192, 128));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushYellowLight(RGB(255, 255, 192));
	CBrush brushDarkRed(RGB(192, 0, 0));
	CBrush brushDarkGreen(RGB(0, 192, 0));
	CBrush brushDarkBlue(RGB(0, 0, 192));

	CPen* ppenOld = MemDC.SelectObject(&penSys);
	CBrush* pbrushOld = MemDC.SelectObject(&brushYellowLight);

	MemDC.Rectangle(rect.left+1, rect.top+1, rect.right-1, rect.bottom-1);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	ppenOld = MemDC.SelectObject(&penGrayLine);
	pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
	rectCenter.SetRect(rect.left+32, rect.top+16, rect.right-16, rect.bottom-16);
	MemDC.Rectangle(rectCenter.left, rectCenter.top+1, rectCenter.right, rectCenter.bottom+1);
	MemDC.SelectObject(pbrushOld);
	

	dptMin.x = m_nRegionMinX;
	dptMax.x = dptMin.x+rectCenter.Width()/m_dScaler;
	dptMin.y = m_nRegionMinY;
	dptMax.y = dptMin.y+rectCenter.Height()/m_dScaler;

	int nRealBase = INT(LINE_NUM_BASE/m_dScaler);

	dptStart.x = (int)((m_nRegionMinX+nRealBase-1)/nRealBase*nRealBase);
	dptStart.y = (int)((m_nRegionMinY+nRealBase-1)/nRealBase*nRealBase);
	
	TransferValuePoint(&dptStart, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);

	int nLineNumBase = LINE_NUM_BASE;
	int nLineNumX = rectCenter.Width()/nLineNumBase+1;
	int nLineNumY = rectCenter.Height()/nLineNumBase+1;

 	nLineNumX -= (nLineNumX-1)*nLineNumBase+(pt.x-rectCenter.left)>rectCenter.Width()?1:0;
 	nLineNumY -= (nLineNumY-1)*nLineNumBase+(rectCenter.bottom-pt.y)>rectCenter.Height()?1:0;

	int nNumText;
	for (i = 0; i < nLineNumX; i++)
	{
		MemDC.MoveTo(pt.x+nLineNumBase*i, rectCenter.top+1);
		MemDC.LineTo(pt.x+nLineNumBase*i, rectCenter.bottom+1);
		nNumText = (int)(dptStart.x+nLineNumBase*i/m_dScaler);
		if (nNumText%(2*nRealBase) == 0)
		{
			rectText.SetRect(pt.x+nLineNumBase*i-15, rectCenter.bottom+3, pt.x+nLineNumBase*i+15, rect.bottom);
			sprintf(szText, "%d", nNumText);
			MemDC.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);
		}
	}
	for (i = 0; i < nLineNumY; i++)
	{
		MemDC.MoveTo(rectCenter.left, pt.y-nLineNumBase*i);
		MemDC.LineTo(rectCenter.right, pt.y-nLineNumBase*i);
		nNumText = (int)(dptStart.y+nLineNumBase*i/m_dScaler);
		if (nNumText%(2*nRealBase) == 0)
		{
			rectText.SetRect(rect.left, pt.y-nLineNumBase*i-15, rectCenter.left-3, pt.y-nLineNumBase*i+15);
			sprintf(szText, "%d", nNumText);
			MemDC.DrawText(szText, rectText, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
		}
	}
	MemDC.SelectObject(ppenOld);

#define POINT_SIZE		3
#define POINT_SIZE_SEL	4
	int nMaxIndex = min(GAMMA_LEVEL_TOTAL, (int)dptMax.x);
	// Draw R Curve
	ppenOld = MemDC.SelectObject(&penDarkRed);
	pbrushOld = MemDC.SelectObject(&brushDarkRed);
	MemDC.SetTextColor(RGB(192, 0 ,0));

	dptValue.x = max(0, m_nRegionMinX);
	if (m_nModeSel == MODE_FULL_MANUAL)
		dptValue.y = m_prgbGamma[(int)dptValue.x].dR;
	else if (m_nModeSel == MODE_RATIO_MANUAL)
		dptValue.y = m_prgbGammaRatioOut[(int)dptValue.x].dR;

	
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = (int)dptValue.x; i < nMaxIndex; i++)
	{
		dptValue.x = (double)i;
		if (m_nModeSel == MODE_FULL_MANUAL)
			dptValue.y = m_prgbGamma[i].dR;
		else if (m_nModeSel == MODE_RATIO_MANUAL)
			dptValue.y = m_prgbGammaRatioOut[i].dR;
			
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
			
		if (pt.y > rectCenter.top && pt.y < rectCenter.bottom)
		{
			MemDC.LineTo(pt);
			if (m_bPointEnableR[i])
			{
				MemDC.Ellipse(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
				if (m_nPointSelect == i && (m_nCurveSelect == R_CURVE || m_nCurveSelect == W_CURVE))
				{
					MemDC.Ellipse(pt.x - POINT_SIZE_SEL, pt.y - POINT_SIZE_SEL, pt.x + POINT_SIZE_SEL, pt.y + POINT_SIZE_SEL);
					rectText.SetRect(pt.x+10, pt.y-10, rect.right, pt.y+10);
					sprintf(szText, "(%d, %d)", ROUND(dptValue.x), ROUND(dptValue.y));
					MemDC.DrawText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
				}
			}
		}
		else
			MemDC.MoveTo(pt);
	}

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Draw G Curve
	ppenOld = MemDC.SelectObject(&penDarkGreen);
	pbrushOld = MemDC.SelectObject(&brushDarkGreen);
	MemDC.SetTextColor(RGB(0, 192 ,0));
	
	dptValue.x = max(0, m_nRegionMinX);
	if (m_nModeSel == MODE_FULL_MANUAL)
		dptValue.y = m_prgbGamma[(int)dptValue.x].dG;
	else if (m_nModeSel == MODE_RATIO_MANUAL)
		dptValue.y = m_prgbGammaRatioOut[(int)dptValue.x].dG;
	
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	
	for (i = (int)dptValue.x; i < nMaxIndex; i++)
	{
		dptValue.x = (double)i;
		if (m_nModeSel == MODE_FULL_MANUAL)
			dptValue.y = m_prgbGamma[i].dG;
		else if (m_nModeSel == MODE_RATIO_MANUAL)
			dptValue.y = m_prgbGammaRatioOut[i].dG;
		
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		
		if (pt.y > rectCenter.top && pt.y < rectCenter.bottom)
		{
			MemDC.LineTo(pt);
			if (m_bPointEnableG[i])
			{
				MemDC.Ellipse(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
				if (m_nPointSelect == i && (m_nCurveSelect == G_CURVE || m_nCurveSelect == W_CURVE))
				{
					MemDC.Ellipse(pt.x - POINT_SIZE_SEL, pt.y - POINT_SIZE_SEL, pt.x + POINT_SIZE_SEL, pt.y + POINT_SIZE_SEL);
					rectText.SetRect(pt.x+10, pt.y-10, rect.right, pt.y+10);
					sprintf(szText, "(%d, %d)", ROUND(dptValue.x), ROUND(dptValue.y));
					MemDC.DrawText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
				}
			}
		}
		else
			MemDC.MoveTo(pt);
	}
	
	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Draw B Curve
	ppenOld = MemDC.SelectObject(&penDarkBlue);
	pbrushOld = MemDC.SelectObject(&brushDarkBlue);
	MemDC.SetTextColor(RGB(0, 0 ,192));
	
	dptValue.x = max(0, m_nRegionMinX);
	if (m_nModeSel == MODE_FULL_MANUAL)
		dptValue.y = m_prgbGamma[(int)dptValue.x].dB;
	else if (m_nModeSel == MODE_RATIO_MANUAL)
		dptValue.y = m_prgbGammaRatioOut[(int)dptValue.x].dB;
	
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	
	for (i = (int)dptValue.x; i < nMaxIndex; i++)
	{
		dptValue.x = (double)i;
		if (m_nModeSel == MODE_FULL_MANUAL)
			dptValue.y = m_prgbGamma[i].dB;
		else if (m_nModeSel == MODE_RATIO_MANUAL)
			dptValue.y = m_prgbGammaRatioOut[i].dB;
		
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		
		if (pt.y > rectCenter.top && pt.y < rectCenter.bottom)
		{
			MemDC.LineTo(pt);
			if (m_bPointEnableB[i])
			{
				MemDC.Ellipse(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
				if (m_nPointSelect == i && (m_nCurveSelect == B_CURVE || m_nCurveSelect == W_CURVE))
				{
					MemDC.Ellipse(pt.x - POINT_SIZE_SEL, pt.y - POINT_SIZE_SEL, pt.x + POINT_SIZE_SEL, pt.y + POINT_SIZE_SEL);
					rectText.SetRect(pt.x+10, pt.y-10, rect.right, pt.y+10);
					sprintf(szText, "(%d, %d)", ROUND(dptValue.x), ROUND(dptValue.y));
					MemDC.DrawText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
				}
			}
		}
		else
			MemDC.MoveTo(pt);
	}

	MemDC.SetTextColor(crFontDefault);
	// DrawCursor
	if (!m_bDropPointFlag)
	{
		TransferValuePoint(&m_dptCursor, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		rectText.SetRect(pt.x+10, pt.y-10, rect.right, pt.y+10);
		sprintf(szText, "(%d, %d)", ROUND(m_dptCursor.x), ROUND(m_dptCursor.y));
		MemDC.DrawText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	}

	// Draw Undo/Redo count
	{
		rectText.SetRect(rectCenter.left, rect.top, rectCenter.right, rectCenter.top);
		sprintf(szText, "%d", m_nCurQueID);
		MemDC.DrawText(szText, rectText, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	GetDlgItem(IDC_GAMMA)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();
	
	GetDlgItem(IDC_GAMMA)->ReleaseDC(pDC);
}

void CGammaManualDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectGamma.PtInRect(point))
	{
		if (m_bMouseDown)
		{
			if (m_bDropPointFlag)
			{
				switch(m_nCurveSelect)
				{
				case R_CURVE:
					{
						CFoldPoint *dptDrop;
						dptDrop = (CFoldPoint *)m_DropPtListR.GetAt(m_posPointR);
						CalcCursorPoint(point);
						dptDrop->Y = m_dYStartR+m_dptCursor.y-m_dptDropStart.y;
						//dptDrop->Y = m_dptCursor.y;
						CalcCurve();
					}
					break;
				case G_CURVE:
					{
						CFoldPoint *dptDrop;
						dptDrop = (CFoldPoint *)m_DropPtListG.GetAt(m_posPointG);
						CalcCursorPoint(point);
						dptDrop->Y = m_dYStartG+m_dptCursor.y-m_dptDropStart.y;
						//dptDrop->Y = m_dptCursor.y;
						CalcCurve();
					}
					break;
				case B_CURVE:
					{
						CFoldPoint *dptDrop;
						dptDrop = (CFoldPoint *)m_DropPtListB.GetAt(m_posPointB);
						CalcCursorPoint(point);
						dptDrop->Y = m_dYStartB+m_dptCursor.y-m_dptDropStart.y;
						//dptDrop->Y = m_dptCursor.y;
						CalcCurve();
					}
					break;
				case W_CURVE:
					{
						CFoldPoint *dptDrop;
						CalcCursorPoint(point);
						dptDrop = (CFoldPoint *)m_DropPtListR.GetAt(m_posPointR);
						dptDrop->Y = m_dYStartR+m_dptCursor.y-m_dptDropStart.y;

						dptDrop = (CFoldPoint *)m_DropPtListG.GetAt(m_posPointG);
						dptDrop->Y = m_dYStartG+m_dptCursor.y-m_dptDropStart.y;

						dptDrop = (CFoldPoint *)m_DropPtListB.GetAt(m_posPointB);
						dptDrop->Y = m_dYStartB+m_dptCursor.y-m_dptDropStart.y;
						CalcCurve();
					}
					break;
				}
				m_bMouseMoved = TRUE;
			}
			else
			{
				m_ptDropEnd = point;
				m_nRegionMinX -= (m_ptDropEnd.x-m_ptDropStart.x);
				m_nRegionMinY += (m_ptDropEnd.y-m_ptDropStart.y);
				
				if (m_nRegionMinX < 0) m_nRegionMinX = 0;
				if (m_nRegionMinY < 0) m_nRegionMinY = 0;
				
				m_ptDropStart = point;
			}
		}

		CalcCursorPoint(point);
		DrawGamma();
	}
	else
		m_bMouseDown = FALSE;

	CDialog::OnMouseMove(nFlags, point);
}

void CGammaManualDlg::CalcCursorPoint(CPoint &point)
{
	CRect rectCenter;
	rectCenter.SetRect(m_rectGamma.left+32, m_rectGamma.top+16, m_rectGamma.right-16, m_rectGamma.bottom-16);
	DPOINT dptMin, dptMax;
	dptMin.x = m_nRegionMinX;
	dptMax.x = dptMin.x+rectCenter.Width()/m_dScaler;
	dptMin.y = m_nRegionMinY;
	dptMax.y = dptMin.y+rectCenter.Height()/m_dScaler;

	TransferValuePoint(&m_dptCursor, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);

}

void CGammaManualDlg::AddPoint(int nIndex)
{
	int i, nCount;
	POSITION pos, posTemp;
	CFoldPoint *dptDrop;

	switch(m_nCurveSelect)
	{
	case R_CURVE:
		{
			pos = m_DropPtListR.FindIndex(0);
			nCount = m_DropPtListR.GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListR.GetNext(pos);
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y = m_prgbGamma[nIndex].dR;
					m_DropPtListR.InsertBefore(posTemp, dptDrop);
					break;
				}
			}
		}
		break;

	case G_CURVE:
		{
			pos = m_DropPtListG.FindIndex(0);
			nCount = m_DropPtListG.GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListG.GetNext(pos);
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y = m_prgbGamma[nIndex].dG;
					m_DropPtListG.InsertBefore(posTemp, dptDrop);
					break;
				}
			}
		}
		break;

	case B_CURVE:
		{
			pos = m_DropPtListB.FindIndex(0);
			nCount = m_DropPtListB.GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListB.GetNext(pos);
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y = m_prgbGamma[nIndex].dB;
					m_DropPtListB.InsertBefore(posTemp, dptDrop);
					break;
				}
			}
		}
		break;
	case W_CURVE:
		{
			// Add R
			pos = m_DropPtListR.FindIndex(0);
			nCount = m_DropPtListR.GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListR.GetNext(pos);
				if (dptDrop->X == nIndex) break;
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y = m_prgbGamma[nIndex].dR;
					m_DropPtListR.InsertBefore(posTemp, dptDrop);
					break;
				}
			}

			// Add G
			pos = m_DropPtListG.FindIndex(0);
			nCount = m_DropPtListG.GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListG.GetNext(pos);
				if (dptDrop->X == nIndex) break;
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y = m_prgbGamma[nIndex].dG;
					m_DropPtListG.InsertBefore(posTemp, dptDrop);
					break;
				}
			}

			// Add B
			pos = m_DropPtListB.FindIndex(0);
			nCount = m_DropPtListB.GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListB.GetNext(pos);
				if (dptDrop->X == nIndex) break;
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y = m_prgbGamma[nIndex].dB;
					m_DropPtListB.InsertBefore(posTemp, dptDrop);
					break;
				}
			}
		}
		break;
	}

	CalcCurve();
	DrawGamma();
}

void CGammaManualDlg::GetDropPtPos()
{
	int i, nCount;
	CFoldPoint *dptDrop;
	POSITION pos;

	switch(m_nCurveSelect)
	{
	case R_CURVE:
		{
			pos = m_DropPtListR.FindIndex(0);
			nCount = m_DropPtListR.GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointR = pos;
				dptDrop = (CFoldPoint *)m_DropPtListR.GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}
		}
		break;
	case G_CURVE:
		{
			pos = m_DropPtListG.FindIndex(0);
			nCount = m_DropPtListG.GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointG = pos;
				dptDrop = (CFoldPoint *)m_DropPtListG.GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}
		}
		break;
	case B_CURVE:
		{
			pos = m_DropPtListB.FindIndex(0);
			nCount = m_DropPtListB.GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointB = pos;
				dptDrop = (CFoldPoint *)m_DropPtListB.GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}
		}
		break;
	case W_CURVE:
		{
			pos = m_DropPtListR.FindIndex(0);
			nCount = m_DropPtListR.GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointR = pos;
				dptDrop = (CFoldPoint *)m_DropPtListR.GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}

			pos = m_DropPtListG.FindIndex(0);
			nCount = m_DropPtListG.GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointG = pos;
				dptDrop = (CFoldPoint *)m_DropPtListG.GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}

			pos = m_DropPtListB.FindIndex(0);
			nCount = m_DropPtListB.GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointB = pos;
				dptDrop = (CFoldPoint *)m_DropPtListB.GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}
		}
		break;
	}
}

BOOL CGammaManualDlg::GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance)
{
	BOOL bResult = FALSE;
	int i;
	int nMin = nTolerance+1;
	int nRangeMin = nPointX-5;
	int nRangeMax = nPointX+5;
	for (i = nRangeMin; i <= nRangeMax; i++)
	{
		if (i>=0 && i<=GAMMA_LEVEL_TOTAL && bPointEnable[i])
		{
			int nTemp = abs(i-nPointX);
			if (nTemp < nMin)
			{
				nMin = nTemp;
				nPointX = i;
			}
			bResult = TRUE;
		}
	}

	return bResult;
}

void CGammaManualDlg::CheckPoint(BOOL bAddPoint)
{
	int nPointX = ROUND(m_dptCursor.x);
	double dPointY, dPointYR, dPointYG, dPointYB;

	switch(m_nCurveSelect)
	{
	case R_CURVE:
		if (m_nModeSel == MODE_FULL_MANUAL)
			dPointY = m_prgbGamma[nPointX].dR;
		else if (m_nModeSel == MODE_RATIO_MANUAL)
			dPointY = m_prgbGammaRatioOut[nPointX].dR;

		if (abs(dPointY-m_dptCursor.y) < SEL_TOLERANCE)
		{
			if (bAddPoint && !m_bPointEnableR[nPointX])
			{
				m_bPointEnableR[nPointX] = TRUE;
				AddPoint(nPointX);
				AddQueue();
			}
			else if (!bAddPoint && GetXMatch(nPointX, m_bPointEnableR, SEL_TOLERANCE))
			{
				m_nPointSelect = nPointX;
				GetDropPtPos();
				m_dYStartR = m_prgbGamma[m_nPointSelect].dR;
				m_bDropPointFlag = TRUE;
			}	
		}
		break;
	case G_CURVE:
		if (m_nModeSel == MODE_FULL_MANUAL)
			dPointY = m_prgbGamma[nPointX].dG;
		else if (m_nModeSel == MODE_RATIO_MANUAL)
			dPointY = m_prgbGammaRatioOut[nPointX].dG;

		if (abs(dPointY-m_dptCursor.y) < SEL_TOLERANCE)
		{
			if (bAddPoint && !m_bPointEnableG[nPointX])
			{
				m_bPointEnableG[nPointX] = TRUE;
				AddPoint(nPointX);
				AddQueue();
			}
			else if (!bAddPoint && GetXMatch(nPointX, m_bPointEnableG, SEL_TOLERANCE))
			{
				m_nPointSelect = nPointX;
				GetDropPtPos();
				m_dYStartG = m_prgbGamma[m_nPointSelect].dG;
				m_bDropPointFlag = TRUE;
			}
		}
		break;
	case B_CURVE:
		if (m_nModeSel == MODE_FULL_MANUAL)
			dPointY = m_prgbGamma[nPointX].dB;
		else if (m_nModeSel == MODE_RATIO_MANUAL)
			dPointY = m_prgbGammaRatioOut[nPointX].dB;

		if (abs(dPointY-m_dptCursor.y) < SEL_TOLERANCE)
		{
			if (bAddPoint && !m_bPointEnableB[nPointX])
			{
				m_bPointEnableB[nPointX] = TRUE;
				AddPoint(nPointX);
				AddQueue();
			}
			else if (!bAddPoint && GetXMatch(nPointX, m_bPointEnableB, SEL_TOLERANCE))
			{
				m_nPointSelect = nPointX;
				GetDropPtPos();
				m_dYStartB = m_prgbGamma[m_nPointSelect].dB;
				m_bDropPointFlag = TRUE;
			}
		}
		break;
	case W_CURVE:
		if (m_nModeSel == MODE_FULL_MANUAL)
		{
			dPointYR = m_prgbGamma[nPointX].dR;
			dPointYG = m_prgbGamma[nPointX].dR;
			dPointYB = m_prgbGamma[nPointX].dR;
		}
		else if (m_nModeSel == MODE_RATIO_MANUAL)
		{
			dPointYR = m_prgbGammaRatioOut[nPointX].dR;
			dPointYG = m_prgbGammaRatioOut[nPointX].dG;
			dPointYB = m_prgbGammaRatioOut[nPointX].dB;
		}

		if ((abs(dPointYR-m_dptCursor.y) < SEL_TOLERANCE) ||
			(abs(dPointYG-m_dptCursor.y) < SEL_TOLERANCE) ||
			(abs(dPointYB-m_dptCursor.y) < SEL_TOLERANCE) )
		{
			if (bAddPoint && (!m_bPointEnableR[nPointX] || !m_bPointEnableG[nPointX] || !m_bPointEnableB[nPointX]))
			{
				m_bPointEnableR[nPointX] = TRUE;
				m_bPointEnableG[nPointX] = TRUE;
				m_bPointEnableB[nPointX] = TRUE;
				AddPoint(nPointX);
				AddQueue();
			}
			else if (!bAddPoint)
			{
				int nPointXR, nPointXG, nPointXB;
				BOOL bFindR = FALSE, bFindG = FALSE, bFindB = FALSE;
				nPointXR = nPointXG = nPointXB = nPointX;
				bFindR = GetXMatch(nPointXR, m_bPointEnableR, SEL_TOLERANCE);
				bFindG = GetXMatch(nPointXG, m_bPointEnableG, SEL_TOLERANCE);
				bFindB = GetXMatch(nPointXB, m_bPointEnableB, SEL_TOLERANCE);

				if (bFindR && bFindG && bFindB && nPointXR == nPointXG && nPointXR == nPointXB)
				{
					m_nPointSelect = nPointXR;
					GetDropPtPos();
					m_dYStartR = m_prgbGamma[m_nPointSelect].dR;
					m_dYStartG = m_prgbGamma[m_nPointSelect].dG;
					m_dYStartB = m_prgbGamma[m_nPointSelect].dB;

					m_bDropPointFlag = TRUE;
				}
			}
		}
		break;

	}
}

void CGammaManualDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	GetDlgItem(IDC_GAMMA)->GetWindowRect(&m_rectGamma);
	ScreenToClient(m_rectGamma);

	if (m_rectGamma.PtInRect(point)) // Gamma table
	{
		m_ptDropStart = point;
		m_bMouseDown = TRUE;
		CalcCursorPoint(point);
		memcpy(&m_dptDropStart, &m_dptCursor, sizeof(DPOINT));
		CheckPoint(FALSE);
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CGammaManualDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_rectGamma.PtInRect(point)) // Gamma table
	{
		CalcCursorPoint(point);
		CheckPoint(TRUE);
		m_bDropPointFlag = FALSE;
	}	
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CGammaManualDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_bMouseDown && m_bDropPointFlag && m_bMouseMoved)
		AddQueue();
	m_bMouseDown = FALSE;
	m_bDropPointFlag = FALSE;
	m_bMouseMoved = FALSE;
	DrawGamma();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CGammaManualDlg::ResetCurve(int nCurve)
{
	POSITION pos;
	int i, nCount;
	CFoldPoint *dptDrop;

	if (nCurve == R_CURVE || nCurve == W_CURVE)
	{
		nCount = m_DropPtListR.GetCount();
		pos = m_DropPtListR.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			dptDrop = (CFoldPoint *)m_DropPtListR.GetNext(pos);
			dptDrop->Y = dptDrop->X;
		}
	}
	if (nCurve == G_CURVE || nCurve == W_CURVE)
	{
		nCount = m_DropPtListG.GetCount();
		pos = m_DropPtListG.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			dptDrop = (CFoldPoint *)m_DropPtListG.GetNext(pos);
			dptDrop->Y = dptDrop->X;
		}
	}
	if (nCurve == B_CURVE || nCurve == W_CURVE)
	{
		nCount = m_DropPtListB.GetCount();
		pos = m_DropPtListB.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			dptDrop = (CFoldPoint *)m_DropPtListB.GetNext(pos);
			dptDrop->Y = dptDrop->X;
		}
	}

	AddQueue();

	CalcCurve();
	DrawGamma();
}

void CGammaManualDlg::SaveGammaFile()
{	
	CString szName;
	char szFile[256], szFileDrv[256], szFileXml[256];
	
	CFileDialog dlg(FALSE, "xml", "Gamma", OFN_OVERWRITEPROMPT, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		szName = dlg.GetPathName();
		
		sprintf_s(szFile, "%s.txt", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileDrv, "%s.bin", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".xml")));
		SaveGammaTable(szFile, szFileDrv, szFileXml, m_prgbGamma);
	}
}

void CGammaManualDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectGamma.PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		
		SubMenu.AppendMenu(MF_STRING, 110, "Reset R");
		SubMenu.AppendMenu(MF_STRING, 111, "Reset G");
		SubMenu.AppendMenu(MF_STRING, 112, "Reset B");
		SubMenu.AppendMenu(MF_STRING, 113, "Reset W");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING, 120, "Apply Gamma to fine tune");
		SubMenu.AppendMenu(MF_STRING, 121, "Save Gamma as");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | (m_nModeSel == MODE_FULL_MANUAL)?MF_CHECKED:0, 130, "Full Manual Mode");
		SubMenu.AppendMenu(MF_STRING | (m_nModeSel == MODE_RATIO_MANUAL)?MF_CHECKED:0, 132, "Ratio Manual Mode");
		SubMenu.AppendMenu(MF_STRING, 140, "Load RefCurve from fine tune");

		POINT curPos;
		::GetCursorPos(&curPos);
		
		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
		
		switch(nSelection)
		{
		case 110:
			ResetCurve(R_CURVE);
			break;
		case 111:
			ResetCurve(G_CURVE);
			break;
		case 112:
			ResetCurve(B_CURVE);
			break;
		case 113:
			ResetCurve(W_CURVE);
			break;
		case 120:
			if (m_nModeSel == MODE_FULL_MANUAL)
				memcpy(g_prgbGamma, m_prgbGamma, sizeof(m_prgbGamma));
			else if (m_nModeSel == MODE_RATIO_MANUAL)
				memcpy(g_prgbGamma, m_prgbGammaRatioOut, sizeof(m_prgbGammaRatioOut));
			m_pFineTune->AddQueue();
			m_pFineTune->Invalidate(FALSE);
			break;
		case 121:
			SaveGammaFile();
			break;
		case 130:
			m_nModeSel = MODE_FULL_MANUAL;
			CalcCurve();
			DrawGamma();
			break;
		case 132:
			m_nModeSel = MODE_RATIO_MANUAL;
			CalcCurve();
			DrawGamma();
			break;
		case 140:
			memcpy(m_prgbGammaImport, g_prgbGamma, sizeof(m_prgbGammaRatioOut));
			CalcCurve();
			DrawGamma();
			break;
		}
		m_bDropPointFlag = FALSE;
	}
	
	CDialog::OnRButtonDown(nFlags, point);
}

void CGammaManualDlg::DeletePoint(int nCurveSel, int &nPointSel)
{
	POSITION pos, posPre;
	int i, nCount;
	CFoldPoint *ptDrop;
	BOOL bTrigger = FALSE;

	if (nCurveSel == R_CURVE || nCurveSel == W_CURVE)
	{
		nCount = m_DropPtListR.GetCount();
		pos = m_DropPtListR.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = pos;
			ptDrop = (CFoldPoint *)m_DropPtListR.GetNext(pos);
			if (ptDrop->X == nPointSel)
			{
				m_bPointEnableR[nPointSel] = FALSE;
				free(ptDrop);
				m_DropPtListR.RemoveAt(posPre);
				bTrigger = TRUE;
				break;
			}
		}
	}
	if (nCurveSel == G_CURVE || nCurveSel == W_CURVE)
	{
		nCount = m_DropPtListG.GetCount();
		pos = m_DropPtListG.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = pos;
			ptDrop = (CFoldPoint *)m_DropPtListG.GetNext(pos);
			if (ptDrop->X == nPointSel)
			{
				m_bPointEnableG[nPointSel] = FALSE;
				free(ptDrop);
				m_DropPtListG.RemoveAt(posPre);
				bTrigger = TRUE;
				break;
			}
		}
	}
	if (nCurveSel == B_CURVE || nCurveSel == W_CURVE)
	{
		nCount = m_DropPtListB.GetCount();
		pos = m_DropPtListB.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			posPre = pos;
			ptDrop = (CFoldPoint *)m_DropPtListB.GetNext(pos);
			if (ptDrop->X == nPointSel)
			{
				m_bPointEnableB[nPointSel] = FALSE;
				free(ptDrop);
				m_DropPtListB.RemoveAt(posPre);
				bTrigger = TRUE;
				break;
			}
		}
	}

	if (bTrigger) 
	{
		nPointSel = -1;
		AddQueue();
	}

	CalcCurve();
	DrawGamma();
}

void CGammaManualDlg::DestroyGammaPtData(GAMMA_UNDO_DATA *gammaPtData)
{
	int i;
	POSITION pos;
	CFoldPoint *dptDrop;
	
	pos=gammaPtData->dropPtListR.FindIndex(0);
	for (i = 0; i < gammaPtData->dropPtListR.GetCount(); i++)
	{
		dptDrop=gammaPtData->dropPtListR.GetNext(pos);
		free(dptDrop);
	}
	gammaPtData->dropPtListR.RemoveAll();
	
	pos=gammaPtData->dropPtListG.FindIndex(0);
	for (i = 0; i < gammaPtData->dropPtListG.GetCount(); i++)
	{
		dptDrop=gammaPtData->dropPtListG.GetNext(pos);
		free(dptDrop);
	}
	gammaPtData->dropPtListG.RemoveAll();
	
	pos=gammaPtData->dropPtListB.FindIndex(0);
	for (i = 0; i < gammaPtData->dropPtListB.GetCount(); i++)
	{
		dptDrop=gammaPtData->dropPtListB.GetNext(pos);
		free(dptDrop);
	}
	gammaPtData->dropPtListB.RemoveAll();

	free(gammaPtData);
}

void CGammaManualDlg::InitialQueue()
{
	RemoveAllQueue();
	AddTailQueue();
	m_nCurQueSel = 0;
	m_nCurQueID = 0;
}

void CGammaManualDlg::AddQueue()
{

	int nCount = m_GammaPtDataList.GetCount();
	for (int i = m_nCurQueSel+1; i < nCount; i++)
	{
		RemoveTailQueue();
	}
	AddTailQueue();

	m_nCurQueSel = m_GammaPtDataList.GetCount()-1;
	SetQueBtn();
}

void CGammaManualDlg::AddTailQueue()
{
	GAMMA_UNDO_DATA *gammaPtData = new GAMMA_UNDO_DATA;
	BackupData(gammaPtData);
	gammaPtData->nID = m_nDoCount;
	m_GammaPtDataList.AddTail(gammaPtData);
	m_nDoCount++;
	if (m_GammaPtDataList.GetCount() > MAX_GAMMA_HISTORY) RemoveHeadQueue();
	m_nCurQueID = gammaPtData->nID;
	//SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);
}

void CGammaManualDlg::RemoveTailQueue()
{
	GAMMA_UNDO_DATA *gammaPtData;

	gammaPtData = (GAMMA_UNDO_DATA*) m_GammaPtDataList.GetTail();
	m_GammaPtDataList.RemoveTail();
	DestroyGammaPtData(gammaPtData);
}

void CGammaManualDlg::RemoveHeadQueue()
{
	GAMMA_UNDO_DATA *gammaPtData;
	gammaPtData = (GAMMA_UNDO_DATA*) m_GammaPtDataList.GetHead();
	m_GammaPtDataList.RemoveHead();
	DestroyGammaPtData(gammaPtData);
}

void CGammaManualDlg::RemoveAllQueue()
{
	int j, nCount;
	GAMMA_UNDO_DATA *gammaPtData;

	nCount = m_GammaPtDataList.GetCount();
	for (j = nCount-1; j >= 0; j--)
	{
		gammaPtData = (GAMMA_UNDO_DATA*)m_GammaPtDataList.GetTail();
		m_GammaPtDataList.RemoveTail();
		DestroyGammaPtData(gammaPtData);
	}
}

void CGammaManualDlg::BackupData(GAMMA_UNDO_DATA *gammaPtData)
{
	int i;
	POSITION pos;
	CFoldPoint *dptDrop, *dptDropBackup;
	
	pos=m_DropPtListR.FindIndex(0);
	for (i = 0; i < m_DropPtListR.GetCount(); i++)
	{
		dptDrop=m_DropPtListR.GetNext(pos);
		dptDropBackup = new CFoldPoint;
		dptDropBackup->X = dptDrop->X;
		dptDropBackup->Y = dptDrop->Y;
		gammaPtData->dropPtListR.AddTail(dptDropBackup);
	}
	
	pos=m_DropPtListG.FindIndex(0);
	for (i = 0; i < m_DropPtListG.GetCount(); i++)
	{
		dptDrop=m_DropPtListG.GetNext(pos);
		dptDropBackup = new CFoldPoint;
		dptDropBackup->X = dptDrop->X;
		dptDropBackup->Y = dptDrop->Y;
		gammaPtData->dropPtListG.AddTail(dptDropBackup);
	}
	
	pos=m_DropPtListB.FindIndex(0);
	for (i = 0; i < m_DropPtListB.GetCount(); i++)
	{
		dptDrop=m_DropPtListB.GetNext(pos);
		dptDropBackup = new CFoldPoint;
		dptDropBackup->X = dptDrop->X;
		dptDropBackup->Y = dptDrop->Y;
		gammaPtData->dropPtListB.AddTail(dptDropBackup);
	}

	//if (Connect && m_bSync) SyncGammaTable();
}

void CGammaManualDlg::RestoreData(GAMMA_UNDO_DATA *gammaPtData)
{
	FreeDropList();

	int i;
	POSITION pos;
	CFoldPoint *dptDrop, *dptDropRestore;
	int nIndexTemp;

	memset(m_bPointEnableR, 0, sizeof(m_bPointEnableR));
	memset(m_bPointEnableG, 0, sizeof(m_bPointEnableG));
	memset(m_bPointEnableB, 0, sizeof(m_bPointEnableB));
	
	pos=gammaPtData->dropPtListR.FindIndex(0);
	for (i = 0; i < gammaPtData->dropPtListR.GetCount(); i++)
	{
		dptDrop=gammaPtData->dropPtListR.GetNext(pos);
		dptDropRestore = new CFoldPoint;
		dptDropRestore->X = dptDrop->X;
		dptDropRestore->Y = dptDrop->Y;
		nIndexTemp = INT(dptDrop->X);
		if (nIndexTemp > 0 && nIndexTemp < GAMMA_LEVEL_TOTAL-1) m_bPointEnableR[nIndexTemp] = TRUE;
		m_DropPtListR.AddTail(dptDropRestore);
	}
	
	pos=gammaPtData->dropPtListG.FindIndex(0);
	for (i = 0; i < gammaPtData->dropPtListG.GetCount(); i++)
	{
		dptDrop=gammaPtData->dropPtListG.GetNext(pos);
		dptDropRestore = new CFoldPoint;
		dptDropRestore->X = dptDrop->X;
		dptDropRestore->Y = dptDrop->Y;
		nIndexTemp = INT(dptDrop->X);
		if (nIndexTemp > 0 && nIndexTemp < GAMMA_LEVEL_TOTAL-1) m_bPointEnableG[(int)dptDrop->X] = TRUE;
		m_DropPtListG.AddTail(dptDropRestore);
	}
	
	pos=gammaPtData->dropPtListB.FindIndex(0);
	for (i = 0; i < gammaPtData->dropPtListB.GetCount(); i++)
	{
		dptDrop=gammaPtData->dropPtListB.GetNext(pos);
		dptDropRestore = new CFoldPoint;
		dptDropRestore->X = dptDrop->X;
		dptDropRestore->Y = dptDrop->Y;
		nIndexTemp = INT(dptDrop->X);
		if (nIndexTemp > 0 && nIndexTemp < GAMMA_LEVEL_TOTAL-1) m_bPointEnableB[(int)dptDrop->X] = TRUE;
		m_DropPtListB.AddTail(dptDropRestore);
	}

	m_nPointSelect = -1;

	CalcCurve();
	DrawGamma();
	//if (Connect && m_bSync) SyncGammaTable();
}

void CGammaManualDlg::Undo() 
{
	if (m_nCurQueSel > 0)
	{
		m_nCurQueSel -= 1;

		GAMMA_UNDO_DATA *gammaPtData = (GAMMA_UNDO_DATA*)m_GammaPtDataList.GetAt(m_GammaPtDataList.FindIndex(m_nCurQueSel));
		RestoreData(gammaPtData);
		m_nCurQueID = gammaPtData->nID;
		//SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);
	}
	SetQueBtn();
}

void CGammaManualDlg::Redo() 
{
	if (m_nCurQueSel < m_GammaPtDataList.GetCount()-1)
	{
		m_nCurQueSel += 1;

		GAMMA_UNDO_DATA *gammaPtData = (GAMMA_UNDO_DATA*)m_GammaPtDataList.GetAt(m_GammaPtDataList.FindIndex(m_nCurQueSel));
		RestoreData(gammaPtData);
		m_nCurQueID = gammaPtData->nID;
		//SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);
	}
	SetQueBtn();
}

void CGammaManualDlg::SetQueBtn()
{
	RefreshToolBar();
	DrawGamma();
	// History Control
// 	if (m_nCurQueSel == 0) GetDlgItem(IDC_BTN_UNDO)->EnableWindow(FALSE);
// 	else GetDlgItem(IDC_BTN_UNDO)->EnableWindow(TRUE);
// 	if (m_nCurQueSel == m_GammaPtDataList.GetCount()-1 || m_GammaPtDataList.IsEmpty()) GetDlgItem(IDC_BTN_REDO)->EnableWindow(FALSE);
// 	else GetDlgItem(IDC_BTN_REDO)->EnableWindow(TRUE);
}

void CGammaManualDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	m_pwndToolBar->DestroyWindow();
	delete m_pwndToolBar;
	m_bRectInitialed = FALSE;
}

void CGammaManualDlg::SyncGammaTable()
{
	if (g_bThreadRunning) return;
	AfxBeginThread(SyncGammaTableFunThread, this);
}

UINT __cdecl CGammaManualDlg::SyncGammaTableFunThread(LPVOID pParam)
{
	CGammaManualDlg* pThis = (CGammaManualDlg*)pParam;
	g_bThreadRunning = TRUE;

	g_pProgressDlg->m_pProgress->SetPos(0);
	g_pProgressDlg->m_pStaticPercent->SetWindowText("0");
	g_pProgressDlg->ShowWindow(SW_SHOW);
	
	WriteGamma_1024(pThis->m_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, g_pProgressDlg->m_pProgress, g_pProgressDlg->m_pStaticPercent);
	
	while(g_pProgressDlg->IsWindowVisible())
	{
		g_pProgressDlg->ShowWindow(SW_HIDE);
	}

	g_bThreadRunning = FALSE;
	return 0;
}

void CGammaManualDlg::RefreshToolBar()
{
	BOOL bR = FALSE, bG = FALSE, bB = FALSE, bW = FALSE;

	switch(m_nCurveSelect)
	{
	case R_CURVE:
		bR = TRUE;
		break;
	case G_CURVE:
		bG = TRUE;
		break;
	case B_CURVE:
		bB = TRUE;
		break;
	case W_CURVE:
		bW = TRUE;
		break;
	}

	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_R_SEL, bR);
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_G_SEL, bG);
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_B_SEL, bB);
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_W_SEL, bW);

	BOOL bView12 = FALSE, bView1X = FALSE, bView2X = FALSE, bView4X = FALSE;

	switch((int)(m_dScaler*2))
	{
	case 1:
		bView12 = TRUE;
		break;
	case 2:
		bView1X = TRUE;
		break;
	case 4:
		bView2X = TRUE;
		break;
	case 8:
		bView4X = TRUE;
		break;
	}

	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_VIEW_12, bView12);
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_VIEW_1X, bView1X);
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_VIEW_2X, bView2X);
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_VIEW_4X, bView4X);

	BOOL bUndo = TRUE, bRedo = TRUE;
	if (m_nCurQueSel == 0) bUndo = FALSE;
	if (m_nCurQueSel == m_GammaPtDataList.GetCount()-1 || m_GammaPtDataList.IsEmpty()) bRedo = FALSE;
		
	m_pwndToolBar->GetToolBarCtrl().EnableButton(ID_UNDO, bUndo);
	m_pwndToolBar->GetToolBarCtrl().EnableButton(ID_REDO, bRedo);
}

void CGammaManualDlg::OnRSel() 
{
	m_nCurveSelect = R_CURVE;
	RefreshToolBar();
	DrawGamma();
}

void CGammaManualDlg::OnGSel() 
{
	m_nCurveSelect = G_CURVE;
	RefreshToolBar();
	DrawGamma();
}

void CGammaManualDlg::OnBSel() 
{
	m_nCurveSelect = B_CURVE;
	RefreshToolBar();
	DrawGamma();
}

void CGammaManualDlg::OnWSel() 
{
	m_nCurveSelect = W_CURVE;
	RefreshToolBar();
	DrawGamma();
}

void CGammaManualDlg::OnView12() 
{
	m_dScaler = 0.5;
	RefreshToolBar();
	DrawGamma();
}

void CGammaManualDlg::OnView1x() 
{
	m_dScaler = 1;
	RefreshToolBar();
	DrawGamma();	
}

void CGammaManualDlg::OnView2x() 
{
	m_dScaler = 2;
	RefreshToolBar();
	DrawGamma();	
}

void CGammaManualDlg::OnView4x() 
{
	m_dScaler = 4;
	RefreshToolBar();
	DrawGamma();
}

void CGammaManualDlg::OnUndo() 
{
	if (m_nCurQueSel != 0) Undo();
	RefreshToolBar();
}

void CGammaManualDlg::OnRedo() 
{
	if (m_nCurQueSel != m_GammaPtDataList.GetCount()-1 && !m_GammaPtDataList.IsEmpty()) Redo();
	RefreshToolBar();
}

void CGammaManualDlg::OnSync() 
{
	m_bSync = !m_bSync;
	m_pwndToolBar->GetToolBarCtrl().CheckButton(ID_SYNC, m_bSync);
	//if (Connect && m_bSync) SyncGammaTable();
}

void CGammaManualDlg::OnSet() 
{
// 	if (Connect) SyncGammaTable();
// 	else
// 		AfxMessageBox("Please connect TV first!");
}

void CGammaManualDlg::OnNew() 
{
	if (IDOK == MessageBox("Do you really want to reset all curve and clear all point?", "Reset", MB_OKCANCEL))
	{
		FreeDropList();
		memset(m_bPointEnableR, 0, sizeof(m_bPointEnableR));
		memset(m_bPointEnableG, 0, sizeof(m_bPointEnableG));
		memset(m_bPointEnableB, 0, sizeof(m_bPointEnableB));
		InitialPoint();
		AddQueue();
	}
}

void CGammaManualDlg::AddManualPointToList(int nFlag, int nIndex, double dValue)
{
	CFoldPoint *dptDrop;
	
	switch(nFlag)
	{
	case R_CURVE:
		dptDrop = new CFoldPoint;
		dptDrop->X = nIndex;
		dptDrop->Y = dValue;
		m_DropPtListR.AddTail(dptDrop);
		if (nIndex != 0 && nIndex != GAMMA_LEVEL_TOTAL-1) m_bPointEnableR[nIndex] = TRUE;
		break;
	case G_CURVE:
		dptDrop = new CFoldPoint;
		dptDrop->X = nIndex;
		dptDrop->Y = dValue;
		m_DropPtListG.AddTail(dptDrop);
		if (nIndex != 0 && nIndex != GAMMA_LEVEL_TOTAL-1) m_bPointEnableG[nIndex] = TRUE;
		break;
	case B_CURVE:
		dptDrop = new CFoldPoint;
		dptDrop->X = nIndex;
		dptDrop->Y = dValue;
		m_DropPtListB.AddTail(dptDrop);
		if (nIndex != 0 && nIndex != GAMMA_LEVEL_TOTAL-1) m_bPointEnableB[nIndex] = TRUE;
		break;
	}
}

BOOL CGammaManualDlg::LoadManualGammaTable(LPCTSTR szFile)
{
	FILE *fp;
	BOOL bResult = FALSE;
	
	fp = fopen(szFile, "r");
	if (fp != NULL)
	{
		char szLine[256];
		fgets(szLine, 256, fp);
		if (strstr(szLine, "Manual Gamma Points Table") != NULL)
		{
			FreeDropList();
			memset(m_bPointEnableR, 0, sizeof(m_bPointEnableR));
			memset(m_bPointEnableG, 0, sizeof(m_bPointEnableG));
			memset(m_bPointEnableB, 0, sizeof(m_bPointEnableB));
			int nIndex, nFlag;
			double dValue;
			while(feof(fp) == 0)
			{
				memset(szLine, 0, sizeof(szLine));
				fgets(szLine, 256, fp);
				if (strlen(szLine) < 3) break;
				sscanf(szLine, "%d %d %lf\n", &nFlag, &nIndex, &dValue);
				AddManualPointToList(nFlag, nIndex, dValue);
			}			
			m_nPointSelect = -1;
			AddQueue();
			CalcCurve();
			DrawGamma();
			bResult = TRUE;
		}
		fclose(fp);
	}
	return bResult;
}

void CGammaManualDlg::SaveManualGammaTable(LPCTSTR szFile)
{
	FILE *fp;
	BOOL bResult = FALSE;
	
	fp = fopen(szFile, "w");
	if (fp != NULL)
	{
		int i, nCount, nFlag;
		POSITION pos;
		CFoldPoint *dptDrop;

		fprintf(fp, "Manual Gamma Points Table\n");
		// Write R
		nFlag = R_CURVE;
		nCount = m_DropPtListR.GetCount();
		pos = m_DropPtListR.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			dptDrop = (CFoldPoint*)m_DropPtListR.GetNext(pos);
			fprintf(fp, "%d\t%d\t%lf\n", nFlag, (int)dptDrop->X, dptDrop->Y);
		}
		// Write G
		nFlag = G_CURVE;
		nCount = m_DropPtListG.GetCount();
		pos = m_DropPtListG.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			dptDrop = (CFoldPoint*)m_DropPtListG.GetNext(pos);
			fprintf(fp, "%d\t%d\t%lf\n", nFlag, (int)dptDrop->X, dptDrop->Y);
		}
		// Write B
		nFlag = B_CURVE;
		nCount = m_DropPtListB.GetCount();
		pos = m_DropPtListB.FindIndex(0);
		for (i = 0; i < nCount; i++)
		{
			dptDrop = (CFoldPoint*)m_DropPtListB.GetNext(pos);
			fprintf(fp, "%d\t%d\t%lf\n", nFlag, (int)dptDrop->X, dptDrop->Y);
		}

		fclose(fp);
	}
}

void CGammaManualDlg::OnOpen() 
{
	char szFile[256];
	
	CFileDialog dlg(TRUE, "mpd", "ManualGamma", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Manual Gamma Point Data Files (*.mpd)|*.mpd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		LoadManualGammaTable(szFile);
	}
}

void CGammaManualDlg::OnSave() 
{
	char szFile[256];
	
	CFileDialog dlg(FALSE, "mpd", "ManualGamma", OFN_OVERWRITEPROMPT, "Manual Gamma Point Data Files (*.mpd)|*.mpd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveManualGammaTable(szFile);
	}
}


void CGammaManualDlg::OnSaveGamma() 
{
	SaveGammaFile();
	
}

void CGammaManualDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	if (bShow)
		if (!m_bPointInitialed) InitialPoint();
	
}
