#pragma once

typedef struct tagDPOINT
{
	double x;
	double y;
} DPOINT, *LPDPOINT;

class CDPoint : public tagDPOINT
{
public:
	CDPoint(){ /* random filled */ }
	CDPoint(double initX, double initY){ x = initX; y = initY; }
	CDPoint(DPOINT initPt){ *(DPOINT*)this = initPt; }
	
	void Offset(double xOffset, double yOffset){ x += xOffset; y += yOffset; }
	void Offset(DPOINT point){ x += point.x; y += point.y; }
	BOOL operator==(DPOINT point) const{ return (x == point.x && y == point.y); }
	BOOL operator!=(DPOINT point) const{ return (x != point.x || y != point.y); }
	void operator+=(DPOINT point){ x += point.x; y += point.y; }
	void operator-=(DPOINT point){ x -= point.x; y -= point.y; }
	void operator=(double init){ x = init; y = init; }
	CDPoint operator-() const{ return CDPoint(-x, -y); }
	CDPoint operator+(DPOINT point) const{ return CDPoint(x + point.x, y + point.y); }

};

class CCalcDCValue
{
public:
	CRect    m_rect;
	CRect    m_rectWnd;
	CCalcDCValue(CWnd* pWnd=NULL, CRect rect=CRect(0,0,0,0))
	{
		m_dptMin = 0;
		m_dptMax = 0;
		m_pWnd = NULL;
		
		if (pWnd) AttachWnd(pWnd, rect);
	}

	~CCalcDCValue()
	{

	}

	void AttachWnd(CWnd* pWnd, CRect rect=CRect(0,0,0,0))
	{
		CRect rectClient;
		m_pWnd = pWnd;

		pWnd->GetWindowRect(&rectClient);
		pWnd->GetParent()->ScreenToClient(&rectClient);
		m_ptZeroOnClient.x = rectClient.left;
		m_ptZeroOnClient.y = rectClient.top;

		if (rect.IsRectNull())
		{
			pWnd->GetClientRect(&m_rect);
			pWnd->GetWindowRect(&m_rectWnd);
			pWnd->GetParent()->ScreenToClient(m_rectWnd);
		}
		else
		{
			m_rect = rect;
			pWnd->GetWindowRect(&m_rectWnd);
			pWnd->GetParent()->ScreenToClient(m_rectWnd);
			m_rectWnd.SetRect(m_rectWnd.left+m_rect.left, m_rectWnd.top+m_rect.top, m_rectWnd.left+m_rect.right, m_rectWnd.top+m_rect.bottom);
		}
	}

	CPoint ValueToPoint(const DPOINT &point, BOOL bUseScreenToClient=FALSE)
	{
		CRect &rect = bUseScreenToClient?m_rectWnd:m_rect;
		return CPoint(ROUND(rect.left + (point.x - m_dptMin.x) / (m_dptMax.x - m_dptMin.x) * rect.Width()),
			ROUND(rect.bottom - (point.y - m_dptMin.y) / (m_dptMax.y - m_dptMin.y) * rect.Height()));
	}
	
	CPoint ValueToPoint(const double &x, const double &y, BOOL bUseScreenToClient=FALSE)
	{
		CRect &rect = bUseScreenToClient?m_rectWnd:m_rect;
		return CPoint(ROUND(rect.left + (x - m_dptMin.x) / (m_dptMax.x - m_dptMin.x) * rect.Width()),
			ROUND(rect.bottom - (y - m_dptMin.y) / (m_dptMax.y - m_dptMin.y) * rect.Height()));
	}
	
	DPOINT PointToValue(const CPoint &point, BOOL bUseScreenToClient=FALSE)
	{
		CRect &rect = bUseScreenToClient?m_rectWnd:m_rect;
		return CDPoint((m_dptMin.x + (point.x - rect.left) / (double)rect.Width() * (m_dptMax.x - m_dptMin.x)),
			(m_dptMin.y - (point.y - rect.bottom) / (double)rect.Height() * (m_dptMax.y - m_dptMin.y)));
	}
	
