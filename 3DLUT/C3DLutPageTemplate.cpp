// 3dlut/C3DLutPageTemplate.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPageTemplate.h"


// C3DLutPageTemplate 对话框

IMPLEMENT_DYNAMIC(C3DLutPageTemplate, CDialogEx)

C3DLutPageTemplate::C3DLutPageTemplate(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PAGE_TEMPLATE, pParent)
{

}

C3DLutPageTemplate::~C3DLutPageTemplate()
{
}

void C3DLutPageTemplate::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_3DLUT_PAGE_TEMPLATE_TAB, m_tabCtrlSubPage);
}


BEGIN_MESSAGE_MAP(C3DLutPageTemplate, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_3DLUT_PAGE_TEMPLATE_TAB, &C3DLutPageTemplate::OnSelchangeTab3dlutPageTemplateTab)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

void C3DLutPageTemplate::InitTabItem(int tabIdx, CString tabName, UINT nIDTemplate, CDialogEx& tabContent) {
	// 插入tab页签
	m_tabCtrlSubPage.InsertItem(tabIdx, tabName);

	// 创建tab内容
	tabContent.Create(nIDTemplate, &m_tabCtrlSubPage);

	// 计算tab可视化区域
	CRect clientRect;
	m_tabCtrlSubPage.GetClientRect(&clientRect);
	m_tabCtrlSubPage.AdjustRect(FALSE, &clientRect);
	// clientRect.DeflateRect(4, 4);

	tabContent.MoveWindow(&clientRect);
	tabContent.ShowWindow(tabIdx == 0 ? SW_SHOW : SW_HIDE);

	// 加入tab列表
	m_tabSubPageList.push_back(&tabContent);
}

BOOL C3DLutPageTemplate::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	InitTabItem(0, _T("Luma Bin 0"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin0);
	InitTabItem(1, _T("Luma Bin 1"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin1);
	InitTabItem(2, _T("Luma Bin 2"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin2);
	InitTabItem(3, _T("Luma Bin 3"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin3);
	InitTabItem(4, _T("Hue Offset"), IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET, m_tabSubPageHueOffset);
	InitTabItem(5, _T("RGB Calibration Cfg"), IDD_DIALOG_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG, m_tabSubPageRGBCali);
	InitTabItem(6, _T("Color Protect"), IDD_DIALOG_3DLUT_SUBPAGE_COLOR_PROTECT, m_tabSubPageColorProtect);
	InitTabItem(7, _T("Loop HSV Tuning"), IDD_DIALOG_3DLUT_SUBPAGE_LOOP_HSV_TUNING, m_tabSubPageLoopHsvTuning);
	InitTabItem(8, _T("Read Color Value"), IDD_DIALOG_3DLUT_SUBPAGE_READ_COLOR_VALUE, m_tabSubPageReadColorValue);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPageTemplate::OnSelchangeTab3dlutPageTemplateTab(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	UNREFERENCED_PARAMETER(pNMHDR);

	int selectedIndex = m_tabCtrlSubPage.GetCurSel();
	for (int i = 0; i < static_cast<int>(m_tabSubPageList.size()); i++) {
		m_tabSubPageList[i]->ShowWindow(i == selectedIndex ? SW_SHOW : SW_HIDE);
	}

	*pResult = 0;
}

void C3DLutPageTemplate::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
	for (auto* pPage : m_tabSubPageList) {
		pPage->DestroyWindow();  // 销毁窗口
	}
	m_tabSubPageList.clear();

	m_tabCtrlSubPage.DeleteAllItems();
}
