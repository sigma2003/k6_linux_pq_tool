#pragma once
#include "afxdialogex.h"
#include "CMemcSubRegisterValueDlg.h"
#include "CMemcDlg.h"

// CMemcMainDlg 对话框

class CMemcMainDlg : public CDialog
{
	DECLARE_DYNAMIC(CMemcMainDlg)

public:
	CMemcMainDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CMemcMainDlg();
	void CreateSubWindow();
	void ChangeTabSel(int nIndex);
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MAIN_MEMC };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CTabCtrl m_tabCtrl;
	CMemcDlg m_dlgMemcPq;
	CMemcSubRegisterValueDlg m_dlgMemcRegisterSet;
	virtual BOOL OnInitDialog();
	afx_msg void OnTcnSelchangeTabMemcMain(NMHDR* pNMHDR, LRESULT* pResult);
};