	void SetCoordMax(const DPOINT &point){m_dptMax = point;}
	void SetCoordMax(double x, double y){m_dptMax.x = x;m_dptMax.y = y;}
	void SetCoordMin(const DPOINT &point){m_dptMin = point;}
	void SetCoordMin(double x, double y){m_dptMin.x = x;m_dptMin.y = y;}
	void SetCoord(const DPOINT &pointMin, const DPOINT &pointMax){m_dptMin = pointMin;m_dptMax = pointMax;}
	void SetCoord(double xMin, double yMin, double xMax, double yMax) {m_dptMin.x = xMin;m_dptMin.y = yMin;m_dptMax.x = xMax;m_dptMax.y = yMax;}
	CPoint TransMousePt(CPoint pt) {pt-=m_ptZeroOnClient; return pt;}
private:
	CDPoint  m_dptMin;
	CDPoint  m_dptMax;
	CWnd*    m_pWnd;
	CPoint	 m_ptZeroOnClient;
};

class CMemDCEx : public CDC
{
public:
	CRect    m_rect;
	
    // constructor sets up the memory DC
	CMemDCEx(CWnd* pWnd=NULL, COLORREF crClear=0, CRect rect=CRect(0,0,0,0)) : CDC()
	{
        m_pOldBitmap = NULL;
		m_bmBits = NULL;
		m_dptMin = 0;
		m_dptMax = 0;
		m_pWnd = NULL;
		m_bAutoBltBack = TRUE;
		m_nKeepBorderSize = 0;

		if (pWnd) AttachWnd(pWnd, crClear, rect);
	}
	
    // Destructor copies the contents of the mem DC to the original DC
    ~CMemDCEx()
    {
		if (m_pWnd)
		{
			if (m_bMemDC)
			{
				if (::IsWindow(m_pWnd->m_hWnd))
				{
					// Copy the offscreen bitmap onto the screen.
					if (m_bAutoBltBack) m_pDC->BitBlt(m_rect.left+m_nKeepBorderSize, m_rect.top+m_nKeepBorderSize, m_rect.Width()-m_nKeepBorderSize*2, m_rect.Height()-m_nKeepBorderSize*2,
					this, m_rect.left+m_nKeepBorderSize, m_rect.top+m_nKeepBorderSize, SRCCOPY);
					//Swap back the original bitmap.
					SelectObject(m_pOldBitmap);
					m_pWnd->ReleaseDC(m_pDC);
				}

				RelaseBitmapBits();
			} else {
				// All we need to do is replace the DC with an illegal value,
				// this keeps us from accidently deleting the handles associated with
				// the CDC that was passed to the constructor.
				m_hDC = m_hAttribDC = NULL;
			}
		}
    }
	
    // Allow usage as a pointer
    CMemDCEx* operator->() {return this;}
	
    // Allow usage as a pointer
    operator CMemDCEx*() {return this;}

	void SetAutoBltBack(BOOL bAutoBltBack){m_bAutoBltBack=bAutoBltBack;}

	void AttachWnd(CWnd* pWnd, COLORREF crClear=0, CRect rect=CRect(0,0,0,0))
	{
		CRect rectClient;
		m_pWnd = pWnd;
		m_pDC = pWnd->GetDC();

		pWnd->GetWindowRect(&rectClient);
		pWnd->GetParent()->ScreenToClient(&rectClient);
		m_ptZeroOnClient.x = rectClient.left;
		m_ptZeroOnClient.y = rectClient.top;
		
		m_bMemDC = !m_pDC->IsPrinting();
		if (m_bMemDC)    // Create a Memory DC
		{
			if (rect.IsRectNull()) pWnd->GetClientRect(&m_rect);
			else m_rect = rect;
			DeleteDC();
			CreateCompatibleDC(m_pDC);
			m_bitmap.DeleteObject();
			m_bitmap.CreateCompatibleBitmap(m_pDC, m_rect.Width(), m_rect.Height());
			m_pOldBitmap = SelectObject(&m_bitmap);
			SetWindowOrg(m_rect.left, m_rect.top);
			// EFW - Bug fix - Fill background in case the user has overridden
			// WM_ERASEBKGND.  We end up with garbage otherwise.
			// CJM - moved to fix a bug in the fix.
			FillSolidRect(m_rect, crClear);
			SetBkMode(TRANSPARENT);
		}
		else// Make a copy of the relevent parts of the current DC for printing
		{
			m_hDC       = m_pDC->m_hDC;
			m_hAttribDC = m_pDC->m_hAttribDC;
		}
	}

