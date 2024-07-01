/*
*SPDX-FileContributor:  NoiseReductionNewSub1 implementation, modify the read/write register address and function.
*/
#if !defined(AFX_NOISEREDUCTIONNEWSUB1DLG_H__53CF7698_25F6_4708_87E4_1BC43FA7E5B5__INCLUDED_)
#define AFX_NOISEREDUCTIONNEWSUB1DLG_H__53CF7698_25F6_4708_87E4_1BC43FA7E5B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NoiseReductionNewSub1Dlg.h : header file
//

#define ID_NR_PAGE	0
#define ID_MNR_PAGE	1
#define ID_ENABLE	3

typedef struct _MASK_VALUE
{
	DWORD dwMask;
	DWORD dwValue;
}MASK_VALUE;

typedef struct _MASK_VALUE_RES
{
	MASK_VALUE sd;
	MASK_VALUE hd;
}MASK_VALUE_RES;

typedef struct _TNR_MODE
{
	WORD tnr_map_thr[6];
	BYTE tnr_map_fac[7];
}TNR_MODE;

typedef struct _SNR_MODE
{
	BYTE snr_luma_sel;
	BYTE snr_luma_chk_middle_pxl;
	BYTE snr_luma_th[2];
	BYTE snr_luma_gain[2];
	BYTE snr_chroma_sel;
	BYTE snr_chroma_chk_middle_pxl;
	BYTE snr_chroma_th[2];
	BYTE snr_chroma_gain[2];
}SNR_MODE;

typedef struct _BASE_NR_MODE{
	BYTE TnrMode[MAP_SRCINDEX_MAX_NUM];
	BYTE TnrSnrMode[MAP_SRCINDEX_MAX_NUM];
	BYTE TnrCMode[MAP_SRCINDEX_MAX_NUM];
	BYTE TnrZMode[MAP_SRCINDEX_MAX_NUM];
	BYTE TnrZCMode[MAP_SRCINDEX_MAX_NUM];
	BYTE Snr1Mode[MAP_SRCINDEX_MAX_NUM];
	BYTE Snr2Mode[MAP_SRCINDEX_MAX_NUM];
}BASE_NR_MODE;

#include "NRItemDlg.h"
#include "NRItemMpegDlg.h"

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub1Dlg dialog

class CNoiseReductionNewSub1Dlg : public CDialog
{
// Construction
private:
	void CreateSubDlg();
	void TabNrCtrl(int nIndex, BOOL bSetValue=TRUE);
	void TabNrMpegCtrl(int nIndex, BOOL bSetValue=TRUE);
	void SetUltraLowEnable();
	void ShowOldUI();

public:
	CNoiseReductionNewSub1Dlg(CWnd* pParent = NULL);   // standard constructor
	CNRItemDlg m_pDlgNR[NR_TAB_NUM];// For VIP Table
	CNRItemMpegDlg m_pDlgNRMpeg[NR_TAB_NUM];// For VIP Table
	BYTE m_byNRSrcIndex[MAP_SRC_NUM];
	NRREG m_nrReg;

	friend class CNoiseReductionDlg;
	friend class CNRItemDlg;
	friend class CNRItemMpegDlg;

// Dialog Data
	//{{AFX_DATA(CNoiseReductionNewSub1Dlg)
	enum { IDD = IDD_DIALOG_NR_NEW_SUB1 };
	CTabCtrl	m_ctrlTabNRMpeg;
	CTabCtrl	m_ctrlTabNR;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNoiseReductionNewSub1Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_nNRTabSel, m_nMpegNRTabSel;
	int nNRSub1MapSrcSel,nNRSub1MapSrcIdxSel;
	BOOL m_bNREnable, m_bMpegNREnable;
	BASE_NR_MODE NrMode;
	void GetValue();
	void SetValue(int nID, int nItem);
	void GetNRStatus();
	void SetApplyTo(int srcIdx, int typeIdx);

	void OnInitNRModeCombox();
	void SetNRModeComboxValue();
	void SetTnrRegValue(int TnrIndex);
	void SetSnrRegValue(int SnrIndex);
	void SetTnrVarValue(int TnrIndex,TNR_MODE TnrValue);
	void SetSnrVarValue(int SnrIndex,SNR_MODE SnrValue);
	void UpdateTnrValue(int TnrIndex,int ModeIndex);
	void UpdateSnrValue(int SnrIndex,int ModeIndex);

	// Generated message map functions
	//{{AFX_MSG(CNoiseReductionNewSub1Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabNr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeTabNrMpeg(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeTnrMode();
	afx_msg void OnSelchangeTnrSnrMode();
	afx_msg void OnSelchangeTnrCMode();
	afx_msg void OnSelchangeTnrZMode();
	afx_msg void OnSelchangeTnrZCMode();
	afx_msg void OnSelchangeSnr1Mode();
	afx_msg void OnSelchangeSnr2Mode();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NOISEREDUCTIONNEWSUB1DLG_H__53CF7698_25F6_4708_87E4_1BC43FA7E5B5__INCLUDED_)
