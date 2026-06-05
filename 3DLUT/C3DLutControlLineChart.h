#pragma once
#include <afxwin.h>
#include "C3DLutXYLineChart.h"

class C3DLutControlLineChart :public CStatic
{
public:
	C3DLutControlLineChart();

	void SetData(const std::vector<XY3DLutChartPoint>& points);
	const std::vector<XY3DLutChartPoint>& GetData() const;
	void ResetData();

	void SetPoint(int index, int x, int y, bool notify = false);
	XY3DLutChartPoint GetPoint(int index) const;
	int GetPointCount() const;

	void SetPointLabel(int index, LPCTSTR label);
	CString GetPointLabel(int index) const;

	void SetOnPointChanged(C3DLutXYLineChart::PointChangedCallback callback);
	void SetOnPointDragConstrain(C3DLutXYLineChart::PointDragConstrainCallback callback);

	void SetYAxisMinValue(int value);
	void SetYAxisMaxValue(int value);
	void SetYAxisStep(int value);
	int GetYAxisMinValue() const;
	int GetYAxisMaxValue() const;
	int GetYAxisStep() const;

	void SetXAxisMinValue(int value);
	void SetXAxisMaxValue(int value);
	void SetXAxisStep(int value);
	void SetYAxisDisplayScale(int scale);
	int GetYAxisDisplayScale() const;
	CString FormatYDisplayValue(int internalY) const;
	int ParseYDisplayValue(LPCTSTR displayText, bool* ok) const;

	int GetXAxisMinValue() const;
	int GetXAxisMaxValue() const;
	int GetXAxisStep() const;

protected:
	virtual void PreSubclassWindow();

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	DECLARE_MESSAGE_MAP()

private:
	C3DLutXYLineChart m_chart;
};