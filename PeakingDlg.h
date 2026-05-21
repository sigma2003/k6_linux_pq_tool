/*
*SPDX-FileContributor:  PEAKING implementation, modify the read/write register address and function.
*/

#if !defined(AFX_PEAKINGDLG_H__61B07FA9_C462_43B5_9253_A0B35EA8039F__INCLUDED_)
#define AFX_PEAKINGDLG_H__61B07FA9_C462_43B5_9253_A0B35EA8039F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PeakingDlg.h : header file
//

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

/////////////////////////////////////////////////////////////////////////////
// CPeakingDlg dialog

#define RES_SD	0
#define RES_MD	1
#define RES_HD	2
#define RES_CUR	3

typedef struct _COMPLEX
{
	double r;
	double i;
} COMPLEX, *LPCOMPLEX;

typedef struct _PEAKING
{
	int nH1;
	int nH2;
	int nH3;
	int nH4;
	int nH5;
	int nH6;
	int nH7;
	int nH8;
	int nH9;
	int nH10;
	int nH11;
	int nH12;
} PEAKING, *LPPEAKING;

class CPeakingDlg : public CDialog
{
// Construction
public:
	CPeakingDlg(CWnd* pParent = NULL);   // standard constructor

	// For VIP Table
	PEAKING m_pk[4][MAP_SRCINDEX_MAX_NUM];

	// For VIP Table Load
	PEAKING m_pkCur;
	int m_nRes;
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nPeakingSrcIdxSel;
	int m_nPeakingSrcSel;
	void ExportXml(xml_node tab_node, int tabidx);
	void ImportXml(xml_node tab_node, int tabidx);

// Dialog Data
	//{{AFX_DATA(CPeakingDlg)
	enum { IDD = IDD_DIALOG_PEAKING };
	CButton	m_ctrlCheckFilter10;
	CButton	m_ctrlCheckFilter20;
	CButton	m_ctrlCheckFilter30;
	CButton	m_ctrlCheckFilter40;
	CButton	m_ctrlCheckFilter50;
	CButton	m_ctrlCheckFilter60;
	CButton	m_ctrlCheckFilter70;
	CButton	m_ctrlCheckFilter80;
	CButton	m_ctrlRadioFilter10;
	CButton	m_ctrlRadioFilter20;
	CButton	m_ctrlRadioFilter30;
	CButton	m_ctrlRadioFilter40;
	CButton	m_ctrlRadioFilter50;
	CButton	m_ctrlRadioFilter60;
	CButton	m_ctrlRadioFilter70;
	CButton	m_ctrlRadioFilter80;
	CEdit	m_ctrlEditFilter10;
	CEdit	m_ctrlEditFilter20;
	CEdit	m_ctrlEditFilter30;
	CEdit	m_ctrlEditFilter40;
	CEdit	m_ctrlEditFilter50;
	CEdit	m_ctrlEditFilter60;
	CEdit	m_ctrlEditFilter70;
	CEdit	m_ctrlEditFilter80;
	CButton	m_ctrlRadioFilterCustom;
	CButton	m_ctrlRadioFilterAlpha;
	CButton m_ctrlRadioFilterLowPass;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPeakingDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CDC m_MemDC;
	CBitmap m_MemBitmap, *m_pOldBit;

	CButton *m_btnFilter[8], *m_chkFilter[8];
	CEdit *m_edtFilter[8];
	int m_nFilter[4][MAP_SRCINDEX_MAX_NUM];
	BOOL m_bAlphaEnable[4][MAP_SRCINDEX_MAX_NUM][8];
	double m_dAlpha[4][MAP_SRCINDEX_MAX_NUM][8];
	PEAKING m_pkCustom, m_pkAlpha;
	int m_nPanelRes;
	BOOL m_bSync, m_bAutoSet;
	COMPLEX m_cOrg[33], m_cH1[33], m_cH2[33], m_cH3[33], m_cH4[33], m_cH5[33], m_cH6[33];
	BOOL m_bCheckSrcMatch;
	int m_nResSel;
	
	void InitialValue();
	BOOL SetDlgItem();
	void SetValue();
	void GetValue();
	void DrawMemDC();
	void DrawPeaking();
	void SetPeakingRange();
	void SetPeakingScroll();
	void SetPeakingScrollEnable();
	BOOL CalcPeakingAlpha();
	void ApplyData(int nIndex);
	CString GetXmlPath();
	// Generated message map functions
	//{{AFX_MSG(CPeakingDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnRadioPF();
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnApplyAll();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnRadioCustom();
	afx_msg void OnRadioAlpha();
	afx_msg void OnDeltaposSpinF10(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF20(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF30(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF40(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF50(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF60(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF70(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinF80(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSaveAlpha();
	afx_msg void OnLoadAlpha();
	afx_msg void OnReset();
	afx_msg void OnApplyTo();
	afx_msg void OnSave();
	afx_msg void OnLoad();
	afx_msg void OnRadioPFLp();
	afx_msg void OnBtnPeakingSetIndex();
	afx_msg void OnBTNDPYPEAKINGExportValue();
	afx_msg void OnBTNDPYPEAKINGImportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PEAKINGDLG_H__61B07FA9_C462_43B5_9253_A0B35EA8039F__INCLUDED_)
