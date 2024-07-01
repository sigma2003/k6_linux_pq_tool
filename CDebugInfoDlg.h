#pragma once
#include "afxdialogex.h"
#include "ParamDefine.h"

// CDebugInfoDlg 对话框

class CDebugInfoDlg : public CDialog
{
	DECLARE_DYNAMIC(CDebugInfoDlg)

public:
	CDebugInfoDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDebugInfoDlg();
	void SetDlgItemInfo();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DEBUG_INFO };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
public:
	Debug_Info* m_pDebugInfo;
	DUT_INFO bufinfo;
	afx_msg void OnBnClickedButtonGetDebugInfo();
	CString GetSwitchString(int on);

};
