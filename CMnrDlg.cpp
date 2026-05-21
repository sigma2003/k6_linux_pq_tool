// CMnrDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
//#include "afxdialogex.h"
#include "CMnrDlg.h"


// CMnrDlg 对话框

IMPLEMENT_DYNAMIC(CMnrDlg, CDialog)

CMnrDlg::CMnrDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_MNR, pParent)
{

}

CMnrDlg::~CMnrDlg()
{
}

void CMnrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMnrDlg, CDialog)
END_MESSAGE_MAP()


// CMnrDlg 消息处理程序
