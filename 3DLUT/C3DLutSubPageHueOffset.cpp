// 3dlut/C3DLutSubPageHueOffset.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageHueOffset.h"

namespace C3DLutSubPageHueOffsetNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points)
	{
		points[dragIndex].y = proposedY;
	}
}

// C3DLutSubPageHueOffset 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageHueOffset, CDialogEx)

C3DLutSubPageHueOffset::C3DLutSubPageHueOffset(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET, pParent)
{
	m_pLut3DHsvOffsetHue = &m_lut3DHsvOffsetHue_Mock;
	for (int i = 0; i < 32; i++) {
		m_lut3DHsvOffsetHue_Mock.data[i].dx = i;
		m_lut3DHsvOffsetHue_Mock.data[i].value = 0;
	}
}

C3DLutSubPageHueOffset::~C3DLutSubPageHueOffset()
{
}

void C3DLutSubPageHueOffset::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_3DLUT_SUBPAGE_HUEOFFSET_PICTURE_CONTROL, m_lineChart);
	DDX_Control(pDX, IDC_LIST_3DLUT_SUBPAGE_HUEOFFSET_TABLE, m_listEditTable);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageHueOffset, CDialogEx)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMIN, &C3DLutSubPageHueOffset::OnKillfocusEdit3dlutSubpageHueoffsetHuemin)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND, &C3DLutSubPageHueOffset::OnClickedButton3dlutSubpageHueoffsetExpand)
END_MESSAGE_MAP()


// C3DLutSubPageHueOffset 消息处理程序

BOOL C3DLutSubPageHueOffset::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_HUEOFFSET_TABLE)->GetClientRect(&tableInitRect);
	ScreenToClient(&tableInitRect);

	GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND)->GetWindowRect(&buttonInitRect);
	ScreenToClient(&buttonInitRect);

	GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_HUEOFFSET_PICTURE_CONTROL)->GetWindowRect(&graphInitRect);
	ScreenToClient(&graphInitRect);

	/* 图形相关设置 */
	m_lineChart.SetXAxisMinValue(0);
	m_lineChart.SetXAxisMaxValue(360);
	m_lineChart.SetXAxisStep(60);

	m_lineChart.SetYAxisMinValue(-45);
	m_lineChart.SetYAxisMaxValue(45);
	m_lineChart.SetYAxisStep(15);

	// m_lineChart.SetYAxisDisplayScale(GRAPH_Y_AXIS_SCALE);

	const int xOffset = 10;
	const int xGap = 11;
	std::vector<XY3DLutChartPoint> pts = {};
	for (int i = 0; i < 32; i++) {
		pts.push_back({ i * xGap + xOffset, m_pLut3DHsvOffsetHue->data[i].value });
	}
	m_lineChart.SetData(pts);

	for (int i = 0; i < 32; i++)
	{
		CString label;
		label.Format(_T("%d"), i);
		m_lineChart.SetPointLabel(i, label);
	}

	// 注册数据点约束回调
	m_lineChart.SetOnPointDragConstrain(C3DLutSubPageHueOffsetNS::GraphPointConstrain);

	// 注册数据点变动回调
	m_lineChart.SetOnPointChanged([this](int index, int x, int y)
		{
			GraphPointChanged(index, x, y);
		}
	);
	/* 图形相关设置 */

	/* 表格初始化 Begin */
	std::vector<std::vector<CString>> tableBody;
	for (int i = 0; i < 32; i++) {
		CString rowIdx;
		CString rowColX;
		CString rowColY;

		rowIdx.Format(_T("%d"), i);
		rowColX.Format(_T("%d"), i * xGap + xOffset);
		rowColY.Format(_T("%.2f"), float(m_pLut3DHsvOffsetHue->data[i].value));

		tableBody.push_back({ rowIdx, rowColX, rowColY });
	}

	m_listEditTable.SetTableData(
		std::vector<CString>{_T(""), _T("index"), _T("hue offset")},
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

	SetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMIN, m_lineChart.GetYAxisMinValue(), TRUE);
	SetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMAX, m_lineChart.GetYAxisMaxValue(), TRUE);
	SetDlgItemText(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, _T("0.5"));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