	int GetBitmap(BITMAP* pBitMap, BOOL bCreateBmpBits=FALSE, BOOL bGetBmpBits=FALSE) 
	{
		int nRtn = m_bitmap.GetBitmap(pBitMap);
		if (nRtn && bCreateBmpBits)
		{
			if (NULL == m_bmBits)
			{
				DWORD dwByteCount = (pBitMap->bmWidth*pBitMap->bmHeight*pBitMap->bmBitsPixel)>>3;
				m_bmBits = new BYTE[dwByteCount];
				if (m_bmBits && bGetBmpBits) m_bitmap.GetBitmapBits(dwByteCount, m_bmBits);
				else memset(m_bmBits, 0, dwByteCount);
			}
			pBitMap->bmBits = m_bmBits;
		}
		return nRtn;
	}

	void RelaseBitmapBits() 
	{
		if (m_bmBits) {delete [] m_bmBits; m_bmBits = NULL;}
	}

	void UpdateBmpDataToMemDC()
	{
		if (m_bmBits)
		{
			BITMAP bmp;
			int nRtn = m_bitmap.GetBitmap(&bmp);
			if (nRtn)
			{
				DWORD dwByteCount = (bmp.bmWidth*bmp.bmHeight*bmp.bmBitsPixel)>>3;
				m_bitmap.SetBitmapBits(dwByteCount, m_bmBits);
			}
		}
	}

	void UpdateBmpDataFromMemDC()
	{
		if (m_bmBits)
		{
			BITMAP bmp;
			int nRtn = m_bitmap.GetBitmap(&bmp);
			if (nRtn)
			{
				DWORD dwByteCount = (bmp.bmWidth*bmp.bmHeight*bmp.bmBitsPixel)>>3;
				m_bitmap.GetBitmapBits(dwByteCount, m_bmBits);
			}
		}
	}

	DWORD GetBitmapBits(DWORD dwCount, LPVOID lpBits) { return m_bitmap.GetBitmapBits(dwCount, lpBits);}
	DWORD SetBitmapBits(DWORD dwCount, const void* lpBits) { return m_bitmap.SetBitmapBits(dwCount, lpBits);}

	CPoint ValueToPoint(const DPOINT &point)
	{
		return CPoint(ROUND(m_rect.left + (point.x - m_dptMin.x) / (m_dptMax.x - m_dptMin.x) * m_rect.Width()),
					  ROUND(m_rect.bottom - (point.y - m_dptMin.y) / (m_dptMax.y - m_dptMin.y) * m_rect.Height()));
	}

	CPoint ValueToPoint(const double &x, const double &y)
	{
		return CPoint(ROUND(m_rect.left + (x - m_dptMin.x) / (m_dptMax.x - m_dptMin.x) * m_rect.Width()),
					ROUND(m_rect.bottom - (y - m_dptMin.y) / (m_dptMax.y - m_dptMin.y) * m_rect.Height()));
	}

	Gdiplus::Point ValueToGdiplusPoint(const double &x, const double &y)
	{
		return Gdiplus::Point(ROUND(m_rect.left + (x - m_dptMin.x) / (m_dptMax.x - m_dptMin.x) * m_rect.Width()),
			ROUND(m_rect.bottom - (y - m_dptMin.y) / (m_dptMax.y - m_dptMin.y) * m_rect.Height()));
	}

	DPOINT PointToValue(const CPoint &point)
	{
		return CDPoint((m_dptMin.x + (point.x - m_rect.left) / (double)m_rect.Width() * (m_dptMax.x - m_dptMin.x)),
		               (m_dptMin.y - (point.y - m_rect.bottom) / (double)m_rect.Height() * (m_dptMax.y - m_dptMin.y)));
	}

	void SetCoordMax(const DPOINT &point){m_dptMax = point;}
	void SetCoordMax(double x, double y){m_dptMax.x = x;m_dptMax.y = y;}
	void SetCoordMin(const DPOINT &point){m_dptMin = point;}
	void SetCoordMin(double x, double y){m_dptMin.x = x;m_dptMin.y = y;}
	void SetCoord(const DPOINT &pointMin, const DPOINT &pointMax){m_dptMin = pointMin;m_dptMax = pointMax;}
	void SetCoord(double xMin, double yMin, double xMax, double yMax)
	{m_dptMin.x = xMin;m_dptMin.y = yMin;m_dptMax.x = xMax;m_dptMax.y = yMax;}

	CPoint TransMousePt(CPoint pt) {pt-=m_ptZeroOnClient; return pt;}

