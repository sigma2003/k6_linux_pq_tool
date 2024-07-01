/*
*SPDX-FileContributor:  NRItem implementation, modify the read/write register address and function.
*/
#if !defined(AFX_NRITEMDLG_H__B5B9F29E_E228_4CAE_8C1C_35D0C3D77DAB__INCLUDED_)
#define AFX_NRITEMDLG_H__B5B9F29E_E228_4CAE_8C1C_35D0C3D77DAB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NRItemDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNRItemDlg dialog

typedef struct _NR_SET
{
	int nTNR_L_C;
	int nTNR_L_S;
	int nTNR_C_C;
	int nTNR_C_S;
	BOOL bTNR_UL_Enable;
	int nTNR_UL_TH;

	int nSNR_L_C_H;
	int nSNR_L_S_H;
	int nSNR_L_C_V;
	int nSNR_L_S_V;
	int nSNR_C_C;
	int nSNR_C_S;
	BOOL bSNR_UL_Enable;
	int nSNR_UL_TH_H;
	int nSNR_UL_TH_V;
} NRSET, *LPNRSET;

typedef struct
{
	int luma_tnr_coring;
	int luma_tnr_strength;
	int chroma_tnr_coring;
	int chroma_tnr_strength;
	int luma_snr_coring;
	int luma_snr_strength;
	int chroma_snr_coring;
	int chroma_snr_strength;
	int block_nr_coring;
	int block_nr_strength;
	int mosquito_nr_coring;
	int mosquito_nr_strength;
} NR_PARAM;

typedef struct
{
	int nrMode;
	int nrMpegMode;
	NR_PARAM nrParam;
} NRREG;

class CNRItemDlg : public CDialog
{
// Construction
public:
	CNRItemDlg(CWnd* pParent = NULL);   // standard constructor

	NRSET m_NRSet[MAP_SRCINDEX_MAX_NUM];// For VIP Table

	// For main window
	void SetDlgItem();
	void InitialValue(int nStrength, int i);
	void SetUltraLowItemEnable(BOOL bEnable);
	void ShowOldUI(BOOL bEnable);

// Dialog Data
	//{{AFX_DATA(CNRItemDlg)
	enum { IDD = IDD_DIALOG_NR_ITEM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNRItemDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CNRItemDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NRITEMDLG_H__B5B9F29E_E228_4CAE_8C1C_35D0C3D77DAB__INCLUDED_)
