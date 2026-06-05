#include "stdafx.h"
#include "C3DLutControlLineChart.h"

namespace
{
	class CMemDC3DLutEx : public CDC
	{
	public:
		CMemDC3DLutEx(CDC* pDC, const CRect& rect)
			: m_pDC(pDC)
			, m_rect(rect)
			, m_pOldBitmap(nullptr)
		{
			CreateCompatibleDC(pDC);
			m_bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
			m_pOldBitmap = SelectObject(&m_bitmap);
			SetWindowOrg(rect.left, rect.top);
		}

		~CMemDC3DLutEx()
		{
			m_pDC->BitBlt(m_rect.left, m_rect.top, m_rect.Width(), m_rect.Height(),
				this, m_rect.left, m_rect.top, SRCCOPY);
			SelectObject(m_pOldBitmap);
		}

	private:
		CDC* m_pDC;
		CRect m_rect;
		CBitmap m_bitmap;
		CBitmap* m_pOldBitmap;
	};
}

BEGIN_MESSAGE_MAP(C3DLutControlLineChart, CStatic)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

C3DLutControlLineChart::C3DLutControlLineChart()
{
}

void C3DLutControlLineChart::SetData(const std::vector<XY3DLutChartPoint>& points)
{
	m_chart.SetData(points);
	Invalidate(FALSE);
}

const std::vector<XY3DLutChartPoint>& C3DLutControlLineChart::GetData() const
{
	return m_chart.GetData();
}

void C3DLutControlLineChart::ResetData()
{
	m_chart.ResetData();
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetPoint(int index, int x, int y, bool notify)
{
	m_chart.SetPoint(index, x, y, notify);
	Invalidate(FALSE);
}

XY3DLutChartPoint C3DLutControlLineChart::GetPoint(int index) const
{
	return m_chart.GetPoint(index);
}

int C3DLutControlLineChart::GetPointCount() const
{
	return m_chart.GetPointCount();
}

void C3DLutControlLineChart::SetPointLabel(int index, LPCTSTR label)
{
	m_chart.SetPointLabel(index, label);
	Invalidate(FALSE);
}

CString C3DLutControlLineChart::GetPointLabel(int index) const
{
	return m_chart.GetPointLabel(index);
}

void C3DLutControlLineChart::SetOnPointChanged(C3DLutXYLineChart::PointChangedCallback callback)
{
	m_chart.SetOnPointChanged(std::move(callback));
}

void C3DLutControlLineChart::SetOnPointDragConstrain(C3DLutXYLineChart::PointDragConstrainCallback callback)
{
	m_chart.SetOnPointDragConstrain(std::move(callback));
}

void C3DLutControlLineChart::SetYAxisMinValue(int value)
{
	m_chart.SetYAxisMinValue(value);
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetYAxisMaxValue(int value)
{
	m_chart.SetYAxisMaxValue(value);
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetYAxisStep(int value)
{
	m_chart.SetYAxisStep(value);
	Invalidate(FALSE);
}

int C3DLutControlLineChart::GetYAxisMinValue() const
{
	return m_chart.GetYAxisMinValue();
}

int C3DLutControlLineChart::GetYAxisMaxValue() const
{
	return m_chart.GetYAxisMaxValue();
}

int C3DLutControlLineChart::GetYAxisStep() const
{
	return m_chart.GetYAxisStep();
}

void C3DLutControlLineChart::SetYAxisDisplayScale(int scale)
{
	m_chart.SetYAxisDisplayScale(scale);
	Invalidate(FALSE);
}

int C3DLutControlLineChart::GetYAxisDisplayScale() const
{
	return m_chart.GetYAxisDisplayScale();
}

CString C3DLutControlLineChart::FormatYDisplayValue(int internalY) const
{
	return m_chart.FormatYDisplayValue(internalY);
}

int C3DLutControlLineChart::ParseYDisplayValue(LPCTSTR displayText, bool* ok) const
{
	return m_chart.ParseYDisplayValue(displayText, ok);
}

void C3DLutControlLineChart::SetXAxisMinValue(int value)
{
	m_chart.SetXAxisMinValue(value);
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetXAxisMaxValue(int value)
{
	m_chart.SetXAxisMaxValue(value);
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetXAxisStep(int value)
{
	m_chart.SetXAxisStep(value);
	Invalidate(FALSE);
}

int C3DLutControlLineChart::GetXAxisMinValue() const
{
	return m_chart.GetXAxisMinValue();
}

int C3DLutControlLineChart::GetXAxisMaxValue() const
{
	return m_chart.GetXAxisMaxValue();
}

int C3DLutControlLineChart::GetXAxisStep() const
{
	return m_chart.GetXAxisStep();
}

void C3DLutControlLineChart::PreSubclassWindow()
{
	ModifyStyle(0, SS_NOTIFY);
	CStatic::PreSubclassWindow();
}

BOOL C3DLutControlLineChart::OnEraseBkgnd(CDC* pDC)
{
	UNREFERENCED_PARAMETER(pDC);
	return TRUE;
}

void C3DLutControlLineChart::OnPaint()
{
	CPaintDC dc(this);

	CRect rect;
	GetClientRect(&rect);

	CMemDC3DLutEx memDC(&dc, rect);
	m_chart.Draw(&memDC, rect);
}

void C3DLutControlLineChart::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rect;
	GetClientRect(&rect);

	if (m_chart.BeginDrag(rect, point))
	{
		SetCapture();
		SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZEALL));
		Invalidate(FALSE);
	}

	CStatic::OnLButtonDown(nFlags, point);
}

void C3DLutControlLineChart::OnLButtonUp(UINT nFlags, CPoint point)
{
	UNREFERENCED_PARAMETER(point);

	if (m_chart.IsDragging())
	{
		m_chart.EndDrag();
		ReleaseCapture();
		Invalidate(FALSE);
	}

	CStatic::OnLButtonUp(nFlags, point);
}

void C3DLutControlLineChart::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_chart.IsDragging())
	{
		CRect rect;
		GetClientRect(&rect);

		if (m_chart.DragTo(rect, point))
		{
			Invalidate(FALSE);
		}
	}

	CStatic::OnMouseMove(nFlags, point);
}