#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "RichButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRichButton

CRichButton::CRichButton()
{
// 	m_cr3DHighLight = ::GetSysColor(COLOR_3DHIGHLIGHT);
// 	m_cr3DLight = ::GetSysColor(COLOR_3DLIGHT);
// 	m_cr3DDkShadow = ::GetSysColor(COLOR_3DDKSHADOW);
// 	m_cr3DShadow = ::GetSysColor(COLOR_3DSHADOW);
// 	m_cr3DFace = ::GetSysColor(COLOR_3DFACE);

	m_cr3DHighLight = RGB(255,240,240);
	m_cr3DLight = RGB(255,224,224);
	m_cr3DDkShadow = RGB(144,96,96);
	m_cr3DShadow = RGB(192,128,128);
	m_cr3DFace = RGB(255,192,192);
}

CRichButton::~CRichButton()
{
}


BEGIN_MESSAGE_MAP(CRichButton, CButton)
	//{{AFX_MSG_MAP(CRichButton)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRichButton message handlers

void CRichButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);

	CString strText;
	GetWindowText(strText);
	CSize Extent = pDC->GetTextExtent(strText);
 	
 	UINT state = lpDrawItemStruct->itemState;
 	CRect focusRect, btnRect, btnRectIn, btnRectInP;
 	focusRect.CopyRect(&lpDrawItemStruct->rcItem);
 	btnRect.CopyRect(&lpDrawItemStruct->rcItem);
	btnRectIn.CopyRect(&lpDrawItemStruct->rcItem);
	btnRectInP.CopyRect(&lpDrawItemStruct->rcItem);

 	focusRect.left += 4;
 	focusRect.right -= 4;
 	focusRect.top += 4;
 	focusRect.bottom -= 4;

 	btnRectIn.left += 1;
 	btnRectIn.right -= 1;
 	btnRectIn.top += 1;
 	btnRectIn.bottom -= 1;

	btnRectInP.left += 2;
	btnRectInP.right -= 2;
	btnRectInP.top += 2;
	btnRectInP.bottom -= 2;

 	const int bufSize = 512;
 	TCHAR buffer[bufSize];
 	GetWindowText(buffer, bufSize);

	CBrush br(m_cr3DFace);
	pDC->FillRect(btnRect, &br);

	pDC->Draw3dRect(btnRect, m_cr3DHighLight, m_cr3DDkShadow);
	pDC->Draw3dRect(btnRectIn, m_cr3DLight, m_cr3DShadow);

 	if (state & ODS_FOCUS)
	{
		pDC->Draw3dRect(btnRect, RGB(0,0,0), RGB(0,0,0));
 		if (state & ODS_SELECTED)
		{
			pDC->Draw3dRect(btnRectIn, m_cr3DShadow, m_cr3DShadow);
 		}
		else
		{
			pDC->Draw3dRect(btnRectIn, m_cr3DHighLight, m_cr3DDkShadow);
			pDC->Draw3dRect(btnRectInP, m_cr3DLight, m_cr3DShadow);
		}
		pDC->DrawFocusRect(focusRect);
 	}
 	else if (state & ODS_DISABLED)
	{
 	}

	pDC->SetBkMode(TRANSPARENT);
	if (state & ODS_DISABLED)
	{
		CPoint pt = CPoint((btnRect.right-Extent.cx)/2, (btnRect.bottom-Extent.cy)/2);
		pDC->DrawState(pt, Extent, strText, DSS_DISABLED, TRUE, 0, (HBRUSH)NULL);
//		pDC->SetTextColor(::GetSysColor(COLOR_GRAYTEXT));
//		pDC->DrawText(strText, btnRect,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}
	else
	{
		pDC->SetTextColor(::GetSysColor(COLOR_BTNTEXT));
		pDC->DrawText(strText, btnRect,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

 } 	

/* 	
BOOL CRichButton::Attach(const UINT nID, CWnd* pParent)
{ 
	ModifyStyle(0,BS_OWNERDRAW,0);
	m_nID = nID;

	if (!SubclassDlgItem(nID, pParent))
	 	return FALSE;

 	return TRUE;
}
*/