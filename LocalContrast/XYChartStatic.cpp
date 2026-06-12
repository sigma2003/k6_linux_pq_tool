#include "stdafx.h"
#include "XYChartStatic.h"

namespace
{
	class CMemDCLCEx : public CDC
	{
	public:
		CMemDCLCEx(CDC* pDC, const CRect& rect)
			: m_pDC(pDC)
			, m_rect(rect)
			, m_pOldBitmap(nullptr)
		{
			CreateCompatibleDC(pDC);
			m_bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
			m_pOldBitmap = SelectObject(&m_bitmap);
			SetWindowOrg(rect.left, rect.top);
		}

		~CMemDCLCEx()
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

BEGIN_MESSAGE_MAP(CXYChartStatic, CStatic)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

CXYChartStatic::CXYChartStatic()
{
}

void CXYChartStatic::SetData(const std::vector<XYChartPoint>& points)
{
	m_chart.SetData(points);
	Invalidate(FALSE);
}

const std::vector<XYChartPoint>& CXYChartStatic::GetData() const
{
	return m_chart.GetData();
}

void CXYChartStatic::ResetData()
{
	m_chart.ResetData();
	Invalidate(FALSE);
}

void CXYChartStatic::SetPoint(int index, int x, int y, bool notify)
{
	m_chart.SetPoint(index, x, y, notify);
	Invalidate(FALSE);
}

XYChartPoint CXYChartStatic::GetPoint(int index) const
{
	return m_chart.GetPoint(index);
}

int CXYChartStatic::GetPointCount() const
{
	return m_chart.GetPointCount();
}

void CXYChartStatic::SetOnPointChanged(CXYLineChart::PointChangedCallback callback)
{
	m_chart.SetOnPointChanged(std::move(callback));
}

void CXYChartStatic::SetOnPointDragConstrain(CXYLineChart::PointDragConstrainCallback callback)
{
	m_chart.SetOnPointDragConstrain(std::move(callback));
}

void CXYChartStatic::SetYAxisMinValue(int value)
{
	m_chart.SetYAxisMinValue(value);
	Invalidate(FALSE);
}

void CXYChartStatic::SetYAxisMaxValue(int value)
{
	m_chart.SetYAxisMaxValue(value);
	Invalidate(FALSE);
}

void CXYChartStatic::SetYAxisStep(int value)
{
	m_chart.SetYAxisStep(value);
	Invalidate(FALSE);
}

int CXYChartStatic::GetYAxisMinValue() const
{
	return m_chart.GetYAxisMinValue();
}

int CXYChartStatic::GetYAxisMaxValue() const
{
	return m_chart.GetYAxisMaxValue();
}

int CXYChartStatic::GetYAxisStep() const
{
	return m_chart.GetYAxisStep();
}

void CXYChartStatic::SetYAxisDisplayScale(int scale)
{
	m_chart.SetYAxisDisplayScale(scale);
	Invalidate(FALSE);
}

int CXYChartStatic::GetYAxisDisplayScale() const
{
	return m_chart.GetYAxisDisplayScale();
}

void CXYChartStatic::SetXAxisMinValue(int value)
{
	m_chart.SetXAxisMinValue(value);
	Invalidate(FALSE);
}

void CXYChartStatic::SetXAxisMaxValue(int value)
{
	m_chart.SetXAxisMaxValue(value);
	Invalidate(FALSE);
}

void CXYChartStatic::SetXAxisStep(int value)
{
	m_chart.SetXAxisStep(value);
	Invalidate(FALSE);
}

int CXYChartStatic::GetXAxisMinValue() const
{
	return m_chart.GetXAxisMinValue();
}

int CXYChartStatic::GetXAxisMaxValue() const
{
	return m_chart.GetXAxisMaxValue();
}

int CXYChartStatic::GetXAxisStep() const
{
	return m_chart.GetXAxisStep();
}

void CXYChartStatic::PreSubclassWindow()
{
	ModifyStyle(0, SS_NOTIFY);
	CStatic::PreSubclassWindow();
}

BOOL CXYChartStatic::OnEraseBkgnd(CDC* pDC)
{
	UNREFERENCED_PARAMETER(pDC);
	return TRUE;
}

void CXYChartStatic::OnPaint()
{
	CPaintDC dc(this);

	CRect rect;
	GetClientRect(&rect);

	CMemDCLCEx memDC(&dc, rect);
	m_chart.Draw(&memDC, rect);
}

void CXYChartStatic::OnLButtonDown(UINT nFlags, CPoint point)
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

void CXYChartStatic::OnLButtonUp(UINT nFlags, CPoint point)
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

void CXYChartStatic::OnMouseMove(UINT nFlags, CPoint point)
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

void CXYChartStatic::SetEnableExtensionLine(bool enable)
{
	m_chart.SetEnableExtensionLine(enable);
}

bool CXYChartStatic::GetEnableExtensionLine()
{
	return m_chart.GetEnableExtensionLine();
}