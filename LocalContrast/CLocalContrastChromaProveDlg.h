#pragma once
#include "afxdialogex.h"


// CLocalContrastChromaProveDlg 对话框

class CLocalContrastChromaProveDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLocalContrastChromaProveDlg)

public:
	CLocalContrastChromaProveDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalContrastChromaProveDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_CONTRAST_CHROMA_PROVE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
