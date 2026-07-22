/*
*SPDX-FileContributor:  Globle implementation, modify the read/write register address and function.
*/
//==================================================================
// Global constant and function definition
// =================================================================
#pragma once
#define _CRTDBG_MAP_ALLOC
#include<stdlib.h>
#include<crtdbg.h>
#include <math.h>
#include <Process.h>
#include <initguid.h>
#include <comdef.h>
#include <GdiPlus.h>
#include <gl\gl.h>
#include <gl\glu.h>
//#include <gl\glaux.h>
//#include <d3d8.h>
//#include <d3dx8.h>
#include <ddraw.h>
//#include <d3d8types.h>

//#pragma comment(lib, "d3d8.lib")
//#pragma comment(lib, "d3dx8.lib")
//#pragma comment(lib, "ddraw.lib")
#pragma comment(lib, "GdiPlus.lib")
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
//#pragma comment(lib, "glaux.lib")
#include "RegDefine.h"
#include "StructDefine.h"
#include "Connect.h"
#include "ToolFun.h"
#include "excel.h"
#include "io.h"
#include <iostream>
#include <string>
#include <atlconv.h>
using namespace std;

using namespace Gdiplus;
using namespace Excel;

#define ADD_MENU_PAGE		0
#define ADD_CIE_MAP_PAGE	0

// MMIO Commands
#define	MEMORY_WRITE_CMD			0x00000001
#define	MEMORY_READ_CMD				0x00000002
#define MEMORY_WRITE_BYTE_CMD		0x00000006
#define MEMORY_READ_BYTE_CMD		0x00000007

// TV Commands
#define CMD_ECHO					0x00000000
#define CMD_LEAVE_CONSOLE			0x00000100
#define	CMD_WHITE_BALANCE			0x00000101
#define	CMD_GAMMA_CORRECTION		0x00000102
#define	CMD_SAVE_GAMMA				0x00000103
#define	CMD_CHANGE_SOURCE			0x00000104
#define	CMD_MULTI_WRITE				0x00000105
#define CMD_READ_MMIO_MASK			0x00000200
#define CMD_WRITE_MMIO_MASK			0x00000201
#define CMD_WRITE_FLASH				0x00000301
#define CMD_READ_FLASH				0x00000302
#define CMD_LOCK_SYNC_PQ			0x00000401


// Connection
#define SP_OPEN_FAILED				0
#define SP_OPEN_SUCCEEDED			1
#define SP_LAST_READ_GOOD			2
#define SP_LAST_READ_BAD			3
#define SP_LAST_WRITE_GOOD			4
#define SP_LAST_WRITE_BAD			5

enum
{
	UART_TYPE	=	0,
	ETHERNET_TYPE	=	1,
};

enum
{
	STRENGTH_WEAK	=	0,
	STRENGTH_LOW	=	STRENGTH_WEAK, // 0
	STRENGTH_MIDDLE, // 1
	STRENGTH_MEDIAN = STRENGTH_MIDDLE, // 1
	STRENGTH_NORMAL = STRENGTH_MIDDLE, // 1
	STRENGTH_STRONG, // 2
	STRENGTH_HIGH = STRENGTH_STRONG, // 2
	STRENGTH_MAX,
};

// Sharpness
#define	SHARP_WEAK		0
#define	SHARP_NORMAL	1
#define SHARP_STRONG	2
// DS Sharpness
#define SD_SEL	0
#define MD_SEL	1
#define HD_SEL	2

//HDR
#define HDR_SCENE 3
#define HDR_REGAMMA_LEVEL 1025
#define HDR_DEGAMMA_LEVEL 1024
#define HDR_TMLUT_LEVEL 1025

// Constant
//#define ROUND(X)					(int)(X)
#define	GAMMA_LEVEL_TOTAL			1024
#define	GAMMA_LEVEL_TOTAL_512		512
#define REFCLK						24576
#define FTRI						33.333

// Target Lv,x,y Loading Type
#define SELECT_TYPE_LV_CURVE		1
#define SELECT_TYPE_LV_TABLE		2
#define SELECT_TYPE_XY_CURVE		3
#define SELECT_TYPE_XY_TABLE		4
#define SELECT_TYPE_S_START			5
#define SELECT_TYPE_S_LEFT			6
#define SELECT_TYPE_S_MID			7
#define SELECT_TYPE_S_RIGHT			8
#define SELECT_TYPE_S_END			9
#define SELECT_TYPE_GM_MEASURE		10
#define SELECT_TYPE_GM_USER			11
#define SELECT_TYPE_SCALE_PIXEL		12
#define SELECT_TYPE_SCALE_CURVE		13
#define SELECT_TYPE_S_LEFT_EXT		14 // Extend
#define SELECT_TYPE_S_MID_LEFT		15 // Extend
#define SELECT_TYPE_S_MID_RIGHT		16 // Extend
#define SELECT_TYPE_S_RIGHT_EXT		17 // Extend
#define	SELECT_COLOR_WHITE			100
#define	SELECT_COLOR_RED			101
#define	SELECT_COLOR_GREEN			102
#define	SELECT_COLOR_BLUE			103

// Target SCurve Type
#define SELECT_TYPE_CURVE_SPLINE1	1
#define SELECT_TYPE_CURVE_SPLINE2	2
#define SELECT_TYPE_CURVE_BEZIER	3

// Target SCurve PopMenu
#define IDM_SCURVE_MENU_RESET				1
#define IDM_SCURVE_MENU_LOAD				2
#define IDM_SCURVE_MENU_SAVE				3
#define IDM_SCURVE_MENU_COLOR_WHITE			4
#define IDM_SCURVE_MENU_COLOR_RED			5
#define IDM_SCURVE_MENU_COLOR_GREEN			6
#define IDM_SCURVE_MENU_COLOR_BLUE			7
#define IDM_SCURVE_MENU_COLOR_RGB			8
#define IDM_SCURVE_MENU_COLOR_RGB_TO_WHITE	9
#define IDM_SCURVE_MENU_BRINGOUT			10
#define IDM_SCURVE_MENU_EXTEND_POINT		11
#define IDM_SCURVE_MENU_EXTEND_POINT_ADV	12

