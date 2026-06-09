#pragma once
#include "afxdialogex.h"


// C3DLutSubPageReadColorValue 对话框

class C3DLutSubPageReadColorValue : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageReadColorValue)

public:
	C3DLutSubPageReadColorValue(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageReadColorValue();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_READ_COLOR_VALUE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
