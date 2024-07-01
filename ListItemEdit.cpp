#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ListItemEdit.h"
#include "ListCtrlEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListItemEdit

CListItemEdit::CListItemEdit()
{
	m_bInputValid = TRUE;
}

CListItemEdit::~CListItemEdit()
{
}


BEGIN_MESSAGE_MAP(CListItemEdit, CEdit)
	//{{AFX_MSG_MAP(CListItemEdit)
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListItemEdit message handlers

BOOL CListItemEdit::PreTranslateMessage(MSG* pMsg) 
{
	if( pMsg->message==WM_KEYDOWN )
	{
		if( pMsg->wParam==13 )
			pMsg->message = WM_KILLFOCUS;
		else if( pMsg->wParam==27 )
		{
			m_bInputValid = FALSE;
			pMsg->message = WM_KILLFOCUS;
		}
	}
	
	return CEdit::PreTranslateMessage(pMsg);
}

void CListItemEdit::OnKillFocus(CWnd* pNewWnd) 
{
	CEdit::OnKillFocus(pNewWnd);
	
	CListCtrlEx *parent = (CListCtrlEx *)GetParent();
	if( parent )
		parent->EndEdit( m_bInputValid );

	m_bInputValid = TRUE;
	
}
