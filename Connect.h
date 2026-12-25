/*
*SPDX-FileContributor:  Connect implementation, modify the read/write and function.
*/
#pragma once
#include <map>
#include <string>
#include <Process.h>
#include "Global.h"
typedef struct _RESOLUTION_T
{
	UINT32 HPixel;
	UINT32 VPixel;
} RESOLUTION_T;

typedef struct _DUT_INFO
{
	UINT32 nSize;
	UINT32 nVersion;
	char	szModelName[64];
	char	szChipName[64];
	char    szProjectId[64];
	RESOLUTION_T stResolution;
	float fLcdInch;
	UINT32 nAndriodVersion;
} DUT_INFO;

typedef void (_cdecl *pfInitialize) (); 
typedef void (_cdecl *pfUnInitialize) ();
//typedef HRESULT (_stdcall *pfRegisterUIInterface) (PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData); 
typedef bool (_cdecl *pfConnectDut) (LPVOID); 
typedef bool (_cdecl *pfConnectCa) (INT); 
typedef bool (_cdecl *pfDisConnectDut) (); 
typedef bool (_cdecl *pfDisConnectCa) (); 
typedef bool (_cdecl *pfGetDutInfo) (LPVOID); 
typedef int (_cdecl *pfReadTuningModule) (INT, INT, LPVOID, INT); 
typedef bool (_cdecl *pfWriteTuningModule) (INT, INT, LPVOID, INT);
typedef bool (_cdecl *pfReadRegByAddr)(DWORD, DWORD*);
typedef bool (_cdecl *pfWriteRegByAddr)(DWORD, DWORD);
typedef int (_cdecl *pfReadTuningXML) (INT, INT, LPVOID); 
typedef bool (_cdecl *pfWriteTuningXML) (INT, INT, LPVOID); 
typedef bool (_cdecl *pfCali) (INT,DWORD, float*, float*, float*, long*); 
typedef void (_cdecl *pfkeystoeSwTop) (LPVOID, LPVOID);

/* 3DLUT BEGIN */
typedef void (*PY_TRANSFER_DATA)(LPBYTE buf, UINT len, UINT nCookie, UINT eUIDataID);
typedef void (*PY_UPDATE_PROGRESS)(UINT nProgress, UINT nCookie, UINT eUIProcessID);
typedef void (*PY_OUTPUT_TEXT)(LPCTSTR lpszStr, UINT nCookie, UINT eUITextID);

typedef bool(_cdecl* pfRegisterUIInterface)(PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData);
typedef void (_cdecl* pfSetPonit)(int nType, LPVOID lpPoints, int nCount);
typedef bool(_cdecl* pfStartCali)(int nType, LPVOID lpPara);
typedef void(_cdecl* pfStopCali)(int nType);

typedef void(_cdecl* pfCalibrateHsvRgbLutN6pro)(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut);
typedef void(_cdecl* pfCalibrateHsvRgb)(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut);

typedef void(_cdecl* pfOpenBin)(LPVOID pBuf, int bintype);
/* 3DLUT END*/

#define ASCII_READ_DELAY	10
#define ASCII_WRITE_DELAY	20

