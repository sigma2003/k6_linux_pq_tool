/*
*SPDX-FileContributor:  implementation of the CMainFrame class
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "SetupDlg.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "RegisterDlg.h"
#include "ProgressDlg.h"
#include "DebugLogDlg.h"
#include "VirtualPanelDlg.h"

CMainFrame *g_pMainFrame;
extern CRegisterDlg *g_pRegister;
extern CProgressDlg *g_pProgressDlg;
extern CDebugLogDlg *g_pDebugLogDlg;
extern CVirtualPanelDlg *g_pVirtualPanelDlg;
/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_WM_SETFOCUS()
	ON_COMMAND(ID_TV_CONNECT, OnTvConnect)
	ON_COMMAND(ID_TV_DISCONNECT, OnTvDisconnect)
	ON_COMMAND(ID_REGISTER_RW, OnRegisterRw)
	ON_UPDATE_COMMAND_UI(ID_TERA_TERM, OnUpdateTeraTerm)
	ON_COMMAND(ID_TERA_TERM, OnTeraTerm)
	ON_WM_CLOSE()
	ON_WM_PAINT()
	ON_COMMAND(ID_DEBUG_LOG, OnDebugLog)
	ON_COMMAND(ID_FREEZE_DPY, OnFreezeDpy)
	ON_UPDATE_COMMAND_UI(ID_FREEZE_DPY, OnUpdateFreezeDpy)
	ON_MESSAGE(WM_HOTKEY,OnHotKey)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_TOOL_MODE,
	ID_INDICATOR_COM_PORT,
	ID_INDICATOR_EXETIME,
// 	ID_INDICATOR_CAPS,
// 	ID_INDICATOR_NUM,
// 	ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	g_pMainFrame = (CMainFrame *)this;
	m_pwndView = NULL;
	m_bInitial = TRUE;
	strcpy(key, "0000");

}

CMainFrame::~CMainFrame()
{

}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
/*
	// create a view to occupy the client area of the frame
	if (!m_wndView.Create(NULL, NULL, AFX_WS_DEFAULT_VIEW,
		CRect(0, 0, 0, 0), this, AFX_IDW_PANE_FIRST, NULL))
	{
		TRACE0("Failed to create view window\n");
		return -1;
	}
*/
	switch(g_dwBarStyle)
	{
	case CBRS_ALIGN_TOP:
		g_dwBarStyle = CBRS_TOP;
		break;
	case CBRS_ALIGN_BOTTOM:
		g_dwBarStyle = CBRS_BOTTOM;
		break;
	case CBRS_ALIGN_LEFT:
		g_dwBarStyle = CBRS_LEFT;
		break;
	case CBRS_ALIGN_RIGHT:
		g_dwBarStyle = CBRS_RIGHT;
		break;
	default:
		g_dwBarStyle = CBRS_TOP;
	}
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | g_dwBarStyle
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	// Hide unused button
	int i;
	UINT ntbID[] = {
						ID_EDIT_CUT
						,ID_EDIT_COPY
						,ID_EDIT_PASTE
						,ID_FILE_PRINT
						,ID_APP_ABOUT
						,ID_SCRIPT
						,ID_TERA_TERM
#ifdef CUSTOMER
						,ID_REGISTER_RW
						,ID_DEBUG_LOG
#endif
	};

	for (i = 0; i < sizeof(ntbID)/sizeof(ntbID[0]); i++)
	{
		m_wndToolBar.GetToolBarCtrl().HideButton(ntbID[i], TRUE);
	}

	this->GetMenu()->RemoveMenu(1, MF_BYPOSITION);
	// Hide Caption bar
	// this->ModifyStyle(WS_CAPTION,0);
/*
	// Hide Menu
	m_menuMain = this->GetMenu();
	this->SetMenu(NULL);
//	this->DrawMenuBar();
	this->SetMenu(m_menuMain);
//	this->DrawMenuBar();
*/
	// Show Icon
	SetIcon(AfxGetApp()->LoadIcon(IDR_MAINFRAME), FALSE);  //tubiao

	m_wndStatusBar.SetPaneText(ID_NUM_TOOL_MODE, (2363 == g_nToolMode)?"Special":"Normal");
