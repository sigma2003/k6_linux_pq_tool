#if !defined(AFX_VIDEODECODERNEWSUB9DLG_H__630188D3_246E_47B9_AFAC_E9DB16C11B1A__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB9DLG_H__630188D3_246E_47B9_AFAC_E9DB16C11B1A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub9Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub9Dlg dialog

class CVideoDecoderNewSub9Dlg : public CDialog
{
// Construction
public:
	CVideoDecoderNewSub9Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub9Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB9 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub9Dlg)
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
	//{{AFX_MSG(CVideoDecoderNewSub9Dlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERNEWSUB9DLG_H__630188D3_246E_47B9_AFAC_E9DB16C11B1A__INCLUDED_)
