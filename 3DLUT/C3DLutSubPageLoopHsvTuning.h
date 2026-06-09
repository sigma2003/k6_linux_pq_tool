#pragma once
#include "afxdialogex.h"


// C3DLutSubPageLoopHsvTuning 对话框

class C3DLutSubPageLoopHsvTuning : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageLoopHsvTuning)

public:
	C3DLutSubPageLoopHsvTuning(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageLoopHsvTuning();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_LOOP_HSV_TUNING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
