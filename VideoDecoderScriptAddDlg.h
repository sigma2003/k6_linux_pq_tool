#if !defined(AFX_VIDEODECODERSCRIPTADDDLG_H__F0BDEE42_D7B3_4A78_8FF3_423BE438E209__INCLUDED_)
#define AFX_VIDEODECODERSCRIPTADDDLG_H__F0BDEE42_D7B3_4A78_8FF3_423BE438E209__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderScriptAddDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderScriptAddDlg dialog

class CVideoDecoderScriptAddDlg : public CDialog
{
// Construction
public:
	CVideoDecoderScriptAddDlg(CWnd* pParent = NULL);   // standard constructor
	
// Dialog Data
	//{{AFX_DATA(CVideoDecoderScriptAddDlg)
	enum { IDD = IDD_DIALOG_VIDEODECODER_SCRIPT_ADD };
	CString	m_strScript;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderScriptAddDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL m_bEditMode;

	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderScriptAddDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERSCRIPTADDDLG_H__F0BDEE42_D7B3_4A78_8FF3_423BE438E209__INCLUDED_)