	int DrawColorText(const CString& str, LPRECT lpRect, UINT nFormat, COLORREF crText, CFont* font=NULL)
	{
		int nRet;
		COLORREF crOld = SetTextColor(crText);
		if (NULL == font)
			nRet = DrawTextBase(str, lpRect, nFormat);
		else
			nRet = DrawFontText(str, lpRect, nFormat, font);
		SetTextColor(crOld);
		return nRet;
	}

	int DrawFontText(const CString& str, LPRECT lpRect, UINT nFormat, CFont* font)
	{
		CFont* fontOld = SelectObject(font);
		int nRet = DrawTextBase(str, lpRect, nFormat);
		SelectObject(fontOld);
		return nRet;
	}

	int DrawTextBase(const CString& str, LPRECT lpRect, UINT nFormat)
	{
		int nRet;
		if ((nFormat & DT_BOTTOM) && !(nFormat & DT_SINGLELINE))
		{
			CRect rect(lpRect);
			DrawText(str, &rect, DT_LEFT | DT_WORDBREAK | DT_CALCRECT | DT_EDITCONTROL);
			rect.SetRect(lpRect->left, lpRect->bottom-rect.bottom, lpRect->right, lpRect->bottom);
			nRet = DrawText(str, rect, nFormat);
		}
		else
			nRet = DrawText(str, lpRect, nFormat);
		return nRet;
	}

	void DrawColorLine(POINT ptStart, POINT ptEnd, int nPenStyle, int nPenThin, COLORREF crPenColor)
	{
		CPen pen(nPenStyle, nPenThin, crPenColor);
		CPen* ppenOld = SelectObject(&pen);
		MoveTo(ptStart);
		LineTo(ptEnd);
		SelectObject(ppenOld);
	}

	void DrawLine(POINT ptStart, POINT ptEnd)
	{
		MoveTo(ptStart);
		LineTo(ptEnd);
	}

	void DrawLine(int nStartX, int nStartY, int nEndX, int nEndY)
	{
		MoveTo(nStartX, nStartY);
		LineTo(nEndX, nEndY);
	}

	void DrawValueLine(double dStartX, double dStartY, double dEndX, double dEndY)
	{
		MoveTo(ValueToPoint(dStartX, dStartY));
		LineTo(ValueToPoint(dEndX, dEndY));
	}

	void DrawValueColorLine(double dStartX, double dStartY, double dEndX, double dEndY, int nPenStyle, int nPenThin, COLORREF crPenColor)
	{
		CPen pen(nPenStyle, nPenThin, crPenColor);
		CPen* ppenOld = SelectObject(&pen);
		DrawValueLine(dStartX, dStartY, dEndX, dEndY);
		SelectObject(ppenOld);
	}

	void MoveToValue(int nX, int nY)
	{
		MoveTo(ValueToPoint(nX, nY));
	}

	void LineToValue(int nX, int nY)
	{
		LineTo(ValueToPoint(nX, nY));
	}

	void EllipseEx(int x, int y, int nPenThin, COLORREF crPenColor, COLORREF crBrush, int nRadiusSize)
	{
		CPen pen(PS_SOLID, nPenThin, crPenColor);
		CBrush brush(crBrush);
		CPen* ppenOld = SelectObject(&pen);
		CBrush* pbrushOld = SelectObject(&brush);
		if (0xffffffff == crPenColor) SelectStockObject(NULL_PEN);
		if (0xffffffff == crBrush) SelectStockObject(NULL_BRUSH);

		Ellipse(x-nRadiusSize, y-nRadiusSize, x+nRadiusSize, y+nRadiusSize);
		SelectObject(pbrushOld);
		SelectObject(ppenOld);
	}

	void EllipseValueEx(int x, int y, int nPenThin, COLORREF crPenColor, COLORREF crBrush, int nRadiusSize)
	{
		CPoint pt = ValueToPoint(x, y);
		EllipseEx(pt.x, pt.y, nPenThin, crPenColor, crBrush, nRadiusSize);
	}

	void EllipseValue(int x, int y, int nRadiusSize)
	{
		CPoint pt = ValueToPoint(x, y);
		Ellipse(pt.x-nRadiusSize, pt.y-nRadiusSize, pt.x+nRadiusSize, pt.y+nRadiusSize);
	}

