#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ListCtrlEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListCtrlEx

CListCtrlEx::CListCtrlEx()
{
	m_bEditing = FALSE;
	m_bModified = FALSE;
	m_bMaskEnable = FALSE;
	m_bMaskSubItemEditableEnable = TRUE;
	m_bIsDouble = TRUE;
	m_bEnableDelKey = FALSE;
	m_ulMask = 0xffffffff;
	m_ulMaskSubItemEditable = 0xffffffff;
	m_ulMaskSubItemEditable = 0x0;
}

CListCtrlEx::~CListCtrlEx()
{
}


BEGIN_MESSAGE_MAP(CListCtrlEx, CListCtrl)
	//{{AFX_MSG_MAP(CListCtrlEx)
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListCtrlEx message handlers

void CListCtrlEx::OnLButtonDown(UINT nFlags, CPoint point) 
{
	POSITION pos;
	BOOL bSelected = FALSE; 

	if( m_bEditing ==TRUE)
		goto defalt_session;

	pos = GetFirstSelectedItemPosition();
	if( pos )
	{
		LVHITTESTINFO testinfo;
		testinfo.pt.x = point.x; 

		testinfo.pt.y = point.y;
		testinfo.flags = LVHT_ONITEMLABEL;
		if( SubItemHitTest(&testinfo)<0 )
			goto defalt_session;
		m_nItem = testinfo.iItem;
		m_nSubItem = testinfo.iSubItem;
		while( pos )
		{
			if( m_nItem==GetNextSelectedItem(pos) )
			{
				bSelected = TRUE;
				break;
            }
		}
		if( bSelected==FALSE )
			goto defalt_session;

		if ( (((1 << m_nItem) & m_ulMask) || !m_bMaskEnable) && (((1 << m_nSubItem) & m_ulMaskSubItemEditable) || !m_bMaskSubItemEditableEnable) )
			m_bEditing = BeginEdit();
		else goto defalt_session;
		return;
    }

defalt_session:

	CListCtrl::OnLButtonDown(nFlags, point);
}

BOOL CListCtrlEx::BeginEdit() 
{
	CRect rect;
	CFont* pFont = GetParent()->GetFont();

	if( GetSubItemRect(m_nItem, m_nSubItem, LVIR_LABEL, rect)==FALSE )
		return FALSE; 

	int style =	WS_CHILD |
				WS_CLIPSIBLINGS |
				WS_EX_TOOLWINDOW |
				WS_BORDER;
	if( m_edit.Create(style, rect, this, IDC_EDIT_LIST_ITEM)==FALSE )
		return FALSE;

	m_edit.SetFont(pFont);
	CString txtItem = GetItemText( m_nItem, m_nSubItem );

	m_edit.SetWindowText( txtItem );
	m_edit.SetFocus();
	m_edit.SetSel( 0, -1 );
	m_edit.ShowWindow( SW_SHOW );

	return TRUE;
}

void CListCtrlEx::EndEdit( BOOL bValidate )
{
	if( bValidate )
	{
		CString txtItem;
		m_edit.GetWindowText( txtItem );
		m_strItemValue = txtItem;
		m_dItemValue = atof(txtItem);
		m_bModified = TRUE;
		if (m_bIsDouble) txtItem.Format("%.3lf", m_dItemValue);
		if ((GetStyle() & LVS_OWNERDATA)==0)
			SetItemText(m_nItem, m_nSubItem, txtItem);
		GetParent()->Invalidate(FALSE);
	}

	m_edit.DestroyWindow();
	m_bEditing = FALSE;
}

BOOL CListCtrlEx::PreTranslateMessage(MSG* pMsg) 
{
	if (m_bEnableDelKey)
	{
		if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_DELETE)
		{
			DeleteItem(m_nItem);
		}
	}

	return CListCtrl::PreTranslateMessage(pMsg);
}