#define PQ_CMDSET_GET_RGN_LUT					0
#define PQ_CMDSET_SET_RGN_LUT					1
#define PQ_CMDSET_GET_RGN_LUT_STR				2
#define PQ_CMDSET_SET_RGN_LUT_STR				3
#define PQ_CMDSET_GET_RGN_LUT_330C				4
#define PQ_CMDSET_SET_RGN_LUT_330C				5
#define PQ_CMDSET_GET_RGN_LUT_V3				6
#define PQ_CMDSET_SET_RGN_LUT_V3				7
#define PQ_CMDSET_GET_RGN_LUT_7AXIS				6
#define PQ_CMDSET_SET_RGN_LUT_7AXIS				7
#define PQ_CMDSET_GET_RGN_LUT_64Bit				8
#define PQ_CMDSET_SET_RGN_LUT_64Bit				9
#define PQ_CMDSET_GET_COLOR_MATRIX				10
#define PQ_CMDSET_SET_COLOR_MATRIX				11
#define PQ_CMDSET_GET_RGN_LUT_FPGA	12
#define PQ_CMDSET_SET_RGN_LUT_FPGA	13
#define PQ_CMDSET_GET_SW_DC_SCENE_DET_SLOPE		20
#define PQ_CMDSET_SET_SW_DC_SCENE_DET_SLOPE		21
#define PQ_CMDSET_GET_SW_DC_SCENE_DET_CHROMA	22
#define PQ_CMDSET_SET_SW_DC_SCENE_DET_CHROMA	23
#define PQ_CMDSET_GET_SW_DC_SCENE_DET_PARAM		24
#define PQ_CMDSET_SET_SW_DC_SCENE_DET_PARAM		25
#define PQ_CMDSET_GET_SW_DC_SCENE_DET_INFO		26
#define PQ_CMDSET_GET_SW_DC_SCENE_DET_SOURCE	27
#define PQ_CMDSET_SET_SW_DC_SCENE_DET_SOURCE	28
#define PQ_CMDSET_GET_DRV_CURRENT_SOURCE	    29
#define PQ_CMDSET_SET_NR_ADJUST_STATUS	30
#define PQ_CMDSET_GET_VIP_FLASH_INFO			60
#define K6_CMD_GET_DUTINFO 0x45

#define K6_TUNING_READ_ACK_MS   1500
#define K6_TUNING_WRITE_ACK_MS  3000
static const BYTE  K6_CMD_TUNING_READ = 0x43;
static const BYTE  K6_CMD_TUNING_WRITE = 0x44;
static const DWORD K6_MAX_PACKET = 32768;
static const DWORD K6_TUNING_OVERHEAD = 7;
static const DWORD K6_TUNING_DATA_POS = 6;
static const DWORD K6_TUNING_READ_MAX = 65536;

typedef struct _FLASH_MAP
{
	unsigned long ulAddress;
	unsigned long ulSize;
} FLASHMAP, *LPFLASHMAP;

typedef struct _SHADOW_MAP
{
	DWORD dwPanelSet;
	DWORD dwGammaTable;
	DWORD dwLogo;
	DWORD dwVIPTable;
	DWORD dwColorLUT;
}SHADOW_MAP;

typedef struct _VIP_SW_DYNAMICCONTRAST_INFO
{
	int HistMinSlope[16];
	int HistMaxSlope[16];
	int chroma_limit[16];
	int dark_th_div_1024;
	int bright_th_div_1024;
	int dark_minus;
	int bright_minus;
	int darkbin_max;
	int brightbin_min;
	int bEnableCustomUserCurveHW:1;
	int histMaxChg;
	int sceneChangeThd;
	int aveYDarkPivotThd;
	int aveYBinOffset;
	
	int aveYPivotYMax;
	int aveYPivotYMin;
	int aveYBrightPivotGainRatio;
	int aveYDarkPivotGainRatio;
	
	int aveYPivotGainMax;
	int aveYPivotGainMin;
	
	int brightMinusHiThd;
	int brightMinusLowThd;
	int brightMinusHi;
	int brightMinusLow;
	
	int darkMinusHiThd;
	int darkMinusLowThd;
	int darkMinusHi;
	int darkMinusLow;
}VIP_SW_DYNAMICCONTRAST_INFO;

typedef struct _VIP_FLASH_INFO
{
	DWORD PANELSET;
	DWORD GAMMATABLE;
	DWORD LOGO;
	DWORD VIPTABLE;
	DWORD LUTTABLE;
} VIP_FLASH_INFO;

typedef struct _CONNECTION_CONFIG
{
	DWORD m_nConnectionType;
	DWORD dwPort; 
	DWORD dwBaudrate; 
	DWORD dwSocketIP; 
	DWORD dwSocketPort;
} CONNECTION_CONFIG;

enum REG_PASS { REG_PASS_NONE, REG_PASS_COUNT, REG_PASS_RUN };

class CFrmConnect
{
public:
	CFrmConnect();
	virtual ~CFrmConnect();

	BOOL m_bTvConnect;
	CONNECTION_CONFIG m_nConnectionCfg;

