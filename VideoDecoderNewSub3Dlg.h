#if !defined(AFX_VIDEODECODERNEWSUB3DLG_H__5012AE3A_3BCF_4D78_B540_8204E805E5D5__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB3DLG_H__5012AE3A_3BCF_4D78_B540_8204E805E5D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub3Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub3Dlg dialog

class CVideoDecoderNewSub3Dlg : public CDialog
{
// Construction
private:
	void SetEnterDYSTValue(BYTE dystOpt);
	BOOL bOpenHideItem;

public:
	CVideoDecoderNewSub3Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub3Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB3 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub3Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void UpdateUI();
	void OpenHideItem();

	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderNewSub3Dlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERNEWSUB3DLG_H__5012AE3A_3BCF_4D78_B540_8204E805E5D5__INCLUDED_)
