// CLocalContrastDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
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
}


BEGIN_MESSAGE_MAP(CLocalContrastDlg, CDialog)
END_MESSAGE_MAP()


// CLocalContrastDlg 消息处理程序
