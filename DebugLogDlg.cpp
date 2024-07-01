// DebugLogDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DebugLogDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDebugLogDlg *g_pDebugLogDlg=NULL;
/////////////////////////////////////////////////////////////////////////////
// CDebugLogDlg dialog


CDebugLogDlg::CDebugLogDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDebugLogDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDebugLogDlg)
	//}}AFX_DATA_INIT
	g_pdlgDebugLog = (CDebugLogDlg*)this;
	m_bInitialed = FALSE;
}


void CDebugLogDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDebugLogDlg)
	DDX_Control(pDX, IDC_EDIT_RECIVE, m_edtRevice);
	DDX_Control(pDX, IDC_EDIT_DEBUG_LOG, m_edtDebugLog);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDebugLogDlg, CDialog)
	//{{AFX_MSG_MAP(CDebugLogDlg)
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	ON_EN_CHANGE(IDC_EDIT_RECIVE, OnChangeEditRecive)
	ON_BN_CLICKED(IDC_BTN_CLEAN_LOG, OnBtnCleanLog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDebugLogDlg message handlers

BOOL CDebugLogDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect;
	GetClientRect(&rect);
	GetDlgItem(IDC_EDIT_DEBUG_LOG)->GetWindowRect(&m_rectListLog);
	ScreenToClient(m_rectListLog);
	m_cxBoderSizeLeftTop.cx = m_rectListLog.left;
	m_cxBoderSizeLeftTop.cy = m_rectListLog.top;
	m_cxBoderSizeRightBottom.cx = rect.right-m_rectListLog.right;
	m_cxBoderSizeRightBottom.cy = rect.bottom-m_rectListLog.bottom;

	m_bInitialed = TRUE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDebugLogDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	if (m_bInitialed)
	{
		CRect rect;
		GetClientRect(&rect);
		rect.SetRect(rect.left+m_cxBoderSizeLeftTop.cx, rect.top+m_cxBoderSizeLeftTop.cy, rect.right-m_cxBoderSizeRightBottom.cx, rect.bottom-m_cxBoderSizeRightBottom.cy);
		GetDlgItem(IDC_EDIT_DEBUG_LOG)->MoveWindow(&rect, FALSE);
		GetDlgItem(IDC_EDIT_DEBUG_LOG)->GetWindowRect(&m_rectListLog);
		ScreenToClient(m_rectListLog);
		Invalidate(TRUE);
	}
}

void CDebugLogDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	g_bIsShowDebugLog = bShow;
}

BOOL CDebugLogDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::OnCommand(wParam, lParam);
}

void CDebugLogDlg::OnChangeEditRecive() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
//	char szText[256];
//	m_edtRevice.GetWindowText(szText, 256);
	AddLog(g_szDebugLogTemp);
}

void CDebugLogDlg::AddLog(char* str)
{	
	int nLineCount = m_edtDebugLog.GetLineCount();
	int nEnd;

 	if (m_edtDebugLog.GetLineCount() > 800)
 	{	
 		nEnd = m_edtDebugLog.LineIndex(200);
 		m_edtDebugLog.SetSel(0, nEnd);
 		m_edtDebugLog.ReplaceSel("");
 		nLineCount = m_edtDebugLog.GetLineCount();
	}

	nEnd = m_edtDebugLog.LineIndex(nLineCount-1);
	
	m_edtDebugLog.SetSel(nEnd, nEnd);
	m_edtDebugLog.ReplaceSel(str);
}

void CDebugLogDlg::OnBtnCleanLog() 
{
	m_edtDebugLog.SetWindowText("");
	
}
