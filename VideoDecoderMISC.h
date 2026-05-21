#if !defined(AFX_VIDEODECODERMISC_H__3659374E_D4E7_4139_80BF_C43E26884B06__INCLUDED_)
#define AFX_VIDEODECODERMISC_H__3659374E_D4E7_4139_80BF_C43E26884B06__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderMISC.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderMISC dialog

class CVideoDecoderMISC : public CDialog
{
// Construction
public:
	CVideoDecoderMISC(CWnd* pParent = NULL);   // standard constructor
	friend class CVideoDecoderDlg;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderMISC)
	enum { IDD = IDD_DIALOG_VD_MISC };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderMISC)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
	

    
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual void UpdateUI(int nID, int nItem);
	//}}AFX_VIRTUAL
    BOOL UpdateValue(int nIDC, BYTE value);
    void SetValue(int nIDC, int nItem);
    	void Draw_Status_L_Pic();
	void Draw_Status_M_Pic();
       void Draw_Status_B_Pic();
	void Draw_Status_H_Pic();
	void Draw_Frame_Cycle_Status_L_Pic();     
	void Draw_Frame_Cycle_Status_M_Pic(); 
	void Draw_Frame_Cycle_Status_B_Pic(); 
	void Draw_Frame_Cycle_Status_H_Pic();     
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderMISC)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERMISC_H__3659374E_D4E7_4139_80BF_C43E26884B06__INCLUDED_)
