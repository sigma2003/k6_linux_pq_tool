
/*
*SPDX-FileContributor:  CTitleTree implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "TitleTree.h"
#include "mainfrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMainFrame *g_pMainFrame;
extern CFrmConnect* g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CTitleTree

IMPLEMENT_DYNCREATE(CTitleTree, CTreeView)

CTitleTree::CTitleTree()
{
	m_dwDefaultStyle |= TVS_SHOWSELALWAYS;
	m_bPreventSelChange = FALSE;
}

CTitleTree::~CTitleTree()
{

}


BEGIN_MESSAGE_MAP(CTitleTree, CTreeView)
	//{{AFX_MSG_MAP(CTitleTree)
	ON_NOTIFY_REFLECT(TVN_SELCHANGED, OnSelchanged)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTitleTree drawing

void CTitleTree::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CTitleTree diagnostics

#ifdef _DEBUG
void CTitleTree::AssertValid() const
{
	CTreeView::AssertValid();
}

void CTitleTree::Dump(CDumpContext& dc) const
{
	CTreeView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTitleTree message handlers

void CTitleTree::OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (m_bPreventSelChange) return;

	UINT i;
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	CTreeCtrl& pTree = (CTreeCtrl&)GetTreeCtrl();

	char szCurItemName[64];
	HTREEITEM hitem = pTree.GetSelectedItem();
	strcpy(szCurItemName, pTree.GetItemText(hitem));

	if (g_bThreadRunning) 
	{
		hitem = pTree.GetFirstVisibleItem();
		for (i = 0; i < pTree.GetCount(); i++)
		{
			if (i == g_nCurTab)
			{
				pTree.SelectItem(hitem);
				break;
			}
			hitem = pTree.GetNextVisibleItem(hitem);
		}
		return;
	}

#ifdef CUSTOMER
	if (g_bLockPageBeforeConnect) 
	{
		int nDlgID = 0;
		for (i = 0; i < TOTAL_PAGES; i++)
		{
			if (strcmp(g_pszDlgTitle[i], szCurItemName) == 0)
				nDlgID = i;
		}
		if (nDlgID != DLG_SETUP && nDlgID != DLG_GAMMA && nDlgID != DLG_PANEL_SET)
		{
			hitem = pTree.GetFirstVisibleItem();
			for (i = 0; i < pTree.GetCount(); i++)
			{
				if (i == g_nCurTab)
				{
					pTree.SelectItem(hitem);
					break;
				}
				hitem = pTree.GetNextVisibleItem(hitem);
			}
			AfxMessageBox("Please Connect TV!");
			return;
		}
	}
#endif

	int nNewSelDlgID = -1;

	for (i = 0; i < TOTAL_PAGES; i++)
	{
		if (g_bDlgShow[i] && strcmp(g_pszDlgTitle[i], pTree.GetItemText(pNMTreeView->itemNew.hItem)) == 0)
		{
			if (i == g_nCurDlgID) return;
			nNewSelDlgID = i;
			break;
		}
	}
	g_pDlg[g_nCurDlgID]->ShowWindow(SW_HIDE);
	g_pDlg[g_nCurDlgID]->DestroyWindow();
	if (nNewSelDlgID >= 0)
	{
#ifdef _DEBUG
		LARGE_INTEGER litmp, litmpstart;
		QueryPerformanceCounter(&litmpstart);
#endif
		g_pMainFrame->m_pwndView->SetScrollPos(SB_HORZ, 0, FALSE);
		g_pMainFrame->m_pwndView->SetScrollPos(SB_VERT, 0, FALSE);
		if (!g_pDlg[nNewSelDlgID]->Create(g_nDlgID[nNewSelDlgID], g_pMainFrame->m_pwndView))
		{
			TCHAR szBuf[256];
			sprintf_s(szBuf, "Dialog %s was not created", g_pszDlgTitle[nNewSelDlgID]);
			AfxMessageBox(szBuf);
			return;
		}
#ifdef _DEBUG
		QueryPerformanceCounter(&litmp);
		TRACE("Dlg %s Time = %d\n", g_pszDlgTitle[nNewSelDlgID], litmp.QuadPart - litmpstart.QuadPart);
#endif
		g_pDlg[nNewSelDlgID]->EnableWindow(TRUE);

		g_pDlg[nNewSelDlgID]->ShowWindow(SW_SHOW);
		g_nCurDlgID = nNewSelDlgID;
		SetDlgViewSize();
		
		hitem = pTree.GetFirstVisibleItem();
		for (UINT j = 0; j < pTree.GetCount(); j++)
		{
			if (strcmp(szCurItemName, pTree.GetItemText(hitem)) == 0)
			{
				g_nCurTab = j;
				break;
			}
			hitem = pTree.GetNextVisibleItem(hitem);
		}
	}
	
	SetFocus();
	
	*pResult = 0;
}

void CTitleTree::SetDlgViewSize()
{
	CSize sizeTotal;
	CRect rect;

	g_pDlg[g_nCurDlgID]->GetClientRect(&rect);
	// TODO: calculate the total size of this view
	sizeTotal.cx = rect.Width();
	sizeTotal.cy = rect.Height();
	g_pMainFrame->m_pwndView->SetScrollSizes(MM_TEXT, sizeTotal);
}

BOOL CTitleTree::GetCurID(UINT &nID)
{
	CTreeCtrl& pTree = (CTreeCtrl&)GetTreeCtrl();
	int i;
	char szItemName[64];
	BOOL bFind = FALSE;

	HTREEITEM hitem = pTree.GetSelectedItem();

	strcpy(szItemName, pTree.GetItemText(hitem));
	for (i = 0; i < TOTAL_PAGES; i++)
	{
		if (strcmp(g_pszDlgTitle[i], szItemName) == 0)
		{
			bFind = TRUE;
			nID = i;
			break;
		}
	}

	return bFind;
}

BOOL CTitleTree::SetIDPage(UINT nID)
{
	CTreeCtrl& pTree = (CTreeCtrl&)GetTreeCtrl();
	UINT i;

	char szItemName[64];
	BOOL bFind = FALSE;

	g_pDlg[g_nCurDlgID]->DestroyWindow();

	HTREEITEM hitem = pTree.GetFirstVisibleItem();
	for (i = 0; i < pTree.GetCount(); i++)
	{
		strcpy(szItemName, pTree.GetItemText(hitem));
		if (strcmp(g_pszDlgTitle[nID], szItemName) == 0)
		{
			bFind = TRUE;
			g_nCurTab = i;
			g_pMainFrame->m_pwndView->SetScrollPos(SB_HORZ, 0, FALSE);
			g_pMainFrame->m_pwndView->SetScrollPos(SB_VERT, 0, FALSE);
			if (!g_pDlg[nID]->Create(g_nDlgID[nID], g_pMainFrame->m_pwndView))
			{
				TCHAR szBuf[256];
				sprintf_s(szBuf, "Dialog %s was not created", g_pszDlgTitle[nID]);
				AfxMessageBox(szBuf);
				return FALSE;
			}
			g_pDlg[nID]->EnableWindow(TRUE);
			g_pDlg[nID]->ShowWindow(SW_SHOW);
			g_nCurDlgID = nID;
			SetDlgViewSize();
			break;
		}
		hitem = pTree.GetNextVisibleItem(hitem);
	}
	if (!bFind)
	{
		g_nCurTab = 0;
		g_pMainFrame->m_pwndView->SetScrollPos(SB_HORZ, 0, FALSE);
		g_pMainFrame->m_pwndView->SetScrollPos(SB_VERT, 0, FALSE);
		if (!g_pDlg[DLG_SETUP]->Create(g_nDlgID[DLG_SETUP], g_pMainFrame->m_pwndView))
		{
			TCHAR szBuf[256];
			sprintf_s(szBuf, "Dialog %s was not created", g_pszDlgTitle[DLG_SETUP]);
			AfxMessageBox(szBuf);
			return FALSE;
		}
	}
	pTree.SelectItem(hitem);

	return bFind;
}

void CTitleTree::AddAllItems(CWnd* pWnd, int nActiveDlgID) 
{
	char szBuf[256]="";
	CTreeCtrl& pTree = (CTreeCtrl&)GetTreeCtrl();
	BOOL bInsertItemOK[TOTAL_PAGES];
	memset(bInsertItemOK, 0, sizeof(bInsertItemOK));

	int nIndex = 0;
	m_bPreventSelChange = TRUE;
	while (nIndex < TOTAL_PAGES)
	{
		if (g_bDlgShow[nIndex] && !bInsertItemOK[nIndex])
		{
			if (pTree.InsertItem(g_pszDlgTitle[nIndex], 0, 0, 0, 0) == NULL)
			{
				sprintf_s(szBuf, "InsertItem %s failed", g_pszDlgTitle[nIndex]);
				AfxMessageBox(szBuf);
				continue;
			}
			bInsertItemOK[nIndex] = TRUE;
		}

		nIndex++;
	}


#ifdef _DEBUG
	LARGE_INTEGER litmp, litmpstart;
	QueryPerformanceCounter(&litmpstart);
#endif
	g_pMainFrame->m_pwndView->SetScrollPos(SB_HORZ, 0, FALSE);
	g_pMainFrame->m_pwndView->SetScrollPos(SB_VERT, 0, FALSE);
	if (!::IsWindow(g_pDlg[nActiveDlgID]->GetSafeHwnd()) && !g_pDlg[nActiveDlgID]->Create(g_nDlgID[nActiveDlgID], pWnd))
	{
		sprintf_s(szBuf, "Dialog %s was not created", g_pszDlgTitle[nActiveDlgID]);
		AfxMessageBox(szBuf);
		return;
	}
#ifdef _DEBUG
	QueryPerformanceCounter(&litmp);
	TRACE("Dlg %s Time = %d\n", g_pszDlgTitle[nActiveDlgID], litmp.QuadPart - litmpstart.QuadPart);
#endif
	g_pDlg[nActiveDlgID]->EnableWindow(TRUE);
	g_pDlg[nActiveDlgID]->ShowWindow(SW_SHOW);
	g_nCurDlgID = nActiveDlgID;
	SetDlgViewSize();

	char szItemName[64];
	HTREEITEM hitem = pTree.GetFirstVisibleItem();
	for (UINT i = 0; i < pTree.GetCount(); i++)
	{
		strcpy(szItemName, pTree.GetItemText(hitem));
		if (strcmp(g_pszDlgTitle[nActiveDlgID], szItemName) == 0)
		{
			pTree.SelectItem(hitem);
			break;
		}
		hitem = pTree.GetNextVisibleItem(hitem);
	}

	m_bPreventSelChange = FALSE;
}

void CTitleTree::DelAllItems(BOOL bSkipSetupPage/*=FALSE*/) 
{
	if (!(bSkipSetupPage && g_nCurDlgID == DLG_SETUP)) g_pDlg[g_nCurDlgID]->EnableWindow(FALSE);
	m_bPreventSelChange = TRUE;
	GetTreeCtrl().DeleteAllItems();
	m_bPreventSelChange = FALSE;
	GetParent()->Invalidate(FALSE);
}
