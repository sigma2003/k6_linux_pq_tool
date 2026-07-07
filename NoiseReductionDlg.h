/*
*SPDX-FileContributor:  NR implementation, modify the read/write register address and function.
*/
#if !defined(AFX_NOISEREDUCTIONDLG_H__92457092_1625_40D4_845A_8BFD5272BFBA__INCLUDED_)
#define AFX_NOISEREDUCTIONDLG_H__92457092_1625_40D4_845A_8BFD5272BFBA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NoiseReductionDlg.h : header file
//
#define ID_ALL -1
#define ID_SLP -2

#define NR_TAB_SEL_NR 0
#define NR_TAB_SEL_TNR 1
#define NR_TAB_SEL_TNR_SNR 2
#define NR_TAB_SEL_TNRC 3
#define NR_TAB_SEL_TNRZ 4
#define NR_TAB_SEL_TNRZC 5
#define NR_TAB_SEL_SNR1 6
#define NR_TAB_SEL_SNR2 7
#define NR_TAB_SEL_NM 8
#define NR_TAB_SEL_MNR 9
#define NR_TAB_SEL_NUM 10

enum
{
	TNR_TAB_TNR,
	TNR_TAB_TNRSNR,
	TNR_TAB_TNRC,
	TNR_TAB_TNRZ,
	TNR_TAB_TNRZC,
	TNR_TAB_NUM
};
enum
{
	TNR_TAB_TNR_V,//before Scaler
	TNR_TAB_TNRZ_V,//after Scaler
	NR_V_TAB_NUM,
};
enum
{
	SNR_TAB_1,//before Scaler
	SNR_TAB_2,//after Scaler
	SNR_TAB_NUM,
};

#include "NoiseMeterDlg.h"
#include "ParamDefine.h"
#include "NoiseReductionNewSub1Dlg.h"
#include "NoiseReductionNewSub2Dlg.h"
#include "NoiseReductionNewSub3Dlg.h"
#include "CMnrDlg.h"
/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionDlg dialog

class CNoiseReductionDlg : public CDialog
{
// Construction
private:
	void ChangeTabSel(int nIndex);
	void CreateSubDlg();
	void InitialValue();
	void GetValue();
	void SetValue();
	void SetDlgItem();
	void ApplyToIndex(int srcIdx, int typeIdx);
	CString GetXmlPath();
	BOOL ImportXml(int nSelection = 100);
	BOOL ExportXml();
	void ResetComboMapSrc();

public:
	CNoiseReductionDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CNoiseReductionNewSub1Dlg; //NR_TAB_SEL_NR
	friend class CNoiseReductionNewSub2Dlg; //NR_TAB_SEL_TNR
	friend class CNoiseReductionNewSub3Dlg; //NR_TAB_SEL_SNR
	friend class NoiseMeterDlg;//NR_TAB_SEL_NM
	friend class CMnrDlg;//NR_TAB_SEL_NM
	CNoiseReductionNewSub1Dlg m_dlgNRSub1; //NR_TAB_SEL_NR
	CNoiseReductionNewSub2Dlg m_dlgNRSub2[TNR_TAB_NUM]; //NR_TAB_SEL_TNR
	CNoiseReductionNewSub3Dlg m_dlgNRSub3[SNR_TAB_NUM]; //NR_TAB_SEL_SNR
	CNoiseReductionNewSub2Dlg m_dlgNRSub4[NR_V_TAB_NUM]; //NR_TAB_SEL_TNR
	NoiseMeterDlg m_dlgNoiseMeter;
	CMnrDlg m_dlgMnr;
	BYTE m_byNRSrcIndex[MAP_SRC_NUM];
	int m_nNRMapIdxSel;
	int m_nNRMapSrcSel;
	int m_nNRTabSel;
	BOOL m_bNRSync;
	int m_nHistSel;
	int m_TnrTabNum;
	int m_SnrTabNum;
	
	nr_common m_nrdata;

// Dialog Data
	//{{AFX_DATA(CNoiseReductionDlg)
	enum { IDD = IDD_DIALOG_NOISE_REDUCTION };
	CTabCtrl	m_ctrlTabNRNew;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNoiseReductionDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNoiseReductionDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnReadXml();
	afx_msg void OnWriteXml();
	afx_msg void OnApplyAll();
	afx_msg void OnApplyTo();
	afx_msg void OnApplyCurrent();
	afx_msg void OnSelchangeTabNrNew(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetIndex();	
	afx_msg void OnResumeNradjust();
	afx_msg void OnBTNNRExportValue();
	afx_msg void OnBTNNRImportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NOISEREDUCTIONDLG_H__92457092_1625_40D4_845A_8BFD5272BFBA__INCLUDED_)