// 	CString strCom;
// 	strCom.Format("COM%d", g_nPortSiS);
	m_wndStatusBar.SetPaneStyle(ID_NUM_COM_PORT, m_wndStatusBar.GetPaneStyle(ID_NUM_COM_PORT) | SBPS_OWNERDRAW);
	m_wndStatusBar.SetPaneText(ID_NUM_COM_PORT, "Disconnect");

	m_wndStatusBar.SetPaneStyle(ID_NUM_EXETIME, m_wndStatusBar.GetPaneStyle(ID_NUM_EXETIME) | SBPS_OWNERDRAW);
	CTime sysTime = CTime::GetCurrentTime();
	srand((unsigned)time(NULL));
	COLORREF cr = (rand()*rand())&0xffffff;
	CString strTime = "Opened on "+sysTime.Format("%H:%M:%S %Y/%m/%d");
	m_wndStatusBar.SetPaneBackgroundColor(ID_NUM_EXETIME, cr, FALSE);
	m_wndStatusBar.SetPaneTextSourceColor(ID_NUM_EXETIME, RGB(GetRValue(cr)>128?0:255, GetGValue(cr)>128?0:255, GetGValue(cr)>128?0:255), FALSE);
	m_wndStatusBar.SetPaneText(ID_NUM_EXETIME, strTime);

	// Create Dialog Items
	m_pwndTree->AddAllItems(m_pwndView, DLG_SETUP);
	CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
	pTree.SetBkColor(GetSysColor(COLOR_3DFACE));
	pTree.SelectItem(pTree.GetFirstVisibleItem());
	RegisterHotKey(this->GetSafeHwnd(), 1003, MOD_CONTROL|MOD_ALT|MOD_SHIFT, 'P');//PanelSet
	RegisterHotKey(this->GetSafeHwnd(), 1004, MOD_CONTROL|MOD_ALT|MOD_SHIFT, 'K');//Keystone
	RegisterHotKey(this->GetSafeHwnd(), 1005, MOD_CONTROL|MOD_ALT|MOD_SHIFT, 'D');//Debug
	RegisterHotKey(this->GetSafeHwnd(), 1006, MOD_CONTROL|MOD_ALT|MOD_SHIFT, 'A');//AISR
	RegisterHotKey(this->GetSafeHwnd(), 1007, MOD_CONTROL|MOD_ALT|MOD_SHIFT, 'C');//CPR
	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
	cs.lpszClass = AfxRegisterWndClass(0);
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers
void CMainFrame::OnSetFocus(CWnd* pOldWnd)
{
	// forward focus to the view window
	//m_wndView.SetFocus();
	if (m_pwndView != NULL) m_pwndView->SetFocus();
}

BOOL CMainFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	// let the view have first crack at the command
//	if (m_wndView.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
//		return TRUE;

	if (m_pwndView != NULL)
		if (m_pwndView->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
			return TRUE;

	// otherwise, do default handling
	return CFrameWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// Creat Splitter View
    if (m_wndSplitter.CreateStatic(this,1,2)==NULL) 
        return FALSE;

	if (!m_wndSplitter.CreateView(0,0,RUNTIME_CLASS(CTitleTree), CSize(100, 600), pContext))
	{   
		return FALSE;
	}

	if (!m_wndSplitter.CreateView(0,1,RUNTIME_CLASS(CChildView), CSize(400, 600), pContext))
	{   
		return FALSE;
	}

	m_pwndTree = (CTitleTree*)m_wndSplitter.GetPane(0,0);
	m_pwndView = (CChildView*)m_wndSplitter.GetPane(0,1);

	RefreshMainTitle();

	return TRUE;
//	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

void CMainFrame::RefreshConnectColor()
{
	if (!m_pwndTree || !m_pwndTree->GetSafeHwnd())
		return;

	CTreeCtrl& tree = m_pwndTree->GetTreeCtrl();

	tree.SetBkColor(g_FrmConnect.m_bTvConnect ? RGB(200, 255, 200) : GetSysColor(COLOR_3DFACE));
	tree.Invalidate();
}

void CMainFrame::OnTvConnect()
{
	int nTemp = g_nCurDlgID;
	CSetupDlg* pSetup = (CSetupDlg*)g_pDlg[DLG_SETUP];

	if (DLG_SETUP != g_nCurDlgID)
		m_pwndTree->SetIDPage(DLG_SETUP);

	pSetup->ConnectAndGetInfo();
	if (pSetup->GetSafeHwnd())
		pSetup->UpdateConnectionItem();

	m_pwndTree->SetIDPage(nTemp);
	RefreshConnectColor();
}

void CMainFrame::OnTvDisconnect()
{
	CSetupDlg* pSetup = (CSetupDlg*)g_pDlg[DLG_SETUP];

	pSetup->DisconnectTV();
	if (pSetup->GetSafeHwnd())
		pSetup->UpdateConnectionItem();
	RefreshConnectColor();
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE)
	{
		return TRUE;
	}
	else if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_RETURN)
	{
#ifndef CUSTOMER
		if (strcmp(key, "1039") == 0 || strcmp(key, "2363") == 0)
		{
			if (g_nToolMode == 1039 || g_nToolMode == 2363)
			{
				g_nToolMode = atoi(key);
			}
			m_wndStatusBar.SetPaneText(ID_NUM_TOOL_MODE, (2363 == g_nToolMode)?"Special":"Normal");
			return TRUE;
		}
#endif
	}
	else if(pMsg->message==WM_KEYDOWN)
	{
		key[0] = key[1];
		key[1] = key[2];
		key[2] = key[3];

		switch (pMsg->wParam)
		{
		case 48:
		case 96:
			key[3] = '0';
			break;
		case 49:
		case 97:
			key[3] = '1';
			break;
		case 50:
		case 98:
			key[3] = '2';
			break;
		case 51:
		case 99:
			key[3] = '3';
			break;
		case 54:
		case 102:
			key[3] = '6';
			break;
		case 57:
		case 105:
			key[3] = '9';
			break;

		default :
			strcpy(key, "0000");
		}

		if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = TRUE;
			if (g_bCursorMove) SetCursor(LoadCursor(NULL,IDC_SIZEALL));
		}
	}
	else if(pMsg->message==WM_KEYUP)
	{
		if (pMsg->wParam==VK_CONTROL) g_bCtrlDown = FALSE;
		{
			g_bCtrlDown = FALSE;
			if (g_bCursorMove) SetCursor(LoadCursor(NULL,IDC_ARROW));
		}
	}

	return CFrameWnd::PreTranslateMessage(pMsg);
}

