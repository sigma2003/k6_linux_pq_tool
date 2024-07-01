#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Reglist.h : header file
//
//#pragma warning(disable : 4786) 
#include "ParamDefine.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
using namespace std;


/////////////////////////////////////////////////////////////////////////////
// Reg List dialog

class CReglistDlg : public CDialog
{
	// Construction
public:
	CReglistDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CReglistDlg();
	// Dialog Data
	//{{AFX_DATA(Reg List)
	enum {IDD = IDD_DIALOG_REGLIST};
	
	BOOL m_bSatGain;
	BOOL m_bUVFunction;
	BOOL m_bDCC;
	BOOL m_bLocalDimming;
	BOOL m_bColorMatrix;
	//BOOL	m_bCpr_Sync;
	//}}AFX_DATA
	SatgainData m_SatReg;
	uv_table m_UvReg;
	dcc_cfg m_DccReg;
	LOCALDIMMING_PARAM m_LocalDimmingReg;
	cm_table m_CmReg;

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Reg List)

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void GetValue();

protected:	

	// Generated message map functions
	//{{AFX_MSG(CCprDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSaveParam();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};