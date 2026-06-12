#pragma once

#include <functional>
#include <vector>

struct XYChartPoint
{
	int x;
	int y;
};

// XY line chart with free X/Y drag and external control sync via callback.
class CXYLineChart
{
public:
	using PointChangedCallback = std::function<void(int index, int x, int y)>;
	// dragIndex + mouse-proposed coords; modify points in place (which move, which stay locked).
	using PointDragConstrainCallback = std::function<void(
		int dragIndex, int proposedX, int proposedY, std::vector<XYChartPoint>& points)>;

	CXYLineChart();

	void Draw(CDC* pDC, const CRect& clientRect);
	bool BeginDrag(const CRect& clientRect, CPoint point);
	bool DragTo(const CRect& clientRect, CPoint point);
	void EndDrag();
	bool IsDragging() const;
	int GetDragIndex() const;

	void SetData(const std::vector<XYChartPoint>& points);
	const std::vector<XYChartPoint>& GetData() const;
	void ResetData();

	void SetPoint(int index, int x, int y, bool notify = false);
	XYChartPoint GetPoint(int index) const;
	int GetPointCount() const;

	void SetOnPointChanged(PointChangedCallback callback);
	void SetOnPointDragConstrain(PointDragConstrainCallback callback);

	void SetYAxisMinValue(int value);
	void SetYAxisMaxValue(int value);
	void SetYAxisStep(int value);
	int GetYAxisMinValue() const;
	int GetYAxisMaxValue() const;
	int GetYAxisStep() const;
	void SetYAxisDisplayScale(int scale);
	int GetYAxisDisplayScale() const;
	CString FormatYDisplayValue(int internalY) const;
	int ParseYDisplayValue(LPCTSTR displayText, bool* ok) const;

	void SetXAxisMinValue(int value);
	void SetXAxisMaxValue(int value);
	void SetXAxisStep(int value);
	int GetXAxisMinValue() const;
	int GetXAxisMaxValue() const;
	int GetXAxisStep() const;

	void SetEnableExtensionLine(bool enable);
	bool GetEnableExtensionLine();

private:
	static const int HitRadius = 10;
	static const int PointRadius = 6;

	bool GetChartRects(const CRect& clientRect, CRect& outerRect, CRect& chartRect) const;
	CPoint XYToPoint(const CRect& chartRect, int x, int y) const;
	int XValueToPixel(const CRect& chartRect, int value) const;
	int YValueToPixel(const CRect& chartRect, int value) const;
	int PixelToXValue(const CRect& chartRect, int pixelX) const;
	int PixelToYValue(const CRect& chartRect, int pixelY) const;
	int ClampX(int value) const;
	int ClampY(int value) const;
	void ClampAllPoints();
	void NotifyPointChanged(int index);
	int HitTestPoint(const CRect& chartRect, CPoint point) const;
	int GetYDisplayDecimals() const;
	CString BuildYDisplayFormat() const;

	std::vector<XYChartPoint> m_points;
	std::vector<XYChartPoint> m_initialPoints;
	PointChangedCallback m_onPointChanged;
	PointDragConstrainCallback m_onPointDragConstrain;
	int m_dragIndex;
	bool m_isDragging;
	int m_yMinValue;
	int m_yMaxValue;
	int m_yStep;
	int m_yDisplayScale;
	int m_xMinValue;
	int m_xMaxValue;
	int m_xStep;

	// 左右数据点延长线
	bool m_enableExtensionLine;
};
