// 3dlut/C3DLutSubPageHueOffset.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageHueOffset.h"


// C3DLutSubPageHueOffset 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageHueOffset, CDialogEx)

C3DLutSubPageHueOffset::C3DLutSubPageHueOffset(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET, pParent)
{

}

C3DLutSubPageHueOffset::~C3DLutSubPageHueOffset()
{
}

void C3DLutSubPageHueOffset::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageHueOffset, CDialogEx)
END_MESSAGE_MAP()


// C3DLutSubPageHueOffset 消息处理程序