void CMainFrame::OnRegisterRw() 
{
	g_pRegister->ShowWindow(SW_SHOW);
}


void CMainFrame::OnUpdateTeraTerm(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(g_bTTSeek);
	
}

void CMainFrame::OnTeraTerm() 
{
	g_bTTSeek = !g_bTTSeek;
}

void CMainFrame::OnClose() 
{
	if (IDYES!=AfxMessageBox("Do you want to exit?",MB_YESNO|MB_ICONQUESTION)) return;
	g_dwBarStyle = m_wndToolBar.GetBarStyle()&(CBRS_ALIGN_TOP|CBRS_ALIGN_BOTTOM|CBRS_ALIGN_LEFT|CBRS_ALIGN_RIGHT);
	UnregisterHotKey(this->GetSafeHwnd(), 1003);
	UnregisterHotKey(this->GetSafeHwnd(), 1004);
	CFrameWnd::OnClose();
}

void CMainFrame::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	if (m_bInitial)
	{

	}

	// Do not call CFrameWnd::OnPaint() for painting messages
}

BOOL CMainFrame::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	LPNMHDR pNmhdr = (LPNMHDR)lParam;

	switch (pNmhdr->code)
	{
		case NM_CUSTOMDRAW:
		{
			LPNMTVCUSTOMDRAW pCustomDraw = (LPNMTVCUSTOMDRAW)lParam;
			switch (pCustomDraw->nmcd.dwDrawStage)
			{
				case CDDS_PREPAINT:
					// Need to process this case and set pResult to CDRF_NOTIFYITEMDRAW,
					// otherwise parent will never receive CDDS_ITEMPREPAINT notification. (GGH)
					*pResult = CDRF_NOTIFYITEMDRAW;
					return true;

				case CDDS_ITEMPREPAINT:
					switch (pCustomDraw->iLevel)
					{
						// painting all 0-level items blue,
						// and all 1-level items red (GGH)
						case 0:
							if (pCustomDraw->nmcd.uItemState == (CDIS_SELECTED)) // selected
							{
								pCustomDraw->clrText = GetSysColor(COLOR_HIGHLIGHTTEXT);
								pCustomDraw->clrTextBk = GetSysColor(COLOR_HIGHLIGHT);
							}
							else if (pCustomDraw->nmcd.uItemState == (CDIS_FOCUS | CDIS_SELECTED)) // selected
							{
								pCustomDraw->clrTextBk = RGB(255, 128, 128);
							}
							break;
						case 1:
							if (pCustomDraw->nmcd.uItemState == (CDIS_FOCUS | CDIS_SELECTED)) // selected
							{
							}
							else
							{
							}
							break;
					}

					*pResult = CDRF_SKIPDEFAULT;
					return false;

			}
		}
		break;
	}
	return CFrameWnd::OnNotify(wParam, lParam, pResult);
}