// Transfer value and point
#define POINT_TO_VALUE				1
#define VALUE_TO_POINT				2

// Data type
#define DATA_TYPE_RGB				1
#define DATA_TYPE_CIE				2
#define DATA_TYPE_LVXY				3
#define DATA_TYPE_INTEGER			4
#define DATA_TYPE_DOUBLE			5
#define DATA_TYPE_STRING			6
#define DATA_TYPE_DIAGPORT				7

// Factory mode target setting
#define TARGET_AUTO					0
#define TARGET_GOLDEN				1
#define TARGET_EXTREME				2

// Region Color
#define REGION_COLOR_NON_SELECT		-1
#define REGION_COLOR_H_RANGE		0
#define REGION_COLOR_M_RANGE		1
#define REGION_COLOR_L_RANGE		2
#define REGION_COLOR_ANGLE_MAX		3
#define REGION_COLOR_ANGLE_MIN		4
#define REGION_COLOR_ROT_ANGLE		5
#define REGION_COLOR_SELECT			6

#define REGION_SYNC_SINGLE_REGION	0
#define REGION_SYNC_ALL				1
#define REGION_SYNC_SINGLE_FUNC		2

// Add by Emily -- begin
#define VIP_SOURCE_EXTS	0 //=COMPONENT
#define VIP_SOURCE_CVD2	1
#define VIP_SOURCE_MPEG	2 //JPEG is the same
#define VIP_SOURCE_HDMI	5
#define VIP_SOURCE_PATN	7

#define VIP_COLOR_SPACE_RGB				0
#define VIP_COLOR_SPACE_YUV444			1
#define VIP_COLOR_SPACE_YUV422			2
#define VIP_COLOR_SPACE_UNKNOWN			3

#define VIP_ENCODE_TYPE_10_6_6_10_8_8	0
#define VIP_ENCODE_TYPE_8_8_8			1
#define VIP_ENCODE_TYPE_10_7_7			2
#define VIP_ENCODE_TYPE_UNKNOWN			3
#define VIP_ENCODE_TYPE_10_10_10		4
#define VIP_ENCODE_TYPE_10_8_8			5

#define REC709	0
#define REC601	1
#define PAL		2
#define XVYCC	3

#define MAX_CHAR	256
#define MAX_CMD		4
#define MAX_MARK_COLOR	5
#define MAX_YUV_COUNT	(1024*64)

#define ADDR_OF_HDMI_COLORSPACE			0xbe0e013a
// Add by Emily -- end

// Add by Ren begin
#define	PI					3.14159265358979323846
#define RTOD				57.29578
#define GAMMA_DRAW_ONTIME	0
#define	IDC_HAND			MAKEINTRESOURCE(32649)
#define RGB16_565(r,g,b)	((COLORREF)(((((BYTE)(r))>>3)|((WORD)(((BYTE)(g))>>2)<<5))|((((DWORD)(BYTE)(b))>>3)<<11)))
#define DEBUG_LOG_BUF_LEN	512
#define CONST_COLOR_R	0xff
#define CONST_COLOR_Y	0xffff
#define CONST_COLOR_G	0xff00
#define CONST_COLOR_C	0xffff00
#define CONST_COLOR_B	0xff0000
#define CONST_COLOR_M	0xff00ff
#define CONST_COLOR_W	0xffffff
#define CONST_COLOR_3D_MASK_TOP_LEFT		0xc0c0c0
#define CONST_COLOR_3D_MASK_BOTTOM_RIGHT	0x808080
#define TAB_SEL_AUTO	-1
#define LIMIT_RANGE(V,MIN,MAX)	if((V) > (MAX)) (V) = (MAX); if((V) < (MIN)) (V) = (MIN);
#define IsSHIFTpressed() ((GetKeyState(VK_SHIFT) & (1 << (sizeof(SHORT)*8-1))) != 0)
#define IsCTRLpressed() ((GetKeyState(VK_CONTROL) & (1 << (sizeof(SHORT)*8-1))) != 0)
#define IsALTpressed() ((GetKeyState(VK_MENU) & (1 << (sizeof(SHORT)*8-1))) != 0)
// Add by Ren end

#define TYPE_BASIC 0
#define TYPE_NORMAL 1
#define	TYPE_FPGA 2

struct SSerInfo {
    SSerInfo() : bUsbDevice(FALSE) {}
    CString strDevPath;          // Device path for use with CreateFile()
    CString strPortName;         // Simple name (i.e. COM1)
    CString strFriendlyName;     // Full name to be displayed to a user
    BOOL bUsbDevice;             // Provided through a USB connection?
    CString strPortDesc;         // friendly name without the COMx
};

struct GammaLut{
	//UINT8 ulEnable;
	unsigned long ulGammaData[GAMMA_LEVEL_TOTAL];
};
struct Gamma_Switch {
	//UINT8 ulEnable;	
	INT uEnable;
};
struct XmlVersion{
	UINT32 nMajorVersion;
	UINT32 version;
};
#define	VDI_PROGRESSIVE	0
#define	VDI_TOP			2
#define	VDI_BOTTOM		1
#define MAP_SRCINDEX_MAX_NUM 6
#define MAP_SRCINDEX_MAX_NUM_EIGHT 8
#define MAP_SRCINDEX_MAX_NUM_NINE 9

enum
{
	NR_TAB_WEAK,
	NR_TAB_MEDIUM,
	NR_TAB_STRONG,
	NR_TAB_CURGET,
	NR_TAB_NUM
};

