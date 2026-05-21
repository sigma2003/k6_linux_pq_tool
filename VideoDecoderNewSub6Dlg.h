#if !defined(AFX_VIDEODECODERNEWSUB6DLG_H__5570E663_F5C4_4752_9B1C_0C75DAF0B676__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB6DLG_H__5570E663_F5C4_4752_9B1C_0C75DAF0B676__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub6Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub6Dlg dialog

class CVideoDecoderNewSub6Dlg : public CDialog
{
// Construction
private:
	void SetNewMode(BYTE newModeOpt);

public:
	CVideoDecoderNewSub6Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub6Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB6 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub6Dlg)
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
	//{{AFX_MSG(CVideoDecoderNewSub6Dlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERNEWSUB6DLG_H__5570E663_F5C4_4752_9B1C_0C75DAF0B676__INCLUDED_)
