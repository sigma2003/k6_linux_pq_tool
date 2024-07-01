// ComboBoxH.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ComboBoxH.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CComboBoxH

CComboBoxH::CComboBoxH()
{
	m_bDroped = FALSE;
}

CComboBoxH::~CComboBoxH()
{
}


BEGIN_MESSAGE_MAP(CComboBoxH, CComboBox)
	//{{AFX_MSG_MAP(CComboBoxH)
	ON_CONTROL_REFLECT(CBN_DROPDOWN, OnDropdown)
	ON_CONTROL_REFLECT(CBN_CLOSEUP, OnCloseup)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboBoxH message handlers

BOOL CComboBoxH::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && !m_bDroped)
	{
		switch (pMsg->wParam)   
		{ 
		case VK_UP:
			pMsg->wParam = VK_DOWN;
			break;
		case VK_DOWN:
			pMsg->wParam = VK_UP;
			break;
		}
	}
	return CComboBox::PreTranslateMessage(pMsg);
}

void CComboBoxH::OnDropdown() 
{
	m_bDroped = TRUE;
	
}

void CComboBoxH::OnCloseup() 
{
	m_bDroped = FALSE;
	
}
