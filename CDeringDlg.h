#pragma once



// CDeringDlg 对话框

class CDeringDlg : public CDialog
{
	DECLARE_DYNAMIC(CDeringDlg)

public:
	CDeringDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDeringDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DERING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
