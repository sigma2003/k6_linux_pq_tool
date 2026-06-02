#pragma once
#include <vector>
#include <memory>
#include "afxdialogex.h"
#include "C3DLutPageTemplate.h"

// C3DLutDlg 对话框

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

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeCombo3dlutLayoutMainType();
private:	
	CStatic m_pictureControlSwitch;
	CComboBox m_comboBox;

	C3DLutPageTemplate m_page3DLutAuto;
	C3DLutPageTemplate m_page3DLutStandard;
	C3DLutPageTemplate m_page3DLutEnhance;
	C3DLutPageTemplate m_pageDCIDefault;
	std::vector<C3DLutPageTemplate*> m_pageList;

	void InitPictureControlSwitch(int idx, CString itemName, UINT nIDTemplate, C3DLutPageTemplate& switchContent);
	void SwitchPage(int index);
public:
	afx_msg void OnDestroy();
};
