#include "stdafx.h"
#include "C3DLutXYLineChart.h"

namespace
{
	bool ArePointsEqual(const std::vector<XY3DLutChartPoint>& left, const std::vector<XY3DLutChartPoint>& right)
	{
		if (left.size() != right.size())
		{
			return false;
		}

		for (size_t i = 0; i < left.size(); ++i)
		{
			if (left[i].x != right[i].x || left[i].y != right[i].y)
			{
				return false;
			}
		}

		return true;
	}
}

// XYLineChart：每个数据点拥有独立的 (x, y) 逻辑坐标，支持 X/Y 双向拖动。
// 绘制流程：布局计算 -> 网格/坐标轴 -> 折线与数据点 -> 拖动时高亮与坐标提示。
// 外部通过 SetOnPointChanged 回调与编辑框等控件双向联动（SetPoint 时 notify=false 可避免回环）。

// 构造函数：初始化默认数据点、坐标轴范围/步长及拖动状态
C3DLutXYLineChart::C3DLutXYLineChart()
	: m_points{ { 10, 42 }, { 25, 58 }, { 40, 49 }, { 55, 72 }, { 70, 63 },
		{ 85, 88 }, { 100, 78 } }
	, m_initialPoints(m_points)
	, m_dragIndex(-1)
	, m_isDragging(false)
	, m_yMinValue(0)
	, m_yMaxValue(120)
	, m_yStep(20)
	, m_xMinValue(0)
	, m_yDisplayScale(1)
	, m_xMaxValue(100)
	, m_xStep(10)
{
}

