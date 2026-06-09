// 3DLUT/C3DLutSubPageColorProtect.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageColorProtect.h"


// C3DLutSubPageColorProtect 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageColorProtect, CDialogEx)

C3DLutSubPageColorProtect::C3DLutSubPageColorProtect(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_COLOR_PROTECT, pParent)
{

}

C3DLutSubPageColorProtect::~C3DLutSubPageColorProtect()
{
}

void C3DLutSubPageColorProtect::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageColorProtect, CDialogEx)
END_MESSAGE_MAP()


// C3DLutSubPageColorProtect 消息处理程序
