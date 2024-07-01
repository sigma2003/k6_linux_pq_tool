/*
*SPDX-FileContributor:  NoiseReductionNewSub3 implementation, modify the read/write register address and function.
*/
#if !defined(AFX_NOISEREDUCTIONNEWSUB3DLG_H__53F3837E_550A_4829_8A4F_A33DF8D6A7E5__INCLUDED_)
#define AFX_NOISEREDUCTIONNEWSUB3DLG_H__53F3837E_550A_4829_8A4F_A33DF8D6A7E5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NoiseReductionNewSub3Dlg.h : header file
//

#define SNR_TH_MAXVAL 255
#define SNR_GAIN_MAXVAL 255
#define SNR_SLP_MAXVAL 63

#include "NRItemSNRDlg.h"

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub3Dlg dialog
typedef struct{
	int snr_sel;
	int chk_middle_pxl;
	int th_1;
	int gain_1;
	int gain_2;
	int slope;
}SNR_PARA;

typedef struct{
	int snr_bypass;
	SNR_PARA  snr_para[2];
}SNR_REG;
class CNoiseReductionNewSub3Dlg : public CDialog
{
// Construction
private:
	void CreateSubDlg();
	void TabSnrCtrl(int nIndex, BOOL bSetValue=TRUE);
	void DrawSNRValue(CPoint pt, DPOINT dptValue, void *pDC, int nIDC, int index);
	void DrawSNRSlope(void *pDC, BYTE setPtSelSNR, BOOL bLuma);
	BOOL CheckIsPoint(CPoint point);
	BOOL CheckRange(CPoint point);
	void SetSNRByPassValue();
	CRect m_rectSNRLuma, m_rectSNRChroma;
	CPoint m_ptDropSNRLuma, m_ptDropSNRChroma;
	BYTE m_nSetPtSelSNRLuma, m_nSetPtSelSNRChroma;
	BOOL m_bStartPtSNRLuma, m_bStartPtSNRChroma, m_bMovePtSNRLuma, m_bMovePtSNRChroma;

public:
	CNoiseReductionNewSub3Dlg(CWnd* pParent = NULL);   // standard constructor
	void InitialValue();
	void SetModifiedValue(int PtSelSNR, BOOL bLuma);
	void SetValue(int nID, int nItem);
	void GetValue();
	void SetDlgItem();
	void DrawSNRMapCurve();
	void CalcValue(SNR_SET *pSNRSet);
	void UpdateSNRValue(int SNRIndex,int nIDC, WORD value);
	CNRItemSNRDlg m_pDlgSNR[NR_TAB_NUM];// For VIP Table
	BOOL m_bSNR1ByPass[MAP_SRCINDEX_MAX_NUM];
	BOOL m_bSNR2ByPass[MAP_SRCINDEX_MAX_NUM];
	BYTE m_byNRSrcIndex[MAP_SRC_NUM];
	int nNRSub3MapSrcSel,nNRSub3MapSrcIdxSel;
	SNR_REG m_snrReg;
	//BOOL m_bSNRMapBypass;

	friend class CNoiseReductionDlg;
	friend class CNRItemSNRDlg;
	int m_nSNRTabSel;
// Dialog Data
	//{{AFX_DATA(CNoiseReductionNewSub3Dlg)
	enum { IDD = IDD_DIALOG_NR_NEW_SUB3 };
	CTabCtrl	m_ctrlTabSNR;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNoiseReductionNewSub3Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	void SetApplyTo(int srcIdx, int typeIdx);

	// Generated message map functions
	//{{AFX_MSG(CNoiseReductionNewSub3Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSelchangeTabSnr(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NOISEREDUCTIONNEWSUB3DLG_H__53F3837E_550A_4829_8A4F_A33DF8D6A7E5__INCLUDED_)
