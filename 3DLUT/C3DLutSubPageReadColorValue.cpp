// 3DLUT/C3DLutSubPageReadColorValue.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageReadColorValue.h"


// C3DLutSubPageReadColorValue 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageReadColorValue, CDialogEx)

C3DLutSubPageReadColorValue::C3DLutSubPageReadColorValue(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_READ_COLOR_VALUE, pParent)
{

}

C3DLutSubPageReadColorValue::~C3DLutSubPageReadColorValue()
{
}

void C3DLutSubPageReadColorValue::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageReadColorValue, CDialogEx)
END_MESSAGE_MAP()


// C3DLutSubPageReadColorValue 消息处理程序
