#if !defined(AFX_VIDEODECODERNEWSUB1DLG_H__5C623B6D_396B_44BF_AAC0_D04CF7CE7B67__INCLUDED_)
#define AFX_VIDEODECODERNEWSUB1DLG_H__5C623B6D_396B_44BF_AAC0_D04CF7CE7B67__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderNewSub1Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub1Dlg dialog

class CVideoDecoderNewSub1Dlg : public CDialog
{
// Construction
private:
	void SetModifiedValue();
	void SetRingLinearValue(BYTE ringCase);
	void DrawRingLinearCurve();
	BOOL CheckIsPoint(CPoint point);
	void HideControl();
	CDC m_MemDCBK_VD1;
	CBitmap m_MemBitmapBK_VD1;
	CRect m_rectRingLinear;
	CPoint m_ptDrop_VD1;
	BYTE m_nSetPtSel_VD1;
	BOOL m_bDropStart_VD1, m_bMovePt_VD1;

public:
	CVideoDecoderNewSub1Dlg(CWnd* pParent = NULL);   // standard constructor
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderNewSub1Dlg)
	enum { IDD = IDD_DIALOG_VD_NEW_SUB1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderNewSub1Dlg)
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
	//{{AFX_MSG(CVideoDecoderNewSub1Dlg)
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

#endif // !defined(AFX_VIDEODECODERNEWSUB1DLG_H__5C623B6D_396B_44BF_AAC0_D04CF7CE7B67__INCLUDED_)
