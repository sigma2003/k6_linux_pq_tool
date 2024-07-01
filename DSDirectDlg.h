
#if !defined(AFX_DSDIRECTDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_)
#define AFX_DSDIRECTDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DSDirectDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDSDirectDlg dialog

class CDSDirectDlg : public CDialog
{
// Construction
public:
	CDSDirectDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDSDirectDlg)
	enum { IDD = IDD_DIALOG_DS_DIRECT };
	CComboBox	m_cmbSDHVSel;
	CComboBox	m_cmbMDHVSel;
	CComboBox	m_cmbHDHVSel;
	CComboBox	m_cmbHDSel;
	CComboBox	m_cmbMDSel;
	CComboBox	m_cmbSDSel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDSDirectDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDSDirectDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DSDIRECTDLG_H__8E6D1668_D232_4136_ACB1_791AEC270BED__INCLUDED_)
