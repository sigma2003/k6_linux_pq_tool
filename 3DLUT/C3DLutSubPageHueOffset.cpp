// 3dlut/C3DLutSubPageHueOffset.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageHueOffset.h"
#include "GlobalDataOf3DLut.h"

namespace C3DLutSubPageHueOffsetNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points)
	{
		BOOL hueLockEnable = GlobalDataOf3DLut::GetInstance().GetTabHueLockOfHueOffset();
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

// C3DLutSubPageHueOffset 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageHueOffset, CDialogEx)

C3DLutSubPageHueOffset::C3DLutSubPageHueOffset(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET, pParent)
{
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
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_HUEMAX, &C3DLutSubPageHueOffset::OnKillfocusEdit3dlutSubpageHueoffsetHuemax)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, &C3DLutSubPageHueOffset::OnKillfocusEdit3dlutSubpageHueoffsetStep)
	ON_BN_CLICKED(IDC_CHECK_3DLUT_SUBPAGE_HUEOFFSET_HUELOCK, &C3DLutSubPageHueOffset::OnClickedCheck3dlutSubpageHueoffsetHuelock)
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

	UpdateGraph();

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
	UpdateTable();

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

	/* 默认折叠表格 Begin */
	CRect rect;
	GetClientRect(&rect);

	m_listEditTable.ShowWindow(SW_HIDE);
	((CButton*)GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND))->SetWindowTextA(_T(">"));

	GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_HUEOFFSET_EXPAND)->SetWindowPos(nullptr, 0, buttonInitRect.top,
		buttonInitRect.Width(), buttonInitRect.Height(),
		SWP_NOZORDER | SWP_SHOWWINDOW);

	GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_HUEOFFSET_PICTURE_CONTROL)->SetWindowPos(nullptr, buttonInitRect.Width(), graphInitRect.top,
		rect.Width() - buttonInitRect.Width(), graphInitRect.Height(), SWP_NOZORDER | SWP_SHOWWINDOW);

	m_lineChart.Invalidate(TRUE);
	/* 默认折叠表格 End */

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
	vector<XY3DLutChartPoint> points = m_lineChart.GetData();
	for (int i = 0; i < points.size(); i++)
	{
		// 更新内存数据
		m_lut3DHsvOffsetHue[i].value = points[i].y;

		// 更新表格数据
		CString tableVal;
		tableVal.Format(_T("%d"), m_lut3DHsvOffsetHue[i].value);
		m_listEditTable.SetCellValue(i, 2, tableVal, FALSE);
	}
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

void C3DLutSubPageHueOffset::OnKillfocusEdit3dlutSubpageHueoffsetHuemax()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateGraphYAxis();
}

void C3DLutSubPageHueOffset::OnKillfocusEdit3dlutSubpageHueoffsetStep()
{
	// TODO: 在此添加控件通知处理程序代码
	CString stepText;
	GetDlgItemText(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, stepText);
	stepText.Trim();

	if (stepText.IsEmpty())
	{
		SetDlgItemText(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, _T("0.5"));
		GlobalDataOf3DLut::GetInstance().SetStepHueOffset(0.5);
		return;
	}

	TCHAR* pEnd = NULL;
	float fValue = _tcstof(stepText, &pEnd);

	if (pEnd == (LPCTSTR)stepText)
	{
		// 输入不是float
		SetDlgItemText(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, _T("0.5"));
		GlobalDataOf3DLut::GetInstance().SetStepHueOffset(0.5);
		return;
	}

	if (*pEnd != 0)
	{
		// 输入末尾包含无效字符
		stepText.Format(_T("%f"), fValue);
		SetDlgItemText(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, stepText);
	}

	if (fabs(fValue) < 1e-6)
	{
		// 等于0判断。该step值会作为分母，不能等于0
		SetDlgItemText(IDC_EDIT_3DLUT_SUBPAGE_HUEOFFSET_STEP, _T("0.5"));
		GlobalDataOf3DLut::GetInstance().SetStepHueOffset(0.5);
		return;
	}

	GlobalDataOf3DLut::GetInstance().SetStepHueOffset(fValue);
}

void C3DLutSubPageHueOffset::SetData(Lut3DHsvItemDataOffsetHue* pDataOffsetHue, int size)
{
	if (size != 32)
	{
		return;
	}

	memcpy(m_lut3DHsvOffsetHue, pDataOffsetHue, size * sizeof(Lut3DHsvItemDataOffsetHue));
}

void C3DLutSubPageHueOffset::UpdateGraph()
{
	// 图形数据更新
	const int xOffset = 10;
	const int xGap = 11;
	std::vector<XY3DLutChartPoint> pts = {};
	for (int i = 0; i < 32; i++) {
		pts.push_back({ i * xGap + xOffset, m_lut3DHsvOffsetHue[i].value });
	}
	m_lineChart.SetData(pts);

	for (int i = 0; i < 32; i++)
	{
		CString label;
		label.Format(_T("%d"), i);
		m_lineChart.SetPointLabel(i, label);
	}
}

void C3DLutSubPageHueOffset::UpdateTable()
{
	// 表格数据更新
	const int xOffset = 10;
	const int xGap = 11;
	std::vector<std::vector<CString>> tableBody;
	for (int i = 0; i < 32; i++) {
		CString rowIdx;
		CString rowColX;
		CString rowColY;

		rowIdx.Format(_T("%d"), i);
		rowColX.Format(_T("%d"), i * xGap + xOffset);
		rowColY.Format(_T("%d"), m_lut3DHsvOffsetHue[i].value);

		tableBody.push_back({ rowIdx, rowColX, rowColY });
	}

	m_listEditTable.SetTableData(
		std::vector<CString>{_T(""), _T("index"), _T("hue offset")},
		tableBody
	);
}

void C3DLutSubPageHueOffset::UpdateUi()
{
	UpdateGraph();
	UpdateTable();
}

void C3DLutSubPageHueOffset::OnClickedCheck3dlutSubpageHueoffsetHuelock()
{
	// TODO: 在此添加控件通知处理程序代码
	BOOL bChecked = ((CButton*)GetDlgItem(IDC_CHECK_3DLUT_SUBPAGE_HUEOFFSET_HUELOCK))->GetCheck();
	GlobalDataOf3DLut::GetInstance().SetTabHueLockOfHueOffset(bChecked);
}

void C3DLutSubPageHueOffset::GetData(Lut3DHsvItemDataOffsetHue* dataOffsetHue, int size)
{
	if (size != 32)
	{
		return;
	}

	memcpy(dataOffsetHue, m_lut3DHsvOffsetHue, size * sizeof(Lut3DHsvItemDataOffsetHue));
}