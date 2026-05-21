#pragma once
//#include "afxdialogex.h"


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

	DECLARE_MESSAGE_MAP()
};
