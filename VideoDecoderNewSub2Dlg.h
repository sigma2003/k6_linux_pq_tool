#if !defined(AFX_VIDEODECODERNEWSUB2DLG_H__55666C04_DE2E_489F_A672_E5100AB7F15D__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB2DLG_H__55666C04_DE2E_489F_A672_E5100AB7F15D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub2Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub2Dlg dialog

class CVideoDecoderNewSub2Dlg : public CDialog
{
// Construction
private:
	void SetModifiedValue();
	void SetMarginLinearValue(BYTE blackCase, BYTE whiteCase);
	void DrawMarginLinearCurve(int nID);
	BOOL CheckIsPoint(int nID, CPoint point);
	void HideControl();
	CDC m_MemDCBK_VD2;
	CBitmap m_MemBitmapBK_VD2;
	CRect m_rectMarginBlack;
	CRect m_rectMarginWhite;
	CPoint m_ptDrop_VD2;
	BYTE m_nSetPtSel_VD2;
	BOOL m_bDropStart_VD2, m_bMovePt_VD2;
	int m_nDropID_VD2;

public:
	CVideoDecoderNewSub2Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub2Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB2 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub2Dlg)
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
	//{{AFX_MSG(CVideoDecoderNewSub2Dlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERNEWSUB2DLG_H__55666C04_DE2E_489F_A672_E5100AB7F15D__INCLUDED_)
