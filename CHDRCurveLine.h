#pragma once
#include "afxdialogex.h"
#include "ParamDefine.h"
#include "color_gamut_conv_dll.h"
#include "color_gamut_conv_dll_data.h"
#include "ToolFun.h"
#include "Global.h"
// CHDRCurveLine 对话框
#define m_nREGAMMA_DIST_SCALE 1025

#define W_CURVE 3
#define SEL_TOLERANCE	5
class CHDRCurveLine : public CDialog
{
	DECLARE_DYNAMIC(CHDRCurveLine)

public:
	CHDRCurveLine(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CHDRCurveLine();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_GMMAP_CURVE_LINE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CRect m_rectLutCurve;
	CDC m_MemDCGammaLut, m_MemDCGrid;
	CBitmap m_MemBitmapGammaLut, * m_pOldBitGammaLut, m_MemBitmapGrid, * m_pOldBitGrid;
	BOOL m_bPointInitialed;
	int m_nRegionMinX, m_nRegionMaxX, m_nRegionMinY, m_nRegionMaxY;
	CPoint m_ptDropStart, m_ptDropEnd;
	DPOINT m_dptMax, m_dptMin;
	BOOL m_bMouseDown;
	GAMUT_CONV_PARA* m_pGamut_conv_para;
	CONFIG_DATA_T* m_pConfig;
	DPOINT m_dptCursor, m_dptDropStart;
	BOOL m_bPointEnableGamma[3][HDR_REGAMMA_LEVEL];
	BOOL m_bDropPointFlag;
	int m_nCurveSelect;
	int m_nPointSelect;
	int indexList[HDR_REGAMMA_LEVEL];
	void DrawGammaLutCurve();
	void DrawMemDC();
	void GenIndexList();
	void SetConfig(GAMUT_CONV_PARA* pGamutConvPara, CONFIG_DATA_T* pConfig);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
};
