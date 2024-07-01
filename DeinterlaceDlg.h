/*
*SPDX-FileContributor:  Deinterlace interface, add xml import and export.
*/
#if !defined(AFX_DEINTERLACEDLG_H__596DEEB9_975B_4B19_8D7F_AD498C56DF2B__INCLUDED_)
#define AFX_DEINTERLACEDLG_H__596DEEB9_975B_4B19_8D7F_AD498C56DF2B__INCLUDED_
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DeinterlaceDlg.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CDeinterlaceDlg dialog
#include "ParamDefine.h"
class CDeinterlaceDlg : public CDialog
{
// Construction
public:
	CDeinterlaceDlg(CWnd* pParent = NULL);   // standard constructor

	// For VIP Table
	deinterlace_common m_DeinterParam;

	//BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nDeinterSrcIdxSel;
	int m_nDeinterSrcSel;

// Dialog Data
	//{{AFX_DATA(CDeinterlaceDlg)
	enum { IDD = IDD_DIALOG_DEINTERLACE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDeinterlaceDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void SetValue();
	void GetValue();
	void SetDlgItem();
	void InitialValue();
	bool m_bSync;
	int m_nRes;
	BOOL m_bCheckSrcMatch;

	// Generated message map functions
	//{{AFX_MSG(CDeinterlaceDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnApplyAll();
	afx_msg void OnApplyTo();
	afx_msg void OnReset();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBtnDeinterlaceSetIndex();
	afx_msg void OnImportXml();
	afx_msg void OnExportXml();
	afx_msg void OnWriteXml();
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnReadXml();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEINTERLACEDLG_H__596DEEB9_975B_4B19_8D7F_AD498C56DF2B__INCLUDED_)
