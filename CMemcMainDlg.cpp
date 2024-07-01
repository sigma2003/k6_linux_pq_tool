// CMemcMainDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CMemcMainDlg.h"


// CMemcMainDlg 对话框

IMPLEMENT_DYNAMIC(CMemcMainDlg, CDialog)

CMemcMainDlg::CMemcMainDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_MAIN_MEMC, pParent)
{

}

CMemcMainDlg::~CMemcMainDlg()
{
}

void CMemcMainDlg::CreateSubWindow()
{
	TCHAR szSubName[2][20] = { "PQ",  "Register Set" };
	CRect rect;
	int i = 0, num = 2;
	for (i = 0; i < num; i++)
	{
		m_tabCtrl.InsertItem(i, szSubName[i]);
	}
	m_tabCtrl.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_tabCtrl.AdjustRect(FALSE, &rect);

	m_dlgMemcPq.Create(IDD_DIALOG_MEMC, this);
	m_dlgMemcPq.MoveWindow(&rect, FALSE);

	m_dlgMemcRegisterSet.Create(IDD_DIALOG_MEMC_REGISTER_SET, this);
	m_dlgMemcRegisterSet.MoveWindow(&rect, FALSE);

}
void CMemcMainDlg::ChangeTabSel(int nIndex)
{
	BOOL bSub1 = FALSE, bSub2 = FALSE ;

	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_tabCtrl.GetCurSel();
	else
		m_tabCtrl.SetCurSel(nIndex);
	switch (nIndex)
	{
	case 0:
		bSub1 = TRUE;
		break;
	case 1:
		bSub2 = TRUE;
		break;
	}
	m_dlgMemcPq.EnableWindow(bSub1);
	m_dlgMemcPq.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);

	m_dlgMemcRegisterSet.EnableWindow(bSub2);
	m_dlgMemcRegisterSet.ShowWindow(bSub2 ? SW_SHOW : SW_HIDE);
}
void CMemcMainDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_MEMC_MAIN, m_tabCtrl);
}


BEGIN_MESSAGE_MAP(CMemcMainDlg, CDialog)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_MEMC_MAIN, &CMemcMainDlg::OnTcnSelchangeTabMemcMain)
END_MESSAGE_MAP()


// CMemcMainDlg 消息处理程序


BOOL CMemcMainDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CreateSubWindow();
	ChangeTabSel(0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void CMemcMainDlg::OnTcnSelchangeTabMemcMain(NMHDR* pNMHDR, LRESULT* pResult)
{
	ChangeTabSel(m_tabCtrl.GetCurSel());
	*pResult = 0;
}
