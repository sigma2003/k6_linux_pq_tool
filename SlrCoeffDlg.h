
/*
*SPDX-FileContributor:  CSlrCoeffDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SLRCOEFFDLG_H__E9F91D6D_C7E9_4D18_B85A_01C324131E22__INCLUDED_)
#define AFX_SLRCOEFFDLG_H__E9F91D6D_C7E9_4D18_B85A_01C324131E22__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SlrCoeffDlg.h : header file
//

#define SEL_SLR_H		0
#define SEL_SLR_H_4W	1
#define SEL_SLR_V		2

#define SLR_METHOD_NO	0
#define SLR_METHOD_UP	1
#define SLR_METHOD_DOWN	2

#define SLR_DOWN_TABLE_COUNT	14

/////////////////////////////////////////////////////////////////////////////
// CSlrCoeffDlg dialog

typedef struct _SLR_COEFF
{
	UINT nH[33][3];
	UINT n4wH[33][3];
	UINT nV[33][3];
}SLR_COEFF, *LPSLR_COEFF;

class CSlrCoeffDlg : public CDialog
{
// Construction
public:
	CSlrCoeffDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSlrCoeffDlg)
	enum { IDD = IDD_DIALOG_SLR_COEFF };
	CListCtrl	m_pListSlrCoeff;
	BOOL	m_bSlrH;
	BOOL	m_bSlrH4W;
	BOOL	m_bSlrV;
	int		m_nSlrSel;
	CString	m_strSlrInfo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSlrCoeffDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	SLR_COEFF m_slrcoeff;
	int m_nCoeffSel;
	
	void CreateDivTable();
	void SetCoeffItem();
	void SetCoeffValue();
	void PresetSlrV(int nSlrMethod, int nSlrIndex);
	void PresetSlrH(int nSlrMethod, int nSlrIndex);
	void ChangeSlrRadioName();

	// Generated message map functions
	//{{AFX_MSG(CSlrCoeffDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGetCoeff();
	afx_msg void OnSaveFile();
	afx_msg void OnLoadFile();
	afx_msg void OnSetCoeff();
	afx_msg void OnPreset();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SLRCOEFFDLG_H__E9F91D6D_C7E9_4D18_B85A_01C324131E22__INCLUDED_)
