// EditH.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "EditH.h"
#include "RegisterDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEditH

CEditH::CEditH()
{
}

CEditH::~CEditH()
{
}


BEGIN_MESSAGE_MAP(CEditH, CEdit)
	//{{AFX_MSG_MAP(CEditH)
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEditH message handlers

void CEditH::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	int nClickLine = LineFromChar(LineIndex());
	TRACE("LineIndex = %d\n", nClickLine);

	TCHAR szBuffer[256] = "";
	*((WORD*)szBuffer) = 256;
	if (GetLine(nClickLine, szBuffer))
	{
		ParseCmd(szBuffer);
	}
	return;
	CEdit::OnLButtonDblClk(nFlags, point);
}

void CEditH::ParseCmd(LPCTSTR pCmdStr)
{
	TRACE("%s\n", pCmdStr);
	int nStrLen = strlen(pCmdStr);
	TCHAR szAddress[32], szValue[32];
	TCHAR szCmd[256];


	if (strstr(pCmdStr, "(R)") != 0)
	{
		if (19 == nStrLen)
		{
			sscanf(pCmdStr, "(R)%s %s", szAddress, szValue);
			szAddress[10] = 0;
			sprintf(szCmd, "byte %s", szAddress);
			((CRegisterDlg*)GetParent())->AddCmdFromEdit(szCmd);
		}
		else if (25 == nStrLen)
		{
			sscanf(pCmdStr, "(R)%s %s", szAddress, szValue);
			szAddress[10] = 0;
			sprintf(szCmd, "word %s", szAddress);
			((CRegisterDlg*)GetParent())->AddCmdFromEdit(szCmd);
		}
	}
	else if (strstr(pCmdStr, "(W)") != 0)
	{
		if (19 == nStrLen)
		{
			sscanf(pCmdStr, "(W)%s %s", szAddress, szValue);
			szAddress[10] = 0;
			sprintf(szCmd, "byte %s %s", szAddress, szValue);
			((CRegisterDlg*)GetParent())->AddCmdFromEdit(szCmd);
		}
		else if (25 == nStrLen)
		{
			sscanf(pCmdStr, "(W)%s %s", szAddress, szValue);
			szAddress[10] = 0;
			sprintf(szCmd, "word %s %s", szAddress, szValue);
			((CRegisterDlg*)GetParent())->AddCmdFromEdit(szCmd);
		}
	}
}
