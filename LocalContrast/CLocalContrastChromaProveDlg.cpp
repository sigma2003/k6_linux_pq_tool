// LocalConstrast\CLocalContrastChromaProveDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "..\ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CLocalContrastChromaProveDlg.h"


// CLocalContrastChromaProveDlg 对话框

IMPLEMENT_DYNAMIC(CLocalContrastChromaProveDlg, CDialogEx)

CLocalContrastChromaProveDlg::CLocalContrastChromaProveDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_LOCAL_CONTRAST_CHROMA_PROVE, pParent)
{

}

CLocalContrastChromaProveDlg::~CLocalContrastChromaProveDlg()
{
}

void CLocalContrastChromaProveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CLocalContrastChromaProveDlg, CDialogEx)
END_MESSAGE_MAP()


// CLocalContrastChromaProveDlg 消息处理程序
