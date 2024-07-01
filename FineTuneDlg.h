#if !defined(AFX_FINETUNEDLG_H__E1D9DBB4_AFBE_4169_9BA3_B95DFCA76DDC__INCLUDED_)
#define AFX_FINETUNEDLG_H__E1D9DBB4_AFBE_4169_9BA3_B95DFCA76DDC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FineTuneDlg.h : header file
//

#include "GammaSmooth.h"
#include "GammaVirtualPanel.h"
#include "GammaManualDlg.h"
#include "ParamDefine.h"
#include "Global.h"

#define DROP_SCALE_PIXEL		0
#define DROP_SCALE_CURVE		1

#define	DROP_COLOR_WHITE		0
#define	DROP_COLOR_RED			1
#define	DROP_COLOR_GREEN		2
#define	DROP_COLOR_BLUE			3

typedef struct _GAMMA_DATA
{
	COLORRGB gamma[1024];
	UINT nID;
} GAMMA_DATA, *LPGAMMA_DATA;

#define MAX_GAMMA_HISTORY	20

/////////////////////////////////////////////////////////////////////////////
// CFineTuneDlg dialog

class CFineTuneDlg : public CDialog
{
// Construction
public:
	CFineTuneDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CFineTuneDlg();
	CStatic* m_pStaticMsg;
	CProgressCtrl* m_pProgress;
	CStatic* m_pStaticPercent;
	void AutoSmoothGamma();

	friend class CGammaSmooth;
	friend class CGammaVirtualPanel;

	void AddQueue(BOOL bRedraw=TRUE);


// Dialog Data
	//{{AFX_DATA(CFineTuneDlg)
	enum { IDD = IDD_DIALOG_FINE_TUNE };
	CTabCtrl	m_ctrlTabFineTuneTool;
	CListCtrl	m_ctrlListGamma;
	CStatic	m_ctrlStaticPercent;
	CProgressCtrl	m_ctrlProgress;
	CStatic	m_ctrlStaticMsg;
	int		m_nScaledType;
	int		m_nDropColor;
	CString	m_strMsg;
	CString	m_strPercent;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFineTuneDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CGammaSmooth m_dlgGammaSmooth;
	CGammaVirtualPanel m_dlgGammaVirtualPanel;
	CGammaManualDlg m_dlgGammaManual;

	COLORRGB m_prgbOffset[GAMMA_LEVEL_TOTAL];
	int m_nToolTabIndexSel;
	int m_nSmoothExt;
	int m_nStartX, m_nEndX;
	DPOINT m_dptSGHit;
	DPOINT m_dptStart;
	double m_dOffset;
	CRect m_rectGamma;
	CRect m_rectScale;
	BOOL m_bMouseDown;
	CDC m_MemDCBK;
	CBitmap m_MemBitmapBK, *m_pOldBitBK;

	int m_nFocusItem;
	int m_nRegionSize;
	int m_nMinX, m_nMaxX, m_nMinY, m_nMaxY;
	int m_nIntervalStart, m_nIntervalEnd;
	void GetRegion(int nFocus, int nSize, int* piMinX, int* piMaxX, int* piMinY, int* piMaxY);
	
	void SetRadioGammaSrc(int nSrcType);
	void SetRadioScale(int nScaleType);
	void SetEditItemData(int nItem);
	void DrawGammaTableCurve();
	void DrawScaleGammaCurve();
	void CreateGammaTable();
	void SetGammaTableText();
	void UpdateGammaTable(int nIndex, double dValue, double* pdGamma);
	void SetRadioScaleColor(int nDropColorSel);
	void SetExcelResult(Worksheets* pexSheets, CHROMATICITY* pcmMeasure);
	void SaveExcelFile(_Workbook* pexBook);
	void SetTableIndexSel(const int nIndex);
	void DrawMemDC();

	CPtrList m_GammaDataList;
	int m_nCurQueSel;
	int m_nCurQueID;
	UINT m_nDoCount;
	void BackupData(GAMMA_DATA *gammaData);
	void RestoreData(GAMMA_DATA *gammaData);
	void InitialQueue();
	void AddTailQueue(BOOL bRedraw=TRUE);
	void RemoveHeadQueue();
	void RemoveTailQueue();
	void RemoveAllQueue();
	void SetQueBtn();
	void ReadGammaXml(COLORRGB* prgbGamma, CStatic* pStaticMsg, CProgressCtrl* pProgress, CStatic* pStaticPercent);
	// Add by Ren begin
	static unsigned __stdcall MeasureLvXYFunc(LPVOID arg);
	static unsigned __stdcall RadioGammaSrcFunc(LPVOID arg);
	static unsigned __stdcall ReadGammaXmlFunc(LPVOID arg);
	static unsigned __stdcall LoadGammaFunc(LPVOID arg);
	static unsigned __stdcall UpdateScaleGammaFunc(LPVOID arg);
	static unsigned __stdcall UpdateWholeGammaFunc(LPVOID arg);
	// Add by Ren end

	// Generated message map functions
	//{{AFX_MSG(CFineTuneDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnModify();
	afx_msg void OnClickGammaList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPattern();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRadioGammaSrc();
	afx_msg void OnRadioScaledGamma();
	afx_msg void OnPrevInterval();
	afx_msg void OnNextInterval();
	afx_msg void OnScaleDecrease();
	afx_msg void OnScaleIncrease();
	afx_msg void OnLoadGamma();
	afx_msg void OnSaveGamma();
	afx_msg void OnRadioColor();
	afx_msg void OnMeasureLvXY();
	afx_msg void OnUpdateScaleGamma();
	afx_msg void OnUpdateWholeGamma();
	afx_msg void OnRclickListGammaTable(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnIndexPattern();
	afx_msg void OnSelchangeTabFinetuneTool(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnManualGamma();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnAddOffset();
	afx_msg void OnReadXml();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FINETUNEDLG_H__E1D9DBB4_AFBE_4169_9BA3_B95DFCA76DDC__INCLUDED_)