// Draw：在指定 DC 与客户区内绘制黑色背景折线图（网格、坐标轴、折线、数据点及拖动反馈）
void C3DLutXYLineChart::Draw(CDC* pDC, const CRect& clientRect)
{
	CRect rect(clientRect);

	// [整块客户区] 先铺黑色底
	//pDC->FillSolidRect(rect, RGB(0, 0, 0));
	pDC->FillSolidRect(rect, ::GetSysColor(COLOR_3DFACE));

	if (m_points.size() < 2 || m_yMaxValue <= m_yMinValue || m_yStep <= 0
		|| m_xMaxValue <= m_xMinValue || m_xStep <= 0)
	{
		return;
	}

	// rect = 外框矩形；chartRect = 中间折线绘图区（左侧留 Y 刻度，下方留 X 刻度）
	CRect chartRect;
	if (!GetChartRects(clientRect, rect, chartRect))
	{
		return;
	}

	// --- [外框层 rect] 圆角边框；标题在 rect 顶部居中（chartRect 上方一条带）---
	CFont titleFont;
	titleFont.CreatePointFont(110, _T("System"));
	CFont* pOldFont = pDC->SelectObject(&titleFont);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB(45, 45, 45));

	CPen borderPen(PS_SOLID, 1, RGB(210, 210, 210));
	CBrush frameBrush(RGB(255, 255, 255));
	CPen* pOldPen = pDC->SelectObject(&borderPen);
	CBrush* pOldBrush = pDC->SelectObject(&frameBrush);
	pDC->RoundRect(rect, CPoint(8, 8));
	//pDC->DrawText(_T("XY\u6298\u7ebf\u56fe"), CRect(rect.left, rect.top, rect.right, chartRect.top - 6),
	//	DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	// [绘图区 chartRect] 黑色铺底（折线与网格绘制在此矩形内）
	// pDC->FillSolidRect(chartRect, RGB(0, 0, 0));

	DrawColorGradient(pDC, chartRect);

	CPen gridPen(PS_SOLID, 1, RGB(230, 230, 230));
	CPen axisPen(PS_SOLID, 1, RGB(140, 140, 140));
	CFont labelFont;
	labelFont.CreatePointFont(85, _T("System"));
	pDC->SelectObject(&labelFont);
	pDC->SetTextColor(RGB(90, 90, 90));

	auto drawYGridLine = [&](int value)
		{
			const int y = YValueToPixel(chartRect, value);
			pDC->SelectObject(&gridPen);
			// 水平网格线：chartRect.left -> chartRect.right
			pDC->MoveTo(chartRect.left, y);
			pDC->LineTo(chartRect.right, y);

			const CString label = FormatYDisplayValue(value);
			// Y 刻度文字：绘图区左外侧，右对齐
			pDC->DrawText(label, CRect(rect.left + 6, y - 8, chartRect.left - 8, y + 8),
				DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
		};

	int lastYGridValue = m_yMinValue;
	for (int value = m_yMinValue; value <= m_yMaxValue; value += m_yStep)
	{
		drawYGridLine(value);
		lastYGridValue = value;
		if (value > m_yMaxValue - m_yStep)
		{
			break;
		}
	}
	if (lastYGridValue != m_yMaxValue)
	{
		drawYGridLine(m_yMaxValue);
	}

	// --- [X 轴网格] 垂直线贯穿 chartRect；刻度数字画在 chartRect 下方 ---
	auto drawXGridLine = [&](int value)
		{
			const int x = XValueToPixel(chartRect, value);
			pDC->SelectObject(&gridPen);
			// 垂直网格线：chartRect.top -> chartRect.bottom
			pDC->MoveTo(x, chartRect.top);
			pDC->LineTo(x, chartRect.bottom);

			CString label;
			label.Format(_T("%d"), value);
			// X 刻度文字：绘图区下外侧，水平居中
			pDC->DrawText(label, CRect(x - 18, chartRect.bottom + 8, x + 18, chartRect.bottom + 26),
				DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		};

	int lastXGridValue = m_xMinValue;
	for (int value = m_xMinValue; value <= m_xMaxValue; value += m_xStep)
	{
		drawXGridLine(value);
		lastXGridValue = value;
		if (value > m_xMaxValue - m_xStep)
		{
			break;
		}
	}
	if (lastXGridValue != m_xMaxValue)
	{
		drawXGridLine(m_xMaxValue);
	}

	// --- [坐标轴] 左竖边 = Y 轴，底横边 = X 轴（chartRect 左下角为原点方向）---
	pDC->SelectObject(&axisPen);
	pDC->MoveTo(chartRect.left, chartRect.top);
	pDC->LineTo(chartRect.left, chartRect.bottom);
	pDC->LineTo(chartRect.right, chartRect.bottom);

	// 逻辑坐标 -> 像素，折线/圆点均落在 chartRect 内
	std::vector<CPoint> pixels(m_points.size());
	for (int i = 0; i < static_cast<int>(m_points.size()); ++i)
	{
		pixels[i] = XYToPoint(chartRect, m_points[i].x, m_points[i].y);
	}

	// --- [chartRect 内] 折线 RGB + 白色数据点（裁剪防止画出绘图区）---
	{
		const int savedDC = pDC->SaveDC();
		pDC->IntersectClipRect(chartRect);

		// 折线
		CPen linePen(PS_SOLID, 2, RGB(64, 64, 64));
		pDC->SelectObject(&linePen);
		pDC->Polyline(pixels.data(), static_cast<int>(pixels.size()));

		// 数据点颜色
		CBrush pointBrush(RGB(64, 64, 64));
		pDC->SelectObject(&pointBrush);
		for (const CPoint& pixel : pixels)
		{
			CRect pointRect(pixel.x - PointRadius, pixel.y - PointRadius,
				pixel.x + PointRadius, pixel.y + PointRadius);
			pDC->Ellipse(pointRect);
		}

		pDC->RestoreDC(savedDC);
	}

	// 数据点标签：显示在当前点下方，随拖动/坐标变化移动
	pDC->SelectObject(&labelFont);
	pDC->SetTextColor(RGB(45, 45, 45));
	for (int i = 0; i < static_cast<int>(pixels.size()); ++i)
	{
		if (i >= static_cast<int>(m_pointLabels.size()) || m_pointLabels[i].IsEmpty())
		{
			continue;
		}

		const CPoint& pixel = pixels[i];
		const int top = pixel.y + PointRadius + PointLabelGap;
		CRect textRect(pixel.x - PointLabelHalfWidth, top,
			pixel.x + PointLabelHalfWidth, top + 16);

		pDC->DrawText(m_pointLabels[i], textRect, DT_CENTER | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
	}

	// --- [拖动时叠加层] 在 chartRect 内当前点上画准线、高亮圈、坐标气泡 ---
	if (m_isDragging && m_dragIndex >= 0 && m_dragIndex < static_cast<int>(pixels.size()))
	{
		const CPoint selectedPoint = pixels[m_dragIndex];
		if (selectedPoint.x >= chartRect.left && selectedPoint.x <= chartRect.right
			&& selectedPoint.y >= chartRect.top && selectedPoint.y <= chartRect.bottom)
		{
			const XY3DLutChartPoint& selected = m_points[m_dragIndex];

			CPen guidePen(PS_DOT, 1, RGB(120, 120, 120));
			CPen highlightPen(PS_SOLID, 2, RGB(255, 128, 0));
			CPen* pOldGuidePen = pDC->SelectObject(&guidePen);

			// 十字准线：水平至 Y 轴，垂直至 X 轴
			pDC->MoveTo(chartRect.left, selectedPoint.y);
			pDC->LineTo(selectedPoint.x, selectedPoint.y);
			pDC->MoveTo(selectedPoint.x, selectedPoint.y);
			pDC->LineTo(selectedPoint.x, chartRect.bottom);
			pDC->SelectObject(pOldGuidePen);

			// 仅重绘被拖动的点：盖住穿过该点的准线，并加高亮圈
			CBrush pointBrush(RGB(64, 64, 64));
			CBrush* pOldPointBrush = pDC->SelectObject(&pointBrush);
			CRect pointRect(selectedPoint.x - PointRadius, selectedPoint.y - PointRadius,
				selectedPoint.x + PointRadius, selectedPoint.y + PointRadius);
			pDC->Ellipse(pointRect);
			pDC->SelectObject(pOldPointBrush);

			pDC->SelectObject(&highlightPen);
			CBrush* pOldHighlightBrush = static_cast<CBrush*>(pDC->SelectStockObject(NULL_BRUSH));
			CRect highlightRect(selectedPoint.x - PointRadius, selectedPoint.y - PointRadius,
				selectedPoint.x + PointRadius, selectedPoint.y + PointRadius);
			pDC->Ellipse(highlightRect);
			pDC->SelectObject(pOldHighlightBrush);

			const CString yDisplay = FormatYDisplayValue(selected.y);
			CString valueText;
			valueText.Format(_T("X=%d, Y=%s"), selected.x, static_cast<LPCTSTR>(yDisplay));

			// 坐标气泡：默认在数据点右上方，超出 chartRect 时向内平移
			CRect textRect(selectedPoint.x + 10, selectedPoint.y - 26,
				selectedPoint.x + 110, selectedPoint.y - 6);
			if (textRect.right > chartRect.right)
			{
				textRect.OffsetRect(chartRect.right - textRect.right, 0);
			}
			if (textRect.top < chartRect.top)
			{
				textRect.OffsetRect(0, chartRect.top - textRect.top);
			}

			pDC->FillSolidRect(textRect, RGB(255, 255, 230));
			CPen textBorderPen(PS_SOLID, 1, RGB(210, 170, 80));
			CPen* pOldTextPen = pDC->SelectObject(&textBorderPen);
			CBrush* pOldTextBrush = static_cast<CBrush*>(pDC->SelectStockObject(NULL_BRUSH));
			pDC->Rectangle(textRect);
			pDC->SelectObject(pOldTextBrush);
			pDC->SelectObject(pOldTextPen);

			pDC->SetTextColor(RGB(45, 45, 45));
			pDC->DrawText(valueText, textRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
	}

	// 恢复进入 Draw 前选入 DC 的 GDI 对象
	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldFont);
}

// BeginDrag：鼠标按下时做命中检测，命中数据点则开始拖动；成功返回 true
bool C3DLutXYLineChart::BeginDrag(const CRect& clientRect, CPoint point)
{
	if (m_points.size() < 2)
	{
		return false;
	}

	CRect outerRect;
	CRect chartRect;
	if (!GetChartRects(clientRect, outerRect, chartRect))
	{
		return false;
	}

	const int hitIndex = HitTestPoint(chartRect, point);
	if (hitIndex < 0)
	{
		return false;
	}

	m_dragIndex = hitIndex;
	m_isDragging = true;
	return true;
}

// DragTo：拖动中将鼠标像素坐标转为逻辑 X/Y 并更新当前点；有变化时通知外部并返回 true
bool C3DLutXYLineChart::DragTo(const CRect& clientRect, CPoint point)
{
	if (!m_isDragging || m_dragIndex < 0 || m_dragIndex >= static_cast<int>(m_points.size()))
	{
		return false;
	}

	CRect outerRect;
	CRect chartRect;
	if (!GetChartRects(clientRect, outerRect, chartRect))
	{
		return false;
	}

	const int proposedX = PixelToXValue(chartRect, point.x);
	const int proposedY = PixelToYValue(chartRect, point.y);

	const std::vector<XY3DLutChartPoint> pointsBefore = m_points;

	if (m_onPointDragConstrain)
	{
		m_onPointDragConstrain(m_dragIndex, proposedX, proposedY, m_points);
	}
	else
	{
		m_points[m_dragIndex].x = proposedX;
		m_points[m_dragIndex].y = proposedY;
	}

	// ClampAllPoints();
	m_points[m_dragIndex].x = ClampX(m_points[m_dragIndex].x);
	m_points[m_dragIndex].y = ClampY(m_points[m_dragIndex].y);

	if (ArePointsEqual(m_points, pointsBefore))
	{
		return false;
	}

	NotifyPointChanged(m_dragIndex);
	return true;
}

// EndDrag：结束拖动，清除拖动索引与状态
void C3DLutXYLineChart::EndDrag()
{
	m_isDragging = false;
	m_dragIndex = -1;
}

// IsDragging：是否正处于拖动状态
bool C3DLutXYLineChart::IsDragging() const
{
	return m_isDragging;
}

// GetDragIndex：返回当前被拖动的数据点索引，未拖动时为 -1
int C3DLutXYLineChart::GetDragIndex() const
{
	return m_dragIndex;
}

// SetData：设置全部数据点并保存为初始数据，同时限制在轴范围内
void C3DLutXYLineChart::SetData(const std::vector<XY3DLutChartPoint>& points)
{
	m_initialPoints = points;
	m_points = points;
	m_pointLabels.assign(points.size(), CString());
	m_initialPointLabels.assign(points.size(), CString());
	ClampAllPoints();
	EndDrag();
}

// GetData：获取当前全部数据点（只读引用）
const std::vector<XY3DLutChartPoint>& C3DLutXYLineChart::GetData() const
{
	return m_points;
}

// ResetData：恢复到 SetData 时保存的初始数据
void C3DLutXYLineChart::ResetData()
{
	m_points = m_initialPoints;
	m_pointLabels = m_initialPointLabels;
	ClampAllPoints();
	EndDrag();
}

// SetPoint：设置指定索引点的坐标；notify 为 true 时触发 OnPointChanged（外部写入宜传 false）
void C3DLutXYLineChart::SetPoint(int index, int x, int y, bool notify)
{
	if (index < 0 || index >= static_cast<int>(m_points.size()))
	{
		return;
	}

	//m_points[index].x = ClampX(x);
	//m_points[index].y = ClampY(y);
	m_points[index].x = x;
	m_points[index].y = y;
	if (notify)
	{
		NotifyPointChanged(index);
	}
}

// GetPoint：获取指定索引点的坐标，索引非法时返回 (0, 0)
XY3DLutChartPoint C3DLutXYLineChart::GetPoint(int index) const
{
	if (index < 0 || index >= static_cast<int>(m_points.size()))
	{
		return XY3DLutChartPoint{ 0, 0 };
	}

	return m_points[index];
}

// GetPointCount：返回当前数据点个数
int C3DLutXYLineChart::GetPointCount() const
{
	return static_cast<int>(m_points.size());
}

// SetPointLabel：设置指定数据点下方显示的标签文本
void C3DLutXYLineChart::SetPointLabel(int index, LPCTSTR label)
{
	if (index < 0 || index >= static_cast<int>(m_points.size()))
	{
		return;
	}

	if (static_cast<int>(m_pointLabels.size()) < static_cast<int>(m_points.size()))
	{
		m_pointLabels.assign(m_points.size(), CString());
	}
	if (static_cast<int>(m_initialPointLabels.size()) < static_cast<int>(m_initialPoints.size()))
	{
		m_initialPointLabels.assign(m_initialPoints.size(), CString());
	}

	const CString text(label != nullptr ? label : _T(""));
	m_pointLabels[index] = text;
	if (index < static_cast<int>(m_initialPointLabels.size()))
	{
		m_initialPointLabels[index] = text;
	}
}

// GetPointLabel：获取指定数据点的标签文本
CString C3DLutXYLineChart::GetPointLabel(int index) const
{
	if (index < 0 || index >= static_cast<int>(m_pointLabels.size()))
	{
		return CString();
	}

	return m_pointLabels[index];
}

// SetOnPointChanged：注册数据点坐标变化回调（拖动或 SetPoint(notify=true) 时触发）
void C3DLutXYLineChart::SetOnPointChanged(PointChangedCallback callback)
{
	m_onPointChanged = std::move(callback);
}

// SetOnPointDragConstrain：注册拖动约束回调（仅鼠标拖动时调用）
void C3DLutXYLineChart::SetOnPointDragConstrain(PointDragConstrainCallback callback)
{
	m_onPointDragConstrain = std::move(callback);
}

// SetYAxisMinValue：设置 Y 轴最小值，并校正最大值与所有数据点
void C3DLutXYLineChart::SetYAxisMinValue(int value)
{
	m_yMinValue = value;
	if (m_yMinValue >= m_yMaxValue)
	{
		m_yMaxValue = m_yMinValue + 1;
	}

	ClampAllPoints();
	EndDrag();
}

// SetYAxisMaxValue：设置 Y 轴最大值，并校正最小值与所有数据点
void C3DLutXYLineChart::SetYAxisMaxValue(int value)
{
	m_yMaxValue = value;
	if (m_yMaxValue <= m_yMinValue)
	{
		m_yMinValue = m_yMaxValue - 1;
	}

	ClampAllPoints();
	EndDrag();
}

// SetYAxisStep：设置 Y 轴网格步长（须大于 0 才生效）
void C3DLutXYLineChart::SetYAxisStep(int value)
{
	if (value > 0)
	{
		m_yStep = value;
	}
}

// GetYAxisMinValue：获取 Y 轴最小值
int C3DLutXYLineChart::GetYAxisMinValue() const
{
	return m_yMinValue;
}

// GetYAxisMaxValue：获取 Y 轴最大值
int C3DLutXYLineChart::GetYAxisMaxValue() const
{
	return m_yMaxValue;
}

// GetYAxisStep：获取 Y 轴网格步长
int C3DLutXYLineChart::GetYAxisStep() const
{
	return m_yStep;
}

// SetYAxisDisplayScale：Y 轴显示倍数（内部值 / scale = 显示小数）
void C3DLutXYLineChart::SetYAxisDisplayScale(int scale)
{
	m_yDisplayScale = scale >= 1 ? scale : 1;
}

// GetYAxisDisplayScale：获取 Y 轴显示倍数
int C3DLutXYLineChart::GetYAxisDisplayScale() const
{
	return m_yDisplayScale;
}

// GetYDisplayDecimals：由显示倍数推导小数位数
int C3DLutXYLineChart::GetYDisplayDecimals() const
{
	if (m_yDisplayScale <= 1)
	{
		return 0;
	}

	int decimals = 0;
	for (int scale = m_yDisplayScale; scale > 1; scale /= 10)
	{
		++decimals;
	}
	return decimals;
}

// BuildYDisplayFormat：生成 Y 显示用 Format 字符串
CString C3DLutXYLineChart::BuildYDisplayFormat() const
{
	CString format;
	format.Format(_T("%%.%df"), GetYDisplayDecimals());
	return format;
}

// FormatYDisplayValue：内部 Y 值转为显示字符串
CString C3DLutXYLineChart::FormatYDisplayValue(int internalY) const
{
	CString label;
	if (m_yDisplayScale <= 1)
	{
		label.Format(_T("%d"), internalY);
	}
	else
	{
		const double displayValue = static_cast<double>(internalY) / m_yDisplayScale;
		label.Format(BuildYDisplayFormat(), displayValue);
	}
	return label;
}

// ParseYDisplayValue：显示字符串转为内部 Y 值
int C3DLutXYLineChart::ParseYDisplayValue(LPCTSTR displayText, bool* ok) const
{
	if (ok != nullptr)
	{
		*ok = false;
	}

	if (displayText == nullptr || displayText[0] == _T('\0'))
	{
		return 0;
	}

	if (m_yDisplayScale <= 1)
	{
		if (ok != nullptr)
		{
			*ok = true;
		}
		return _ttoi(displayText);
	}

	TCHAR* endPtr = nullptr;
	const double displayValue = _tcstod(displayText, &endPtr);
	if (endPtr == displayText)
	{
		return 0;
	}

	if (ok != nullptr)
	{
		*ok = true;
	}

	// 四舍五入
	return static_cast<int>(displayValue * m_yDisplayScale + (displayValue >= 0.0 ? 0.5 : -0.5));
}

// SetXAxisMinValue：设置 X 轴最小值，并校正最大值与所有数据点
void C3DLutXYLineChart::SetXAxisMinValue(int value)
{
	m_xMinValue = value;
	if (m_xMinValue >= m_xMaxValue)
	{
		m_xMaxValue = m_xMinValue + 1;
	}

	ClampAllPoints();
	EndDrag();
}

// SetXAxisMaxValue：设置 X 轴最大值，并校正最小值与所有数据点
void C3DLutXYLineChart::SetXAxisMaxValue(int value)
{
	m_xMaxValue = value;
	if (m_xMaxValue <= m_xMinValue)
	{
		m_xMinValue = m_xMaxValue - 1;
	}

	ClampAllPoints();
	EndDrag();
}

// SetXAxisStep：设置 X 轴网格步长（须大于 0 才生效）
void C3DLutXYLineChart::SetXAxisStep(int value)
{
	if (value > 0)
	{
		m_xStep = value;
	}
}

// GetXAxisMinValue：获取 X 轴最小值
int C3DLutXYLineChart::GetXAxisMinValue() const
{
	return m_xMinValue;
}

// GetXAxisMaxValue：获取 X 轴最大值
int C3DLutXYLineChart::GetXAxisMaxValue() const
{
	return m_xMaxValue;
}

// GetXAxisStep：获取 X 轴网格步长
int C3DLutXYLineChart::GetXAxisStep() const
{
	return m_xStep;
}

// GetChartRects：根据客户区计算外框矩形与绘图区矩形（为坐标轴标签预留边距）
bool C3DLutXYLineChart::GetChartRects(const CRect& clientRect, CRect& outerRect, CRect& chartRect) const
{
	outerRect = clientRect;
	// outerRect.DeflateRect(24, 24, 24, 24);
	if (outerRect.Width() <= 120 || outerRect.Height() <= 100)
	{
		return false;
	}

	chartRect = outerRect;
	chartRect.DeflateRect(54, 34, 24, 44);
	return chartRect.Width() > 0 && chartRect.Height() > 0;
}

// XYToPoint：将逻辑坐标 (x, y) 转换为绘图区内的屏幕像素点
CPoint C3DLutXYLineChart::XYToPoint(const CRect& chartRect, int x, int y) const
{
	return CPoint(XValueToPixel(chartRect, x), YValueToPixel(chartRect, y));
}

// XValueToPixel：将 X 轴逻辑值映射为绘图区内的水平像素坐标
int C3DLutXYLineChart::XValueToPixel(const CRect& chartRect, int value) const
{
	return chartRect.left
		+ chartRect.Width() * (value - m_xMinValue) / (m_xMaxValue - m_xMinValue);
}

// YValueToPixel：将 Y 轴逻辑值映射为绘图区内的垂直像素坐标（向上为正）
int C3DLutXYLineChart::YValueToPixel(const CRect& chartRect, int value) const
{
	return chartRect.bottom
		- chartRect.Height() * (value - m_yMinValue) / (m_yMaxValue - m_yMinValue);
}

// PixelToXValue：将水平像素坐标反算为 X 轴逻辑值，并限制在轴范围内
int C3DLutXYLineChart::PixelToXValue(const CRect& chartRect, int pixelX) const
{
	const int span = m_xMaxValue - m_xMinValue;
	if (chartRect.Width() <= 0 || span <= 0)
	{
		return m_xMinValue;
	}

	const int value = m_xMinValue + (pixelX - chartRect.left) * span / chartRect.Width();
	return ClampX(value);
}

// PixelToYValue：将垂直像素坐标反算为 Y 轴逻辑值，并限制在轴范围内
int C3DLutXYLineChart::PixelToYValue(const CRect& chartRect, int pixelY) const
{
	const int span = m_yMaxValue - m_yMinValue;
	if (chartRect.Height() <= 0 || span <= 0)
	{
		return m_yMinValue;
	}

	const int value = m_yMinValue + (chartRect.bottom - pixelY) * span / chartRect.Height();
	return ClampY(value);
}

// ClampX：将 X 限制在 [m_xMinValue, m_xMaxValue] 内
int C3DLutXYLineChart::ClampX(int value) const
{
	if (value < m_xMinValue)
	{
		return m_xMinValue;
	}
	if (value > m_xMaxValue)
	{
		return m_xMaxValue;
	}
	return value;
}

// ClampY：将 Y 限制在 [m_yMinValue, m_yMaxValue] 内
int C3DLutXYLineChart::ClampY(int value) const
{
	if (value < m_yMinValue)
	{
		return m_yMinValue;
	}
	if (value > m_yMaxValue)
	{
		return m_yMaxValue;
	}
	return value;
}

// ClampAllPoints：将所有数据点的 X、Y 限制在当前轴范围内
void C3DLutXYLineChart::ClampAllPoints()
{
	for (XY3DLutChartPoint& point : m_points)
	{
		point.x = ClampX(point.x);
		point.y = ClampY(point.y);
	}
}

// NotifyPointChanged：若已注册回调，则通知外部指定索引点的坐标已变化
void C3DLutXYLineChart::NotifyPointChanged(int index)
{
	if (!m_onPointChanged || index < 0 || index >= static_cast<int>(m_points.size()))
	{
		return;
	}

	const XY3DLutChartPoint& point = m_points[index];
	m_onPointChanged(index, point.x, point.y);
}

// HitTestPoint：检测鼠标是否落在某数据点命中区内，命中返回点索引，否则返回 -1
int C3DLutXYLineChart::HitTestPoint(const CRect& chartRect, CPoint point) const
{
	for (int i = 0; i < static_cast<int>(m_points.size()); ++i)
	{
		const CPoint valuePoint = XYToPoint(chartRect, m_points[i].x, m_points[i].y);
		if (abs(point.x - valuePoint.x) <= HitRadius && abs(point.y - valuePoint.y) <= HitRadius)
		{
			return i;
		}
	}

	return -1;
}

namespace C3DLutXYLineChartNS
{
	// 与 createImage 中 widthPlot 对齐规则一致
	int AlignWidthPlotForHue(int widthPlot)
	{
		if (widthPlot <= 0)
		{
			return widthPlot;
		}
		if (widthPlot % 4 > 0)
		{
			return (widthPlot / 4 + 1) * 4;
		}
		return widthPlot;
	}

	// 与 Python 一致：默认 (0,255,0)，绘图区内按 HSV 算 RGB 再 ×90%
	COLORREF LumaBinBackgroundColorAtColumn(int& nAngle, int widthPlotAligned, int hsvStart, int brightness)
	{
		int colorR = 0;
		int colorG = 255;
		int colorB = 0;

		if (widthPlotAligned <= 0)
		{
			return RGB(colorR * 90 / 100, colorG * 90 / 100, colorB * 90 / 100);
		}

		if (nAngle % widthPlotAligned == 0)
		{
			nAngle = 0;
		}

		const int nHue = (hsvStart + (nAngle * 360 / widthPlotAligned)) % 360;
		++nAngle;

		const int nSaturation = 1;
		const int nRatio = static_cast<int>(static_cast<float>(nHue) / 60.0f);
		const float f = static_cast<float>(nHue) / 60.0f - static_cast<float>(nRatio);
		const int a = static_cast<int>(brightness * (1 - nSaturation));
		const int b = static_cast<int>(brightness * (1 - nSaturation * f));
		const int c = static_cast<int>(brightness * (1 - nSaturation * (1 - f)));

		switch (nRatio)
		{
		case 0:
			colorB = brightness;
			colorG = b;
			colorR = a;
			break;
		case 1:
			colorB = brightness;
			colorG = a;
			colorR = c;
			break;
		case 2:
			colorB = b;
			colorG = a;
			colorR = brightness;
			break;
		case 3:
			colorB = a;
			colorG = c;
			colorR = brightness;
			break;
		case 4:
			colorB = a;
			colorG = brightness;
			colorR = b;
			break;
		case 5:
		default:
			colorB = c;
			colorG = brightness;
			colorR = a;
			break;
		}

		return RGB(colorR * 90 / 100, colorG * 90 / 100, colorB * 90 / 100);
	}
}

void C3DLutXYLineChart::DrawColorGradient(CDC* pDC, const CRect& rect) const
{
	const int xMax = rect.Width();
	if (xMax <= 0 || rect.Height() <= 0)
	{
		return;
	}

	const int widthPlotAligned = C3DLutXYLineChartNS::AlignWidthPlotForHue(xMax);
	const int hsvStart = 180;
	const int brightness = 255;
	int nAngle = 0;

	for (int x = 0; x < xMax; ++x)
	{
		const COLORREF color = C3DLutXYLineChartNS::LumaBinBackgroundColorAtColumn(nAngle, widthPlotAligned, hsvStart, brightness);
		pDC->FillSolidRect(rect.left + x, rect.top, 1, rect.Height(), color);
	}
}