	void RectangleValue(int x, int y, int nRadiusSize)
	{
		CPoint pt = ValueToPoint(x, y);
		Rectangle(pt.x-nRadiusSize, pt.y-nRadiusSize, pt.x+nRadiusSize, pt.y+nRadiusSize);
	}

	void RectangleValueEx(int x, int y, int nPenThin, COLORREF crPenColor, COLORREF crBrush, int nRadiusSize)
	{
		CPoint pt = ValueToPoint(x, y);
		RectangleEx(pt.x, pt.y, nPenThin, crPenColor, crBrush, nRadiusSize);
	}

	void RectangleEx(int x, int y, int nPenThin, COLORREF crPenColor, COLORREF crBrush, int nRadiusSize)
	{
		CPen pen(PS_SOLID, nPenThin, crPenColor);
		CBrush brush(crBrush);
		CPen* ppenOld = SelectObject(&pen);
		CBrush* pbrushOld = SelectObject(&brush);
		if (0xffffffff == crPenColor) SelectStockObject(NULL_PEN);
		if (0xffffffff == crBrush) SelectStockObject(NULL_BRUSH);
		
		Rectangle(x-nRadiusSize, y-nRadiusSize, x+nRadiusSize, y+nRadiusSize);
		SelectObject(pbrushOld);
		SelectObject(ppenOld);
	}

	void RectangleColor(LPCRECT lpRect, int nPenStyle, int nPenThin, COLORREF crPenColor, COLORREF crBrush)
	{
		CPen pen(nPenStyle, nPenThin, crPenColor);
		CBrush brush(crBrush);
		CPen* ppenOld = SelectObject(&pen);
		CBrush* pbrushOld = SelectObject(&brush);
		if (0xffffffff == crPenColor) SelectStockObject(NULL_PEN);
		if (0xffffffff == crBrush) SelectStockObject(NULL_BRUSH);

		Rectangle(lpRect);

		SelectObject(pbrushOld);
		SelectObject(ppenOld);
	}

	void CrossMarkValue(int x, int y, int nRadiusSize)
	{
		CPoint pt = ValueToPoint(x, y);
		CrossMark(pt.x, pt.y, nRadiusSize);
	}

	void CrossMarkEx(int x, int y, int nPenThin, COLORREF crPenColor, int nRadiusSize)
	{
		CPen pen(PS_SOLID, nPenThin, crPenColor);
		CPen* ppenOld = SelectObject(&pen);
		CrossMark(x, y, nRadiusSize);

		SelectObject(ppenOld);
	}

	void CrossMark(int x, int y, int nRadiusSize)
	{
		DrawLine(x-nRadiusSize, y-nRadiusSize, x+nRadiusSize, y+nRadiusSize);
		DrawLine(x-nRadiusSize, y+nRadiusSize, x+nRadiusSize, y-nRadiusSize);
	}

	void CrossMarkValueEx(int x, int y, int nPenThin, COLORREF crPenColor, int nRadiusSize)
	{
		CPoint pt = ValueToPoint(x, y);
		CrossMarkEx(pt.x, pt.y, nPenThin, crPenColor, nRadiusSize);
	}

	void FillRectColor(LPRECT lpRect, COLORREF crColor)
	{
		CBrush brush(crColor);
		CBrush* pbrushOld = SelectObject(&brush);
		FillRect(lpRect, &brush);
		SelectObject(pbrushOld);
	}

	void SetKeepBorderSize(int nSize) {m_nKeepBorderSize = nSize;}


	
private:
    CBitmap  m_bitmap;      // Offscreen bitmap
    CBitmap* m_pOldBitmap;  // bitmap originally found in CMemDCEx
    CDC*     m_pDC;         // Saves CDC passed in constructor
    BOOL     m_bMemDC;      // TRUE if CDC really is a Memory DC.
	CWnd*    m_pWnd;
	CDPoint  m_dptMin;
	CDPoint  m_dptMax;
	LPVOID	 m_bmBits;
	BOOL	 m_bAutoBltBack;
	int		 m_nKeepBorderSize;
	CPoint	 m_ptZeroOnClient;
};

template<class DATA_TYPE>
class CUndoQueue
{
public:
	CUndoQueue() {
		m_bIntied = FALSE;
		m_nMaxHistory = 66;
		m_pwndUndoCtrl = NULL;
		m_pwndRedoCtrl = NULL;
		m_pwndMsg = NULL;
		m_data = NULL;
		m_nCurQueSel = 0;
		m_nCurQueID = 0;
		m_nDoCount = 0;
	}
	
