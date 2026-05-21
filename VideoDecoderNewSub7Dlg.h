#if !defined(AFX_VIDEODECODERNEWSUB7DLG_H__DE3D146D_3CC9_4D59_93AE_EA23E4CAC791__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB7DLG_H__DE3D146D_3CC9_4D59_93AE_EA23E4CAC791__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub7Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub7Dlg dialog

class CVideoDecoderNewSub7Dlg : public CDialog
{
// Construction
public:
	CVideoDecoderNewSub7Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub7Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB7 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub7Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void UpdateUI();
	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderNewSub7Dlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERNEWSUB7DLG_H__DE3D146D_3CC9_4D59_93AE_EA23E4CAC791__INCLUDED_)