enum    // for sharpness strength 0%, 50%, 100%
{
	STRENGTH_0_PERCENT,
	STRENGTH_50_PERCENT,
	STRENGTH_100_PERCENT,
	STRENGTH_INDEX_NUM
};
/*
typedef enum
{
	CVD2_AV_PQ_PALM, // 0
	CVD2_AV_PQ_NTSC443,
	CVD2_AV_PQ_PALIBGDK,
	CVD2_AV_PQ_PAL60,
	CVD2_AV_PQ_SECAM,
	CVD2_TV_PQ_PALM, // 5
	CVD2_TV_PQ_PALIBGDK,
	CVD2_TV_PQ_SECAM,
	NTSC_M_SV_IN,
	PAL_IBGHD_SV_IN,
	SECAM_SV_IN, // 10
	CVD2_AV_PQ_PALM,
	CVD2_TV_PQ_PALM,
	PAL_M_SV_IN,
	CVD2_AV_PQ_PALN,
	CVD2_TV_PQ_PALM, // 15
	PAL_N_SV_IN,
	END_TIME_IN // 17
}TimeEnum;*/
typedef enum
{
	CVD2_AV_PQ_NTSCM,      // AV输入，NTSC M制式
	CVD2_AV_PQ_NTSC443,    // AV输入，NTSC 4.43制式
	CVD2_AV_PQ_PALIBGDK,   // AV输入，PAL I/B/G/D/K制式
	CVD2_AV_PQ_PALM,       // AV输入，PAL M制式
	CVD2_AV_PQ_PALN,       // AV输入，PAL N制式
	CVD2_AV_PQ_PAL60,      // AV输入，PAL 60制式CVD2_AV_PQ_SECAM
	CVD2_AV_PQ_SECAM,      // AV输入，SECAM制式
	CVD2_TV_PQ_NTSCM,      // TV输入，NTSC M制式
	CVD2_TV_PQ_PALIBGDK,   // TV输入，PAL I/B/G/D/K制式
	CVD2_TV_PQ_PALM,       // TV输入，PAL M制式
	CVD2_TV_PQ_PALN,       // TV输入，PAL N制式
	CVD2_TV_PQ_SECAM,      // TV输入，SECAM制式
	END_TIME_IN,           // 枚举最大值，用于数组大小
} DRV_CVD2_PQTABLE_IDX;
// 二进制文件头部结构
typedef struct
{
	int offset;  // 数据偏移量（从文件头开始计算，单位：字节）
	int count;   // 数据条目数量
} PQ_BOOK_ENTRY;

// 二进制文件整体头部
typedef struct
{
	PQ_BOOK_ENTRY entries[END_TIME_IN];  // 12个枚举对应的索引信息
	// 紧接着是实际数据（data指针仅用于内存操作，不写入文件）
} PQ_BOOK_HEADER;
typedef enum
{
	MAP_SRC_DTV_SD, // 0
	MAP_SRC_DTV_HD,
	MAP_SRC_DTV_UHD,
	MAP_SRC_HDMI_SD,
	MAP_SRC_HDMI_HD,
	MAP_SRC_HDMI_UHD, // 5
	MAP_SRC_DVI,
	MAP_SRC_JPEG,
	MAP_SRC_NETWORK,
	MAP_SRC_HDR10,
	MAP_SRC_HDR10_PLUS,
	MAP_SRC_HDR_HLG,
	MAP_SRC_HDR_DOLBY,
	MAP_SRC_NUM,
}MapSource;

//sync with TV driver
typedef enum _NR_SOURCE_INDEX
{
    NR_SOURCE_ATV,
    NR_SOURCE_AV,
    NR_SOURCE_SV,
    NR_SOURCE_COMPONENT,
    NR_SOURCE_HDMI,
    NR_SOURCE_DTV,
    NR_SOURCE_JPEG,
    NR_SOURCE_PC,
    NR_SOURCE_DVI,
    NR_SOURCE_SCART,
    NR_SOURCE_END = 0xff
} NR_SOURCE_INDEX;

enum{ // for panel set
	CHIP_SEL_531,
	CHIP_SEL_506,
	CHIP_SEL_305,
};

enum{
	CHIP_ID_START = 0,
	CHIP_ID_UIS6780 = CHIP_ID_START,
	CHIP_ID_331,
	CHIP_ID_533,
	CHIP_ID_8503,
	CHIP_ID_8506,
	CHIP_ID_8503E,
	CHIP_ID_8532,
	CHIP_ID_UIS6761,
	CHIP_ID_MAX_NUM,
};

#define CHIP_ID_LIST {0x00000001}

enum
{
	DLG_SETUP	=	0,
	DLG_PANEL_SET,
	DLG_GAMMA,
	DLG_USER_CURVE,
	DLG_DS_SHARPNESS,
	DLG_H_SHARPNESS,
	DLG_SHARPNESS,
	DLG_PEAKING,
	DLG_DPYTOP_SHARPNESS,
	DLG_SLRSHARPNESS,	
	DLG_NOISE_REDUCTION,
	DLG_Sigama_NR,
	DLG_UV_FUNCTION,
	DLG_SATURATIONGAIN,
	DLG_HDR,
	DLG_AISR,
	DLG_LOCAL_DIMMING,
	DLG_MEMC,
	DLG_CPR,
	DLG_CM,
	DLG_COLORLUT,
	DLG_RANGE,
	DLG_REG_COMP,
	DLG_KEYSTONE,
	DLG_BLANK,
	DLG_ADIANALYSIS,
	DLG_DPYANALYSIS,
	DLG_DEINTERLACE,
	DLG_DEBUG,
	DLG_DEBUG_INFO,
	DLG_DECONTOUR,
	DLG_DERING,
	
	DLG_LOCAL_CONTRAST,
	DLG_CVD2,
	DLG_DEJAGGY,
	DLG_3DLUT,
	TOTAL_PAGES,
};

