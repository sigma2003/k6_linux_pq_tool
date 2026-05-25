// LocalConstrast\CLocalContrastPureLumaDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "..\ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CLocalContrastPureLumaDlg.h"


// CLocalContrastPureLumaDlg 对话框

IMPLEMENT_DYNAMIC(CLocalContrastPureLumaDlg, CDialogEx)

CLocalContrastPureLumaDlg::CLocalContrastPureLumaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_LOCAL_CONTRAST_PURE_LUMA, pParent)
{

}

CLocalContrastPureLumaDlg::~CLocalContrastPureLumaDlg()
{
}

void CLocalContrastPureLumaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CLocalContrastPureLumaDlg, CDialogEx)
END_MESSAGE_MAP()


// CLocalContrastPureLumaDlg 消息处理程序
