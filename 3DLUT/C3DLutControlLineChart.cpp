#include "stdafx.h"
#include "C3DLutControlLineChart.h"

namespace
{
	class C3DLutMemDCEx : public CDC
	{
	public:
		C3DLutMemDCEx(CDC* pDC, const CRect& rect)
			: m_pDC(pDC)
			, m_rect(rect)
			, m_pOldBitmap(nullptr)
		{
			CreateCompatibleDC(pDC);
			m_bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
			m_pOldBitmap = SelectObject(&m_bitmap);
			SetWindowOrg(rect.left, rect.top);
		}

		~C3DLutMemDCEx()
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

void C3DLutControlLineChart::SetData(const std::vector<int>& values)
{
	m_lineChart.SetData(values);
	Invalidate(FALSE);
}

const std::vector<int>& C3DLutControlLineChart::GetData() const
{
	return m_lineChart.GetData();
}

void C3DLutControlLineChart::ResetData()
{
	m_lineChart.ResetData();
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetMoveAllPointsEnabled(bool enabled)
{
	m_lineChart.SetMoveAllPointsEnabled(enabled);
}

bool C3DLutControlLineChart::IsMoveAllPointsEnabled() const
{
	return m_lineChart.IsMoveAllPointsEnabled();
}

void C3DLutControlLineChart::SetYAxisMinValue(int value)
{
	m_lineChart.SetYAxisMinValue(value);
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetYAxisMaxValue(int value)
{
	m_lineChart.SetYAxisMaxValue(value);
	Invalidate(FALSE);
}

void C3DLutControlLineChart::SetYAxisStep(int value)
{
	m_lineChart.SetYAxisStep(value);
	Invalidate(FALSE);
}

int C3DLutControlLineChart::GetYAxisMinValue() const
{
	return m_lineChart.GetYAxisMinValue();
}

int C3DLutControlLineChart::GetYAxisMaxValue() const
{
	return m_lineChart.GetYAxisMaxValue();
}

int C3DLutControlLineChart::GetYAxisStep() const
{
	return m_lineChart.GetYAxisStep();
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

	C3DLutMemDCEx memDC(&dc, rect);
	m_lineChart.Draw(&memDC, rect);
}

void C3DLutControlLineChart::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rect;
	GetClientRect(&rect);

	if (m_lineChart.BeginDrag(rect, point))
	{
		SetCapture();
		SetCursor(AfxGetApp()->LoadStandardCursor(IDC_SIZENS));
		Invalidate(FALSE);
	}

	CStatic::OnLButtonDown(nFlags, point);
}

void C3DLutControlLineChart::OnLButtonUp(UINT nFlags, CPoint point)
{
	UNREFERENCED_PARAMETER(point);

	if (m_lineChart.IsDragging())
	{
		m_lineChart.EndDrag();
		ReleaseCapture();
		Invalidate(FALSE);
	}

	CStatic::OnLButtonUp(nFlags, point);
}

void C3DLutControlLineChart::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_lineChart.IsDragging())
	{
		CRect rect;
		GetClientRect(&rect);

		if (m_lineChart.DragTo(rect, point))
		{
			Invalidate(FALSE);
		}
	}

	CStatic::OnMouseMove(nFlags, point);
}

void C3DLutControlLineChart::SetTitle(CString title)
{
	m_lineChart.SetTitle(title);
	Invalidate(FALSE);
}