enum    // Pre-dccti
{
	C_gain_0,
	C_gain_1,
	C_th1,
	C_gain_2,
	C_gain_lp,
	MAX_POINT_NUM
};

// ENGPC CMD
typedef enum _TUNING_MODULE_E
{
	E_MAINVERSION = 0,
		E_GAMMA,
		E_SATGAIN,
		E_ColorLut,
		E_ColorMatrix,
		E_UV_Function, //5
		E_DCC_Config,
		E_DCC_Param,
		E_DCC_HistInfo,
		E_DSSharpness,
		E_DPYSharpness,//10
		E_DPYPeaking,
		E_HorSharpness,
		E_DPYTOP,
		E_PREDCTI,
		E_POSTDCTI,//15
		E_PREDLTI,
		E_POSTDLTI,
		E_POST2D,
		E_PEAKING_LTI_Y,
		E_HDR_CFG,//20
		E_HDR_TMLUT,
		E_LOCALDIMMING,
		E_CPR,
		E_KeyStone,
		E_AISR,//25
		E_AISR_PARAM,
		E_MEMC,
		E_Deinterlace,
		E_NR,
		E_TNR,//30
		E_TNR_SNR,
		E_TNRC, 
		E_TNRZ,
		E_TNRZC,
		E_SNR1,//35
		E_SNR2,
		E_SigmaNR,
		E_IMGQUALITY_SETVALUE,//ImageQuality SetValue Structure
		E_RANGE_DEFAULT,//Range Default Value
		E_ColorMatrixDefault,//40
		E_RANGE_SHARPNESS,
		E_AIPQ_DELTA,
		E_AIPQ_SCENE,
		E_AIPQ_SETVALUE,
		E_HDR_REGAMMALUT, //45

		//E_NoiseReduction,     

		//E_NR_DRV_CURRENT_SOURCE,
		E_HDR_TM_LUT_DATA,//46
		E_HDR_DEGAMMALUT,//47
		E_HDR_DEBUG_INFO,//48
		E_DPY_SHARPNESS_TOP_CB, //49
		E_DPY_SHARPNESS_TOP_CR,//50
		E_DPY_SHARPNESS_MODE,//51
		E_DPY_SHARPNESS_MEMC,//52
		E_GAMMA_SWITCH,//53
		E_AISR_SCENE_SWITCH,//54
        E_DERING_INFO,//55 Dering
		E_LOCAL_CONTRAST,//56 Local contrast
		E_DEJAGGY,//57 Dejaggy
		E_MNR,//58 MNR
		E_NOISE_METER,//59 Noise Meter
		E_DECONTOUR,//60 Decontour
		E_DPY_3D_LUT,//61 Dpy 3DLut

		E_UNDEFINE_MODULE = 0xFFFF
}TUNING_MODULE_E;


typedef enum CMD_PKT_TYPE
{
   
    BSL_CMD_GET_DUTINFO			= 0x01,			/* 0x01 */  
	BSL_CMD_SET_PATTERN			= 0x02,			/* 0x02 Show pattern */  
	BSL_CMD_READ_REG_BYADDR		= 0x03,			/* 0x03 Read LCD register by address */ 
	BSL_CMD_WRITE_REG_BYADDR	= 0x04,			/* 0x04 Write LCD register by address */ 

	/* Read tunning config file */
	BSL_CMD_START_READ_TUNING_FILE_DATA		= 0x05,		/* 0x05 the start flag of the file size  */
	BSL_CMD_MIDST_READ_TUNING_FILE_DATA		= 0x06,		/* 0x06 the midst flag of the data reading  */
	BSL_CMD_END_READ_TUNING_FILE_DATA		= 0x07,     /* 0x07 the end flag of the data reading */

	/* Write tunning config file */
	BSL_CMD_START_WRITE_TUNING_FILE_DATA	= 0x08,		/* 0x08 the start flag of the data downloading  */
	BSL_CMD_MIDST_WRITE_TUNING_FILE_DATA	= 0x09,		/* 0x09 the midst flag of the data downloading  */
	BSL_CMD_END_WRITE_TUNING_FILE_DATA		= 0x0A,     /* 0x0A the end flag of the data downloading */

	/* Module Operation */
	BSL_CMD_READ_TUNING_MODULE		= 0x0B,		/* 0x0B Read tuning module  */
	BSL_CMD_WRITE_TUNING_MODULE		= 0x0C,		/* 0x0C Write tuning module  */
    BSL_CMD_READ_TUNING_MODULE_XML		= 0x0D,		/* 0x0B Read tuning module  */
    BSL_CMD_WRITE_TUNING_MODULE_XML		= 0x0E,		/* 0x0C Write tuning module  */
	
    BSL_CMD_READ_AMBIENTLIGHT		= 0x0F,		/* 0x0C Write tuning module  */
    BSL_CMD_SET_BACKLIGHT			= 0x10,		/* 0x10 Set BackLight */
	
	BSL_UNDEFINE_CMD = 0xFFFF
	
}pkt_type_s;

typedef enum tagCaliType
{
	E_GAMMA_CALI = 0,
	E_MEASURE,
	E_CALI_LAST
}CALI_TYPE;

typedef enum tagBinFileType
{
	E_LOOPHSVTUNING = 0,
	E_LOOPN6PROHSVTUNING
}BIN_FILE_TYPE;

#define TYPE_LUMA	0
#define TYPE_CHROMA	1
#define TYPE_ALL	2

