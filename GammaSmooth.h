#if !defined(AFX_GAMMASMOOTH_H__079BFD91_3F18_4819_BB01_8C1D2B15DDC8__INCLUDED_)
#define AFX_GAMMASMOOTH_H__079BFD91_3F18_4819_BB01_8C1D2B15DDC8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaSmooth.h : header file
//

#include "ListCtrlEx.h"

#define FLAG_NONE	0
#define FLAG_FIRST	1
#define FLAG_LAST	2

#define COLOR_R		0
#define COLOR_G		1
#define COLOR_B		2

enum{
	COL_INDEX = 0,
	COL_RED,
	COL_GREEN,
	COL_BLUE,
	COL_FLAG,
	COL_COMMENT
};

/////////////////////////////////////////////////////////////////////////////
// CGammaSmooth dialog

class CGammaSmooth : public CDialog
{
// Construction
public:
	CGammaSmooth(CWnd* pParent = NULL);   // standard constructor
	friend class CFineTuneDlg;
	BOOL SmoothGammaCount(int bUpdateR,int bUpdateG,int bUpdateB);

	class CCustomSmoothTab
	{
	public:
		CIntArray m_IndexArray;
		CStringArray m_CommentArray;
		int m_nFirstIndex;
		int m_nLastIndex;

		CCustomSmoothTab(){m_nFirstIndex = -1; m_nLastIndex = -1;}
		void BackupList(const CListCtrl& listCtrl);
	};


// Dialog Data
	//{{AFX_DATA(CGammaSmooth)
	enum { IDD = IDD_DIALOG_GAMMA_SMOOTH };
	CListCtrlEx	m_ctrlListSmoothPoint;
	int		m_nSmoothIntervalCmbIndex;
	int		m_nSmoothStartCmbIndex;
	int		m_nSmoothEndCmbIndex;
	BOOL	m_bSmoothG;
	BOOL	m_bSmoothB;
	BOOL	m_bSmoothR;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaSmooth)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_nSmoothInterval, m_nSmoothStartIndex, m_nSmoothEndIndex;
	BOOL m_bFirstPTEnable;
	BOOL m_bLastPTEnable;
	CCustomSmoothTab m_tabSmooth;
	
	void InitSmoothInterval(CComboBox* pCombo);
	void InitSmoothStartIndex(CComboBox* pCombo);
	void InitSmoothEndIndex(CComboBox* pCombo);
	void CreateSmoothPointTable();
	void SetCustomSmoothData(COLORRGB* prgbGamma, int nColor, int &nStart, int &nEnd, CFoldPointList *pSList);
	BOOL LoadGammaSmoothTable(LPCTSTR szFile);
	void SaveGammaSmoothTable(LPCTSTR szFile);
	void SetGammaTableText();
	void AddSmoothPointToList(int nQueGammaIndex, int nFlag, LPCTSTR szComment=NULL);
	void RestoreList(CListCtrl& listCtrl, CCustomSmoothTab &tabSmooth);
	
	// Generated message map functions
	//{{AFX_MSG(CGammaSmooth)
	virtual BOOL OnInitDialog();
	afx_msg void OnSmoothGamma();
	afx_msg void OnPaint();
	afx_msg void OnRclickListSmoothPoint(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCustomSmooth();
	afx_msg void OnClickListSmoothPoint(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLoadFile();
	afx_msg void OnSaveFile();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMASMOOTH_H__079BFD91_3F18_4819_BB01_8C1D2B15DDC8__INCLUDED_)
