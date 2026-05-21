// VideoDecoderScriptAddDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderScript.h"
#include "VideoDecoderScriptAddDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderScriptAddDlg dialog


CVideoDecoderScriptAddDlg::CVideoDecoderScriptAddDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderScriptAddDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderScriptAddDlg)
	m_strScript = _T("");
	//}}AFX_DATA_INIT
}


void CVideoDecoderScriptAddDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderScriptAddDlg)
	DDX_Text(pDX, IDC_EDIT_ADD_SCRIPT, m_strScript);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderScriptAddDlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderScriptAddDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderScriptAddDlg message handlers

BOOL CVideoDecoderScriptAddDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_bEditMode = ((CVideoDecoderScript*)GetParent())->m_bEditMode;
	
	if (m_bEditMode)
	{
		((CVideoDecoderScript*)GetParent())->SaveSriptStr(m_strScript);
		UpdateData(FALSE);
		SetWindowText("Edit Script");
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CVideoDecoderScriptAddDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderScriptAddDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CVideoDecoderScriptAddDlg::OnOK() 
{
	UpdateData(TRUE);
	((CVideoDecoderScript*)GetParent())->LoadSriptStr(m_strScript, !m_bEditMode);
	
	CDialog::OnOK();
}