void GetINIMem(INI_FILE *iniFile, LPCTSTR lpFileName);
void DestoryINIMem(INI_FILE *iniFile);
DWORD GetPrivateProfileStringMem(IN LPCSTR lpAppName, IN LPCSTR lpKeyName, IN LPCSTR lpDefault, OUT LPSTR lpReturnedString, IN DWORD nSize, IN INI_FILE* lpiniFile);
BOOL WritePrivateProfileStringMem(IN LPCTSTR lpAppName, IN LPCTSTR lpKeyName, IN LPCTSTR lpString, IN INI_FILE* lpiniFile, IN BOOL bRemoveString=FALSE);
BOOL DumpPrivateProfileMemToFile(IN INI_FILE* lpiniFile, OUT LPCTSTR lpFileName);
inline BOOL WritePrivateProfileIntMem(IN LPCTSTR lpAppName, IN LPCTSTR lpKeyName, IN int nValue, IN INI_FILE* lpiniFile, IN CString &str);
inline BOOL WritePrivateProfileHexMem(IN LPCTSTR lpAppName, IN LPCTSTR lpKeyName, IN int nValue, IN INI_FILE* lpiniFile, IN CString &str);

// Connection
void InitPort(CComboBox* pCombo, BOOL bShowFriendlyName = FALSE);
void InitBaudRate(CComboBox* pCombo);
void RefreshMainTitle();

// Data Initial & Destroy
void InitData();
void NewData(LPVOID* ppData, int nDataType, int nCount, double dInitValue = -1);
void ResetData(LPVOID* ppData, int nDataType, int nCount, double dInitValue = -1);
void DestroyData();

// SiS R/W
void FreezeInput();

// File Load and Save
void LoadGammaTableXml(LPCTSTR szFileXml, COLORRGB* prgbGamma, int nTableIndex=0);
void LoadGammaTable(LPCTSTR lpszFile, COLORRGB* prgbGamma);
void LoadGammaTableFactory(LPCTSTR lpszFile, COLORRGB* prgbGamma, BOOL bIsSameFile);
void LoadTargetXY(char* szFile, CHROMATICITY* pcmTarget, BOOL bIsSameFile = FALSE);
void LoadTargetLv(char* szFile, CHROMATICITY* pcmTarget, BOOL bIsSameFile = FALSE);
void LoadToolSetting(char* szFile);
void SaveGammaTable(char* szFile, char* szFileDrv, char* szFileXml, COLORRGB* prgbGamma);
void SaveMergeGammaTable(LPCTSTR szFileXml, COLORRGB prgbGammas[8][GAMMA_LEVEL_TOTAL], char szLabel[] = "", int szCount = 3);
void SaveTargetXY(char* szFile, CHROMATICITY* pcmTarget);
void SaveTargetLv(char* szFile, CHROMATICITY* pcmTarget);
void SaveTargetTable(char* szFile, CHROMATICITY* pcmTarget, COLORRGB* prgbGamma);
void SaveToolSetting(char* szFile);

// Measure function
void GetChromaticity(int nidxR, int nidxG, int nidxB, CHROMATICITY* pcm);
void GetPanelMatrix(int nIndex, CStatic* pStaticMsg = NULL);
void ComputePanelMatrix(double* dMatrixRGB2XYZ, double* dMatrixXYZ2RGB, CHROMATICITY* pcmMaxR, CHROMATICITY* pcmMaxG, CHROMATICITY* pcmMaxB, CHROMATICITY* pcmMaxW);
BOOL GetInverse(double* dMatrixIn, double* dMatrixOut, int nSquare);
double GetDetermine(double* dMatrixIn, int nSquare);

// CIE Calc
void ComputeRGB(CHROMATICITY cm, COLORCIE* pcie, COLORRGB* prgb, double *dMatrixXYZ2RGB);
void ComputeLvxy(COLORRGB rgb, CHROMATICITY* pcm);
void MatrixMultiply(double* dMatrixIn1, double* dMatrixIn2, double* dMatrixOut, int nRow, int nColumn);

// Gamma R/W
BOOL WriteGamma_1024(COLORRGB* prgbGamma, int nStart, int nEnd, CStatic* pStaticMsg, CProgressCtrl* pProgress, CStatic* pStaticPercent);
void ReadGamma(COLORRGB* prgbGamma, CStatic* pStaticMsg = NULL, CProgressCtrl* pProgress = NULL, CStatic* pStaticPercent = NULL);

void GetValueAll();


