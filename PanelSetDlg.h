/*
*SPDX-FileContributor:  PanelSET implementation, modify the read/write register address and function.
*/
#if !defined(AFX_PANELSETDLG_H__C039FA1C_5DF4_4985_BA2E_375D3B31DABF__INCLUDED_)
#define AFX_PANELSETDLG_H__C039FA1C_5DF4_4985_BA2E_375D3B31DABF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PanelSetDlg.h : header file
//

#include "ListCtrlEx.h"
#include "PanelSetLogoDlg.h"
#include "PanelSetPanelDlg.h"
#include "PanelSetLVDSDlg.h"
#include "PanelSetFineTuneDlg.h"
#include "PanelSetAllPLLDlg.h"
/////////////////////////////////////////////////////////////////////////////
// CPanelSetDlg dialog

#define MAX_LOGO_SIZE_H 1920
#define MAX_LOGO_SIZE_V 1200

#define MIN_SAFE_FVCO	400
#define MAX_SAFE_FVCO	800

#define MIN_SAFE_FVCO_K8 1200
#define MAX_SAFE_FVCO_K8 2400

#define LV_DANGEROUS	0
#define LV_MARGIN		1
#define	LV_GOOD			2

#define LVDS_PACK_DEFAULT 0
#define LVDS_PACK_OPTION1 1

#define LVDS_TYPE_JEIDA		0
#define LVDS_TYPE_VESA_LSB	1
#define LVDS_TYPE_VESA_MSB	2
#define LVDS_TYPE_UNKNOWN	3

#define LVDS_LINK_SINGLE	1
#define LVDS_LINK_DUAL		2
#define LVDS_LINK_UNKNOWN	3

#define PWM_SOURCE_PCLK		0
#define PWM_SOURCE_24576K	1

#define PNL_INTERFACE_LVDS		0
#define PNL_INTERFACE_DP	1

#define PNL_HVSYNC_ENABLE		0
#define PNL_HVSYNC_DISABLE	1

#define PNL_HIGH_ACTIVE		0
#define PNL_LOW_ACTIVE	1

#define SUPPORT_24in_48out     0
#define SUPPORT_24in_50out	   1
#define SUPPORT_24in_60out	   2

#define PANEL_SETTING_FILE     0
#define LOGO_SETTING_FILE	   1
#define LVDS_SETTING_FILE	   2

//#define LVDS_BACKLIGHT_READ

#define CalcByHTotal 0
#define CalcByVTotal 1

enum {
	FR_48HZ = 0,//	0
	FR_50HZ,//		1
	FR_60HZ,//		2
	FR_120HZ,//		3
	FR_NUM//		4
};


enum{
	TABLE_BYCLICK = -1,
	TABLE_PANEL_SETTING = 0,
	TABLE_LOGO,
	TABLE_BOARD_LVDS,
	TABLE_FINE_TUNE
};

enum{
	AUTO_CALC_SYNC_ALL,
	AUTO_CALC_SYNC_H,
	AUTO_CALC_SYNC_V
};

typedef struct _PANEL_PARAMETER_ {
	unsigned long	PanelHorizontalEnd;
	unsigned long	PanelVerticalEnd;
	unsigned char	PanelHorizontalSyncStart;
	unsigned char	PanelHorizontalSyncEnd;
	unsigned char	PanelVerticalSyncStart;
	unsigned char	PanelVerticalSyncEnd;
	//unsigned long	Reserve01;
	unsigned short	PanelVerticalMaxEnd;
	unsigned short	Reserve01;
	unsigned long	PanelHorizontalDisplayStart;
	unsigned long	PanelVerticalDisplayStart;
	unsigned long	PanelHorizontalDisplayEnd;
	unsigned long	PanelVerticalDisplayEnd;
	unsigned char	PanelBlueOverScan;
	unsigned char	PanelGreenOverScan;
	unsigned char	PanelRedOverScan;
	unsigned char	Reserve02;
}PANEL_PARAMETER,*PPANEL_PARAMETER;

typedef struct _DISPLAY_POSITION_ {
	unsigned long	DpyHorizontalDisplayStart;
	unsigned long	DpyVerticalDisplayStart;
	unsigned long	DpyHorizontalDisplayEnd;
	unsigned long	DpyVerticalDisplayEnd;
	unsigned char	DpyOffset;
	unsigned char	DpySize;
	unsigned char	Reserve01;
	unsigned char	Reserve02;
	unsigned long	DpyLine;
}DISPLAY_POSITION,*PDISPLAY_POSITION;

