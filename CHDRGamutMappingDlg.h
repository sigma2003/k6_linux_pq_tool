#pragma once
#include "afxdialogex.h"

#include "color_gamut_conv_dll.h"
#include "color_gamut_conv_dll_data.h"
#include "ParamDefine.h"
const float REC2020_PRI[4][2] = {
	{0.70800,0.29200 },
	{0.17000,0.79700 },
	{0.13100,0.04600 },
	{0.31270,0.32900 }
};
const float REC709_PRI[4][2] = {
	{0.64000,0.33000 },
	{0.30000,0.60000 },
	{0.15000,0.06000 },
	{0.31270,0.32900 }
};
typedef void(_cdecl* pGenerateGamutMatrix) (CONFIG_DATA_T*, GAMUT_CONV_PARA*);
typedef int(_cdecl* pGenerateDeGamLut) (CONFIG_DATA_T*, GAMUT_CONV_PARA*);
typedef int(_cdecl* pGenerateReGamLut) (CONFIG_DATA_T*, GAMUT_CONV_PARA*);
class CHDRGamutMappingDlg : public CDialog
{
	DECLARE_DYNAMIC(CHDRGamutMappingDlg)

public:
	CHDRGamutMappingDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CHDRGamutMappingDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_GAMUT_MAPPING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButtonGmmapingExport();
	afx_msg void OnBnClickedButtonGmmapCmTestParttern();
public:
	CONFIG_DATA_T* m_pConfig;
	GAMUT_CONV_PARA* m_pGamut_conv_para;
	HDR_REGAMMA_DATA m_hdrRgData;
	HDR_REGAMMA_REG m_hdrRgReg;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCheckGmmapBt2020();
	afx_msg void OnBnClickedCheckGmmapRec709();
	CString Double2String(double value);
	double GetItemDoubleFromID(int id);
	afx_msg void OnBnClickedButtonGmmapGetValue();
	afx_msg void OnBnClickedButtonGmmapSetValue();
	void UpdateUI();
	void GetUIData();
	void saveConfig(CString strFilePath);
	BOOL loadConfig(CString strFilePath);
	HMODULE	pGammautLib;
	pGenerateGamutMatrix pGenGmautMatrix;
	pGenerateDeGamLut pGenDeGamLut;
	pGenerateReGamLut pGenReGamLut;

	CListBox m_listRegammaLutData;
	CListBox m_listDegammaLut;
	afx_msg void OnCbnSelchangeComboGmmapReType();
	afx_msg void OnCbnSelchangeComboGmmapDeType();
	afx_msg void OnBnClickedButtonCurveLineDe();
	afx_msg void OnBnClickedButtonCurveLineRe();

	afx_msg void OnBnClickedButtonGammapCalcMatrix();
};
