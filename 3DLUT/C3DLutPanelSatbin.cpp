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
		BOOL hueLockEnable = GlobalDataOf3DLut::GetInstance().GetTopHueLock();
		if (hueLockEnable) {
			// 当前图形数据点锁定，一起移动
			int yDiff = proposedY - points[dragIndex].y;
			for (int i = 0; i < points.size(); i++)
			{
				points[i].y += yDiff;
			}
		}
		else
		{
			points[dragIndex].y = proposedY;
		}
	}
}
// C3DLutPanelSatbin 对话框

IMPLEMENT_DYNAMIC(C3DLutPanelSatbin, CDialogEx)

C3DLutPanelSatbin::C3DLutPanelSatbin(int nLumaBinIdx, int nSatBinIdx, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, pParent)
	, m_nLumaBinIdx(nLumaBinIdx)
	, m_nSatBinIdx(nSatBinIdx)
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

	m_pictureControlLineChart.SetYAxisDisplayScale(m_nYAxisDisplayScale);

	UpdateGraph();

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
	UpdateTable();

	m_listEditTable.SetEditableColumn(2);
	m_listEditTable.SetCellValueChangedCallback(
		[this](int row, int column, const CString& oldText, const CString& newText)
		{
			TablePointChanged(row, column, oldText, newText);
		}
	);
	/* 表格初始化 End */

	/* 跨Tab联动 Begin */
	GlobalDataOf3DLut::GetInstance().RegisterGraphSatbinChangeCallBack([this](int nData, int diff) {
		//CString msg;
		//msg.Format(_T("Called, luma:%d, sat:%d, nData:%d, diff:%d"), m_nLumaBinIdx, m_nSatBinIdx, nData, diff);
		//CAppLogger::WriteLine(msg);

		BOOL dataLock = GlobalDataOf3DLut::GetInstance().GetTopHueLock();

		int scale = m_pictureControlLineChart.GetYAxisDisplayScale();
		float diffFloat = diff * 1.0 / scale;

		if (dataLock)
		{
			for (int i = 0; i < 32; i++)
			{
				// 更新内存数据
				m_dataSatbin[i].value += diffFloat;

				// 更新图形数据
				int newValue = int(m_dataSatbin[i].value * scale);
				XY3DLutChartPoint point = m_pictureControlLineChart.GetPoint(i);
				m_pictureControlLineChart.SetPoint(i, point.x, newValue, false);

				// 更新表格数据
				CString tableVal;
				tableVal.Format(_T("%.2f"), m_dataSatbin[i].value);
				m_listEditTable.SetCellValue(i, 2, tableVal, FALSE);
			}
		}
		else {
			// 更新内存数据
			m_dataSatbin[nData].value += diffFloat;

			// 更新图形数据
			int newValue = int(m_dataSatbin[nData].value * scale);
			XY3DLutChartPoint point = m_pictureControlLineChart.GetPoint(nData);
			m_pictureControlLineChart.SetPoint(nData, point.x, newValue, false);

			// 更新表格数据
			CString tableVal;
			tableVal.Format(_T("%.2f"), m_dataSatbin[nData].value);
			m_listEditTable.SetCellValue(nData, 2, tableVal, FALSE);
		}
		});
	/* 跨Tab联动 End */

	/* 左侧表格隐藏 Begin */
	{
		CRect rect;
		GetClientRect(&rect);

		m_listEditTable.ShowWindow(SW_HIDE);

		GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->SetWindowPos(nullptr, 0, 0,
			buttonInitRect.Width(), buttonInitRect.Height(), SWP_NOZORDER | SWP_SHOWWINDOW);

		GetDlgItem(IDC_BUTTON_3DLUT_PANEL_SATBIN_TOGGLE_CONTENT)->SetWindowTextA(_T(">"));

		m_pictureControlLineChart.SetWindowPos(nullptr, buttonInitRect.Width(), graphInitRect.top,
			rect.Width() - buttonInitRect.Width(), graphInitRect.Height(),
			SWP_NOZORDER | SWP_SHOWWINDOW);
	}
	/* 左侧表格隐藏 End */

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPanelSatbin::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
	GlobalDataOf3DLut::GetInstance().ClearGraphSatbinCallBack();
}

