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
#define K6 "k6"
/*
typedef struct sharp_peaking_filter_para {
	int filter_h1;
	int filter_h2;
	int filter_h3;
	int filter_h4;
	int filter_h5;
	int filter_h6;
	int filter_h7;
	int filter_h8;
	int filter_h9;
	int filter_h10;
	int filter_h11;
	int filter_h12;
} filter;

typedef struct sharp_peaking_filter_spare_para {
	int spare_h1;
	int spare_h2;
	int spare_h3;
	int spare_h4;
	int spare_h5;
	int spare_h6;
}spare_data;

typedef struct sharp_peaking_filter_data_t {
	unsigned char two_filter;
	unsigned char shoot_ctrl_mode;
	unsigned short two_coeff_th;
	struct sharp_peaking_filter_para filter_para;
	struct sharp_peaking_filter_spare_para y;
	//struct sharp_peaking_filter_spare_para c;
} filter_all_data;*/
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
	unsigned char reserved[104];
} PEAKING, *LPPEAKING;
typedef struct _PEAKING_K6
{
	int two_filter;
	int shoot_ctrl_mode;
	int two_coeff_th;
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
	int nSpareH1;
	int nSpareH2;
	int nSpareH3;
	int nSpareH4;
	int nSpareH5;
	int nSpareH6;
	unsigned char reserved[44];

} PEAKING_K6, * LPPEAKING_K6;
class CPeakingDlg : public CDialog
{
// Construction
public:
	CPeakingDlg(CWnd* pParent = NULL);   // standard constructor
#ifdef K6
	PEAKING_K6 m_pk[4][MAP_SRCINDEX_MAX_NUM];
	int nDataSize;
	// For VIP Table Load
	PEAKING_K6 m_pkCur;
#else
	PEAKING m_pk[4][MAP_SRCINDEX_MAX_NUM];

	PEAKING m_pkCur;
#endif
	// For VIP Table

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

	CButton *m_btnFilter[9], *m_chkFilter[9];
	CEdit *m_edtFilter[9];
	int m_nFilter[4][MAP_SRCINDEX_MAX_NUM];
	BOOL m_bAlphaEnable[4][MAP_SRCINDEX_MAX_NUM][9];
	double m_dAlpha[4][MAP_SRCINDEX_MAX_NUM][9];

#ifdef K6
	PEAKING_K6 m_pkCustom, m_pkAlpha;
#else
    PEAKING m_pkCustom, m_pkAlpha;
#endif
	int m_nPanelRes;
	BOOL m_bSync, m_bAutoSet;
	COMPLEX m_cOrg[33], m_cH1[33], m_cH2[33], m_cH3[33], m_cH4[33], m_cH5[33], m_cH6[33], m_cH7[33], m_cH8[33], m_cH9[33], m_cH10[33], m_cH11[33], m_cH12[33];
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
public:
	CComboBox m_cmbShootMode;
	afx_msg void OnCbnSelchangeComboShootCtrlMode();
	afx_msg void OnBnClickedCheckTwoFilter();
	CButton m_chkTwoFilter;
	CButton m_ctrlRadioFilter90;
	CEdit m_ctrlEditFilter90;
	CButton m_ctrlCheckFilter90;
	afx_msg void OnDeltaposSpinF90(NMHDR* pNMHDR, LRESULT* pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PEAKINGDLG_H__61B07FA9_C462_43B5_9253_A0B35EA8039F__INCLUDED_)
