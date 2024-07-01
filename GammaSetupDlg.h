/*
*SPDX-FileContributor:  GamaSetup implementation, modify the read/write register address and function.
*/
#if !defined(AFX_GAMMASETUPDLG_H__99CC8662_E9FF_4F97_B0F5_EE6683E5EA63__INCLUDED_)
#define AFX_GAMMASETUPDLG_H__99CC8662_E9FF_4F97_B0F5_EE6683E5EA63__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaSetupDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGammaSetupDlg dialog

class CGammaSetupDlg : public CDialog
{
	// Construction
public:
	CGammaSetupDlg(CWnd* pParent = NULL);   // standard constructor

	void InitInterval(CComboBox* pCombo);


	// Dialog Data
	//{{AFX_DATA(CGammaSetupDlg)
	enum { IDD = IDD_DIALOG_GAMMA_SETUP };
	CStatic	m_ctrlStaticPercent;
	CProgressCtrl	m_ctrlProgress;
	CStatic	m_ctrlStaticMsg;
	CString	m_strGammaTable1;
	CString	m_strGammaTable2;
	CString	m_strGammaTable3;
	CString	m_strGammaTable1Part;
	CString	m_strGammaTable2Part;
	CString	m_strGammaTable3Part;
	CString	m_strGammaTableLabel;
	BOOL	m_bAddGammaCRC;
	CString	m_strMsg;
	CString	m_strPercent;
	//}}AFX_DATA


	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaSetupDlg)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

	// Implementation
protected:

	CStatic* m_pStaticMsg;
	CProgressCtrl* m_pProgress;
	CStatic* m_pStaticPercent;

	int m_nCurLoop;
	BOOL m_bRebackToolMode; // For load result/dump file
	char m_szIntFile[MAX_PATH];
	COleSafeArray *saResult;
	COleSafeArray *saResultExt;
	COleSafeArray *saResultStr;
	COleSafeArray *saResultStrExt;

	void InitGammaLevel(CComboBox* pCombo); 
	void InitPanelPixel(CComboBox* pCombo);
	void InitDithering(CComboBox* pCombo);
	void SetTargetLvItems(int nLoadType);
	void SetTargetXYItems(int nLoadType);
	void SetEditDoubleText(int nCtrlID, double dValue);
	void GenerateMeasureData(CHROMATICITY** ppcmMeasure, COLORRGB** pprgbMeasure, COLORRGB** pprgbMax, COLORRGB** pprgbMin);
	void MeasurePanel(CHROMATICITY* pcmMeasure);
	void SetExcelResult(Worksheets* pexSheets, BOOL bIsDump);
	void SetExcelExtreme(int nIndex, BOOL bIsDump);
	void SetExcelMatrix(int nIndex);
	void SetExcelMeasureRGB(int nIndex, BOOL bIsDump);
	void SetExcelResultPattern(Worksheets* pexSheets, CHROMATICITY* pcmMeasure);
	void SaveExcelFilePattern(_Workbook* pexBook);
	void SaveExcelFile(_Workbook* pexBook, BOOL bHasDialog, BOOL bHasPassword);
	void MoveExcelFile();

	static unsigned __stdcall MeasureCorrectionFunc(LPVOID arg);
	void SetResultValue(int nLoop, BOOL bIsDump);
	bool GetExcelResult(int nLoop);
	void SetGammaPatternGen(BOOL bEnable);

	// Generated message map functions
	//{{AFX_MSG(CGammaSetupDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnRadioTargetLv();
	afx_msg void OnLoadTargetLv();
	afx_msg void OnRadioTargetXY();
	afx_msg void OnLoadTargetXY();
	afx_msg void OnMeasureCorrection();
	afx_msg void OnSaveGamma();
	afx_msg void OnMeasurePattern();
	afx_msg void OnSaveSetting();
	afx_msg void OnLoadSetting();
	afx_msg void OnChangeDir();
	afx_msg void OnLoadData();
	afx_msg void OnDestroy();
	afx_msg void OnGammaEnable();
	afx_msg void OnGammaDisable();
	LRESULT NotifyMeasureCorrection(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMASETUPDLG_H__99CC8662_E9FF_4F97_B0F5_EE6683E5EA63__INCLUDED_)
