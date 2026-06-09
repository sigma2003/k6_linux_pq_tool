#pragma once
#include <vector>
#include <memory>
#include "afxdialogex.h"
#include "C3DLutPageTemplate.h"

// C3DLutDlg 对话框
#define OPERATION_TABLE_NUM 6
#define LUT_TABLE_NUM 8

class C3DLutDlg : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutDlg)

public:
	C3DLutDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_LAYOUT_MAIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:	
	afx_msg void OnSelchangeCombo3dlutLayoutMainType();
	afx_msg void OnDestroy();
private:
	// Operation区域Index
	int m_nOperationTableIdx = 0;

	// 界面下方占位符
	CStatic m_pictureControlSwitch;

	// 填充占位符
	C3DLutPageTemplate m_page3DLutPageTemplate;

	void OnInitOperation();
	void OnInitPageTemplate();
};