typedef struct _SCALER_REGISTER_ {
	unsigned long	SlrReset;
	unsigned long	SlrConfig;
	unsigned long	SlrHorizontalFactor;
	unsigned long	SlrVerticalFactor;
	unsigned long	SlrVerticalDown;
/*
	unsigned long	SlrLeft;
	unsigned long	SlrRight;
	unsigned long	SlrLeft0;
	unsigned long	SlrRight0;
	unsigned long	SlrHorizontalFactor0;
*/
	unsigned char	PanelSet_Ascii_Version[20];
	unsigned long	SlrLine;
	unsigned long	SlrInc;
}SCALER_REGISTER,*PSCALER_REGISTER;

typedef struct _BRVIP_FLASH_ {
	PANEL_PARAMETER		PanelParameter;
	DISPLAY_POSITION	DisplayPosition;
	unsigned long		Version;
	unsigned short		DeviceID;
	unsigned short		VendorID;
	unsigned long		Dpy00;
	unsigned long		Dpy20;
	unsigned long		Before_MMIOAddress;
	unsigned long		VIPAddress;
	unsigned long		After_MMIOAddress;
	SCALER_REGISTER		ScalerRegister;
//	unsigned long		Gpio_15;
//	unsigned long		Gpio_16;
	unsigned short		I2C0_IndexAddress;
	unsigned short      I2C1_IndexAddress;
	unsigned short      Reserve03;
	unsigned char       PanelBackLight_GPIOmode;
	unsigned char       PanelPower_GPIOmode;
	unsigned char		PanelBackLight_GPIOPin;
	unsigned char		PanelPower_GPIOPin;
	unsigned char		PanelBackLight_ActiveValue;
	unsigned char		PanelPower_ActiveValue;
	DWORD				LCDBackLightOrder;
	DWORD				LCDBackLight_OtherFrq;
	DWORD				LCDBackLightMap_00;
	DWORD				LCDBackLightMap_01;
	DWORD				LCDBackLightMap_02;
	DWORD				LCDBackLightMap_03;
	DWORD				LCDBackLightMap_04;
	DWORD 				LCDBackLightMap_05;
	DWORD 				LCDBackLightMap_06;
	DWORD 				LCDBackLightMap_07;
	DWORD 				LCDBackLightMap_08;
	DWORD 				LCDBackLightMap_09;
	DWORD 				LCDBackLightMap_10;
	DWORD 				LCDBackLightMap_11;
	DWORD 				LCDBackLightMap_12;
	DWORD 				LCDBackLightMap_13;
	DWORD 				LCDBackLightMap_14;
	DWORD 				LogoType;
	DWORD 				LogoSize;
	DWORD               PanelBackLight_OffdelayTime;
	DWORD				PanelBackPower_OffdelayTime;
}BRVIP_FLASH,*PBRVIP_FLASH;
enum
{
	PANEL_TYPE  = 0,
	PANEL_POWERENABLE_TO_LVDS_POWERON_T2,
	PANEL_LVDS_DATAEN_TO_BLEN_T3,
	PANEL_BLOFF_TO_LVDS_POWER_DOWN_T4,
	PANEL_LVDS_POWER_DOWN_TO_PANEL_POWER_OFF_T5,
	PANEL_PCLK,
	PANEL_PCLK_PAL,
	PANEL_PCLK_MAX,
	PANEL_PCLK_MIN,
	PANEL_WIDTH,
	PANEL_HEIGHT,
	PANEL_MAX_HTOTAL,
	PANEL_TYP_HTOTAL,
	PANEL_TYP_HTOTAL_PAL,
	PANEL_MIN_HTOTAL,
	PANEL_MAX_VTOTAL,
	PANEL_TYP_VTOTAL,
	PANEL_TYP_VTOTAL_PAL,
	PANEL_MIN_VTOTAL,
	PANEL_INVERT,
	PANEL_LVDS_SWAP,
	PANEL_CHANNEL_NUM,
	PANEL_COLOR_DEPTH,
	PANEL_LVDS_TYPE,
	PANEL_INTERFACE,
	PANEL_HVSYNC_EN,
	PANEL_HSYNC_POLARITY,
	PANEL_VSYNC_POLARITY,
	PANEL_PLL_REFDIV_60HZ,
	PANEL_PLL_NDIV_60HZ,
	PANEL_PLL_TXDIV_60HZ,
	PANEL_PLL_FDDIV_60HZ,
	PANEL_HSYNC_START_60HZ,
	PANEL_HSYNC_END_60HZ,
	PANEL_HVALID_START_60HZ,
	PANEL_HVALID_END_60HZ,
	PANEL_VSYNC_START_60HZ,
	PANEL_VSYNC_END_60HZ,
	PANEL_VVALID_START_60HZ,
	PANEL_VVALID_END_60HZ,
	PANEL_HTOTAL_60HZ,
	PANEL_VTOTAL_60HZ,
	PANEL_MAX_VTOTAL_60HZ,
	PANEL_PLL_REFDIV_50HZ,
	PANEL_PLL_NDIV_50HZ,
	PANEL_PLL_TXDIV_50HZ,
	PANEL_PLL_FDDIV_50HZ,
	PANEL_HSYNC_START_50HZ,
	PANEL_HSYNC_END_50HZ,
	PANEL_HVALID_START_50HZ,
	PANEL_HVALID_END_50HZ,
	PANEL_VSYNC_START_50HZ,
	PANEL_VSYNC_END_50HZ,
	PANEL_VVALID_START_50HZ,
	PANEL_VVALID_END_50HZ,
	PANEL_HTOTAL_50HZ,
	PANEL_VTOTAL_50HZ,
	PANEL_MAX_VTOTAL_50HZ,
	PANEL_PLL_REFDIV_48HZ,
	PANEL_PLL_NDIV_48HZ,
	PANEL_PLL_TXDIV_48HZ,
	PANEL_PLL_FDDIV_48HZ,
	PANEL_HSYNC_START_48HZ,
	PANEL_HSYNC_END_48HZ,
	PANEL_HVALID_START_48HZ,
	PANEL_HVALID_END_48HZ,
	PANEL_VSYNC_START_48HZ,
	PANEL_VSYNC_END_48HZ,
	PANEL_VVALID_START_48HZ,
	PANEL_VVALID_END_48HZ,
	PANEL_HTOTAL_48HZ,
	PANEL_VTOTAL_48HZ,
	PANEL_MAX_VTOTAL_48HZ,
	PANEL_PWM_FREQ,
	PANEL_BL_INVERT,
	PANEL_PWM_REF_VSYNC,
	PANEL_PWM_SRC,
	PANEL_PWM_DUTY_MIN,
	PANEL_PWM_DUTY_MAX,
	PANEL_DYN_BL_MIN,
	PANEL_DYN_BL_MAX,
	PANEL_DYN_BL_NORMAL,
	PANEL_MAX_END,
};
enum
{
	LOGO_COLOR_RED=0,
	LOGO_COLOR_GREEN,
	LOGO_COLOR_BLUE,
	LOGO_MAX_END,
};
enum
{
	BOARD_LVDS_SWAP=0,
	LVDS_EVEN_0,
	LVDS_EVEN_1,
	LVDS_EVEN_2,
	LVDS_EVEN_3,
	LVDS_EVEN_4,
	LVDS_EVEN_5,
	LVDS_EVEN_6,
	LVDS_ODD_0,
	LVDS_ODD_1,
	LVDS_ODD_2,
	LVDS_ODD_3,
	LVDS_ODD_4,
	LVDS_ODD_5,
	LVDS_ODD_6,
	LVDS_TX_CLK_SWING,
	LVDS_TX_SWING,
	LVDS_INCLUDE_PATH,
	LVDS_MAX_END,
};

