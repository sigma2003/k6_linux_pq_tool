#if !defined(AFX_MENUSETDLG_H__D07EA803_1B9B_4124_B370_A5BD06511DE0__INCLUDED_)
#define AFX_MENUSETDLG_H__D07EA803_1B9B_4124_B370_A5BD06511DE0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MenuSetDlg.h : header file
//
#include "GridCtrl_src/GridCtrl.h"
/////////////////////////////////////////////////////////////////////////////
// CMenuSetDlg dialog

#define SZ_SIZE			32
#define MENU_SRC_NUM	8
#define RES_SRC_NUM		2
#define SVD_SRC_NUM		3

enum{
	RES_480I		=0,
	RES_480P,
	RES_576I,
	RES_576P,
	RES_720P,
	RES_1035I,
	RES_1080I,
	RES_1080P30,
	RES_1080P,
	END_RES,
	END_RES_PLUS
};

enum{
	SVD_NTSC		=0,
	SVD_NTSC_443,
	SVD_PAL_IBGDH,
	SVD_PAL_M,
	SVD_PAL_CN,
	SVD_PAL_60,
	SVD_SECAM,
	END_SVD_SPEC,
};

typedef struct _MENU_SET_PIC_MODE
{
	TCHAR szPicModeName[SZ_SIZE];
	TCHAR szBrightness[SZ_SIZE];
	TCHAR szContrast[SZ_SIZE];
	TCHAR szSharpness[SZ_SIZE];
	TCHAR szColor[SZ_SIZE];
	TCHAR szTint[SZ_SIZE];
	TCHAR szStaticGamma[SZ_SIZE];
	TCHAR szBLE[SZ_SIZE];
	TCHAR szWLE[SZ_SIZE];
} MENU_SET_PIC_MODE;

typedef struct _MENU_SET_PIC_STD_RES
{
	TCHAR szPicStdResName[SZ_SIZE];
	TCHAR szBrightness[SZ_SIZE];
	TCHAR szContrast[SZ_SIZE];
	TCHAR szSharpness[SZ_SIZE];
	TCHAR szColor[SZ_SIZE];
	TCHAR szTint[SZ_SIZE];
	TCHAR szStaticGamma[SZ_SIZE];
	TCHAR szBLE[SZ_SIZE];
	TCHAR szWLE[SZ_SIZE];
	TCHAR szReserve[SZ_SIZE];
} MENU_SET_PIC_STD_RES;

typedef struct _MENU_SET_CT_MODE
{
	TCHAR szCTModeName[32];
	TCHAR szRGain[SZ_SIZE];
	TCHAR szGGain[SZ_SIZE];
	TCHAR szBGain[SZ_SIZE];
	TCHAR szROffset[SZ_SIZE];
	TCHAR szGOffset[SZ_SIZE];
	TCHAR szBOffset[SZ_SIZE];
	TCHAR szGammaTable[SZ_SIZE];
	TCHAR szBacklight[SZ_SIZE];
} MENU_SET_CT_MODE;

typedef struct _MENU_SET_CT_STD_RES
{
	TCHAR szCTStdResName[32];
	TCHAR szRGain[SZ_SIZE];
	TCHAR szGGain[SZ_SIZE];
	TCHAR szBGain[SZ_SIZE];
	TCHAR szROffset[SZ_SIZE];
	TCHAR szGOffset[SZ_SIZE];
	TCHAR szBOffset[SZ_SIZE];
	TCHAR szReserve[SZ_SIZE];
} MENU_SET_CT_STD_RES;

typedef struct _MENU_SET_OC
{
	TCHAR szHoverscan[SZ_SIZE];
	TCHAR szVoverscan[SZ_SIZE];
	TCHAR szHpostion[SZ_SIZE];
	TCHAR szVpostion[SZ_SIZE];
} MENU_SET_OC;

typedef struct _MENU_SET_PIC_CT
{
	TCHAR szVivid[SZ_SIZE];
	TCHAR szStandard[SZ_SIZE];
	TCHAR szMovie[SZ_SIZE];
	TCHAR szUser[SZ_SIZE];
} MENU_SET_PIC_CT;

