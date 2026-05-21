#if !defined(AFX_VIDEODECODERNEWSUB5DLG_H__9DCE8C44_1096_4F50_854C_55F9F171D3FC__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB5DLG_H__9DCE8C44_1096_4F50_854C_55F9F171D3FC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub5Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub5Dlg dialog

class CVideoDecoderNewSub5Dlg : public CDialog
{
// Construction
private:
	void SetDebugModeValue(BYTE value1, BYTE value2, BYTE value3, BYTE option);

public:
	CVideoDecoderNewSub5Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub5Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB5 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub5Dlg)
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
	//{{AFX_MSG(CVideoDecoderNewSub5Dlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERNEWSUB5DLG_H__9DCE8C44_1096_4F50_854C_55F9F171D3FC__INCLUDED_)
