// 3DLUT/C3DLutSubPageLoopHsvTuning.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageLoopHsvTuning.h"


// C3DLutSubPageLoopHsvTuning 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageLoopHsvTuning, CDialogEx)

C3DLutSubPageLoopHsvTuning::C3DLutSubPageLoopHsvTuning(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_LOOP_HSV_TUNING, pParent)
{

}

C3DLutSubPageLoopHsvTuning::~C3DLutSubPageLoopHsvTuning()
{
}

void C3DLutSubPageLoopHsvTuning::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageLoopHsvTuning, CDialogEx)
END_MESSAGE_MAP()


// C3DLutSubPageLoopHsvTuning 消息处理程序
