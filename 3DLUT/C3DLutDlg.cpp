// 3dlut\C3DLutDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutDlg.h"


// C3DLutDlg 对话框

IMPLEMENT_DYNAMIC(C3DLutDlg, CDialogEx)

C3DLutDlg::C3DLutDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_LAYOUT_MAIN, pParent)
{

}

C3DLutDlg::~C3DLutDlg()
{
}

void C3DLutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//DDX_Control(pDX, IDC_TAB_3DLUT_MAIN, m_tabCtrl3DlutMain);
	DDX_Control(pDX, IDC_STATIC_3DLUT_LAYOUT_MAIN_PICTURECONTROL, m_pictureControlSwitch);
	DDX_Control(pDX, IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE, m_comboBox);
}


BEGIN_MESSAGE_MAP(C3DLutDlg, CDialogEx)
	//ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_3DLUT_MAIN, &C3DLutDlg::OnSelchangeTab3dlutMain)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE, &C3DLutDlg::OnSelchangeCombo3dlutLayoutMainType)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// C3DLutDlg 消息处理程序

BOOL C3DLutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Clear accumulated state from previous DestroyWindow/Recreate cycles
	//m_comboBox.ResetContent();
	//m_pageList.clear();

	// TODO:  在此添加额外的初始化
	//InitTabItem(0, _T("Luma Bin 0"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin0);
	//InitTabItem(1, _T("Luma Bin 1"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin1);
	//InitTabItem(2, _T("Luma Bin 2"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin2);
	//InitTabItem(3, _T("Luma Bin 3"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin3);
	//InitTabItem(4, _T("Hue Offset"), IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET, m_tabSubPageHueOffset);
	//InitTabItem(5, _T("RGB Calibration Cfg"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageRGBCali);
	//InitTabItem(6, _T("SCP Cfg"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageSCPCfg);
	//InitTabItem(7, _T("Loop HSV Tuning"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLoopHSV);
	
	//m_pageList.push_back(&m_page3DLutAuto);
	//m_pageList.push_back(&m_page3DLutStandard);
	//m_pageList.push_back(&m_page3DLutEnhance);
	//m_pageList.push_back(&m_pageDCIDefault);

	InitPictureControlSwitch(0, _T("3DLut Auto"), IDD_DIALOG_3DLUT_PAGE_TEMPLATE, m_page3DLutAuto);
	InitPictureControlSwitch(1, _T("3DLut Enhance"), IDD_DIALOG_3DLUT_PAGE_TEMPLATE, m_page3DLutStandard);
	InitPictureControlSwitch(2, _T("3DLut Standard"), IDD_DIALOG_3DLUT_PAGE_TEMPLATE, m_page3DLutEnhance);
	InitPictureControlSwitch(3, _T("DCI DeFault"), IDD_DIALOG_3DLUT_PAGE_TEMPLATE, m_pageDCIDefault);

	m_comboBox.SetCurSel(0);
	SwitchPage(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

/// <summary>
/// 初始化tab页签
/// </summary>
/// <param name="tabIdx"></param>
/// <param name="tabName"></param>
/// <param name="nIDTemplate"></param>
/// <param name="tabContent"></param>
//void C3DLutDlg::InitTabItem(int tabIdx, CString tabName, UINT nIDTemplate, CDialogEx& tabContent) {
//	// 插入tab页签
//	m_tabCtrl3DlutMain.InsertItem(tabIdx, tabName);
//
//	// 创建tab内容
//	tabContent.Create(nIDTemplate, &m_tabCtrl3DlutMain);
//
//	// 计算tab可视化区域
//	CRect clientRect;
//	m_tabCtrl3DlutMain.GetClientRect(&clientRect);
//	m_tabCtrl3DlutMain.AdjustRect(FALSE, &clientRect);
//	// clientRect.DeflateRect(4, 4);
//
//	tabContent.MoveWindow(&clientRect);
//	tabContent.ShowWindow(tabIdx == 0 ? SW_SHOW : SW_HIDE);
//
//	// 加入tab列表
//	m_tabSubPageList.push_back(&tabContent);
//}

//void C3DLutDlg::OnSelchangeTab3dlutMain(NMHDR* pNMHDR, LRESULT* pResult)
//{
//	// TODO: 在此添加控件通知处理程序代码
//	UNREFERENCED_PARAMETER(pNMHDR);
//
//	int selectedIndex = m_tabCtrl3DlutMain.GetCurSel();
//	for (int i = 0; i < static_cast<int>(m_tabSubPageList.size()); i++) {
//		m_tabSubPageList[i]->ShowWindow(i == selectedIndex ? SW_SHOW : SW_HIDE);
//	}
//
//	*pResult = 0;
//}
void C3DLutDlg::OnSelchangeCombo3dlutLayoutMainType()
{
	// TODO: 在此添加控件通知处理程序代码
	SwitchPage(m_comboBox.GetCurSel());
}

void C3DLutDlg::InitPictureControlSwitch(int idx, CString itemName, UINT nIDTemplate, C3DLutPageTemplate& switchContent)
{
	// Comobox列表名称
	m_comboBox.AddString(itemName);

	// Picture Control绑定
	switchContent.Create(nIDTemplate, &m_pictureControlSwitch);

	CRect rect;
	GetDlgItem(IDC_STATIC_3DLUT_LAYOUT_MAIN_PICTURECONTROL)->GetClientRect(&rect);
	switchContent.MoveWindow(&rect);

	m_pageList.push_back(&switchContent);
}

void C3DLutDlg::SwitchPage(int index)
{
	for (int i = 0; i < static_cast<int>(m_pageList.size()); i++) {
		m_pageList[i]->ShowWindow(i == index ? SW_SHOW : SW_HIDE);
	}
}

void C3DLutDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
	m_comboBox.ResetContent();

	for (auto* page : m_pageList) {
		page->DestroyWindow();
	}

	m_pageList.clear();

}
