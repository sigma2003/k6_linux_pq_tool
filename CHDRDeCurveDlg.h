#pragma once
#include "afxdialogex.h"
#include "ParamDefine.h"
#include "color_gamut_conv_dll.h"
#include "color_gamut_conv_dll_data.h"
#include "ToolFun.h"
#include "Global.h"
#define W_CURVE 3
#define SEL_TOLERANCE	5
// CHDRDeCurveDlg 对话框

class CHDRDeCurveDlg : public CDialog
{
	DECLARE_DYNAMIC(CHDRDeCurveDlg)

public:
	CRect m_rectLutCurve;
	CDC m_MemDCGammaLut, m_MemDCGrid;
	CBitmap m_MemBitmapGammaLut, * m_pOldBitGammaLut, m_MemBitmapGrid, * m_pOldBitGrid;

	DPOINT m_dptMax, m_dptMin;
	BOOL m_bRectInitialed;
	BOOL m_bPointInitialed;
	int m_nRegionMinX, m_nRegionMaxX, m_nRegionMinY, m_nRegionMaxY;
	CPoint m_ptDropStart, m_ptDropEnd;
	BOOL m_bMouseDown;
	DPOINT m_dptCursor, m_dptDropStart;
	//double m_prgbGamma[3][GAMMA_LEVEL_TOTAL];
	CFoldPointList m_DropPtListGamma[3];
	BOOL m_bPointEnableGamma[3][GAMMA_LEVEL_TOTAL];

	int m_nCurveSelect;
	int m_nPointSelect;
	POSITION m_posPointGamma;
	double m_dYStartGamma;
	GAMUT_CONV_PARA* m_pGamut_conv_para;
	CONFIG_DATA_T* m_pConfig;
	BOOL m_bDropPointFlag;
	CHDRDeCurveDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CHDRDeCurveDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_GMMAP_DE_CURVE_LINE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void DrawGammaLutCurve();
	void DrawMemDC();
	void GenIndexList();
	void SetConfig(GAMUT_CONV_PARA* pGamutConvPara, CONFIG_DATA_T* pConfig);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	CStatic m_staticCurve;
};
