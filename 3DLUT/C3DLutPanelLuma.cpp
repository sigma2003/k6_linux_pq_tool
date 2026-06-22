// 3dlut/C3DLutPanelLuma.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPanelLuma.h"
#include "../Log/AppLogger.h"
#include "GlobalDataOf3DLut.h"

namespace C3DLutPanelLumaNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points)
	{
		points[dragIndex].y = proposedY;
	}
}
// C3DLutPanelLuma 对话框

IMPLEMENT_DYNAMIC(C3DLutPanelLuma, CDialogEx)

C3DLutPanelLuma::C3DLutPanelLuma(int nLumaBinIdx, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PANEL_LUMA, pParent)
	, m_nLumaBinIdx(nLumaBinIdx)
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
	m_lineChart.ResetData();
}

BOOL C3DLutPanelLuma::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化

	/* 图形相关设置 */
	m_lineChart.SetXAxisMinValue(0);
	m_lineChart.SetXAxisMaxValue(360);
	m_lineChart.SetXAxisStep(60);

	m_lineChart.SetYAxisMinValue(0);
	m_lineChart.SetYAxisMaxValue(100);
	m_lineChart.SetYAxisStep(25);

	m_lineChart.SetYAxisDisplayScale(m_nYAxisDisplayScale);

	UpdateUi();

	// 注册数据点约束回调
	m_lineChart.SetOnPointDragConstrain(C3DLutPanelLumaNS::GraphPointConstrain);

	// 注册数据点变动回调
	m_lineChart.SetOnPointChanged([this](int index, int x, int y)
		{
			GraphPointChanged(index, x, y);
		}
	);
	/* 图形相关设置 */

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPanelLuma::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
}

void C3DLutPanelLuma::GraphPointChanged(int index, int x, int y)
{
	const int scale = m_lineChart.GetYAxisDisplayScale();
	vector<XY3DLutChartPoint> points = m_lineChart.GetData();
	for (int i = 0; i < points.size(); i++)
	{
		// 更新内存数据
		m_dataLuma[i].value = points[i].y * 1.0 / scale;
	}

	// 告知lumaBinIdx，用于判断回调函数
	GlobalDataOf3DLut::GetInstance().NotifyGraphXIndicatorChange(m_nLumaBinIdx, index);
}

void C3DLutPanelLuma::SetData(Lut3DHsvItemData* dataLuma, int size)
{
	if (size != 32)
	{
		return;
	}

	memcpy(m_dataLuma, dataLuma, size * sizeof(Lut3DHsvItemData));
}

void C3DLutPanelLuma::UpdateUi()
{
	const int xOffset = 10;
	const int xGap = 11;
	std::vector<XY3DLutChartPoint> pts = {};
	for (int i = 0; i < 32; i++) {
		pts.push_back({ i * xGap + xOffset, int(m_dataLuma[i].value * m_nYAxisDisplayScale) });
	}
	m_lineChart.SetData(pts);

	for (int i = 0; i < 32; i++)
	{
		CString label;
		label.Format(_T("%d"), i);
		m_lineChart.SetPointLabel(i, label);
	}
}

void C3DLutPanelLuma::GetData(Lut3DHsvItemData* dataLuma, int size)
{
	if (size != 32)
	{
		return;
	}

	memcpy(dataLuma, m_dataLuma, size * sizeof(Lut3DHsvItemData));
}