#pragma once



// CDejaggySub1 对话框

class CDejaggySub1 : public CDialog
{
	DECLARE_DYNAMIC(CDejaggySub1)

public:
	CDejaggySub1(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDejaggySub1();
	CString m_strCurveTitle[4];

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DJG_SUB1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_cmbCurveType;
};
