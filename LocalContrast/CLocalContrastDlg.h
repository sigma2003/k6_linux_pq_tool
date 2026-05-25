#pragma once
//#include "afxdialogex.h"
#include "CLocalContrastPureLumaDlg.h"
#include "CLocalContrastChromaProveDlg.h"

// CLocalContrastDlg 对话框

class CLocalContrastDlg : public CDialog
{
	DECLARE_DYNAMIC(CLocalContrastDlg)

public:
	CLocalContrastDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalContrastDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_CONTRAST };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
private:
	CTabCtrl m_tabLocalContrastCurve;
	CLocalContrastPureLumaDlg m_pureLumaDlg;
	CLocalContrastChromaProveDlg m_chromaProveDlg;

	void InitTabItem(int tabIdx, CString tabName, CDialogEx& dialog, UINT templateId);
	void ShowTabDlg(int tabIdx);
public:
	afx_msg void OnSelchangeTabLocalcontrastCurve(NMHDR* pNMHDR, LRESULT* pResult);
};
