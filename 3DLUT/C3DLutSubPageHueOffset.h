#pragma once
#include "afxdialogex.h"


// C3DLutSubPageHueOffset 对话框

class C3DLutSubPageHueOffset : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageHueOffset)

public:
	C3DLutSubPageHueOffset(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageHueOffset();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
