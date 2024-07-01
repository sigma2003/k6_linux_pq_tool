#if !defined(AFX_DCSCENEDETSUB1DLG_H__4F66D7F5_C6B7_40BC_BCD2_799BB6A6B9FD__INCLUDED_)
#define AFX_DCSCENEDETSUB1DLG_H__4F66D7F5_C6B7_40BC_BCD2_799BB6A6B9FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DCSceneDetSub1Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDCSceneDetSub1Dlg dialog

class CDCSceneDetSub1Dlg : public CDialog
{
// Construction
public:
	CDCSceneDetSub1Dlg(CWnd* pParent = NULL);   // standard constructor

	friend class CDynamicContrastSceneDetectDlg;
	void UpdateUI();

// Dialog Data
	//{{AFX_DATA(CDCSceneDetSub1Dlg)
	enum { IDD = IDD_DIALOG_DC_SCENEDET_SUB1 };
	long	m_Contrast_Lv;
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDCSceneDetSub1Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	void SetParam();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CDCSceneDetSub1Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DCSCENEDETSUB1DLG_H__4F66D7F5_C6B7_40BC_BCD2_799BB6A6B9FD__INCLUDED_)
