#pragma once
#include "afxdialogex.h"


// CLocalContrastPureLumaDlg 对话框

class CLocalContrastPureLumaDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLocalContrastPureLumaDlg)

public:
	CLocalContrastPureLumaDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalContrastPureLumaDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_CONTRAST_PURE_LUMA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
