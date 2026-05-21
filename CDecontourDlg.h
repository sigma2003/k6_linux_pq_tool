#pragma once



// CDecontourDlg 对话框

class CDecontourDlg : public CDialog
{
	DECLARE_DYNAMIC(CDecontourDlg)

public:
	CDecontourDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDecontourDlg();

// 对话框数据
//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DECONTOUR };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnReadXml();
	afx_msg void OnWriteXml();
	afx_msg void OnApplyAll();
	afx_msg void OnApplyTo();
	afx_msg void OnApplyCurrent();
	afx_msg void OnSelchangeTabNrNew(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetIndex();
	afx_msg void OnResumeNradjust();
	afx_msg void OnBTNNRExportValue();
	afx_msg void OnBTNNRImportValue();
	DECLARE_MESSAGE_MAP()
public:
	CTabCtrl m_tabCurve;
private:
	void ChangeTabSel(int nIndex);
	void CreateSubDlg();
	void InitialValue();
	void GetValue();
	void SetValue();
	void SetDlgItem();
	void ApplyToIndex(int srcIdx, int typeIdx);
	CString GetXmlPath();
	BOOL ImportXml(int nSelection = 100);
	BOOL ExportXml();
public:
	virtual BOOL OnInitDialog();
};
