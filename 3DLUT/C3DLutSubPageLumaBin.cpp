// 3dlut/C3DLutSubPageLumaBin.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageLumaBin.h"


// C3DLutSubPageLumaBin 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageLumaBin, CDialogEx)

C3DLutSubPageLumaBin::C3DLutSubPageLumaBin(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, pParent)
{

}

C3DLutSubPageLumaBin::~C3DLutSubPageLumaBin()
{
}

void C3DLutSubPageLumaBin::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_3DLUT_SUBPAGE_LUMABIN_LUMA, m_tabLuma);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_SUBPAGE_LUMABIN_EXPANDALL, m_btnExpandAll);
	DDX_Control(pDX, IDC_STATIC_3DLUT_SUBPAGE_LUMABIN_SATBIN, m_pictureControlSatbin);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageLumaBin, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// C3DLutSubPageLumaBin 消息处理程序


BOOL C3DLutSubPageLumaBin::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 左侧Luma，单个tab
	m_tabLuma.InsertItem(0, _T("Luma"));

	CRect tabClientRect;
	m_tabLuma.GetClientRect(&tabClientRect);
	m_tabLuma.AdjustRect(FALSE, &tabClientRect);

	if (m_panelLuma.Create(IDD_DIALOG_3DLUT_PANEL_LUMA, &m_tabLuma))
	{
		m_panelLuma.MoveWindow(&tabClientRect);
		m_panelLuma.ShowWindow(SW_SHOW);
	}

	// 右侧Satbin，带有滚动条
	CRect rect;
	m_pictureControlSatbin.GetClientRect(&rect);
	m_satbinScroll.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_SCROLL, &m_pictureControlSatbin);
	m_satbinScroll.MoveWindow(rect);
	m_satbinScroll.ShowWindow(SW_SHOW);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutSubPageLumaBin::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码	
	m_tabLuma.DeleteAllItems();

	m_panelLuma.DestroyWindow();
	m_satbinScroll.DestroyWindow();
}