void C3DLutPanelSatbin::GraphPointChanged(int index, int x, int y)
{
	float oldVal = m_dataSatbin[index].value;

	const int scale = m_pictureControlLineChart.GetYAxisDisplayScale();

	vector<XY3DLutChartPoint> points = m_pictureControlLineChart.GetData();
	for (int i = 0; i < points.size(); i++)
	{
		// 更新内存数据
		m_dataSatbin[i].value = points[i].y * 1.0 / scale;

		// 更新表格数据
		CString tableVal;
		tableVal.Format(_T("%.2f"), m_dataSatbin[i].value);
		m_listEditTable.SetCellValue(i, 2, tableVal, FALSE);
	}

	BOOL notify = GlobalDataOf3DLut::GetInstance().GetTopLumaLock();
	if (notify) {
		int oldValInt = int(round(oldVal * scale));
		int newValInt = y;
		int diff = newValInt - oldValInt;

		//CString msg;
		//msg.Format(_T("Trigger, oldVal: %d, newVal: %d"), oldValInt, newValInt);
		//CAppLogger::WriteLine(msg);

		GlobalDataOf3DLut::GetInstance().NotifyGraphSatbinChange(m_nLumaBinIdx, m_nSatBinIdx, index, diff);
	}
}

void C3DLutPanelSatbin::TablePointChanged(int row, int column, const CString& oldText, const CString& newText)
{
	float newVal = _ttof(newText);

	// 更新内存数据
	m_dataSatbin[row].value = newVal;

	// 更新图形数据
	const int scale = m_pictureControlLineChart.GetYAxisDisplayScale();
	int newValue = int(newVal * scale);
	// row对应图形数据索引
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

void C3DLutPanelSatbin::SetData(Lut3DHsvItemData* dataSatbin, int size)
{
	if (size != 32)
	{
		return;
	}

	memcpy(m_dataSatbin, dataSatbin, size * sizeof(Lut3DHsvItemData));
}

void C3DLutPanelSatbin::UpdateGraph()
{
	const int xOffset = 10;
	const int xGap = 11;

	std::vector<XY3DLutChartPoint> pts = {};
	for (int i = 0; i < 32; i++) {
		pts.push_back({ i * xGap + xOffset,int(m_dataSatbin[i].value * m_nYAxisDisplayScale) });
	}
	m_pictureControlLineChart.SetData(pts);

	for (int i = 0; i < 32; i++)
	{
		CString label;
		label.Format(_T("%d"), int(m_dataSatbin[i].dx));
		m_pictureControlLineChart.SetPointLabel(i, label);
	}
}

void C3DLutPanelSatbin::UpdateTable()
{
	const int xOffset = 10;
	const int xGap = 11;

	std::vector<std::vector<CString>> tableBody;
	for (int i = 0; i < 32; i++) {
		CString rowIdx;
		CString rowColX;
		CString rowColY;

		rowIdx.Format(_T("%d"), i);
		rowColX.Format(_T("%d"), i * xGap + xOffset);
		rowColY.Format(_T("%.2f"), (m_dataSatbin[i].value));

		tableBody.push_back({ rowIdx, rowColX, rowColY });
	}

	m_listEditTable.SetTableData(
		std::vector<CString>{_T(""), _T("index"), _T("sat bin")},
		tableBody
	);
}

void C3DLutPanelSatbin::UpdateUi()
{
	UpdateGraph();
	UpdateTable();
}

void C3DLutPanelSatbin::GetData(Lut3DHsvItemData* dataSatbin, int size)
{
	if (size != 32)
	{
		return;
	}

	memcpy(dataSatbin, m_dataSatbin, size * sizeof(Lut3DHsvItemData));
}