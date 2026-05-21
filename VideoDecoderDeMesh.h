#if !defined(AFX_VIDEODECODERDEMESH_H__BB0DDB40_E0D1_44AF_82DD_9BD6A2AF2AC4__INCLUDED_)
#define AFX_VIDEODECODERDEMESH_H__BB0DDB40_E0D1_44AF_82DD_9BD6A2AF2AC4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderDeMesh.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderDeMesh dialog

class CVideoDecoderDeMesh : public CDialog
{
// Construction
public:
	CVideoDecoderDeMesh(CWnd* pParent = NULL);   // standard constructor
	friend class CVideoDecoderDlg;
      CRect m_Rect_Status_L;
      void Draw_Status_L_Pic();
	void Draw_Status_M_Pic();
	void Draw_Status_H_Pic();
// Dialog Data
	//{{AFX_DATA(CVideoDecoderDeMesh)
	enum { IDD = IDD_DIALOG_VD_DeMesh };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderDeMesh)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual void UpdateUI();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderDeMesh)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERDEMESH_H__BB0DDB40_E0D1_44AF_82DD_9BD6A2AF2AC4__INCLUDED_)
