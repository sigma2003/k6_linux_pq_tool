// 3dlut/C3DLutPanelLuma.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPanelLuma.h"


// C3DLutPanelLuma 对话框

IMPLEMENT_DYNAMIC(C3DLutPanelLuma, CDialogEx)

C3DLutPanelLuma::C3DLutPanelLuma(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PANEL_LUMA, pParent)
{

}

C3DLutPanelLuma::~C3DLutPanelLuma()
{
}

void C3DLutPanelLuma::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_LUMA_LINECHART, m_lineChart);
}


BEGIN_MESSAGE_MAP(C3DLutPanelLuma, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PANEL_LUMA_RESET, &C3DLutPanelLuma::OnBnClickedButton3dlutPanelLumaReset)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// C3DLutPanelLuma 消息处理程序

void C3DLutPanelLuma::OnBnClickedButton3dlutPanelLumaReset()
{
	// TODO: 在此添加控件通知处理程序代码
}

BOOL C3DLutPanelLuma::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_lineChart.SetTitle(_T("Luma"));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPanelLuma::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
}