enum
{
	PB_PanelSet_Ascii_Version       =0,
	PB_PanelHorizontalEnd             ,
	PB_PanelVerticalEnd               ,
	PB_PanelHorizontalSyncStart       ,
	PB_PanelHorizontalSyncEnd         ,
	PB_PanelVerticalSyncStart	       ,
	PB_PanelVerticalSyncEnd	       ,
	PB_PanelVerticalMaxEnd				,
	PB_PanelHorizontalDisplayStart	   ,
	PB_PanelVerticalDisplayStart	   ,
	PB_PanelHorizontalDisplayEnd      ,
	PB_PanelVerticalDisplayEnd		   ,
	PB_PanelBlueOverScan		       ,
	PB_PanelGreenOverScan		       ,
	PB_PanelRedOverScan	           ,
	PB_DpyHorizontalDisplayStart      ,
	PB_DpyVerticalDisplayStart	       ,
	PB_DpyHorizontalDisplayEnd        ,
	PB_DpyVerticalDisplayEnd          ,
	PB_DpyOffset			           ,
	PB_DpySize				           ,
	PB_DpyLine				           ,
	PB_Version				           ,
	PB_DeviceID			           ,
	PB_VendorID			           ,
	PB_Dpy00				           ,
	PB_Dpy20				           ,
	PB_Before_MMIOAddress			   ,
	PB_VIPAddress				       ,
	PB_After_MMIOAddress			   ,
	PB_SlrReset					       ,
	PB_SlrConfig				       ,
	PB_SlrHorizontalFactor			   ,
	PB_SlrVerticalFactor			   ,
	PB_SlrVerticalDown				   ,
	PB_SlrLeft				           ,
	PB_SlrRight				           ,
	PB_SlrLeft0				           ,
	PB_SlrRight0				       ,
	PB_SlrHorizontalFactor0			   ,
	PB_SlrLine				           ,
	PB_SlrInc				           ,
	PB_Gpio_15				           ,
	PB_Gpio_16				           ,
	PB_I2C0_IndexAddress			   ,
	PB_I2C1_IndexAddress			   ,
	PB_PanelBackLight_GPIOMode         ,
	PB_PanelPower_GPIOMode	           ,
	PB_PanelBackLight_GPIOPin          ,
	PB_PanelPower_GPIOPin	           ,
	PB_PanelBackLight_ActiveValue      ,
	PB_PanelPower_ActiveValue          ,
	PB_LCDBackLightOrder				,
	PB_LCDBackLight_OtherFrq			,
	PB_LCDBackLightMap_00				,
	PB_LCDBackLightMap_01				,
	PB_LCDBackLightMap_02				,
	PB_LCDBackLightMap_03				,
	PB_LCDBackLightMap_04				,
	PB_LCDBackLightMap_05				,
	PB_LCDBackLightMap_06				,
	PB_LCDBackLightMap_07				,
	PB_LCDBackLightMap_08				,
	PB_LCDBackLightMap_09				,
	PB_LCDBackLightMap_10				,
	PB_LCDBackLightMap_11				,
	PB_LCDBackLightMap_12				,
	PB_LCDBackLightMap_13				,
	PB_LCDBackLightMap_14				,
	PB_LogoType							,
	PB_LogoSize							,
	PB_PanelBackLight_OffdelayTime		,
	PB_PanelBackPower_OffdelayTime		,
	PB_MAX_END                         ,
};

