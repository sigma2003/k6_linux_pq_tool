#pragma once

#include "XYLineChart.h"

// CStatic wrapper for CXYLineChart with mouse drag and control sync.
class CXYChartStatic : public CStatic
{
public:
	CXYChartStatic();

	void SetData(const std::vector<XYChartPoint>& points);
	const std::vector<XYChartPoint>& GetData() const;
	void ResetData();

	void SetPoint(int index, int x, int y, bool notify = false);
	XYChartPoint GetPoint(int index) const;
	int GetPointCount() const;

	void SetOnPointChanged(CXYLineChart::PointChangedCallback callback);
	void SetOnPointDragConstrain(CXYLineChart::PointDragConstrainCallback callback);

	void SetYAxisMinValue(int value);
	void SetYAxisMaxValue(int value);
	void SetYAxisStep(int value);
	int GetYAxisMinValue() const;
	int GetYAxisMaxValue() const;
	int GetYAxisStep() const;

	void SetXAxisMinValue(int value);
	void SetXAxisMaxValue(int value);
	void SetXAxisStep(int value);
	int GetXAxisMinValue() const;
	int GetXAxisMaxValue() const;
	int GetXAxisStep() const;
	void SetYAxisDisplayScale(int scale);
	int GetYAxisDisplayScale() const;

	void SetEnableExtensionLine(bool enable);
	bool GetEnableExtensionLine();

protected:
	virtual void PreSubclassWindow();

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	DECLARE_MESSAGE_MAP()

private:
	CXYLineChart m_chart;
};
