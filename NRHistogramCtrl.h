#if !defined(AFX_NRHISTOGRAMCTRL_H__AADD4CFB_176D_4049_9DAC_5AF513F861E1__INCLUDED_)
#define AFX_NRHISTOGRAMCTRL_H__AADD4CFB_176D_4049_9DAC_5AF513F861E1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NRHistogramCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNRHistogramCtrl dialog

class CNRHistogramCtrl : public CDialog
{
// Construction
public:
	CNRHistogramCtrl(CWnd* pParent = NULL);   // standard constructor
	void SetHistEditBoxValue();
	int m_HistThr[16];
// Dialog Data
	//{{AFX_DATA(CNRHistogramCtrl)
	enum { IDD = IDD_DIALOG_NR_HISTOGRAM_CTRL };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNRHistogramCtrl)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void InitHistThreshold();
	void SetThresholdValue(int CtrlID);
	// Generated message map functions
	//{{AFX_MSG(CNRHistogramCtrl)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NRHISTOGRAMCTRL_H__AADD4CFB_176D_4049_9DAC_5AF513F861E1__INCLUDED_)
