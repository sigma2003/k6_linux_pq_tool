/*
*SPDX-FileContributor:  DCC interface, modify the read/write register address and function.
*/
#if !defined(AFX_DYNAMICCONTRASTSCENEDETECTDLG_H__C6C14F0B_4BCB_4323_8B0A_94FF45B6CB92__INCLUDED_)
#define AFX_DYNAMICCONTRASTSCENEDETECTDLG_H__C6C14F0B_4BCB_4323_8B0A_94FF45B6CB92__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DynamicContrastSceneDetectDlg.h : header file
//

enum
{
		SUB_DLG_1,
		SUB_DLG_2,
};

#include "ParamDefine.h"
#include "DCSceneDetSub1Dlg.h"
#include "DCSceneDetSub2Dlg.h"
#include "ColorAdjustTool.h"
/////////////////////////////////////////////////////////////////////////////
// CDynamicContrastSceneDetectDlg dialog

class CDynamicContrastSceneDetectDlg : public CDialog
{
// Construction
public:
	CDynamicContrastSceneDetectDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CUserCurveDlg;
	friend class CDCSceneDetSub1Dlg;
	friend class CDCSceneDetSub2Dlg;

	BOOL m_bShowAllItems;
	CUndoQueue<dcc_cfg> m_undoQueueSceneDC[MAP_SRCINDEX_MAX_NUM];
	void GetCurValue(dcc_cfg* pSWDCSet);
	void GetValue();
	void SetValue();
	void GetValueAll();
// Dialog Data
	//{{AFX_DATA(CDynamicContrastSceneDetectDlg)
	enum { IDD = IDD_DIALOG_DYNAMIC_CONTRAST_SCENE_DETECT };
	CStatic	m_staticDoID;
	CButton	m_btnRedo;
	CButton	m_btnUndo;
	CTabCtrl	m_ctrlTab;
	BOOL	m_bSync;
	//}}AFX_DATA
	
	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDynamicContrastSceneDetectDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	
	// Implementation
protected:
	CDCSceneDetSub1Dlg m_dlgSub1;
	CDCSceneDetSub2Dlg m_dlgSub2;
	CString strPassword;
	drop_cfg m_dropCfg[3];

	void CreatTab();
	void ShowVirtualHistogram();
	void InitSceneSelComboBox(int nInitSel=0);
	void UpdateAllAndSync();
	void UpdateUIValue();
	void UpdateSceneNo();
	void SaveSetFile(LPCTSTR strFileName);
	void LoadSetFile(LPCTSTR strFileName, int iRgn=-1);
	BOOL ImportXml(int nSelection = 100);
	BOOL ExportXml();
	// Generated message map functions
	//{{AFX_MSG(CDynamicContrastSceneDetectDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnGetValue();
	afx_msg void OnSetValue();
	afx_msg void OnReadXml();
	afx_msg void OnWriteXml();
	afx_msg void OnDestroy();
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	afx_msg void OnApplyAll();
	afx_msg void OnApplyTo();
	afx_msg void OnSaveDcSetFile();
	afx_msg void OnLoadDcSetFile();
	afx_msg void OnApplyToScene();
	afx_msg void OnGetValueALL();
	afx_msg void OnBtnApplyToChromaScene();
	afx_msg void OnBTNDCCImportValue();
	afx_msg void OnBTNDCCExportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DYNAMICCONTRASTSCENEDETECTDLG_H__C6C14F0B_4BCB_4323_8B0A_94FF45B6CB92__INCLUDED_)
