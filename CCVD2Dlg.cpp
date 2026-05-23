// CCVD2Dlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
//#include "afxdialogex.h"
#include "CCVD2Dlg.h"


// CCVD2Dlg 对话框

IMPLEMENT_DYNAMIC(CCVD2Dlg, CDialog)

CCVD2Dlg::CCVD2Dlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_CVD2, pParent)
{

}

CCVD2Dlg::~CCVD2Dlg()
{
}

void CCVD2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CCVD2Dlg, CDialog)
END_MESSAGE_MAP()


// CCVD2Dlg 消息处理程序
