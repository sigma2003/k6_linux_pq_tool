/*
*SPDX-FileContributor:  CRegisterDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_REGISTERDLG_H__73A8B756_A6C1_4A6E_A8F1_FF80736178AE__INCLUDED_)
#define AFX_REGISTERDLG_H__73A8B756_A6C1_4A6E_A8F1_FF80736178AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RegisterDlg.h : header file
//

#include "ComboBoxH.h"
#include "EditH.h"
/////////////////////////////////////////////////////////////////////////////
// CRegisterDlg dialog

class CRegisterDlg : public CDialog
{
// Construction
public:
	CRegisterDlg(CWnd* pParent = NULL);   // standard constructor
	void AddCmdFromEdit(LPCTSTR pCmd);

// Dialog Data
	//{{AFX_DATA(CRegisterDlg)
	enum { IDD = IDD_DIALOG_REGISTER };
	CEditH	m_edtCmd;
	CComboBoxH	m_ctrlComboCmd;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRegisterDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void RegCmd();
	CComboBox* m_pCombo;
	void SendPasteCmd(char* szCmd);
//	void SendCmd(char* szCmd);

	// Generated message map functions
	//{{AFX_MSG(CRegisterDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnReadReg();
	afx_msg void OnWriteReg();
	afx_msg void OnSendSysCmd();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REGISTERDLG_H__73A8B756_A6C1_4A6E_A8F1_FF80736178AE__INCLUDED_)
