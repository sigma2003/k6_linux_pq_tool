#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "SpinButtonCtrlEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSpinButtonCtrlEx

CSpinButtonCtrlEx::CSpinButtonCtrlEx()
{

}

CSpinButtonCtrlEx::~CSpinButtonCtrlEx()
{
}


BEGIN_MESSAGE_MAP(CSpinButtonCtrlEx, CSpinButtonCtrl)
	//{{AFX_MSG_MAP(CSpinButtonCtrlEx)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSpinButtonCtrlEx message handlers

void CSpinButtonCtrlEx::OnLButtonDown(UINT nFlags, CPoint point) 
{
	::PostMessage(GetParent()->GetSafeHwnd(), UWM_SPIN_MOUSE_EVENT, GetDlgCtrlID(), WM_LBUTTONDOWN);

	CSpinButtonCtrl::OnLButtonDown(nFlags, point);
}

void CSpinButtonCtrlEx::OnLButtonUp(UINT nFlags, CPoint point) 
{
	::PostMessage(GetParent()->GetSafeHwnd(), UWM_SPIN_MOUSE_EVENT, GetDlgCtrlID(), WM_LBUTTONUP);
	
	CSpinButtonCtrl::OnLButtonUp(nFlags, point);
}
