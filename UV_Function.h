/*
*SPDX-FileContributor:  UV_Function implementation, modify the read/write register address and function.
*/
#if !defined(AFX_UV_FUNCTION_H__A3D97381_753B_46DA_A6B6_7A7A47941A8F__INCLUDED_)
#define AFX_UV_FUNCTION_H__A3D97381_753B_46DA_A6B6_7A7A47941A8F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UV_Function.h : header file
//
#include "UV_CORING.h"
#include "UV_Offset.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
enum
{
	TAB_UV_CORING,
    TAB_UV_OFFSET,
	TAB_UV_FUNCTION_NUM,
};

#include "ParamDefine.h"
/////////////////////////////////////////////////////////////////////////////
// UV_Function dialog

class UV_Function : public CDialog
{
// Construction
private:
	void ChangeTabSel(int nIndex);
      void CreateSubDlg();
      void SetDlgItem();
      void GetValue();
      void SetValue();
	  CString GetXmlPath();
	  void ImportXml(xml_node tab_node, int tab_idx);
	  void ExportXml(xml_node tab_node, int tab_idx);
public:
	UV_Function(CWnd* pParent = NULL);   // standard constructor
	void InitUvValue(void);
	UV_CORING m_dlgUVCoring; 
	UV_Offset m_dlgUVOffset;
	int m_UV_Function_TabSel;
    int m_nUV_Function_SrcIdxSel;
    int m_nUV_Function_SrcSel;
	int uv_coring_single[7];

// Dialog Data
	//{{AFX_DATA(UV_Function)
	enum { IDD = IDD_DIALOG_UV_FUNCTION };
	CTabCtrl	m_UV_Function_tabctrl;
	BOOL	m_UV_Function_Sync;
	uv_common m_UvData;
	uv_reg m_UvReg;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(UV_Function)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(UV_Function)
	afx_msg void OnSelchangeTabUvFunction(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnBUTTONUVFUNCTIONSetIndex();
	afx_msg void OnBTNUVFUNCTIONGetValue();
	afx_msg void OnBTNUVFUNCTIONWriteToTV();
	afx_msg void OnBTNUVFUNCTIONImportValue();
	afx_msg void OnBTNUVFUNCTIONExportValue();
	afx_msg void OnBTNUVFUNCTIONReadXml();
	afx_msg void OnBTNUVFUNCTIONWriteXml();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UV_FUNCTION_H__A3D97381_753B_46DA_A6B6_7A7A47941A8F__INCLUDED_)