// Utility
BOOL SetComboSelect(CComboBox* pCombo, int nSelection = 0, int nDataType = 0);
void AutoSetComboWidth(CComboBox* pCombo, CWnd *pWnd);
void TransferValuePoint(DPOINT* pdPoint, DPOINT dptMin, DPOINT dptMax, CPoint* pPoint, CRect rect, int nFlag);
void TransferIn(LPVOID pData, double* pd1, double* pd2, double* pd3, int nDataType, int nTotalLevel);
void TransferOut(LPVOID pData, double* pd1, double* pd2, double* pd3, int nDataType, int nTotalLevel);
void GetExtremeValue(double* pdTable, int nidxStart, int nidxEnd, double* pdMax, double* pdMin);
void Interpolation(double* pdTable, int nStep);
void TargetLvSPline(CHROMATICITY* pcmTarget);
void ConvertYCbCr(COLORRGB* rgbIn, COLORYUV* yuvOut, BOOL bIsITU601, BOOL bLimit = FALSE);
void ConvertYRGB(COLORYUV* yuvIn, COLORRGB* rgbOut, BOOL bIsITU601, BOOL bLimit = FALSE);
BOOL GetExeFilePath(TCHAR *szPath, TCHAR* szName, UINT nMax);
BOOL LoadPictureFile(CString fname,LPPICTURE *lppi);
void SaveToClipboard(char *str);
void MatrixComplex(double *dMatrixSa, double *dMatrixSb, double *dMatrixT);
void SleepHQ(unsigned int nms);
void CopyFromClipboard(char *str);
void CopyFromClipboard(CString &str);
COLORREF RGBConvert(COLORRGB* crRGB);
COLORREF RGB2BGR(COLORREF rgb);
bool EnumSerialPorts(CArray<SSerInfo,SSerInfo&> &asi, BOOL bIgnoreBusyPorts=TRUE);
char *htoa(int nValue, char* szText, BOOL bI=FALSE, int nAlignNum=8);
void InitialMapSrcIndex(BYTE *pSrcIndex);
void InitialCMenuMapSrc(CMenu *pCMenu, BYTE *pSrcIndex, int selectNum);
void InitialComboMapSrc(CComboBox *pCombo, BYTE *pSrcIndex, BOOL bAddIndex);
void InitialComboMapSrcIndex(CComboBox *pCombo, BYTE *pSrcIndex, BOOL bAddSrcName);
BOOL GetFolderDialog(IN CWnd *wnd, OUT LPTSTR lpszFolder, IN LPCTSTR lpszTitle=NULL, IN LPCTSTR lpszInitFolder=NULL, IN LPCTSTR lpszRoot=NULL);
double CalcPointDistancePower(DPOINT &pt0, DPOINT &pt1);
int CalcPointDistancePower(POINT &pt0, POINT &pt1);
int CalcPointDistancePower(POINT &pt0, POINT &pt1);
int CalcPointDistancePower(CPoint &pt0, CPoint &pt1);
int CalcPointDistancePower(int x0, int y0, int x1, int y1);
double CalcPointDistancePower(double x0, double y0, double x1, double y1);
int FindMinIndex(double *Data, int nNum);
void DebugLogPrint(LPCTSTR szFmt, ...);
void CheckSrcMatch(OUT BOOL& bCheckSrcMatch, IN int& nSrcSelect);
void GetDpyDataFromVIP338(double dPercentX, double dPercentY, COLORRGB* prgb, int nStage, OUT CSize* pszWnd/*=NULL*/);
void GetDpyDataFromVIP338(UINT x, UINT y, COLORRGB* prgb, int nStage);
unsigned int GetCurrentTimeByMinite();
void LoadColorMatrixMapLib();
// Tera Term Control
extern BOOL g_bTTSeek;

// Setup Page
void SetTargetColorTemp(CHROMATICITY* pcmTarget);
void CorrectGamma(COLORRGB* prgb, double* pdY);
BOOL GenerateTable(OUT double* pdTargetOut, IN double* pdTargetIn, IN double* pdOrgOut, IN double* pdOrgIn, IN int nTotalLevel, IN int nPatternLevel);
void SetTargetChroma(CHROMATICITY* pcm, COLORRGB* prgb);
void GenerateAllSteps(CHROMATICITY* pcm, COLORRGB* prgb, double *dMatrixXYZ2RGB, int nTotalLevel, int nMeasureInterval, int nPatternLevel);
BOOL CorrectByTargetRGB(COLORRGB* prgbGammaOut, COLORRGB* prgbEstimateIn, COLORRGB* prgbGammaOrgIn, COLORRGB* prgbMeasureIn, int nTotalLevel, int nPatternLevel);

int GetInRangeIndexDark(double* pdColor, double dMin);
int GetInRangeIndexLight(double* pdColor, double dMax);
void ReviseChromaDark(double* pdColor, double dGoldenRatio, int nOMin);
void ReviseChromaLight(double* pdColor, double dMax, double* pdR = NULL, double* pdB = NULL, double* pdMatrix = NULL);
void ReviseTargetChroma(COLORRGB* prgbEstimate);
void GammaColorTempCorrection(CHROMATICITY* pcmEstimate, COLORRGB* prgbEstimate);

// Excel operate
void Excel_Init();
void Excel_CreateWorkBook(_Workbook** ppexBook, Worksheets** ppexSheets, BOOL bIsAddExtraSheet = FALSE, int nSheetsCount = 0);
void Excel_OpenWorkBook(_Workbook** ppexBook, Worksheets** ppexSheets, char *szFile, char *szPassword); // Add by Ren
void Excel_SetValue(int nColumnL, int nColumnR, int nRow, void* value, int nDataType);
void Excel_DrawChart(int nColLBegin, int nColRBegin, int nRowBegin, int nColLEnd, int nColREnd, int nRowEnd);
void Excel_SaveFile(_Workbook* pexBook, char* szFile, BOOL bHasPassword);
void SetExcelColumn(void* value, char* szTitle2, int nIndex, int nDataType, char* szTitle1 = "");
void Excel_Destroy();

// VIP Capture function
void ConvertRGB(double n1, double n2, double n3, UINT nFlag, COLORRGB* prgbData);
BOOL RegReadWord(UINT nAddr, UINT* pData);
BOOL RegReadByte(UINT nAddr, BYTE* pData);
BOOL RegWriteByte(UINT nAddr, BYTE* pData);
BOOL RegWriteWord(UINT nAddr, UINT* pData);
bool GetBit(const byte pByte[], UINT nBitIndex);
UINT GetBitData(const byte pByte[], UINT nBitIndex, UINT nBitWidth);
void SetBit(byte pByte[], UINT nBitIndex, bool bValue);
void SetBitData(byte pByte[], UINT nBitIndex, UINT nBitWidth, UINT nData);

// Bezier Curve
void HermiteCurve(int x1, int y1, int x2, int y2, int xr1, int yr1, int xr2, int yr2, double *SCurve);
void BezierCurve(int x1, int y1, int x2, int y2, int xr1, int yr1, int xr2, int yr2, double *SCurve);
void LoadSCurve(char* szFile);
void SaveSCurve(char* szFile);

