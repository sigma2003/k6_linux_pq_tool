// CLocalContrastDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "..\ColorAdjustTool.h"
//#include "afxdialogex.h"
#include "CLocalContrastDlg.h"


// CLocalContrastDlg 对话框

IMPLEMENT_DYNAMIC(CLocalContrastDlg, CDialog)

CLocalContrastDlg::CLocalContrastDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_LOCAL_CONTRAST, pParent)
{

}

CLocalContrastDlg::~CLocalContrastDlg()
{
}

void CLocalContrastDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_LOCALCONTRAST_CURVE, m_tabLocalContrastCurve);
}


BEGIN_MESSAGE_MAP(CLocalContrastDlg, CDialog)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_LOCALCONTRAST_CURVE, &CLocalContrastDlg::OnSelchangeTabLocalcontrastCurve)
END_MESSAGE_MAP()


// CLocalContrastDlg 消息处理程序
void CLocalContrastDlg::InitTabItem(int tabIdx, CString tabName, CDialogEx& dialog, UINT templateId) {
	m_tabLocalContrastCurve.InsertItem(tabIdx, tabName);

	CRect rect;
	m_tabLocalContrastCurve.GetClientRect(&rect);
	m_tabLocalContrastCurve.AdjustRect(FALSE, &rect);

	if (dialog.Create(templateId, &m_tabLocalContrastCurve)) {
		dialog.MoveWindow(&rect);
	}
}

void CLocalContrastDlg::ShowTabDlg(int tabIdx)
{
	m_chromaProveDlg.ShowWindow(tabIdx == 0 ? SW_SHOW : SW_HIDE);
	m_pureLumaDlg.ShowWindow(tabIdx == 1 ? SW_SHOW : SW_HIDE);
}

BOOL CLocalContrastDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化
	InitTabItem(0, _T("Chroma Prove"), m_chromaProveDlg, IDD_DIALOG_LOCAL_CONTRAST_CHROMA_PROVE);
	InitTabItem(1, _T("Pure Luma"), m_pureLumaDlg, IDD_DIALOG_LOCAL_CONTRAST_PURE_LUMA);
	
	ShowTabDlg(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CLocalContrastDlg::OnSelchangeTabLocalcontrastCurve(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	UNREFERENCED_PARAMETER(pNMHDR);

	ShowTabDlg(m_tabLocalContrastCurve.GetCurSel());

	*pResult = 0;
}
