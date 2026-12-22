#if !defined(AFX_NRITEMTNRDLG_H__383BA1F8_32D2_409B_9C29_79C40B02948C__INCLUDED_)
#define AFX_NRITEMTNRDLG_H__383BA1F8_32D2_409B_9C29_79C40B02948C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NRItemTNRDlg.h : header file
//
#define TNR_ALPHA_INIT_MAX 127

#define TNR_MAP_THR_NUM 5
#define TNR_MAP_SLP_NUM 6
#define TNR_MAP_FAC_NUM 6

typedef struct _TNR_SET
{
	WORD tnr_map_thr[TNR_MAP_THR_NUM+1];//Thr5 don't save to bin
	int tnr_map_slp[TNR_MAP_SLP_NUM];
	BYTE tnr_map_fac[TNR_MAP_FAC_NUM+1];//Fac6 don't save to bin
	int alpha_init;
}TNR_SET;

/////////////////////////////////////////////////////////////////////////////
// CNRItemTNRDlg dialog

class CNRItemTNRDlg : public CDialog
{
// Construction
private:
	WORD GetLocalValue(int nIDC);
	void LimitRange(int &value, int min, int max);

public:
	CNRItemTNRDlg(CWnd* pParent = NULL);   // standard constructor
	TNR_SET m_TNRSet[MAP_SRCINDEX_MAX_NUM];//For VIP Table
	BOOL m_bIsCurGetPage;

	BOOL UpdateValue(int nIDC, WORD value);
	void SetDlgItem(int nID);
	void InitialValue(BYTE type, BYTE srcndex);
	BYTE GetTNRDiv();
	void CalcSlope(TNR_SET *pTNRSet);
	int GetActiveMapIdx();

// Dialog Data
	//{{AFX_DATA(CNRItemTNRDlg)
	enum { IDD = IDD_DIALOG_NR_ITEM_TNR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNRItemTNRDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNRItemTNRDlg)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposSpinThr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinFac(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinAlphaInit(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NRITEMTNRDLG_H__383BA1F8_32D2_409B_9C29_79C40B02948C__INCLUDED_)
