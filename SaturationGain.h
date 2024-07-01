/*
*SPDX-FileContributor:  CSaturationGainDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SATURATIONGAIN_H__DB72548D_236A_435C_B5B4_0EE583A299CB__INCLUDED_)
#define AFX_SATURATIONGAIN_H__DB72548D_236A_435C_B5B4_0EE583A299CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SaturationGain.h : header file
//
#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

/////////////////////////////////////////////////////////////////////////////
// SATURATION_GAIN dialog

typedef struct
{
	int EditID;
	int ScrollID;
}UI_Map;


class CSaturationGainDlg : public CDialog
{
// Construction
public:
	CSaturationGainDlg(CWnd* pParent = NULL);   // standard constructor
	Satgain_Common m_saturationGainData;
	UI_Map SatMap[17];
	BOOL bDpySatEn;
	BOOL bDpySatOpt;
	int CHIP_ID;
	int nDpySatAll;
	int nDpyHue;
	int cX0,cY0,cX1,cY1;
	void DrawBG(CMemDCEx &MemDC);
	void DrawFG(CMemDCEx &MemDC);
	int sat_gain[17];
	char szText_x[200];
	CRect mrectSaturation;
	BOOL m_bMouseDown;
	int m_nPtSel;
	void SelectPt(CPoint point);
	void MovePoint(CPoint point);
	void UpdateHW();
	//BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nSatGainSrcIdxSel;
	int m_nSatGainSrcSel;
	void GetInitialValue(BOOL bFromVIPTable);
	void DrawUI();
	CString GetXmlPath();
	void ImportXml(xml_node tab_node, int tab_idx);
	void ExportXml(xml_node tab_node, int tab_idx);
	// Dialog Data
	//{{AFX_DATA(SaturationGain)
	enum { IDD = IDD_DIALOG_SATURATIONGAIN };
	BOOL	m_bSyncWithTV;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SATURATIONGAIN)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void InitUIMapping();
	void UpdateEditBoxValue();
	void UpdateScrollBarValue();
	void SetEditBoxValue(int EditID,int value);
	int GetEditBoxValue(int EditID);
	void SetScrollBarValue(int ScrollBarID,int value);
	int GetScrollBarValue(int ScrollBarID);
	BOOL SetEditBoxChange(int CtrlID);
	BOOL CheckEditBoxChange(int EditID,int OriginalValue);
	int m_bUseEnChange;
	// Generated message map functions
	//{{AFX_MSG(SATURATIONGAIN)
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBUTTONSetIndex();
	afx_msg void OnBtnWritetotv();
	afx_msg void OnBtnSatGetfromtv();
	afx_msg void OnBtnSATGAINImportValue();
	afx_msg void OnBtnSATGAINExportValue();
	afx_msg void OnBTNReadXml();
	afx_msg void OnBTNWriteXml();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SATURATIONGAIN_H__DB72548D_236A_435C_B5B4_0EE583A299CB__INCLUDED_)