void CMainFrame::OnDebugLog() 
{
	g_pDebugLogDlg->ShowWindow(SW_SHOW);
	
}

void CMainFrame::OnFreezeDpy() 
{
	FreezeInput();
}

void CMainFrame::OnUpdateFreezeDpy(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(!g_bFreezeInput);
	
}
HTREEITEM CMainFrame::FindTreeItem(HTREEITEM item,CString& strText)   
{   
	HTREEITEM   hFind;   
	if(item == NULL)   
		return  NULL;  
	CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
	while(item!=NULL)   
	{   
		if(pTree.GetItemText(item) == strText)   
			return item;  

		if(pTree.ItemHasChildren(item))   
		{
			item = pTree.GetChildItem(item);   
			hFind = FindTreeItem(item,strText);   
			if(hFind)   
			{   
				return hFind;   
			}   
			else   
				item= pTree.GetNextSiblingItem(pTree.GetParentItem(item));   
		}
		else   
		{
			item = pTree.GetNextSiblingItem(item);   
			if(item == NULL)   
				return NULL;   
		}
	}  
	return   item;   
}

LRESULT CMainFrame::OnHotKey(WPARAM wParam,LPARAM lParam)
{
	switch (wParam)
	{
		case 1003:
			if(g_bDlgShow[DLG_PANEL_SET] == FALSE)
			{
				g_bDlgShow[DLG_PANEL_SET] = TRUE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.InsertItem(g_pszDlgTitle[DLG_PANEL_SET], 0, pTree.GetFirstVisibleItem());
				Invalidate(FALSE);
			}else{
				g_bDlgShow[DLG_PANEL_SET] = FALSE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.DeleteItem(pTree.GetNextVisibleItem(pTree.GetFirstVisibleItem()));
				Invalidate(FALSE);
			}
			break;
		case 1004:
			if(g_bDlgShow[DLG_KEYSTONE] == FALSE)
			{
				g_bDlgShow[DLG_KEYSTONE] = TRUE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.InsertItem(g_pszDlgTitle[DLG_KEYSTONE], 0, 0, 0, 0);
				Invalidate(FALSE);
			}else{
				g_bDlgShow[DLG_KEYSTONE] = FALSE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.DeleteItem(pTree.GetLastVisibleItem());
				Invalidate(FALSE);
			}
			break;
		case 1005:
			if(g_bDlgShow[DLG_DEBUG] == FALSE)
			{
				g_bDlgShow[DLG_DEBUG] = TRUE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.InsertItem(g_pszDlgTitle[DLG_DEBUG], 0, 0, 0, 0);
				Invalidate(FALSE);
			}else{
				CString str = g_pszDlgTitle[DLG_DEBUG];
				g_bDlgShow[DLG_DEBUG] = FALSE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				HTREEITEM hitem = FindTreeItem(pTree.GetRootItem(),str);
				pTree.DeleteItem(hitem);
				Invalidate(FALSE);
			}
			break;
		case 1006:
			if(g_bDlgShow[DLG_AISR] == FALSE)
			{
				g_bDlgShow[DLG_AISR] = TRUE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.InsertItem(g_pszDlgTitle[DLG_AISR], 0, 0, 0, 0);
				Invalidate(FALSE);
			}else{
				CString str = g_pszDlgTitle[DLG_AISR];
				g_bDlgShow[DLG_AISR] = FALSE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				HTREEITEM hitem = FindTreeItem(pTree.GetRootItem(),str);
				pTree.DeleteItem(hitem);
				Invalidate(FALSE);
			}
			break;
		case 1007:
			if(g_bDlgShow[DLG_CPR] == FALSE)
			{
				g_bDlgShow[DLG_CPR] = TRUE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				pTree.InsertItem(g_pszDlgTitle[DLG_CPR], 0, 0, 0, 0);
				Invalidate(FALSE);
			}else{
				CString str = g_pszDlgTitle[DLG_CPR];
				g_bDlgShow[DLG_CPR] = FALSE;
				CTreeCtrl& pTree = (CTreeCtrl&)m_pwndTree->GetTreeCtrl();
				HTREEITEM hitem = FindTreeItem(pTree.GetRootItem(),str);
				pTree.DeleteItem(hitem);
				Invalidate(FALSE);
			}
			break;
	}


	return 0L;
}