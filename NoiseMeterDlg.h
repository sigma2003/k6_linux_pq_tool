#pragma once

// NoiseMeterDlg 对话框

class NoiseMeterDlg : public CDialog
{
	DECLARE_DYNAMIC(NoiseMeterDlg)

public:
	NoiseMeterDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~NoiseMeterDlg();

// 对话框数据
	//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_NR_NEW_SUB4 };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheck1();
};
