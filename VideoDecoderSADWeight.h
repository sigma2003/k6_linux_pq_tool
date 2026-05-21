#if !defined(AFX_VIDEODECODERSADWEIGHT_H__CF807142_3FF5_46DB_9300_D2DEE1905C36__INCLUDED_)
#define AFX_VIDEODECODERSADWEIGHT_H__CF807142_3FF5_46DB_9300_D2DEE1905C36__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderSADWeight.h : header file
//

#define SAD_WEIGHT_VARIANCE_ITEM 17
#define SAD_WEIGHT_VARIANCE_CASE 5

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderSADWeight dialog

class CVideoDecoderSADWeight : public CDialog
{
// Construction
private:
	void DrawSADWeightCurve(int nID);
	void SetModifiedValue();
	BOOL CheckIsPoint(int nID, CPoint point);
	void SetSADWeightValue(BYTE bSADWeightCase);
	CDC m_MemSADWeight;
	CBitmap m_MemBitmapSADWeight;
	CRect m_rectSADWeight;
	BYTE m_nSetPtSelSAD;
	BOOL m_bDropStartSAD, m_bMovePtSAD;
	CPoint m_ptDropSAD;
public:
	CVideoDecoderSADWeight(CWnd* pParent = NULL);   // standard constructor
	friend class CVideoDecoderDlg;
	void SetValue(int nIDC, int nItem);
	BOOL UpdateValue(BYTE value);

// Dialog Data
	//{{AFX_DATA(CVideoDecoderSADWeight)
	enum { IDD = IDD_DIALOG_VD_SAD_WEIGHT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderSADWeight)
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
	//{{AFX_MSG(CVideoDecoderSADWeight)
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERSADWEIGHT_H__CF807142_3FF5_46DB_9300_D2DEE1905C36__INCLUDED_)