	~CUndoQueue() {
		RemoveAllQueue();
	}

	void InitialQueue(DATA_TYPE *data, BOOL bIsAutoData=TRUE)
	{
		if (m_bIntied) return;
		m_bIntied = TRUE;
		if (bIsAutoData) m_data = data;
		if (!m_dataList.IsEmpty()) return;

		AddTailQueue(data, FALSE);
	}
	
	void InitialUI(CWnd* pwndUndoCtrl = NULL, 
		CWnd* pwndRedoCtrl = NULL, 
		CWnd* pwndMsg = NULL
		)
	{
		m_pwndUndoCtrl = pwndUndoCtrl;
		m_pwndRedoCtrl = pwndRedoCtrl;
		m_pwndMsg = pwndMsg;
		
		CString strMsg;
		strMsg.Format("%d", m_nCurQueID);
		if (m_pwndMsg) m_pwndMsg->SetWindowText(strMsg);
		SetQueBtn();
	}

	void UninitialUI()
	{
		m_pwndUndoCtrl = NULL;
		m_pwndRedoCtrl = NULL;
		m_pwndMsg = NULL;
	}

	void RefreshUI()
	{
		CString strMsg;
		strMsg.Format("%d", m_nCurQueID);
		if (m_pwndMsg) m_pwndMsg->SetWindowText(strMsg);
		SetQueBtn();
	}

	void AddQueue(IN DATA_TYPE *dataCur=NULL, BOOL bRedraw=TRUE)
	{
		DATA_TYPE *data;
		
		if (NULL != dataCur)
			data = dataCur;
		else if (NULL != m_data)
			data = m_data;
		else return;
		
		int nCount = m_dataList.GetCount();
		for (int i = m_nCurQueSel+1; i < nCount; i++)
		{
			RemoveTailQueue();
		}
		AddTailQueue(data, bRedraw);
		
		m_nCurQueSel = m_dataList.GetCount()-1;
		if (bRedraw) SetQueBtn();
	}

	BOOL GetUndo(DATA_TYPE **data)
	{
		if (m_nCurQueSel > 0)
		{
			m_nCurQueSel -= 1;
			
			CDataBase *dataBase = (CDataBase*)m_dataList.GetAt(m_dataList.FindIndex(m_nCurQueSel));
			*data = &dataBase->m_data;
			if (NULL != m_data) RestoreData(&dataBase->m_data, m_data);
			m_nCurQueID = dataBase->m_nID;
			
			if (m_pwndMsg)
			{
				CString strMsg;
				strMsg.Format("%d", m_nCurQueID);
				m_pwndMsg->SetWindowText(strMsg);
			}
			SetQueBtn();
			return TRUE;
		}
		return FALSE;
	}

	BOOL GetRedo(DATA_TYPE **data)
	{
		if (m_nCurQueSel < m_dataList.GetCount()-1)
		{
			m_nCurQueSel += 1;
			
			CDataBase *dataBase = (CDataBase*)m_dataList.GetAt(m_dataList.FindIndex(m_nCurQueSel));
			*data = &dataBase->m_data;
			if (NULL != m_data) RestoreData(&dataBase->m_data, m_data);
			m_nCurQueID = dataBase->m_nID;
			
			if (m_pwndMsg)
			{
				CString strMsg;
				strMsg.Format("%d", m_nCurQueID);
				m_pwndMsg->SetWindowText(strMsg);
			}
			SetQueBtn();
			return TRUE;
		}
		return FALSE;
	}

	void ResetQueueCount()
	{
		POSITION pos;
		CDataBase *dataBase;
		int i;
		for (i = m_dataList.GetCount()-1; i >= 0; i--)
		{
			pos = m_dataList.FindIndex(i);
			dataBase = (CDataBase*)m_dataList.GetAt(pos);
			if (i == m_nCurQueSel)
			{
				m_nCurQueID = dataBase->m_nID = 0;
				continue;
			}
			m_dataList.RemoveAt(pos);
			free(dataBase);
		}
		m_nCurQueSel = 0;
		m_nDoCount = 1;

		if (m_pwndMsg)
		{
			CString strMsg;
			strMsg.Format("%d", m_nCurQueID);
			m_pwndMsg->SetWindowText(strMsg);
		}
		SetQueBtn();
	}
	
