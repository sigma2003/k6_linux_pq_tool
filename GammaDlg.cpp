#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "GammaDlg.h"
#include "GammaSetupDlg.h"
#include "GammaMerge.h"
#include "TargetDlg.h"
#include "ResultDlg.h"
#include "FineTuneDlg.h"
//#include "ProductDlg.h"
//#include "FactoryDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGammaDlg dialog


CGammaDlg::CGammaDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_pDlgGamma[0] = new CGammaSetupDlg;
	m_pDlgGamma[1] = new CTargetDlg;
	m_pDlgGamma[2] = new CResultDlg;
	m_pDlgGamma[3] = new CFineTuneDlg;
	m_pDlgGamma[4] = new CGammaMerge;
	m_nCurTab = 0;
}

CGammaDlg::~CGammaDlg()
{
	for (int i = 0; i < 5; i++)
	{
		delete m_pDlgGamma[i];
	}
}

void CGammaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaDlg)
	DDX_Control(pDX, IDC_TAB_GAMMA, m_ctrlTabGamma);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGammaDlg, CDialog)
	//{{AFX_MSG_MAP(CGammaDlg)
	ON_WM_DESTROY()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_GAMMA, OnSelchangeTabGamma)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaDlg message handlers

BOOL CGammaDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	char szDlgName[5][32] = { "Gamma Setup", "Target", "Result", "Fine Tune","Table Merge"};
	
	for (int i = 0; i < 5; i++)
		m_ctrlTabGamma.InsertItem(i, szDlgName[i]);
	m_ctrlTabGamma.SetCurSel(m_nCurTab);

	CreateSubWindow(m_nCurTab);

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CGammaDlg::CreateSubWindow(int nTabIndex)
{
	int nDlgID[5] = { IDD_DIALOG_GAMMA_SETUP, IDD_DIALOG_TARGET, IDD_DIALOG_RESULT, IDD_DIALOG_FINE_TUNE,IDD_DIALOG_GAMMA_MERGE};

	CRect rect;
	GetDlgItem(IDC_TAB_GAMMA)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabGamma.AdjustRect(FALSE, &rect);
	
#ifdef _DEBUG
	LARGE_INTEGER litmp, litmpstart;
	QueryPerformanceCounter(&litmpstart);
#endif
	m_pDlgGamma[nTabIndex]->Create(nDlgID[nTabIndex], &m_ctrlTabGamma);
  	m_pDlgGamma[nTabIndex]->MoveWindow(&rect, FALSE);
 	m_pDlgGamma[nTabIndex]->EnableWindow(TRUE);
	m_pDlgGamma[nTabIndex]->ShowWindow(SW_SHOW);
#ifdef _DEBUG
	QueryPerformanceCounter(&litmp);
	TRACE("Dlg Gamma %d Time = %d\n", m_nCurTab, litmp.QuadPart - litmpstart.QuadPart);
#endif
}

BOOL CGammaDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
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

BOOL CGammaDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CGammaDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	for (int i = 0; i < 4; i++)
	{
		m_pDlgGamma[i]->DestroyWindow();
	}	
}

void CGammaDlg::OnSelchangeTabGamma(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int nDlgID[5] = { IDD_DIALOG_GAMMA_SETUP, IDD_DIALOG_TARGET, IDD_DIALOG_RESULT, IDD_DIALOG_FINE_TUNE,IDD_DIALOG_GAMMA_MERGE};

	if (g_bThreadRunning) 
	{
		m_ctrlTabGamma.SetCurSel(m_nCurTab);
		return;
	}

	if (m_ctrlTabGamma.GetCurSel() == m_nCurTab)
		return;

	m_pDlgGamma[m_nCurTab]->ShowWindow(SW_HIDE);
	m_pDlgGamma[m_nCurTab]->DestroyWindow();
	m_nCurTab = m_ctrlTabGamma.GetCurSel();

	CreateSubWindow(m_nCurTab);
	
	*pResult = 0;
}
