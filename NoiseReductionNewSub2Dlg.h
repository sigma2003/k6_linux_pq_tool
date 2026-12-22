/*
*SPDX-FileContributor:  NoiseReductionNewSub2 implementation, modify the read/write register address and function.
*/
#if !defined(AFX_NOISEREDUCTIONNEWSUB2DLG_H__E5054FC8_5CD8_49EB_8BB9_2A985B2EAFF2__INCLUDED_)
#define AFX_NOISEREDUCTIONNEWSUB2DLG_H__E5054FC8_5CD8_49EB_8BB9_2A985B2EAFF2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NoiseReductionNewSub2Dlg.h : header file
//

#define TNR_THR_MAXVAL 255
#define TNR_FAC_MAXVAL 255
#define TNR_SLP_MAXVAL 16383

#include "NRItemTNRDlg.h"
typedef struct{
	int th_0;
	int th_1;
	int th_2;
	int th_3;
	int th_4;
	int slp_0;
	int slp_1;
	int slp_2;
	int slp_3;
	int slp_4;
	int slp_5;
	int fac_0;
	int fac_1;
	int fac_2;
	int fac_3;
	int fac_4;
	int fac_5;
	int alpha_init;
}TNR_PARA;

typedef struct 
{
	int tnr_map_en;
	TNR_PARA  tnr_para;
	TNR_PARA  v_tnr_para;
} TNR_REG;

typedef struct
{
	int tnr_map_en;
	TNR_PARA tnr_para;
} TNR_C_REG;

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub2Dlg dialog

class CNoiseReductionNewSub2Dlg : public CDialog
{
// Construction
private:
	void CreateSubDlg();
	void TabTnrCtrl(int nIndex, BOOL bSetValue=TRUE);
	double TransferValue(BOOL bPointToValue, double value);
	BOOL CheckIsPoint(CPoint point);
	BOOL CheckRange(CPoint point);
	CRect m_rectTNR;
	CPoint m_ptDropTNR;
	BYTE m_nSetPtSelTNR;
	BOOL m_bDropStartTNR, m_bMovePtTNR;

public:
	CNoiseReductionNewSub2Dlg(CWnd* pParent = NULL);   // standard constructor
	void InitialValue();
	int HandleSlp(int slp, BOOL bSetHW);
	void SetModifiedValue(int PtSelTNR);
	void SetValue(int nID, int nItem);
	void GetValue();
	void SetDlgItem();
	void DrawTNRMapCurve();
	void CalcValue(TNR_SET *pTNRSet);
	void UpdateTNRValue(int TNRIndex,int nIDC, WORD value);
	CNRItemTNRDlg m_pDlgTNR[NR_TAB_NUM];// For VIP Table
	BYTE m_bTNRMapEnable[MAP_SRCINDEX_MAX_NUM];
	BYTE m_byNRSrcIndex[MAP_SRC_NUM];
	int nNRSub2MapSrcSel,nNRSub2MapSrcIdxSel;
	int m_nTNRTabSel;
	TNR_REG m_tnrReg;
	TNR_C_REG m_tnrCReg;
	friend class CNoiseReductionDlg;
	friend class CNRItemTNRDlg;

// Dialog Data
	//{{AFX_DATA(CNoiseReductionNewSub2Dlg)
	enum { IDD = IDD_DIALOG_NR_NEW_SUB2 };
	CTabCtrl	m_ctrlTabTNR;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNoiseReductionNewSub2Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	unsigned long HistValue[16];
	unsigned long HistAll;
	int m_bShowHistogram;
	void SetApplyTo(int srcIdx, int typeIdx);

	// Generated message map functions
	//{{AFX_MSG(CNoiseReductionNewSub2Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnSelchangeTabTnr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnGetHistogram();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NOISEREDUCTIONNEWSUB2DLG_H__E5054FC8_5CD8_49EB_8BB9_2A985B2EAFF2__INCLUDED_)
