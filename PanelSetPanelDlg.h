#if !defined(AFX_PANELSETCLOCKDLG_H__4DEA82F5_55BA_4A54_8BB6_24990536F581__INCLUDED_)
#define AFX_PANELSETCLOCKDLG_H__4DEA82F5_55BA_4A54_8BB6_24990536F581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PanelSetPanelDlg.h : header file
//
#include "ListCtrlEx.h"
/////////////////////////////////////////////////////////////////////////////
// CPanelSetPanelDlg dialog

class CPanelSetPanelDlg : public CDialog
{
// Construction
public:
	CPanelSetPanelDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPanelSetPanelDlg)
	enum { IDD = IDD_DIALOG_PANEL_SET_PANEL };
	//CButton	m_chkShow100Hz;
	CListCtrlEx	m_ctrlListPwrSeq;
	CStatic	m_staticPwrSeq;
	CEdit m_ctrledit_H_S_S;
	CEdit m_ctrledit_V_S_S;
	CEdit m_ctrledit_H_D_E;
	CEdit m_ctrledit_V_D_E;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPanelSetPanelDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPanelSetPanelDlg)
	virtual BOOL OnInitDialog();
	void LoadPwrSeqImg();
	void DrawPwrSeq();
	void PwrSeqListModify();
	void SetPwrSeqItem();
	void CreatePwrSeqTable();
	void EnablePalSpecItem();
	void HideDialogItem();
	CDC m_MemDCPwrSeq;
	afx_msg void OnPaint();
	afx_msg void OnShowPll();
	afx_msg void OnMatchPll();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDeltaposSpinRefdiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinNdiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinTxDiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinFdDiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnGenPanelSet();
	afx_msg void OnLoadPanelSet();
	afx_msg void OnCalcSync();
	afx_msg void OnSpinHT(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVT(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinHPDS(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVPDS(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDropdownComboLvdsType();
	afx_msg void OnGetFineTune();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PANELSETCLOCKDLG_H__4DEA82F5_55BA_4A54_8BB6_24990536F581__INCLUDED_)
