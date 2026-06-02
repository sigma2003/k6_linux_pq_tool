// 3dlut/C3DLutPanelSatbin.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPanelSatbin.h"


// C3DLutPanelSatbin 对话框

IMPLEMENT_DYNAMIC(C3DLutPanelSatbin, CDialogEx)

C3DLutPanelSatbin::C3DLutPanelSatbin(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, pParent)
{

}

C3DLutPanelSatbin::~C3DLutPanelSatbin()
{
}

void C3DLutPanelSatbin::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_ITEM_LINECHART, m_pictureControlLineChart);
	DDX_Control(pDX, IDC_LIST_3DLUT_PANEL_SATBIN_ITEM_TABLE, m_listEditTable);
}


BEGIN_MESSAGE_MAP(C3DLutPanelSatbin, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// C3DLutPanelSatbin 消息处理程序

BOOL C3DLutPanelSatbin::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_listEditTable.SetTableData(
		std::vector<CString>{_T(""), _T("index"), _T("sat bin")},
		std::vector<std::vector<CString>>{
			{_T("0"), _T("1"), _T("2")},
			{ _T("1"), _T("8"), _T("42")},
			{ _T("2"), _T("15"), _T("28")}
	});
	m_listEditTable.SetEditableColumn(2);
	m_listEditTable.SetCellValueChangedCallback(
		[this](int row, int column, int oldValue, int newValue)
		{
			CString message;
			message.Format(_T("单元格变化触发成功：行=%d，列=%d，旧值=%d，新值=%d"),
				row, column, oldValue, newValue);
			AfxMessageBox(message);
		});

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPanelSatbin::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}