typedef struct _DIV_DATA
{
	int refdiv;
	int ndiv;
	int txdiv;
	int fddiv;
	double fvco;
	double PClk;
	double Fv;
	BOOL bSSC;
} DIVMATCH, *LPDIVMATCH;

typedef struct _PANELSET_DATA
{
	CString szItem;
	CString szValue;
} PANELSETDATA, *LPPANELSETDATA;

BOOL PanelSetBin2INI(char* pInFile, char *pOutFile);
static BOOL bCreate;
class CPanelSetDlg : public CDialog
{
// Construction
public:
	CPanelSetDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CPanelSetPanelDlg;
	friend class CPanelSetLogoDlg;
	friend class CPanelSetLVDSDlg;
	friend class CPanelSetFineTuneDlg;
	friend class CPanelSetAllPLLDlg;

	BOOL m_bNeedConnectReset;
	void SyncChipSetAfterTVConnect();


// Dialog Data
	//{{AFX_DATA(CPanelSetDlg)
	enum { IDD = IDD_DIALOG_PANEL_SET };
	CTabCtrl	m_ctrlTabTable;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPanelSetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CPanelSetPanelDlg m_pDlgPanel;
	CPanelSetLogoDlg m_pDlgLogo;
	CPanelSetLVDSDlg m_pDlgLVDS;
	CPanelSetFineTuneDlg m_pDlgFineTune;
	CPanelSetAllPLLDlg m_pDlgAllPLL;
	int m_nHPeriodMin, m_nHPeriodMid, m_nHPeriodMidPal, m_nHPeriodMax;
	int m_nVPeriodMin, m_nVPeriodMid, m_nVPeriodMidPal, m_nVPeriodMax;
	double m_dPClkMax, m_dPClkMid, m_dPClkMidPal, m_dPClkMin,m_dChipPClk;
	int m_nHtotal[FR_NUM], m_nHactive, m_nHblank[FR_NUM], m_nVtotal[FR_NUM], m_nVactive, m_nVblank[FR_NUM], m_nVtotalMax[FR_NUM];
	int m_nPHend[FR_NUM], m_nPHSstart[FR_NUM], m_nPHSend[FR_NUM], m_nPHDstart[FR_NUM], m_nPHDend[FR_NUM];
	int m_nPVend[FR_NUM], m_nPVSstart[FR_NUM], m_nPVSend[FR_NUM], m_nPVDstart[FR_NUM], m_nPVDend[FR_NUM], m_nPVendMax[FR_NUM];
	int m_nHVerify[FR_NUM], m_nVVerify[FR_NUM];
	double m_dCurPClk[FR_NUM], m_dFv[FR_NUM], m_dCurFv[FR_NUM], m_dCurFvMin[FR_NUM], m_dCurFv2xMax[FR_NUM], m_dCurFv2xMin[FR_NUM], m_dCurFv24Max[FR_NUM], m_dCurFv24Min[FR_NUM];
	int m_nSingleDual, m_nLVDSType, m_nPanelBit;//, m_nSSCEnable[FR_NUM], m_nSSCType[FR_NUM];
	int m_nrefdiv[FR_NUM], m_nndiv[FR_NUM], m_ntxdiv[FR_NUM], m_nfddiv[FR_NUM];
	double m_dfvco[FR_NUM], m_dFsr[FR_NUM];
	int m_nDynBacklight_Max,m_nDynBacklight_Min,m_nDynBacklight_Normal;
	//int m_nFmain[FR_NUM], m_nf_div[FR_NUM], m_nSDMMAX[FR_NUM], m_nSDMINC[FR_NUM];
	COLORREF m_colorLogoBG, *m_cLogo;
	int m_LogoSize;
	int m_nLogoH, m_nLogoV, m_nLogoDpyH, m_nLogoDpyV, m_nLogoSlrH, m_nLogoSlrV, m_nLogoSlrHFactor, m_nLogoSlrVFactor, m_nLogoSlrConfig;
	BOOL m_bLogoCenter;
	int m_nBL, m_nBLOrder;
	double m_dBLPWMFBase;
	BOOL m_bFixFrameLock, m_bAddFrameLock50,m_bAddFrameLock60;
	int m_bAddFrameLock48;
	int m_nWidth, m_nHeight;
	BOOL m_bLogoBinLoad, m_bKeepRatio;
	int m_nLVDSLinkSwap,m_nPanelLinkSwap;
	BOOL FT_bFineTunePanel;
	double m_dHSR, m_dHDR, m_dVSR, m_dVDR;
	//double m_dHSRMEMC, m_dHDRMEMC, m_dVSRMEMC, m_dVDRMEMC;
	int m_nFrmRateMode;
	//BOOL m_bSSCCheck[FR_NUM];
	BOOL m_bPClkCheck[FR_NUM], m_bVTotalMaxCheck[FR_NUM];
	int m_nFvCheck[FR_NUM], m_nFvMinCheck[FR_NUM], m_nFv2xMaxCheck[FR_NUM], m_nFv2xMinCheck[FR_NUM], m_nFv24MaxCheck[FR_NUM], m_nFv24MinCheck[FR_NUM];
	BOOL m_bLimitVtotal[FR_NUM];
	int m_nInterFace, m_nHVSyncEnable, m_nHSyncPolarity,m_nVSyncPolarity;
	int m_nPPOnDelay, m_nPBLOnDelay,m_nPPOffDelay, m_nPBLOffDelay;
	int m_nPanelInvert;
	int m_szFileName;
	CString m_szBackLightMMIO[20];
	int bBacklightNum;
	double m_dCalcParm;
	char m_szLabel[20];
	BOOL m_bUseCustomBaseClk;
	//double m_dCustomPClk;
	int m_nCalcMethod;
	BOOL m_bDisplayLogo;
	int m_nTabListSel;
	int m_nPWMSource;
	BOOL m_bPWMRefVSync;
	double m_dPWMRatioMin, m_dPWMRatioMax;
	int m_nLVDSMapPin[2][7];
	int m_nTXClockSwing,m_nTXSwing;
	PANELSETDATA m_PanelSet[PANEL_MAX_END];
	PANELSETDATA m_LogoSet[LOGO_MAX_END];
	PANELSETDATA m_LvdsSet[LVDS_MAX_END];
	CPtrList m_divItemList;
	int FT_nFrameLockRate,FT_nHtotal,FT_nVtotal,FT_nPanelLinkSwap, FT_nVtotalMax;
	int FT_nPHSstart, FT_nPHSend, FT_nPHDstart, FT_nPHDend;
	int FT_nPVSstart, FT_nPVSend, FT_nPVDstart, FT_nPVDend;
	int FT_nSingleDual, FT_nLVDSType, FT_nPanelBit;
	int FT_nrefdiv, FT_nndiv, FT_ntxdiv, FT_nfddiv;
	double FT_dfvco,FT_dCurPClK,FT_dCurFv,FT_dCurFvMin;
	double FT_dBLPWMFBase, FT_dCurPClk;
	int FT_nHVSyncEnable, FT_nHSyncPolarity,FT_nVSyncPolarity;
	int FT_nPWMSource,FT_nTXClockSwing,FT_nTXSwing,FT_nBL;
	BOOL FT_bPWMRefVSync;

