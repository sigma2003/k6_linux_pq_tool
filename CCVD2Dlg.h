#pragma once
//#include "afxdialogex.h"


// CCVD2Dlg 对话框

class CCVD2Dlg : public CDialog
{
	DECLARE_DYNAMIC(CCVD2Dlg)

public:
	CCVD2Dlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CCVD2Dlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_CVD2 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