// Spline Curve
// Spline1
void tangent(double *y, double *dy, int n);
double spline(double *x, double *y, double *dy, double xa, int n);
//void SplineCurve1(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, double *SCurve);
void SplineCurve1(POINT *nptS, int nptSNum, double *SCurve);
DWORD CountCRC32(char *pData, int len);
void SetDlgItemLong (int nID, DWORD dwValue, BOOL fSigned );
// Spline2
class CFoldPoint
{
	public:
		double X;
		double Y;
		CFoldPoint(double X, double Y)
		{
			this->X = X;
			this->Y = Y;
		}
		CFoldPoint(){}
};
typedef CTypedPtrList<CPtrList, CFoldPoint*> CFoldPointList;
typedef CArray<double, double&> CDoubleArray;
typedef CArray<int, int&> CIntArray;

template <class TYPE, class ARG_TYPE>
class CArrayM  :  public CArray <TYPE, ARG_TYPE>
{
public:
	void operator =(const CArrayM<TYPE, ARG_TYPE> &arg)
	{
		RemoveAll();
		Append(arg);
	}
};

typedef CArrayM<Point, Point&> PointD1;
typedef CArrayM<PointD1, PointD1&> PointD2;

void ZG(CDoubleArray *A,CDoubleArray *B,CDoubleArray *C,CDoubleArray *G,int &LOGI);
void SPLine4(CDoubleArray *X,CDoubleArray *Y,double &XI,double&YI,CDoubleArray *A,CDoubleArray *B,CDoubleArray *C,CDoubleArray *G,int &LOGI,int MD);
void SPLine(CFoldPointList *pList,CFoldPointList *pDestList,int SM,int Continue);
//void SplineCurve2(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, double *SCurve);
void SPLineContinueGamma(CFoldPointList *pList,CFoldPointList *pDestList);
void SplineCurve2(POINT *nptS, int nptSNum, double *SCurve);

// x,y -> T
double CalcColorTemp(double x, double y);

// Other Tool
int __cdecl strcmpex(const void *arg1, const void *arg2);
BOOL IsNumeric(LPCTSTR lpszStr);
Status ImageResize(Image* pImage, int nWidth, int nHeight, CDC *pDC, CDC *pDCMem, InterpolationMode mode/*=InterpolationModeHighQualityBicubic*/, ULONG nQuality/*=100*/);
BOOL ImageFromMem(LPCTSTR p_lpFileName,Image * & p_pImage);
//==================================================================
// Global external variable definition
// =================================================================

// Global

extern UINT g_nChipIDName[CHIP_ID_MAX_NUM];
extern UINT g_nChipID;
extern UINT g_nChipIDFromTable;

extern CDialog* g_pDlg[TOTAL_PAGES];
extern UINT g_nDlgID[TOTAL_PAGES];
extern BOOL g_bDlgShow[TOTAL_PAGES];
extern BOOL g_bDlgCreated[TOTAL_PAGES];
extern char g_pszDlgTitle[TOTAL_PAGES][256];
extern CRect g_rectDlg;

extern int g_tooltype;

extern char g_szDebugLogTemp[DEBUG_LOG_BUF_LEN];
extern CDialog* g_pdlgDebugLog;
extern BOOL g_bIsShowDebugLog;
extern DWORD g_dwBarStyle;
extern int g_nCurTab;
extern int g_nCurDlgID;
extern unsigned int g_nBuildVer;
extern int g_nToolMode;
extern int g_nAutoSaveSetting;
extern BOOL g_bReadFlashFast;
extern bool g_bThreadRunning;
extern char g_szAppPath[MAX_PATH];
extern double g_dXYMax;
extern double g_dXYMin;
extern bool g_bCtrlDown;
extern bool g_bCursorMove;
extern char g_szStrength[4][16];
extern char g_szStrengthPer[3][8];
extern char g_szStrengthEx[6][10];
extern char g_szMapSrc[MAP_SRC_NUM][15];
extern char g_szMapSrcIdx[MAP_SRCINDEX_MAX_NUM][10];
extern BOOL g_bUseWorkDirDefault;
extern BOOL g_bLockPageBeforeConnect;
extern CFont g_ftWingdings;
extern CFont g_ftWebdings;
extern char g_szFlashSize[64];
extern UINT g_nDrawBGStep;
extern BOOL g_bPQSyncLock;
extern BOOL g_bFreezeInput;
extern int g_nFlashSizeSel;
extern BOOL g_bEnableCompress;
extern XmlVersion sharpnessVersion;
extern BOOL g_bAddGammaCRCName;

extern CString g_strLastAccessVIPFile;

// Color analysizer connection
extern BOOL g_bCAConnect;

// TV connection
extern CFrmConnect g_FrmConnect;

// Rec709
extern double g_dMatrixRGB2XYZ[3][3];
extern double g_dMatrixXYZ2RGB[3][3];

// Excel file used
extern COleVariant g_covOptional;
extern bool g_bExcelRunning;
extern int g_nColumnL;
extern int g_nColumnR;
extern _Application* g_pexApp;
extern _Workbook* g_pexBook; // Internal used
extern _Workbook* g_pexBookExt; // External used
extern Worksheets* g_pexSheets; // Internal used
extern Worksheets* g_pexSheetsExt; // External used
extern _Worksheet* g_pexSheet;
extern Range* g_pexRange;


// Gamma Setup Page
extern char g_szWorkDir[MAX_PATH];
extern bool g_bReadExcel; // Check if Read Excel OK
extern bool g_bPanel10BitMeasure;
extern int g_nInterval;
extern int g_nDelayTime;
extern int g_nGammaBit;
extern int g_nPanelBit;
extern int g_nPatternLevel;
extern int g_nDithering;
extern int g_nDitheringBit;

extern BOOL g_m_bSmooth;
extern BOOL g_m_bEnableGamma;
extern double g_dLvMinLimit;
extern double g_dLvMaxLimit;

extern int g_nLvTotal;
extern int g_nxyTotal;

extern int g_nLoopCount;
extern BOOL g_bIsMeasureRGB;

extern char g_szTargetLvFile[MAX_PATH];
extern char g_szTargetXYFile[MAX_PATH];

