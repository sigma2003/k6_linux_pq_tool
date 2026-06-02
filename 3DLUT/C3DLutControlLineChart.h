#pragma once
#include <afxwin.h>
#include "CLineChart.h"

class C3DLutControlLineChart :public CStatic
{
public:
	C3DLutControlLineChart();
	void SetData(const std::vector<int>& values);
	const std::vector<int>& GetData() const;
	void ResetData();
	void SetMoveAllPointsEnabled(bool enabled);
	bool IsMoveAllPointsEnabled() const;
	void SetYAxisMinValue(int value);
	void SetYAxisMaxValue(int value);
	void SetYAxisStep(int value);
	int GetYAxisMinValue() const;
	int GetYAxisMaxValue() const;
	int GetYAxisStep() const;
	void SetTitle(CString title);
protected:
	virtual void PreSubclassWindow();

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	DECLARE_MESSAGE_MAP()

private:
	CLineChart m_lineChart;
};

