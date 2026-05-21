#pragma once
//#include "afxdialogex.h"


// CMnrDlg 对话框

class CMnrDlg : public CDialog
{
	DECLARE_DYNAMIC(CMnrDlg)

public:
	CMnrDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CMnrDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MNR };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
