#pragma once
#include "afxdialogex.h"


// C3DLutSubPageRGBCalibrationCfg 对话框

class C3DLutSubPageRGBCalibrationCfg : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageRGBCalibrationCfg)

public:
	C3DLutSubPageRGBCalibrationCfg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageRGBCalibrationCfg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