	void SetLogoCenter(BOOL bCenter=TRUE);
	void SetFineTune();
	void GetFineTune();
	void FixFrameLock();
	void SyncNtscPalH();
	void SyncNtscPalV();

	bool CheckClock();
	bool CheckVTotal();
	void ActiveTabList(int nTable);
	void Set120HzDlgItem(bool bEnable);
	void UpdateItemUI();
	void InitPanelSetItem();
	void SetPanelSetValue(/*BOOL bSkipDelete=FALSE*/);
	void MatchPLL();
	void ShowAllPLL();
	void MatchAllPLL();

	int m_nChipSet;
	void CalcClockValue(int PanelSetHzIdx);

	void Calc();
	int BMP2Bin(char *szFileIn, char *szFileOut);
	int Image2Bin(char *szFileIn, char *szFileOut, int *pnWidth=NULL);

	void CalcMethodPLL();
	void CalcMethodSync();
	void CalcMethodSpec();
	void CalcMethodByHVtotal(int CalCRule);
	void CheckCalcHVtotalRange();
	void CalcMethodByAuto();
	BOOL CheckSpecBasic();
	//void Set2xLockDlgItem(bool bEnable);
	void SavePanelSet(LPCTSTR szFile);
	void AdjustSubTable();
	void CalcAndUpdateLogoItem();
	void UpdateSpecItem();
	void UpdateHVSyncItem();
	void UpdateMainPageOtherItem();
	void UpdateClockPageItem();
	void UpdatePWMPageItem();
	void CalcVerifyAndChecker();
	void CalcAutoSyncPosition(int nFrmRateMode, int nSyncType=AUTO_CALC_SYNC_ALL);
	void CalcLogoSize();
	BOOL Check330PLL();
	BOOL CheckHFrontPorch();
	void LoadPanelSetFile(LPCTSTR lpstrFilePath);

	void Panel_GetPWMFineTune();
	void Panel_SetPWMFineTune();
	void Panel_SetHWLVDSValue();
	void Panel_SetSWLVDSValue();

	int Panel_GetMinSafeFVCO();
	int Panel_GetMaxSafeFVCO();

	UINT Panel_UseChipRule();
	// Generated message map functions
	//{{AFX_MSG(CPanelSetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeTabPanelSetTable(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	void UpdateLVDSMap();
	void UpdateFineTuneSetting();
	void CalcSSCFineTuneSetting();
	void UpdateFineTuneValue();
	void ReadBackFineTuneValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PANELSETDLG_H__C039FA1C_5DF4_4985_BA2E_375D3B31DABF__INCLUDED_)
