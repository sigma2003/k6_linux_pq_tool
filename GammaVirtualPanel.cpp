/*
*SPDX-FileContributor:  AdiAnalyze implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "FineTuneDlg.h"
#include "GammaVirtualPanel.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFineTuneDlg *m_pFineTune;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CGammaVirtualPanel dialog

CGammaVirtualPanel::CGammaVirtualPanel(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaVirtualPanel::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaVirtualPanel)
	m_nHPos = 0;
	m_nVPos = 0;
	m_nGrayLevelIndex = 0;
	//}}AFX_DATA_INIT
	m_nPanelH = 1920;
	m_nPanelV = 1080;
	m_bIsHit = FALSE;
	m_pointVPHit.x = m_pointVPHit.y = -10;
	m_dPercentX = m_dPercentY = 0;
	m_rgbIdx.dR = m_rgbIdx.dG = m_rgbIdx.dB = 0;
	
	m_nGrayLevel = 16;
	m_colorMark = RGB(255,0,0);
	m_bMouseDown = FALSE;
}


void CGammaVirtualPanel::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaVirtualPanel)
	DDX_Text(pDX, IDC_EDIT_H_POS, m_nHPos);
	DDX_Text(pDX, IDC_EDIT_V_POS, m_nVPos);
	DDX_CBIndex(pDX, IDC_COMBO_GRAY_LEVEL, m_nGrayLevelIndex);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CGammaVirtualPanel, CDialog)
	//{{AFX_MSG_MAP(CGammaVirtualPanel)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_CHANGE_MARK_COLOR, OnChangeMarkColor)
	ON_BN_CLICKED(IDC_BTN_MARK_CLEAR, OnMarkClear)
	ON_BN_CLICKED(IDC_BTN_CAPTURE_INDEX, OnCaptureIndex)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_SET_DARK, OnSetDark)
	ON_BN_CLICKED(IDC_BTN_SET_BRIGHT, OnSetBright)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaVirtualPanel message handlers

BOOL CGammaVirtualPanel::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_pFineTune = (CFineTuneDlg*)(GetParent());
	
	InitGrayLevel((CComboBox*)GetDlgItem(IDC_COMBO_GRAY_LEVEL));

	GetDlgItem(IDC_VIRTUAL_PANEL)->GetWindowRect(&m_rectVirtual);
	this->ScreenToClient(&m_rectVirtual);
	
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_MARK_COLOR))->SetBackgroundColor(FALSE, m_colorMark);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CGammaVirtualPanel::PreTranslateMessage(MSG* pMsg) 
{
	if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_H_POS)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_V_POS)->Detach()))
	{
		if (pMsg->wParam == VK_RETURN)
			SetLocation();
	}
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CGammaVirtualPanel::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	int nIndex = 0;
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_GRAY_LEVEL)
		{
			nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_GRAY_LEVEL))->GetCurSel();
			
			((CComboBox*)GetDlgItem(IDC_COMBO_GRAY_LEVEL))->GetLBText(nIndex, szText);
			m_nGrayLevel = atoi(szText);
			DrawVirtualPanel(m_pointVPHit);
		}
		break;
	case EN_CHANGE:
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		//else if (IDC_BTN_ADI_FILL_CR_EN == nCtrlID)
		//{
		//	if (g_CFrmConnect->m_bTvConnect)
		//	{
		//		g_CFrmConnect->WriteRegByAddr(reg_adix_colorfil_en, (g_CFrmConnect->ReadRegByAddr(reg_adix_colorfil_en)&0xfffffffe)+1);
		//	}
		//}
		//else if (IDC_BTN_ADI_FILL_CR_DIS == nCtrlID)
		//{
		//	if (g_CFrmConnect->m_bTvConnect)
		//	{
		//		g_CFrmConnect->WriteRegByAddr(reg_adix_colorfil_en, g_CFrmConnect->ReadRegByAddr(reg_adix_colorfil_en)&0xfffffffe);
		//	}
		//}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CGammaVirtualPanel::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectVirtual.PtInRect(point)) // virtual panel
	{
		m_pointVPHit = point;
		//m_dPercentX = (m_pointVPHit.x - m_rectVirtual.left) / (double)m_rectVirtual.Width();
		//m_dPercentY = (m_pointVPHit.y - m_rectVirtual.top) / (double)m_rectVirtual.Height();
		m_dPercentX = (point.x - m_rectVirtual.left) / (double)m_rectVirtual.Width();
		m_dPercentY = (point.y - m_rectVirtual.top) / (double)m_rectVirtual.Height();
		m_bIsHit = TRUE;
		
		this->ClientToScreen(&m_pointVPHit);
		GetDlgItem(IDC_VIRTUAL_PANEL)->ScreenToClient(&m_pointVPHit);
		DrawVirtualPanel(m_pointVPHit);
		SetDlgItemInt(IDC_EDIT_H_POS, (int)(m_dPercentX*m_nPanelH));
		SetDlgItemInt(IDC_EDIT_V_POS, (int)(m_dPercentY*m_nPanelV));
		if (g_CFrmConnect->m_bTvConnect) SetBorder();
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CGammaVirtualPanel::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDown = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CGammaVirtualPanel::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnMouseMove(nFlags, point);
}

void CGammaVirtualPanel::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	char szText[32];

	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_GRAY_LEVEL), m_nGrayLevel);

	SetDlgItemInt(IDC_STATIC_INDEX_R, (int)m_rgbIdx.dR);
	SetDlgItemInt(IDC_STATIC_INDEX_G, (int)m_rgbIdx.dG);
	SetDlgItemInt(IDC_STATIC_INDEX_B, (int)m_rgbIdx.dB);
	SetDlgItemInt(IDC_STATIC_VALUE_R, (int)m_rgbValue.dR);
	SetDlgItemInt(IDC_STATIC_VALUE_G, (int)m_rgbValue.dG);
	SetDlgItemInt(IDC_STATIC_VALUE_B, (int)m_rgbValue.dB);

	DrawVirtualPanel(m_pointVPHit);

	if (g_bPanelSizeInitial)
	{
		UINT nWidthPNL = 0, nHeightPNL = 0, nValue = 0;
		if( RegReadWord(reg_pnl_hde, &nWidthPNL) && RegReadWord(reg_pnl_hds, &nValue) )
		{
			nWidthPNL&= 0xffff;
			nWidthPNL-= nValue&0xffff;
			//nWidthPNL<<= 1;
		}	
		
		if( RegReadWord(reg_pnl_vde, &nHeightPNL) && RegReadWord(reg_pnl_vds, &nValue) )
		{
			nHeightPNL&= 0xffff;
			nHeightPNL-= nValue&0xffff;
		}
		
		m_nPanelH = nWidthPNL;
		m_nPanelV = nHeightPNL;
		sprintf_s(szText, "/%d", m_nPanelH);
		SetDlgItemText(IDC_STATIC_PNL_H, szText);
		sprintf_s(szText, "/%d", m_nPanelV);
		SetDlgItemText(IDC_STATIC_PNL_V, szText);
		SetLocation();
	}
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CGammaVirtualPanel::InitGrayLevel(CComboBox* pCombo) 
{
	pCombo->AddString("16");
	pCombo->AddString("32");
	pCombo->AddString("64");
}

void CGammaVirtualPanel::DrawVirtualPanel(CPoint point)
{
	// Modify by Ren begin
	int nTotalPartsX = (((CComboBox*)GetDlgItem(IDC_COMBO_GRAY_LEVEL))->GetCurSel()+1)*16;
	int nTotalPartsY = 2;
	int nIndex, nX, nY;
	CRect rect, rectPoint;
	CDC* pDC=GetDlgItem(IDC_VIRTUAL_PANEL)->GetDC();
	GetDlgItem(IDC_VIRTUAL_PANEL)->GetClientRect(&rect);
	
	// Create pen and brush
	CPen penDarkGray(PS_SOLID, 1, RGB(64, 64, 64));
	CPen penLightGray(PS_SOLID, 1, RGB(128, 128, 128));
	CPen penWhite(PS_SOLID, 1, RGB(255, 255, 255));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_ACTIVEBORDER)); // 200, 208, 212
	CBrush brushWhite(RGB(255, 255, 255));
	CBrush brushSys(GetSysColor(COLOR_ACTIVEBORDER));
	DWORD dColor = GetSysColor(COLOR_ACTIVEBORDER);
	// Modify by Ren end
	
	// Draw entire region of S-curve 
	CPen* ppenOld = pDC->SelectObject(&penSys);
	CBrush* pbrushOld = pDC->SelectObject(&brushSys);
	
	pDC->Rectangle(rect.left + 1, rect.top + 1, rect.right - 1, rect.bottom - 1);
	
	pDC->SelectObject(pbrushOld);
	pDC->SelectObject(ppenOld);
	
	nIndex = 1;
	while (nIndex < nTotalPartsX)
	{
		if (nIndex % 4 == 0)
			ppenOld = pDC->SelectObject(&penDarkGray);
		else
			ppenOld = pDC->SelectObject(&penLightGray);
		
		nX = ROUND(nIndex * rect.Width() / (double)nTotalPartsX);
		pDC->MoveTo(nX, rect.top + 1);
		pDC->LineTo(nX, rect.bottom - 1);
		
		pDC->SelectObject(ppenOld);
		
		nIndex++;
	}
	
	ppenOld = pDC->SelectObject(&penDarkGray);
	
	nIndex = 1;
	while (nIndex < nTotalPartsY)
	{
		nY = ROUND(nIndex * rect.Height() / (double)nTotalPartsY);
		pDC->MoveTo(rect.left + 1, nY);
		pDC->LineTo(rect.right - 1, nY);
		
		nIndex++;
	}
	
	pDC->SelectObject(ppenOld);
	
	// Draw Hit point
	//	this->ClientToScreen(&point);
	//	GetDlgItem(IDC_VIRTUAL_PANEL)->ScreenToClient(&point);
	
	rectPoint = CRect(point.x - 2, point.y - 2, point.x + 2, point.y + 2);
	pDC->FillRect(&rectPoint, &brushWhite);
	
	GetDlgItem(IDC_VIRTUAL_PANEL)->ReleaseDC(pDC);	
}

void CGammaVirtualPanel::SetBorder()
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		UINT nPHStart, nPHEnd, nPVStart, nPVEnd;
		UINT nHHStart, nHHEnd, nHVStart, nHVEnd;
		
		nPHStart = g_CFrmConnect->ReadRegByAddr(0x5840c400);
		nPVStart = g_CFrmConnect->ReadRegByAddr(0x5840c404);
		nPHEnd = g_CFrmConnect->ReadRegByAddr(0x5840c408);
		nPVEnd = g_CFrmConnect->ReadRegByAddr(0x5840c40c);
		
		nHHStart = (unsigned int)(nPHStart+m_dPercentX*(nPHEnd-nPHStart)-3);
		nHHEnd = (unsigned int)(nPHStart+m_dPercentX*(nPHEnd-nPHStart)+3);
		
		nHVStart = (unsigned int)(nPVStart+m_dPercentY*(nPVEnd-nPVStart)-6);
		nHVEnd = (unsigned int)(nPVStart+m_dPercentY*(nPVEnd-nPVStart)+6);
		
		
		g_CFrmConnect->WriteRegByAddr(0x5840c0b0, nHHStart);
		g_CFrmConnect->WriteRegByAddr(0x5840c0b4, nHHEnd);
		g_CFrmConnect->WriteRegByAddr(0x5840c0b8, nHVStart);
		g_CFrmConnect->WriteRegByAddr(0x5840c0bc, nHVEnd);
		
		g_CFrmConnect->WriteRegByAddr(0x5840c008, (g_CFrmConnect->ReadRegByAddr(0x5840c008)&0xff000000)+GetRValue(m_colorMark)*256*256+GetGValue(m_colorMark)*256+GetBValue(m_colorMark));
		g_CFrmConnect->WriteRegByAddr(0x5840c094, (g_CFrmConnect->ReadRegByAddr(0x5840c094)&0xfffeffff)+0x10000);
		g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfeffffff)+0x1000000);
	}
}

void CGammaVirtualPanel::OnChangeMarkColor() 
{
	CColorDialog cdlg(CC_FULLOPEN);
	if(cdlg.DoModal() == IDOK)
	{
		m_colorMark = cdlg.GetColor();
		((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_MARK_COLOR))->SetBackgroundColor(FALSE, m_colorMark);
		if (g_CFrmConnect->m_bTvConnect) SetBorder();
	}
}

void CGammaVirtualPanel::OnMarkClear() 
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		g_CFrmConnect->WriteRegByAddr(0x5840c008, (g_CFrmConnect->ReadRegByAddr(0x5840c008)&0xff000000));
		g_CFrmConnect->WriteRegByAddr(0x5840c094, (g_CFrmConnect->ReadRegByAddr(0x5840c094)&0xfffeffff));
		g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfeffffff));
	}
	else
	{
		 AfxMessageBox(_T("Please connect TV first."));
	}
}

void CGammaVirtualPanel::OnCaptureIndex() 
{
	if (g_bThreadRunning) return;
	else if (!g_CFrmConnect->m_bTvConnect)
	{
		 AfxMessageBox(_T("Please connect TV first."));
		return;
	}
	
	// Thread begin
	HANDLE hCaptureGammaIndex;
	g_bThreadRunning = TRUE;
	hCaptureGammaIndex = (HANDLE)_beginthreadex(0 , 0 , CGammaVirtualPanel::CaptureGammaIndexThread , (LPVOID)this , 0 , 0);	
	if (hCaptureGammaIndex != NULL)
	{
		CloseHandle(hCaptureGammaIndex);
	}
}
void CGammaVirtualPanel::CaptureGammaIndexFunc()
{
	char szPos[16];
	COLORRGB rgbIndex = {0, 0, 0};
	COLORRGB rgbValue = {0, 0, 0};
	
	if (m_bIsHit)
	{
		OnMarkClear();
		GetDpyDataFromVIP338(m_dPercentX, m_dPercentY, &rgbIndex, 5);
		GetDpyDataFromVIP338(m_dPercentX, m_dPercentY, &rgbValue, 8);
		m_rgbIdx.dR = (int)(rgbIndex.dR*4);
		m_rgbIdx.dG = (int)(rgbIndex.dG*4);
		m_rgbIdx.dB = (int)(rgbIndex.dB*4);
		m_rgbValue.dR = (int)(rgbValue.dR*4);
		m_rgbValue.dG = (int)(rgbValue.dG*4);
		m_rgbValue.dB = (int)(rgbValue.dB*4);
		if (g_CFrmConnect->m_bTvConnect) SetBorder();
		
		sprintf_s(szPos, "100");
		m_pFineTune->m_pProgress->SetPos(100);
		m_pFineTune->m_pStaticPercent->SetWindowText(szPos);
		m_pFineTune->m_pStaticMsg->SetWindowText("Capture finished!");
		
		m_pFineTune->m_nFocusItem = (int)m_rgbIdx.dG;
		m_pFineTune->GetRegion(m_pFineTune->m_nFocusItem, m_pFineTune->m_nRegionSize, &m_pFineTune->m_nMinX, &m_pFineTune->m_nMaxX, &m_pFineTune->m_nMinY, &m_pFineTune->m_nMaxY);
		m_pFineTune->m_nIntervalStart = m_pFineTune->m_nMinX / m_pFineTune->m_nRegionSize + 1;
		m_pFineTune->m_nIntervalEnd = m_pFineTune->m_nMaxX / m_pFineTune->m_nRegionSize + 1;
		
		m_pFineTune->Invalidate(FALSE);
	}
	else
	{
		AfxMessageBox("Please choose one point on virtual panel!");
	}
}

unsigned __stdcall CGammaVirtualPanel::CaptureGammaIndexThread(LPVOID arg)
{
	CGammaVirtualPanel* apThis = (CGammaVirtualPanel*)arg;
	apThis->CaptureGammaIndexFunc();

	g_bThreadRunning = FALSE;
	return 0;
}

void CGammaVirtualPanel::SetLocation()
{
	UINT nHPos, nVPos;
	
	nHPos = GetDlgItemInt(IDC_EDIT_H_POS, FALSE);
	nVPos = GetDlgItemInt(IDC_EDIT_V_POS, FALSE);
	m_dPercentX = (double)nHPos/m_nPanelH;
	m_dPercentY = (double)nVPos/m_nPanelV;
	m_bIsHit = TRUE;
	
	DPOINT dptValue, dptMin, dptMax;
	dptMin.x = 0;
	dptMin.y = m_nPanelV;
	dptMax.x = m_nPanelH;
	dptMax.y = 0;
	dptValue.x = nHPos;
	dptValue.y = nVPos;
	
	CRect rect;
	GetDlgItem(IDC_VIRTUAL_PANEL)->GetClientRect(&rect);
	
	TransferValuePoint(&dptValue, dptMin, dptMax, &m_pointVPHit, rect, VALUE_TO_POINT);
	DrawVirtualPanel(m_pointVPHit);
	if (g_CFrmConnect->m_bTvConnect) SetBorder();
}

void CGammaVirtualPanel::OnDestroy() 
{
	CDialog::OnDestroy();
	
	UpdateData(TRUE);
	
}

void CGammaVirtualPanel::OnSetDark() 
{
	int nIndexIn = GetDlgItemInt(IDC_EDIT_DARK_GRAY);
	int nIndexOut;

	nIndexOut = 64+(219*4)*nIndexIn/255;
	g_CFrmConnect->WriteRegByAddr(reg_adix_blkr, 512);
	g_CFrmConnect->WriteRegByAddr(reg_adix_blkg, nIndexOut);
	g_CFrmConnect->WriteRegByAddr(reg_adix_blkb, 512);
}

void CGammaVirtualPanel::OnSetBright() 
{
	int nIndexIn = GetDlgItemInt(IDC_EDIT_BRIGHT_GRAY);
	int nIndexOut;
	
	nIndexOut = 64+(219*4)*nIndexIn/255;
	g_CFrmConnect->WriteRegByAddr(reg_adix_blkr, 512);
	g_CFrmConnect->WriteRegByAddr(reg_adix_blkg, nIndexOut);
	g_CFrmConnect->WriteRegByAddr(reg_adix_blkb, 512);
}
