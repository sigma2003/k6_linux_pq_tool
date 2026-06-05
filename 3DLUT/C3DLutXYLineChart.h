#pragma once

#include <atlstr.h>
#include <functional>
#include <vector>

struct XY3DLutChartPoint
{
	int x;
	int y;
};

// XY line chart with free X/Y drag and external control sync via callback.
class C3DLutXYLineChart
{
public:
	using PointChangedCallback = std::function<void(int index, int x, int y)>;
	// dragIndex + mouse-proposed coords; modify points in place (which move, which stay locked).
	using PointDragConstrainCallback = std::function<void(
		int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points)>;

	C3DLutXYLineChart();

	void Draw(CDC* pDC, const CRect& clientRect);
	bool BeginDrag(const CRect& clientRect, CPoint point);
	bool DragTo(const CRect& clientRect, CPoint point);
	void EndDrag();
	bool IsDragging() const;
	int GetDragIndex() const;

	void SetData(const std::vector<XY3DLutChartPoint>& points);
	const std::vector<XY3DLutChartPoint>& GetData() const;
	void ResetData();

	void SetPoint(int index, int x, int y, bool notify = false);
	XY3DLutChartPoint GetPoint(int index) const;
	int GetPointCount() const;

	void SetPointLabel(int index, LPCTSTR label);
	CString GetPointLabel(int index) const;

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

private:
	static const int HitRadius = 10;
	static const int PointRadius = 4;
	static const int PointLabelGap = 4;
	static const int PointLabelHalfWidth = 48;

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

	void DrawColorGradient(CDC* pDC, const CRect& rect) const;

	std::vector<XY3DLutChartPoint> m_points;
	std::vector<XY3DLutChartPoint> m_initialPoints;
	std::vector<CString> m_pointLabels;
	std::vector<CString> m_initialPointLabels;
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
};