	BOOL LoadPQKernelLib();
	VOID InitPQKernel();
	VOID UnInitPQKernel();
	VOID FreePQKernelLib();
	HMODULE	pKernel;

	pfInitialize m_pfInitialize;
	pfUnInitialize m_pfUnInitialize;
	pfConnectDut m_pfConnectDut;
	pfConnectCa m_pfConnectCa;

	pfDisConnectDut m_pfDisConnectDut;
	pfDisConnectCa m_pfDisConnectCa;
	pfGetDutInfo m_pfGetDutInfo;
	pfReadTuningModule m_pfReadTuningModule;
	pfWriteTuningModule m_pfWriteTuningModule;
	pfReadRegByAddr m_pfReadRegByAddr;
	pfWriteRegByAddr m_pfWriteRegByAddr;
	pfReadTuningXML m_pfReadTuningXML;
	pfWriteTuningXML m_pfWriteTuningXML;
	pfCali m_pfCali;
	pfkeystoeSwTop m_pfkeystoeSwTop;
	BOOL m_bIRQ;

	pfRegisterUIInterface m_pfRegisterUIInterface;
	pfSetPonit m_pfSetPonit;
	pfStartCali m_pfStartCali;
	pfStopCali m_pfStopCali;

	pfCalibrateHsvRgbLutN6pro m_pfCalibrateHsvRgbLutN6pro;
	pfCalibrateHsvRgb m_pfCalibrateHsvRgb;

	pfOpenBin m_pfOpenBin;
	BOOL m_bLinkBroken;

	BOOL ConnectTV(DWORD ConnectionType, DWORD Port, DWORD Baudrate, DWORD SocketIP, DWORD SocketPort);
	BOOL DisConnectTV();
	BOOL GetDutInfo(DUT_INFO* pRcv);
	VOID WriteRegByAddr(DWORD dwRegAddr, DWORD dwRegData);
	VOID WriteByteByAddr(DWORD dwRegAddr, DWORD dwRegData);
	VOID WriteMaskByAddr(DWORD dwRegAddr, int nStartBit, int nEndBit, DWORD dwValue);
	DWORD ReadRegByAddr(DWORD dwRegAddr);
	DWORD ReadByteByAddr(DWORD dwRegAddr);
	DWORD ReadMaskByAddr(DWORD dwRegAddr, int nStartBit, int nEndBit);
	
	DWORD ReadMaskByAddrInverse(DWORD ulAddress, int nStartBit, int nEndBit, DWORD dwValue = 0);
	DWORD ReadByteMaskByAddr(DWORD ulAddress, int nStartBit, int nEndBit);
	DWORD ReadByteMaskByAddrInverse(DWORD ulAddress, int nStartBit, int nEndBit);

	BOOL RegisterUIInterface(PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData);
	INT ReadTuningModule(INT nModule, INT nCmd, LPVOID pBuf, INT nSize);
	BOOL WriteTuningModule(INT nModule, INT nCmd, LPVOID pBuf, INT nSize);
	VOID SetPoint(int nType, LPVOID lpPoints, int nCount);
	BOOL StartCali(int nType, LPVOID lpPara);
	VOID StopCali(int nType);

	VOID CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut);
	VOID CalibrateHsvRgbLutN6pro(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut);

	VOID OpenBin(LPVOID pBuf, int bintype);
	void OnLinkBroken(LPCTSTR info);

	REG_PASS m_nRegPass = REG_PASS_NONE;
	DWORD m_dwRegTotal = 0;
	DWORD m_dwRegDone = 0;
	LPCTSTR m_szRegTitle = _T("");
	BOOL RegPassStep();
	void BeginRegCount();
	void BeginRegProgress(LPCTSTR title);
	void EndRegProgress();
};

BOOL K6LinuxUartConnect(DWORD port, DWORD baud);
void K6LinuxUartDisconnect();
CString K6LinuxUartGetLastErrorText();
BOOL K6LinuxUartGetFile(const char* remotePath, const char* localPath);
INT K6LinuxUartReadTuning(INT nModule, LPVOID pBuf, INT nSize);
BOOL K6LinuxUartWriteTuning(INT nModule, LPCVOID pBuf, INT nSize);