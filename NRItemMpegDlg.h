/*
*SPDX-FileContributor:  NRITEMMPEG implementation, modify the read/write register address and function.
*/
#if !defined(AFX_NRITEMMPEGDLG_H__21284C91_36CD_42D5_AB8A_E124E6F18A60__INCLUDED_)
#define AFX_NRITEMMPEGDLG_H__21284C91_36CD_42D5_AB8A_E124E6F18A60__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NRItemMpegDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNRItemMpegDlg dialog

typedef struct _MPEG_NR_SET_
{
	int nB_NR_C;
	int nB_NR_S;

	int nM_NR_C;
	int nM_NR_S;
} MPEGNRSET, *LPMPEGNRSET;

class CNRItemMpegDlg : public CDialog
{
// Construction
public:
	CNRItemMpegDlg(CWnd* pParent = NULL);   // standard constructor

	// For VIP Table
	MPEGNRSET m_MpegNRSet[MAP_SRCINDEX_MAX_NUM];

	// For main window
	void SetDlgItem();
	void InitialValue(int nStrength, int i);

// Dialog Data
	//{{AFX_DATA(CNRItemMpegDlg)
	enum { IDD = IDD_DIALOG_NR_ITEM_MPEG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNRItemMpegDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(CNRItemMpegDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NRITEMMPEGDLG_H__21284C91_36CD_42D5_AB8A_E124E6F18A60__INCLUDED_)
