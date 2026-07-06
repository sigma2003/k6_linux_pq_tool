#pragma once
#include "afxdialogex.h"
#include "C3DLutControlEditTable.h"
#include "DataStruct.h"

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
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()

private:
	// Color Space/Cali Model联合控制的表格
	C3DLutControlEditTable m_editTable;

	// 对应DCI-P3/sRGB内存数据
	RgbCaliDataIn m_rgbCaliDataInArr[2] = {};

	// RGB导入导出表格
	C3DLutControlEditTable m_editTableCheckPoint;

	// 对应CheckPoint内存数据
	CheckPoint m_checkPoint = {};

	// CheckPoint数据数量
	int m_nCheckPointNum = 0;


	// COEF表格，由Check Flag控制
	C3DLutControlEditTable m_editTableCoef;


	void InitComboBoxColorSpace();
	void InitComboBoxCalibrationMode();

	void UpdateTableColorSpace(int comboColorSpaceIdx, int comboCaliModeIdx);
	void UpdateHiddenControl(int comboCaliModeIdx);

	bool CellValueChangingCallbackOfColorSpace(int row, int column, const CString& oldText, CString& newText);
	void CellValueChangedCallbackOfColorSpace(int row, int column, const CString& oldText, const CString& newText);

	void FormatInputFloat(int decimalPlace, CString& valueUpdating);
	void FormatInputInt(int minValue, CString& valueUpdating);

	void AssignFloat(int decimalPlace, CString valueStr, float& valueUpdating);
	void AssignInt(int minValue, CString valueStr, int& valueUpdating);
	void AssignDouble(int decimalPlace, CString valueStr, double& valueUpdating);

	void UpdateTableCheckPoint();

	void UpdateTableCoef();

public:
	afx_msg void OnSelchangeCombo3dlutSubpageRgbCalibrationCfg();
	afx_msg void OnSelchangeCombo3dlutSubpageRgbCalibrationCfgMode();
	afx_msg void OnClickedCheck3dlutSubpageRgbCalibrationCfgCheckFlag();
	afx_msg void OnClickedButton3dlutSubpageRgbCalibrationCfgImport();
	afx_msg void OnClickedButton3dlutSubpageRgbCalibrationCfgExport();

	void GetDataRgbCaliDataIn(RgbCaliDataIn* pRgbCaliDataIn);
	void GetDataCheckPoint(CheckPoint* pCheckPoint);
	int GetDataColorSpace();
	int GetDataCalibrationMode();
	int GetDataSampleLevel();
	int GetDataCheckPointNum();

	void SetDataRgbCaliDataIn(RgbCaliDataIn* pRgbCaliDataIn);
	// S6中使用导入时设置的check point num成员变量，数值可能改变无法恢复原来的状态
	void SetDataCheckPoint(CheckPoint* pCheckPoint, int checkPointNum);
	void SetDataSampleLevel(int sampleValue);
	void SetDataColorSpace(int colorSpace);

	void UpdateUi();
};
