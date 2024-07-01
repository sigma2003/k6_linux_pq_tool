/*
*SPDX-FileContributor:  Hor sharpness implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "HSharpnessDarkItemDlg.h"
#include "HSharpnessDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CHSharpnessDlg* g_pHSharpness;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CHSharpnessDarkItemDlg dialog


CHSharpnessDarkItemDlg::CHSharpnessDarkItemDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHSharpnessDarkItemDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHSharpnessDarkItemDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CHSharpnessDarkItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHSharpnessDarkItemDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHSharpnessDarkItemDlg, CDialog)
	//{{AFX_MSG_MAP(CHSharpnessDarkItemDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHSharpnessDarkItemDlg message handlers

BOOL CHSharpnessDarkItemDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CHSharpnessDarkItemDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_CHECK_DARK_SHRP_EN)
		{
			HSHARPDKBASE *hshrpdkBase = &g_pHSharpness->m_hshrpdkData[g_pHSharpness->m_nHSharpSrcIdxSel];
			hshrpdkBase->bEnable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
			g_pHSharpness->m_undoQueueHSharpDark[g_pHSharpness->m_nHSharpSrcIdxSel].AddQueue();

			if (g_CFrmConnect->m_bTvConnect &&  g_pHSharpness->m_bSync) g_pHSharpness->SetValue();
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CHSharpnessDarkItemDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->wParam == VK_RETURN)
	{
		HSHARPDKBASE *hshrpdkBase = &g_pHSharpness->m_hshrpdkData[g_pHSharpness->m_nHSharpSrcIdxSel];
		if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_TH_0)->Detach()) ||
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_FAC_0)->Detach()) ||
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_TH_1)->Detach()) ||		
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_FAC_1)->Detach()) ||
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_TH_2)->Detach()) ||
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_FAC_2)->Detach()) ||
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_TH_3)->Detach()) ||
			(pMsg->hwnd == GetDlgItem(IDC_EDIT_FAC_3)->Detach()))
		{
			int x[4];
			int y[4];
			BOOL bModify[4] = {0};
			BOOL bModified = FALSE;
			x[0] = GetDlgItemInt(IDC_EDIT_TH_0);
			y[0] = GetDlgItemInt(IDC_EDIT_FAC_0);
			x[1] = GetDlgItemInt(IDC_EDIT_TH_1);
			y[1] = GetDlgItemInt(IDC_EDIT_FAC_1);
			x[2] = GetDlgItemInt(IDC_EDIT_TH_2);
			y[2] = GetDlgItemInt(IDC_EDIT_FAC_2);
			x[3] = GetDlgItemInt(IDC_EDIT_TH_3);				
			y[3] = GetDlgItemInt(IDC_EDIT_FAC_3);
			
			int i;
			for (i = 0; i < 4; i++)
			{
				bModify[i] = (x[i] != hshrpdkBase->nTh[i] || y[i] != hshrpdkBase->nFac[i]);
			}

			memcpy(hshrpdkBase->nTh, x, sizeof(x));
			memcpy(hshrpdkBase->nFac, y, sizeof(y));
			
			for (i = 0; i < 4; i++)
			{
				if (bModify[i])
				{
					bModified = TRUE;
					CalcSlope(i);
				}
			}
			if (bModified) g_pHSharpness->m_undoQueueHSharpDark[g_pHSharpness->m_nHSharpSrcIdxSel].AddQueue();
			UpdateUI();
			if (g_CFrmConnect->m_bTvConnect &&  g_pHSharpness->m_bSync) g_pHSharpness->SetValue();
		}
	}

	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CHSharpnessDarkItemDlg::CalcSlope(int nPt)
{
	HSHARPDKBASE *hshrpdkBase = &g_pHSharpness->m_hshrpdkData[g_pHSharpness->m_nHSharpSrcIdxSel];
	int x[6] = {0, 200, 400, 600, 800, 1023};
	int y[6] = {0, 50, 250, 775, 975, 1031};
	int s[5];
	int nTemp;
	memcpy(&x[1], hshrpdkBase->nTh, sizeof(int)*4);
	memcpy(&y[1], hshrpdkBase->nFac, sizeof(int)*4);
	memcpy(&s, hshrpdkBase->nSlope, sizeof(int)*5);

	int &x0 = x[nPt];
	int &x1 = x[nPt+1];
	int &x2 = x[nPt+2];
	int &y0 = y[nPt];
	int &y1 = y[nPt+1];
	int &y2 = y[nPt+2];
	int &s0 = s[nPt];
	int &s1 = s[nPt+1];

	int x1_org = x1 = max(x0+1, min(x1, x2-1));
	int y1_org = y1 = max(y0+1, min(y1, y2-1));

	s0 = max(1, min(255, ((y1-y0)*32+1)/(x1-x0)/2));
	s1 = max(1, min(255, ((y2-y1)*32+1)/(x2-x1)/2));
	TRACE("Slope0 = %d, Slope1 = %d\n", s0, s1);
	if (s0 != s1)
	{
		nTemp = ((x2-x0)*s1-y2*16)*s0+y0*s1*16;
		y1 = nTemp/(s1-s0)/16;
		x1 = ((y1-y0)*16+x0*s0)/s0;
	}

	if ((x1 >= x2 && y1 >= y2) || (x1 <= x0 && y1 <= y0))
	{
		x1 = x1_org;
		y1 = y1_org;
	}

	memcpy(hshrpdkBase->nTh, &x[1], sizeof(int)*4);
	memcpy(hshrpdkBase->nFac, &y[1], sizeof(int)*4);
	memcpy(hshrpdkBase->nSlope, s, sizeof(int)*5);
}

void CHSharpnessDarkItemDlg::UpdateUI()
{
	HSHARPDKBASE *hshrpdkBase = &g_pHSharpness->m_hshrpdkData[g_pHSharpness->m_nHSharpSrcIdxSel];

	((CButton*)GetDlgItem(IDC_CHECK_DARK_SHRP_EN))->SetCheck(hshrpdkBase->bEnable);

	SetDlgItemInt(IDC_EDIT_TH_0, hshrpdkBase->nTh[0]);
	SetDlgItemInt(IDC_EDIT_TH_1, hshrpdkBase->nTh[1]);
	SetDlgItemInt(IDC_EDIT_TH_2, hshrpdkBase->nTh[2]);
	SetDlgItemInt(IDC_EDIT_TH_3, hshrpdkBase->nTh[3]);

	SetDlgItemInt(IDC_EDIT_FAC_0, hshrpdkBase->nFac[0]);
	SetDlgItemInt(IDC_EDIT_FAC_1, hshrpdkBase->nFac[1]);
	SetDlgItemInt(IDC_EDIT_FAC_2, hshrpdkBase->nFac[2]);
	SetDlgItemInt(IDC_EDIT_FAC_3, hshrpdkBase->nFac[3]);

	g_pHSharpness->DrawDarkCurve();
}
