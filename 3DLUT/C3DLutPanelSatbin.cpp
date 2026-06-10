// 3dlut/C3DLutPanelSatbin.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPanelSatbin.h"
#include "../Log/AppLogger.h"

namespace C3DLutPanelSatbinNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points)
	{
		points[dragIndex].y = proposedY;
	}
}
// C3DLutPanelSatbin 对话框

IMPLEMENT_DYNAMIC(C3DLutPanelSatbin, CDialogEx)

C3DLutPanelSatbin::C3DLutPanelSatbin(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, pParent)
{
	m_pLut3DHsv = &m_lut3DHsvMock;
	for (int i = 0; i < 32; i++) {
		m_lut3DHsvMock.data[i].dx = i;
		m_lut3DHsvMock.data[i].value = 2.0;
	}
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
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT, &C3DLutPanelSatbin::OnClickedButton3dlutPanelSatbinToggleContent)
END_MESSAGE_MAP()


// C3DLutPanelSatbin 消息处理程序

BOOL C3DLutPanelSatbin::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	GetDlgItem(IDC_LIST_3DLUT_PANEL_SATBIN_ITEM_TABLE)->GetWindowRect(&tableInitRect);
	ScreenToClient(&tableInitRect);

	GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->GetWindowRect(&buttonInitRect);
	ScreenToClient(&buttonInitRect);

	GetDlgItem(IDC_STATIC_3DLUT_PANEL_SATBIN_ITEM_LINECHART)->GetWindowRect(&graphInitRect);
	ScreenToClient(&graphInitRect);

	/* 图形初始化 Begin */
	m_pictureControlLineChart.SetXAxisMinValue(0);
	m_pictureControlLineChart.SetXAxisMaxValue(360);
	m_pictureControlLineChart.SetXAxisStep(60);

	m_pictureControlLineChart.SetYAxisMinValue(0);
	m_pictureControlLineChart.SetYAxisMaxValue(400);
	m_pictureControlLineChart.SetYAxisStep(100);
	m_pictureControlLineChart.SetYAxisDisplayScale(GRAPH_Y_AXIS_SCALE);

	const int xOffset = 10;
	const int xGap = 11;
	std::vector<XY3DLutChartPoint> pts = {};
	for (int i = 0; i < m_nLut3DHsvLength; i++) {
		pts.push_back({ i * xGap + xOffset,int(m_pLut3DHsv->data[i].value * GRAPH_Y_AXIS_SCALE) });
	}
	m_pictureControlLineChart.SetData(pts);

	for (int i = 0; i < m_nLut3DHsvLength; i++)
	{
		CString label;
		label.Format(_T("%d"), int(m_pLut3DHsv->data[i].dx));
		m_pictureControlLineChart.SetPointLabel(i, label);
	}

	// 注册数据点约束回调
	m_pictureControlLineChart.SetOnPointDragConstrain(C3DLutPanelSatbinNS::GraphPointConstrain);

	// 注册数据点变动回调
	m_pictureControlLineChart.SetOnPointChanged([this](int index, int x, int y)
		{
			GraphPointChanged(index, x, y);
		}
	);

	/* 图形初始化 End */

	/* 表格初始化 Begin */
	std::vector<std::vector<CString>> tableBody;
	for (int i = 0; i < m_nLut3DHsvLength; i++) {
		CString rowIdx;
		CString rowColX;
		CString rowColY;

		rowIdx.Format(_T("%d"), i);
		rowColX.Format(_T("%d"), i * xGap + xOffset);
		rowColY.Format(_T("%.2f"), (m_pLut3DHsv->data[i].value));

		tableBody.push_back({ rowIdx, rowColX, rowColY });
	}

	m_listEditTable.SetTableData(
		std::vector<CString>{_T(""), _T("index"), _T("sat bin")},
		tableBody
	);

	m_listEditTable.SetEditableColumn(2);
	m_listEditTable.SetCellValueChangedCallback(
		[this](int row, int column, const CString& oldText, const CString& newText)
		{
			TablePointChanged(row, column, oldText, newText);
		}
	);
	/* 表格初始化 End */
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPanelSatbin::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}

void C3DLutPanelSatbin::GraphPointChanged(int index, int x, int y)
{
	const int scale = m_pictureControlLineChart.GetYAxisDisplayScale();

	// 更新内存数据结构
	m_pLut3DHsv->data[index].value = float(y * 1.0 / scale);

	// 表格数据
	CString tableVal;
	tableVal.Format(_T("%.2f"), m_pLut3DHsv->data[index].value);
	// index对应表格的行
	m_listEditTable.SetCellValue(index, 2, tableVal, FALSE);
}

void C3DLutPanelSatbin::TablePointChanged(int row, int column, const CString& oldText, const CString& newText)
{
	const int scale = m_pictureControlLineChart.GetYAxisDisplayScale();

	// int oldValue = int(_ttof(oldText) * GRAPH_Y_AXIS_SCALE);
	int newValue = int(_ttof(newText) * scale);

	XY3DLutChartPoint point = m_pictureControlLineChart.GetPoint(row);

	m_pictureControlLineChart.SetPoint(row, point.x, newValue, false);
}

BOOL C3DLutPanelSatbin::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
		return TRUE;
	else
		return CDialogEx::PreTranslateMessage(pMsg);
}

void C3DLutPanelSatbin::OnClickedButton3dlutPanelSatbinToggleContent()
{
	// TODO: 在此添加控件通知处理程序代码
	// m_pictureControlLineChart;
	CRect rect;
	GetClientRect(&rect);

	BOOL tableVisible = m_listEditTable.IsWindowVisible();
	if (tableVisible) {
		m_listEditTable.ShowWindow(SW_HIDE);

		GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->SetWindowPos(nullptr, 0, 0,
			buttonInitRect.Width(), buttonInitRect.Height(), SWP_NOZORDER | SWP_SHOWWINDOW);

		GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->SetWindowTextA(_T(">"));

		m_pictureControlLineChart.SetWindowPos(nullptr, buttonInitRect.Width(), graphInitRect.top,
			rect.Width() - buttonInitRect.Width(), graphInitRect.Height(),
			SWP_NOZORDER | SWP_SHOWWINDOW);

		m_pictureControlLineChart.Invalidate(TRUE);
	}
	else
	{
		m_listEditTable.ShowWindow(SW_SHOW);

		GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->SetWindowPos(nullptr, 
			buttonInitRect.left, buttonInitRect.top,
			buttonInitRect.Width(), buttonInitRect.Height(), 
			SWP_NOZORDER | SWP_SHOWWINDOW);

		GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->SetWindowTextA(_T("<"));

		m_pictureControlLineChart.SetWindowPos(nullptr, 
			graphInitRect.left, graphInitRect.top,
			graphInitRect.Width(), graphInitRect.Height(),
			SWP_NOZORDER | SWP_SHOWWINDOW);

		m_pictureControlLineChart.Invalidate(TRUE);
	}
}
