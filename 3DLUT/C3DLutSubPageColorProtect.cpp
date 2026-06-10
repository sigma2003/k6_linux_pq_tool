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
	m_pLut3DColorProtect = &m_lut3DColorProtect_Mock;

	m_pLut3DColorProtect->hue_th1 = 0.0;
	m_pLut3DColorProtect->hue_th2 = 60.0;

	m_lut3DColorProtect_Mock.sat_th1 = 0.3;
	m_lut3DColorProtect_Mock.sat_th2 = 0.8;

	m_lut3DColorProtect_Mock.luma_th1 = 0.2;
	m_lut3DColorProtect_Mock.luma_th2 = 0.8;

	m_lut3DColorProtect_Mock.sat_slope1 = 1.0;
	m_lut3DColorProtect_Mock.sat_slope2 = 0.9;

	m_lut3DColorProtect_Mock.luma_slope1 = 1.0;
	m_lut3DColorProtect_Mock.luma_slope2 = 1.1;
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

BOOL C3DLutSubPageColorProtect::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH1, m_pLut3DColorProtect->hue_th1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH2, m_pLut3DColorProtect->hue_th2);
	
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH1, m_pLut3DColorProtect->sat_th1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH2, m_pLut3DColorProtect->sat_th2);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH1, m_pLut3DColorProtect->luma_th1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH2, m_pLut3DColorProtect->luma_th2);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE1, m_pLut3DColorProtect->sat_slope1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE2, m_pLut3DColorProtect->sat_slope2);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE1, m_pLut3DColorProtect->luma_slope1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE2, m_pLut3DColorProtect->luma_slope2);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutSubPageColorProtect::SetItemText(UINT nID, float value)
{
	CString valTxt;
	valTxt.Format("%.2f", value);

	SetDlgItemText(nID, valTxt);
}