typedef struct _MENU_SET_SRC_UNIT
{
	TCHAR szSrcName[SZ_SIZE];
	TCHAR szPicModeTitle[SZ_SIZE];
	MENU_SET_PIC_MODE mset_pic[4];
	TCHAR szReserve0[SZ_SIZE];
	TCHAR szCTModeTitle[SZ_SIZE];
	MENU_SET_CT_MODE mset_ct[4];
	TCHAR szReserve1[SZ_SIZE];
	TCHAR szOCTitle[SZ_SIZE];
	MENU_SET_OC mset_oc;
	TCHAR szReserve2[SZ_SIZE];
	TCHAR szDCTitle[SZ_SIZE];
	TCHAR szDC[SZ_SIZE];
	TCHAR szReserve3[SZ_SIZE];
	TCHAR szNRTitle[32];
	TCHAR szNR[SZ_SIZE];
	TCHAR szReserve4[SZ_SIZE];
	TCHAR szDefPicModeTitle[SZ_SIZE];
	TCHAR szDefPicMode[SZ_SIZE];
	TCHAR szReserve5[SZ_SIZE];
	TCHAR szPicCTTitle[SZ_SIZE];
	MENU_SET_PIC_CT mset_pic_ct;
	TCHAR szReserve6[SZ_SIZE];
	TCHAR szClrWhiteTitle[SZ_SIZE];
	TCHAR szClrWhite[SZ_SIZE];
	TCHAR szReserve7[SZ_SIZE];
	TCHAR szAdpDimmTitle[SZ_SIZE];
	TCHAR szAdpDimm[SZ_SIZE];
	TCHAR szReserve8[SZ_SIZE];
	TCHAR szRGBRangeTitle[SZ_SIZE];
	TCHAR szRGBRange[SZ_SIZE];
	TCHAR szReserve9[SZ_SIZE];
	TCHAR szMEMCTitle[SZ_SIZE];
	TCHAR szMEMC[SZ_SIZE];
	TCHAR szReserve10[SZ_SIZE];
} MENU_SET_SRC_UNIT;

typedef struct _MENU_SET_SRC
{
	MENU_SET_SRC_UNIT unitName;
	MENU_SET_SRC_UNIT unitValue;
} MENU_SET_SRC;

typedef struct _MENU_SET_SRC_RES_PIC_UNIT
{
	TCHAR szSrcTitle[SZ_SIZE];
	MENU_SET_PIC_STD_RES mset_pic_res;
}MENU_SET_SRC_RES_PIC_UNIT;

typedef struct _MENU_SET_SRC_RES_CT_UNIT
{
	TCHAR szSrcTitle[SZ_SIZE];
	MENU_SET_CT_STD_RES mset_ct_res;
}MENU_SET_SRC_RES_CT_UNIT;

typedef struct _MENU_SET_SRC_RES_UNIT
{
	MENU_SET_SRC_RES_PIC_UNIT mset_pic_res_unit[RES_SRC_NUM];
	MENU_SET_SRC_RES_CT_UNIT mset_ct_res_unit[RES_SRC_NUM];
}MENU_SET_SRC_RES_UNIT;

typedef struct _MENU_SET_SVD_SPEC_UNIT
{
	TCHAR szSpecName[SZ_SIZE];
	TCHAR szBrightness[SZ_SIZE];
	TCHAR szContrast[SZ_SIZE];
	TCHAR szSaturation[SZ_SIZE];
	TCHAR szHue[SZ_SIZE];
	TCHAR szPriCTI[SZ_SIZE];
	TCHAR szSecCTI[SZ_SIZE];
	TCHAR szLTI[SZ_SIZE];
	TCHAR szLDLY[SZ_SIZE];
	TCHAR szFilter[SZ_SIZE];
	TCHAR sz3DOption[SZ_SIZE];
	TCHAR szHPosition[SZ_SIZE];
	TCHAR szVPosition[SZ_SIZE];
}MENU_SET_SVD_SPEC_UNIT;

typedef struct _MENU_SET_SVD_SRC_UNIT
{
	TCHAR szSrcTitle[SZ_SIZE];
	TCHAR szSVDTitle[SZ_SIZE];
	MENU_SET_SVD_SPEC_UNIT mset_svd_spec_unit[END_SVD_SPEC];
}MENU_SET_SVD_SRC_UNIT;

typedef struct _MENU_SET_SVD_SRC
{
	MENU_SET_SVD_SRC_UNIT unitName;
	MENU_SET_SVD_SRC_UNIT unitValue;
} MENU_SET_SVD_SRC;

class CMenuSetDlg : public CDialog
{
// Construction
public:
	CMenuSetDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMenuSetDlg)
	enum { IDD = IDD_DIALOG_MENU_SET };
		// NOTE: the ClassWizard will add data members here
    BOOL    m_bRejectEditAttempts;
    BOOL    m_bRejectEditChanges;
	int		m_nGridSel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMenuSetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

	static BOOL CALLBACK GridCallback(GV_DISPINFO *pDispInfo, LPARAM lParam);

// Implementation
protected:
	CGridCtrl m_GridVIPNormal, m_GridVIPRes, m_GridADC;
	void InitialGirdVIPNormal(CGridCtrl* pGrid);
	void InitialGirdVIPRes(CGridCtrl* pGrid);
	void InitialGirdADC(CGridCtrl* pGrid);
	void GetValue(int nRows);
	void GetValueExt(int nRows);
	void SetGridCellReadonly(int nRow, int nCol, bool bEnable, CGridCtrl* pGrid);
	void SetGridShow();

	// Generated message map functions
	//{{AFX_MSG(CMenuSetDlg)
	virtual BOOL OnInitDialog();
    afx_msg void OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridStartEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridStartSelChange(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridEndSelChange(NMHDR *pNotifyStruct, LRESULT* pResult);
    afx_msg void OnGridBeginDrag(NMHDR *pNotifyStruct, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MENUSETDLG_H__D07EA803_1B9B_4124_B370_A5BD06511DE0__INCLUDED_)