BOOL C3DLutSubPageHueOffset::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
	{
		if (pMsg->wParam != VK_RETURN)
		{
			return TRUE;
		}

		const UINT ctrlId = ::GetDlgCtrlID(pMsg->hwnd);
		switch (ctrlId)
		{
		case IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMIN:
		case IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMAX:
			// 更新图形Y轴
			UpdateGraphYAxis();
			break;
		default:
			break;
		}

		return TRUE;
	}
	else
	{
		return CDialogEx::PreTranslateMessage(pMsg);
	}
}

void C3DLutSubPageHueOffset::GraphPointChanged(int index, int x, int y)
{
	m_pLut3DHsvOffsetHue->data[index].value = y;

	CString tableVal;
	tableVal.Format(_T("%d"), m_pLut3DHsvOffsetHue->data[index].value);
	// 更新表格数据，index对应表格的行
	m_listEditTable.SetCellValue(index, 2, tableVal, FALSE);
}

void C3DLutSubPageHueOffset::TablePointChanged(int row, int column, const CString& oldText, const CString& newText)
{
	int newValue = int(_ttof(newText));

	// 更新图形数据
	XY3DLutChartPoint point = m_lineChart.GetPoint(row);
	m_lineChart.SetPoint(row, point.x, newValue, false);
}
void C3DLutSubPageHueOffset::OnKillfocusEdit3dlutSubpageHueoffsetHuemin()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateGraphYAxis();
}

void C3DLutSubPageHueOffset::UpdateGraphYAxis() {
	BOOL minTranslated = FALSE;
	BOOL maxTranslated = FALSE;

	int yMin = GetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMIN, &minTranslated, TRUE);
	int yMax = GetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMAX, &maxTranslated, TRUE);

	if (!minTranslated)
	{
		SetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMIN, yMin, TRUE);
	}

	if (!maxTranslated)
	{
		SetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMAX, yMax, TRUE);
	}

	m_lineChart.SetYAxisMinValue(yMin);
	m_lineChart.SetYAxisMaxValue(yMax);
}
void C3DLutSubPageHueOffset::OnClickedButton3dlutSubpageHueoffsetExpand()
{
	// TODO: 在此添加控件通知处理程序代码
	BOOL tableVisible = !m_listEditTable.IsWindowVisible();

	CRect rect;
	GetClientRect(&rect);

	if (tableVisible)
	{
		// 显示表格
		m_listEditTable.ShowWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND))->SetWindowTextA(_T("<"));

		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND)->SetWindowPos(nullptr, buttonInitRect.left, buttonInitRect.top, buttonInitRect.Width(),
			buttonInitRect.Height(), SWP_NOZORDER | SWP_SHOWWINDOW);

		GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_HUEOFFSET_PICTURE_CONTROL)->SetWindowPos(nullptr, graphInitRect.left, graphInitRect.top, graphInitRect.Width(),
			graphInitRect.Height(), SWP_NOZORDER | SWP_SHOWWINDOW);

		m_lineChart.Invalidate(TRUE);
	}
	else
	{
		// 隐藏表格
		m_listEditTable.ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND))->SetWindowTextA(_T(">"));

		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND)->SetWindowPos(nullptr, 0, buttonInitRect.top,
			buttonInitRect.Width(), buttonInitRect.Height(),
			SWP_NOZORDER | SWP_SHOWWINDOW);

		GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_HUEOFFSET_PICTURE_CONTROL)->SetWindowPos(nullptr, buttonInitRect.Width(), graphInitRect.top,
			rect.Width() - buttonInitRect.Width(), graphInitRect.Height(), SWP_NOZORDER | SWP_SHOWWINDOW);

		m_lineChart.Invalidate(TRUE);
	}
}