	class CDataBase
	{
	public:
		DATA_TYPE m_data;
		int m_nID;
	};

protected:
	CPtrList m_dataList;
	BOOL m_bIntied;
	int m_nCurQueSel;
	int m_nCurQueID;
	INT m_nDoCount;
	INT m_nMaxHistory;
	CWnd* m_pwndUndoCtrl;
	CWnd* m_pwndRedoCtrl;
	CWnd* m_pwndMsg;
	DATA_TYPE* m_data;

	void BackupData(IN DATA_TYPE *dataCur, OUT DATA_TYPE *data){memcpy(data, dataCur, sizeof(DATA_TYPE));}
	void RestoreData(IN DATA_TYPE *data, OUT DATA_TYPE *dataCur){memcpy(dataCur, data, sizeof(DATA_TYPE));}
	void AddTailQueue(IN DATA_TYPE *dataCur, BOOL bRedraw=TRUE)
	{
		CDataBase *dataBase = new CDataBase;
		
		BackupData(dataCur, &dataBase->m_data);
		dataBase->m_nID = m_nCurQueID = m_nDoCount;
		m_dataList.AddTail(dataBase);
		m_nDoCount++;
		if (m_dataList.GetCount() > m_nMaxHistory) RemoveHeadQueue();
		
		CString strMsg;
		strMsg.Format("%d", m_nCurQueID);
		if (bRedraw && m_pwndMsg) m_pwndMsg->SetWindowText(strMsg);
	}
	void RemoveHeadQueue()
	{
		CDataBase *dataBase;
		
		dataBase = (CDataBase*) m_dataList.GetHead();
		m_dataList.RemoveHead();
		free(dataBase);
	}
	void RemoveTailQueue()
	{
		CDataBase *dataBase;
		
		dataBase = (CDataBase*) m_dataList.GetTail();
		m_dataList.RemoveTail();
		free(dataBase);
	}
	void RemoveAllQueue()
	{
		int i, nCount;
		CDataBase *dataBase;
		
		nCount = m_dataList.GetCount();
		for (i = 0; i < nCount; i++)
		{
			dataBase = (CDataBase*)m_dataList.GetTail();
			delete dataBase;
			m_dataList.RemoveTail();
		}
		
	}
	void SetQueBtn()
	{
		// History Control
		if (m_pwndUndoCtrl)
		{
			if (m_nCurQueSel == 0) m_pwndUndoCtrl->EnableWindow(FALSE);
			else m_pwndUndoCtrl->EnableWindow(TRUE);
		}
		if (m_pwndRedoCtrl)
		{
			if (m_nCurQueSel == m_dataList.GetCount()-1 || m_dataList.IsEmpty()) m_pwndRedoCtrl->EnableWindow(FALSE);
			else m_pwndRedoCtrl->EnableWindow(TRUE);
		}
	}
};

class K6Progress
{
public:
	K6Progress();
	~K6Progress();

	void Open(DWORD baud);
	void SetStatus(LPCTSTR text);
	void SetTotal(DWORD total);
	void Update(DWORD done);
	void StartItems(DWORD total, LPCTSTR title);
	void UpdateItems(DWORD done, LPCTSTR title);
	void Close();

private:
	void Pump();

	HWND m_hWnd, m_hLabel, m_hBar, m_hParent;
	DWORD m_total, m_bytesPerSec, m_start, m_lastTick;
};

typedef struct _COLOR_HSI
{
	double dHue;
	double dSat;
	double dInt;
} COLORHSI;
typedef void (*ColorCalc)(IN COLORHSI*, OUT COLORHSI*, double, double, int, int);
BOOL ExtractResource(IN int nSourceID, IN LPCTSTR lpResourceType, IN LPCTSTR lpFileName);
void TeraTermControl(BOOL bWantConnectTT, int nPort);
void HSI2RGB(double Hue, double Saturation, double Intensity, double &r, double &g, double &b);
void RGB2HSI(unsigned int r, unsigned int g, unsigned int b, double &Hue, double &Saturation, double &Intensity);
void YCC2RGB(COLORYUV* yuvIn, COLORRGB* rgbOut, double* pdMatrix, BOOL bLimit);

void TransRGB2YUV(OUT int &nY, OUT int &nU, OUT int &nV, IN int nR, IN int nG, IN int nB);
