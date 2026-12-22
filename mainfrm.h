#if !defined(AFX_MAINFRM_H__C964D2DF_08D7_45A5_83AF_322D0FD66DEC__INCLUDED_)
#define AFX_MAINFRM_H__C964D2DF_08D7_45A5_83AF_322D0FD66DEC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ChildView.h"
#include "TitleTree.h"
#include "RichStatusBar.h"

enum{
	ID_NUM_SEPARATOR,
	ID_NUM_TOOL_MODE,
	ID_NUM_COM_PORT,
	ID_NUM_EXETIME,
};

class CMainFrame : public CFrameWnd
{
	
public:
	CMainFrame();
	CChildView* m_pwndView;
	CRichStatusBar  m_wndStatusBar;

protected: 
	DECLARE_DYNAMIC(CMainFrame)

// Attributes
public:
	CTitleTree* m_pwndTree;
protected:
	CToolBar    m_wndToolBar;
	
	CSplitterWnd m_wndSplitter;
	

// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
	void RefreshConnectColor();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
//	CStatusBar  m_wndStatusBar;
	CMenu* m_menuMain;

	char key[5];
	BOOL m_bInitial;

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSetFocus(CWnd *pOldWnd);
	afx_msg void OnTvConnect();
	afx_msg void OnTvDisconnect();
	afx_msg void OnRegisterRw();
	afx_msg void OnScript();
	afx_msg void OnUpdateTeraTerm(CCmdUI* pCmdUI);
	afx_msg void OnTeraTerm();
	afx_msg void OnClose();
	afx_msg void OnPaint();
	afx_msg void OnDebugLog();
	afx_msg void OnFreezeDpy();
	afx_msg void OnUpdateFreezeDpy(CCmdUI* pCmdUI);
	afx_msg LRESULT OnHotKey(WPARAM wParam,LPARAM lParam);
	HTREEITEM FindTreeItem(HTREEITEM item,CString& strText);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__C964D2DF_08D7_45A5_83AF_322D0FD66DEC__INCLUDED_)
