#if !defined(AFX_VIDEODECODERSCRIPT_H__B2C684EE_B74F_464B_9645_6111CBBD362B__INCLUDED_)
#define AFX_VIDEODECODERSCRIPT_H__B2C684EE_B74F_464B_9645_6111CBBD362B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderScript.h : header file
//

#include "ToolBarCtrlEx.h"
#include "ListCtrlScript.h"

#define SVD_SCRIPT_EDIT_MODE_ADD	0
#define SVD_SCRIPT_EDIT_MODE_EDIT	1

typedef struct _SVD_SCRIPT_UNIT
{
	BYTE byRange;
	BYTE byAddress[2];
	BYTE byValue;
} SVD_SCRIPT_UNIT, *LPSVD_SCRIPT_UNIT;

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderScript dialog

class CVideoDecoderScript : public CDialog
{
// Construction
public:
	CVideoDecoderScript(CWnd* pParent = NULL);   // standard constructor

	// For sub window
	BOOL m_bEditMode;
	void SaveSriptStr(CString &str);
	void LoadSriptStr(CString &str, BOOL bAppend);
	void RefreshList();

// Dialog Data
	//{{AFX_DATA(CVideoDecoderScript)
	enum { IDD = IDD_DIALOG_VIDEODECODER_SCRIPT };
	CListCtrlScript	m_ctrlScript;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderScript)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void CreateTable();
	void RefreshToolBar();
	void LoadSriptFile(LPCTSTR lpFile, BOOL bAppend);
	
	void SaveSriptFile(LPCTSTR lpFile);
	BYTE GetRangeFromComment(TCHAR *szComment);
	void AddScriptList(TCHAR *szCmd, TCHAR *szAddress, TCHAR *szValue, TCHAR *szComment, CDWordArray &dwData);
	
	CToolBarCtrlEx m_wndToolBar;
	CRect m_rectScript;
	CSize m_cxBoderSizeLeftTop;
	CSize m_cxBoderSizeRightBottom;
	BOOL m_bInitialed;
	UINT m_nSrcIndex;
	
	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderScript)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSvdScriptOpenFile();
	afx_msg void OnSvdScriptSaveFile();
	afx_msg void OnSvdScriptSync();
	afx_msg void OnSvdAddNew();
	afx_msg void OnSvdScriptPaste();
	afx_msg void OnSvdEdit();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERSCRIPT_H__B2C684EE_B74F_464B_9645_6111CBBD362B__INCLUDED_)
