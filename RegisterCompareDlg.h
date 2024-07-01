/*
*SPDX-FileContributor:  REGISTERCOMPAREDLG implementation, modify the read/write register address and function.
*/
#if !defined(AFX_REGISTERCOMPAREDLG_H__8ACD4240_80AC_4432_9D8D_4A9DB9D34104__INCLUDED_)
#define AFX_REGISTERCOMPAREDLG_H__8ACD4240_80AC_4432_9D8D_4A9DB9D34104__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif 
#include "Resource.h"
#include "GridCtrl_src/GridCtrl.h"
#include "AutoComplete/AutoCompl.h"
#include<vector>
enum
{
	YELLOW_LIGHT = 0,
	MAGENTA_LIGHT,
	CYAN_LIGHT,
	RED_LIGHT,
	GREEN_LIGHT,
	BLUE_LIGHT,
	END_COLOR
};

enum
{
	ADDR_ALL = -1,
	ADDR_1000 = 0,
	ADDR_1010,
	ADDR_1020,
	ADDR_1030,
	ADDR_1040,
	ADDR_2000,
	ADDR_2040,
	ADDR_4040,
	ADDR_4060,
	ADDR_4080,
	ADDR_40C0,
	ADDR_40D0,
	ADDR_40F0,
	ADDR_NUM
};

enum SIZE_MODE
{
	SIZE_BYTE = 16,
	SIZE_DWORD = 4,
	SIZE_WORD = 8
};

enum SEL_MODE
{
	SEL_SINGLE = 0,
	SEL_MULTI,
};

#define	DATA_NUM	1024

typedef CArrayM<DWORD, DWORD&> DWARRAY;
typedef CArrayM<DWARRAY, DWARRAY&> DDWARRAY;
typedef CArrayM<BYTE, BYTE&> BYARRAY;
typedef CArrayM<BYARRAY, BYARRAY&> DBYARRAY;

typedef struct _LOCATE
{
	int nRow;
	int nCol;
} LOCATE;

typedef struct _REG_DATA_ITEM
{
	DWORD dwAddress;
	TCHAR szName[32];
	UINT nRangeLow;
	UINT nRangeHigh;
	TCHAR szDescription[1024];
}REG_DATA_ITEM;

typedef struct _REG_DATA
{
	TCHAR szbit[512];
	TCHAR szName[1024];
	TCHAR szRW[512];
}REG_DATA;

typedef struct _REG_DATA_GROUP
{
	CPtrList regItemVIP[16];
	CPtrList regItemSVD;
}REG_DATA_GROUP;

typedef CArrayM<REG_DATA_ITEM, REG_DATA_ITEM&> REG_DATA_ITEM_ARRAY;

class CRegisterCompareDlg : public CDialog
{
	// Construction
public:
	CRegisterCompareDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRegisterCompareDlg();

	// Dialog Data
	//{{AFX_DATA(CRegisterCompareDlg)
	enum { IDD = IDD_DIALOG_REG_COMP };
	CListCtrl	m_ctrlListReg;
	CComboBox	m_cmbAddrRight;
	CComboBox	m_cmbAddrLeft;
	int		m_nSizeSel;
	int		m_nAddrLeftSel;
	int		m_nAddrRightSel;
	//}}AFX_DATA
	// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRegisterCompareDlg)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

	// Implementation
protected:

	BOOL    m_bRejectEditAttempts;
	BOOL    m_bRejectEditChanges;
	BOOL	m_bMarkDiff;
	BOOL	m_bSyncAddr;
	BOOL	m_bSetAllAddr;
	BOOL    m_bDowrd;
	CAutoComplete m_acRegSch;
	REG_DATA_GROUP m_regData;
	DDWARRAY	m_dwDataLeft;
	DDWARRAY	m_dwDataRight;
	DBYARRAY	m_byColor;
	DWORD m_dwAddrHeadLeft, m_dwAddrHeadRight;
	SIZE_MODE m_sizeMode;
	LOCATE m_selStart;
	LOCATE m_selEnd;
	BOOL m_bFirstInitial;
	LONG m_lLastScollPosLeft;
	LONG m_lLastScollPosRight;

	CGridCtrl m_GridLeft;
	CGridCtrl m_GridRight;
	void GetValue(DDWARRAY &dwData, CComboBox* pCombo, CGridCtrl *pGrid, int nRows);
	void ShowTransData(CComboBox *pCombo, int nListMode = SEL_SINGLE);
	void CreateIni(CString filekey, CString configdir, CString filename);
	bool ReadIni(CString filekey, CString addrHead, CString section, CString filePath, REG_DATA &configInfo);
	bool GetIniInfo(DWORD dwAddress, REG_DATA &configInfo);
	void LoadReg(LPCTSTR szFile);
	int GetRegItem(REG_DATA_ITEM_ARRAY &regItems, DWORD dwAddressStart, DWORD dwAddressEnd = 0, int nListMode = SEL_SINGLE);
	void SetColorDataAll();
	void SetColorData(IN int nIndeColor, IN DWORD dwAddr);
	void TransRegItemToCell(IN DWORD dwAddrBase, IN REG_DATA_ITEM* pregItem, OUT int &nStart, OUT int &nNum);
	void SetGridItem(int nCtrlID, GV_DISPINFO *pDispInfo);
	void AddRegItemToList(DWORD dwAddress, PCTSTR bit= NULL, PCTSTR szName = NULL, PCTSTR RorW = NULL);
	void ClearAllRegItemFromList();
	void CreateRegListTable();
	void SortRegData();
	int Partition(int nIndex, int left, int right);
	void QuickSort(int nIndex, int left, int right);
	void Swap(int nIndex, int a, int b);
	int Compare(int nIndex, int a, int b);
	void DumpToFile(FILE *fp, DDWARRAY &dwData, int nIndex);
	void SaveFile(DDWARRAY &dwData, int nIndex);
	void LoadFile(DDWARRAY &dwData);
	void ReadFromDump(DDWARRAY &dwData, int nCase, int nIndexHigh, int nIndexLow, DWORD *dwValue);
	void ReleaseData();
	void SetSizeMode(const SIZE_MODE nSizeMode);
	void SetGridUI(CGridCtrl *pGrid, int nRows);
	static UINT __cdecl GetValueLeftThread(LPVOID pParam);
	static UINT __cdecl GetValueRightThread(LPVOID pParam);

	static BOOL CALLBACK GridCallback(GV_DISPINFO *pDispInfo, LPARAM lParam);

	// Generated message map functions
	//{{AFX_MSG(CRegisterCompareDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGridLeftDblClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftRClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftStartEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftStartSelChange(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftEndSelChange(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridLeftBeginDrag(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightDblClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightRClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightStartEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightStartSelChange(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightEndSelChange(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridRightBeginDrag(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGetValueLeft();
	afx_msg void OnGetValueRight();
	afx_msg void OnLoadReg();
	afx_msg void OnDestroy();
	afx_msg LRESULT OnGridVScroll(WPARAM wParam,LPARAM lParam);
	afx_msg void OnSetValueLeft();
	afx_msg void OnSetValueRight();
	afx_msg void OnLeftSave();
	afx_msg void OnRightSave();
	afx_msg void OnLeftLoad();
	afx_msg void OnRightLoad();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REGISTERCOMPAREDLG_H__8ACD4240_80AC_4432_9D8D_4A9DB9D34104__INCLUDED_)
