/*
*SPDX-FileContributor:  CSLRSharpnessDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SLRSHARPNESSDLG_H__7363FF44_FE2A_49BD_9083_DE8DF7B57379__INCLUDED_)
#define AFX_SLRSHARPNESSDLG_H__7363FF44_FE2A_49BD_9083_DE8DF7B57379__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SLRSharpnessDlg.h : header file
//

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define ID_ALL -1
#define TABNUM  6 //8
enum{
    e_Peaking,
    e_LTI,
    e_MAXNUM,
};

enum { 
	HP_3_TAP,
	HP_5_TAP,
};

enum { 
	BP_7_TAP,
	BP_9_TAP,
};

enum { 
	EP_11_TAP,
	EP_13_TAP,
};

/////////////////////////////////////////////////////////////////////////////
// SLRSHARPNESS dialog

class CSLRSharpnessDlg : public CDialog
{
// Construction
public:
	CSLRSharpnessDlg(CWnd* pParent = NULL);   // standard constructor
	CDialog *m_pDlgSLRSharpness[TABNUM];
	int m_nCurTab;
	void CreateSubWindow(int nTabIndex);
	char szText_x[100];
	CRect rectText;

	BYTE m_bySLPSrcIndex[MAP_SRC_NUM];
	int m_nSLPMapIdxSel;
	int m_nSLPMapSrcSel;
	void ImportXml(xml_node tab_node, int tabidx, bool bmemc);
	void ExportXml(xml_node tab_node, int tabidx, bool bmemc);
	CString GetXmlPath();
// Dialog Data
	//{{AFX_DATA(SLRSHARPNESS)
	enum { IDD = IDD_DIALOG_SLRSHARPNESS };
	CTabCtrl	m_SLRSharpness;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SLRSHARPNESS)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SLRSHARPNESS)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabSLRSharpness(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetIndex();
	afx_msg void OnBTNSLRSHARPNESSExportValue();
	afx_msg void OnBTNSLRSHARPNESSImportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SLRSHARPNESSDLG_H__7363FF44_FE2A_49BD_9083_DE8DF7B57379__INCLUDED_)
