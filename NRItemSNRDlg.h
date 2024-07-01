#if !defined(AFX_NRITEMSNRDLG_H__83BF91B3_F632_4596_AB4A_202F6CFD0E5E__INCLUDED_)
#define AFX_NRITEMSNRDLG_H__83BF91B3_F632_4596_AB4A_202F6CFD0E5E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NRItemSNRDlg.h : header file
//

#define SNR_MAP_TH_NUM 2
#define SNR_MAP_GAIN_NUM 2

typedef struct _SNR_SET
{
	BYTE snr_sel;
	BYTE snr_chk_middle_pxl;
	BYTE snr_th[SNR_MAP_TH_NUM];//th[1]: don't save to bin
	BYTE snr_gain[SNR_MAP_GAIN_NUM];
	WORD snr_slope;
}SNR_SET;

/////////////////////////////////////////////////////////////////////////////
// CNRItemSNRDlg dialog

class CNRItemSNRDlg : public CDialog
{
// Construction
private:
	BYTE GetRangeValue(int nIDC);
	BYTE GetLocalValue(int nIDC);
	void LimitRange(int &value, int min, int max);

public:
	CNRItemSNRDlg(CWnd* pParent = NULL);   // standard constructor
	SNR_SET m_SNRSet_Luma[MAP_SRCINDEX_MAX_NUM];//For VIP Table
	SNR_SET m_SNRSet_Chroma[MAP_SRCINDEX_MAX_NUM];//For VIP Table

	void SetDlgItem(int nID);
	void InitialValue(BYTE type, BYTE srcndex);
	void CalcSlope(SNR_SET *pSNRSet);
	
	BOOL UpdateValue(int nIDC, WORD value);

// Dialog Data
	//{{AFX_DATA(CNRItemSNRDlg)
	enum { IDD = IDD_DIALOG_NR_ITEM_SNR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNRItemSNRDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	double tmpSlope;
	// Generated message map functions
	//{{AFX_MSG(CNRItemSNRDlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposSpinSnr(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NRITEMSNRDLG_H__83BF91B3_F632_4596_AB4A_202F6CFD0E5E__INCLUDED_)
