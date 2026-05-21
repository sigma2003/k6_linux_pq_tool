#if !defined(AFX_VIDEODECODERTIMINGDLG_H__1C1DD35C_3ABE_446A_86D0_5A0990946876__INCLUDED_)
#define AFX_VIDEODECODERTIMINGDLG_H__1C1DD35C_3ABE_446A_86D0_5A0990946876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderTimingDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderTimingDlg dialog

class CVideoDecoderTimingDlg : public CDialog
{
// Construction
public:
	CVideoDecoderTimingDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CVideoDecoderTimingDlg)
	enum { IDD = IDD_DIALOG_VIDEODECODER_TIMING };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderTimingDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderTimingDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERTIMINGDLG_H__1C1DD35C_3ABE_446A_86D0_5A0990946876__INCLUDED_)