extern COLORRGB* g_prgbGammaOrg; // R'm, G'm, B'm
extern CHROMATICITY* g_pcmMeasure; // xm, ym, Lvm
extern CHROMATICITY* g_pcmMaxR; // Panel Max R
extern CHROMATICITY* g_pcmMaxG; // Panel Max G
extern CHROMATICITY* g_pcmMaxB; // Panel Max B
extern CHROMATICITY* g_pcmMaxW; // Panel Max W
extern CHROMATICITY* g_pcmMin; // Panel Min W
extern COLORRGB* g_prgbMeasure; // Rm, Gm, Bm
extern COLORRGB* g_prgbMax; // Rm(max), Gm(max), Bm(max)
extern COLORRGB* g_prgbMin; // Rm(min), Gm(min), Bm(min)
extern COLORRGB* g_prgbCorrect; // Rs3t, Gs3t, Bs3t, generated by standard gamma

extern CHROMATICITY* g_pcmTarget; // xt, yt, Lvt
extern COLORRGB* g_prgbTarget; // Rt, Gt, Bt

extern CHROMATICITY* g_pcmMeasureExcel; // xm, ym, Lvm (read from Excel)
extern CHROMATICITY g_pcmMaxRExcel; // Panel Max R (read from Excel)
extern CHROMATICITY g_pcmMaxGExcel; // Panel Max G (read from Excel)
extern CHROMATICITY g_pcmMaxBExcel; // Panel Max B (read from Excel)
extern CHROMATICITY g_pcmMaxWExcel; // Panel Max W (read from Excel)
extern CHROMATICITY g_pcmMinExcel; // Panel Min W (read from Excel)

extern COLORRGB* g_prgbGamma; // Estimated R't, G't, B't
extern CHROMATICITY* g_pcmEstimateLv; // Estimated xt, yt, Lvt after revised Lv
extern COLORRGB* g_prgbEstimateLv; // Estimated Rt, Gt, Bt after revised Lv
extern CHROMATICITY* g_pcmEstimate; // Estimated xt, yt, Lvt after revised all Lv, x, y
extern COLORRGB* g_prgbEstimate; // Estimated Rt, Gt, Bt after revised all of Lv, x, y

extern CPtrList g_rgbGammaList;
extern CPtrList g_cmMeasureList;
extern CPtrList g_rgbMeasureList;
extern CPtrList g_rgbMaxList;
extern CPtrList g_rgbMinList;

extern CHROMATICITY* g_pcmMeasureR; // Panel original R
extern CHROMATICITY* g_pcmMeasureG; // Panel original G
extern CHROMATICITY* g_pcmMeasureB; // Panel original B
extern CHROMATICITY* g_pcmMeasureRExcel; // Panel original R (read from Excel)
extern CHROMATICITY* g_pcmMeasureGExcel; // Panel original G (read from Excel)
extern CHROMATICITY* g_pcmMeasureBExcel; // Panel original B (read from Excel)

extern CHROMATICITY* g_pcmMeasurePattern; // Pattern gen measure
extern CHROMATICITY* g_pcmMeasurePatternR; // Pattern gen measure R
extern CHROMATICITY* g_pcmMeasurePatternG; // Pattern gen measure G
extern CHROMATICITY* g_pcmMeasurePatternB; // Pattern gen measure B

// Target Page
extern double g_dMaxLightX;
extern double g_dMaxLightY;
extern int g_nIntervalMaxLightAfter;
extern double g_dLightX;
extern double g_dLightY;
extern int g_nIntervalAfter;
extern double g_dDarkX;
extern double g_dDarkY;
extern int g_nIntervalBefore;
extern double g_dPowerFactor;
extern double g_dContrastRatio;
extern double g_dAlphaXYDark;
extern double g_dAlphaXYLight;
extern double g_dAlphaXYMaxLight;
extern DPOINT *g_dptTargetTable;

extern int g_nLoadLvType;
extern int g_nLoadxyType;
extern int g_nSPointType;
extern int g_nSCurveType;
extern int g_nSCurveColor;
extern int g_nSPointExtend; // Extend

extern DPOINT g_dptStart, g_dptLeft, g_dptMid, g_dptRight, g_dptEnd;
extern DPOINT g_dptStartR, g_dptLeftR, g_dptMidR, g_dptRightR, g_dptEndR;
extern DPOINT g_dptStartG, g_dptLeftG, g_dptMidG, g_dptRightG, g_dptEndG;
extern DPOINT g_dptStartB, g_dptLeftB, g_dptMidB, g_dptRightB, g_dptEndB;
// Extend
extern DPOINT g_dptLeftExt, g_dptMidLeft, g_dptMidRight, g_dptRightExt;

extern double* g_pdLvCorrect; // Lvs3t, generated by standard gamma
extern double* g_pdLvS; // S-curve used Lvsct
extern double *g_pdGammaIdxS, *g_pdGammaIdxSR, *g_pdGammaIdxSG, *g_pdGammaIdxSB; // S-curve used gamma index

extern BOOL g_bIsNeedUpdateGlobalPoints;
extern BOOL g_bSCurveShowRGB;
extern int g_bAutoTargetLv;


// Result Page
extern int g_nMaxPosition;
extern int g_nCurrentPosition;
extern bool g_bCanDrawMeasurePattern;
extern bool g_bReDrawMeasurePattern;
extern bool g_bDrawReadResult;


// FineTune Page
extern int g_nGammaSrcType;
extern CHROMATICITY *g_pcmMeasureFineTune; // FineTune Page measure Lv,x,y
extern bool g_bPanelSizeInitial;

// Region Color Page
extern int g_nRegionHardSync;

// CVD2 Page
extern int g_nAutoSwitchConnect;

extern string tablist[13];

extern string strengthlist[3];

extern string tnrlist[5];

extern string tnrlistEn[5];

extern string snrlist[2];

extern HMODULE pCmMap;