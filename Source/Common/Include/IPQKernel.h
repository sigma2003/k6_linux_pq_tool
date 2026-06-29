/*
 * SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
#ifndef _IPQ_KERNEL_H_
#define _IPQ_KERNEL_H_

#ifdef  PQKERNEL_EXPORTS
    #define PQKERNEL_API extern "C" __declspec(dllexport)
#else
    #define PQKERNEL_API extern "C" __declspec(dllimport)
#endif


#define PROG_BEGIN  (0)
#define PROG_END    (100)

#pragma pack(push,4)

enum EUI_DATA_ID
{
    eUI_DATA_GAMMA_TEST_RESULT = 0,
    eUI_DATA_LUT_CALI_RESULT,
    eUI_DATA_MEASURE_RESULT,
    eUI_DATA_COLORCALI_RESULT,
    eUI_DATA_LAST
};

enum EUI_TEXT_ID
{
    eUI_TEXT_INFO = 0,
    eUI_TEXT_INFO_PASS = 1,
    ERR_TEXT_INFO_UNPASS = 2, 

    eUI_TEXT_WARNING = 1000,

    eUI_TEXT_ERROR   = 2000,
    ERR_CONNECT            = 2001,
    ERR_SETPATTERN         = 2002,
    ERR_MEASURE            = 2003,
    ERR_ENTERMODE          = 2004,

    ERR_DISGAMMA           = 2101,
    ERR_DISCMS             = 2103,
    ERR_CAlILUT            = 2201,
    ERR_WRITEGAMMA         = 2202,
    ERR_ENABLEGAMMA         = 2302,
    ERR_MSRMINMAX           = 2303,

    ERR_CHECKPRESTATION     = 2401,
    ERR_UPDATEPRESTATION     = 2402,


    eUI_TEXT_INFO_CCAT    = 3000,
    eUI_TEXT_WARNING_CCAT = 3100,
    eUI_TEXT_ERROR_CCAT   = 3200,

    eUI_TEXT_LAST
};

enum EUI_PROCESS_ID
{
    eUI_PROGRESS_GAMMA_CALI = 0,
    eUI_PROGRESS_WHITEPOINT_CALI,
    eUI_PROGRESS_READ_TUNING_FILE,
    eUI_PROGRESS_MEASURE,
    eUI_PROGRESS_COLORCALI,
    eUI_PROGRESS_LAST
};

typedef void (__stdcall *IUI_Transfer_Data)(WPARAM wparam, LPARAM lparam, UINT nCookie, EUI_DATA_ID eUIDataID,LPVOID pUserData);
typedef void (__stdcall *IUI_Update_Progress)(UINT nProgress, UINT nCookie, EUI_PROCESS_ID eUIProcessID, LPVOID pUserData);
typedef void (__stdcall *IUI_Output_Text)(LPCTSTR lpszStr, UINT nCookie, EUI_TEXT_ID eUITextID, LPVOID pUserData);


typedef void (*PY_TRANSFER_DATA)(LPBYTE buf, UINT len, UINT nCookie, UINT eUIDataID);
typedef void (*PY_UPDATE_PROGRESS)(UINT nProgress, UINT nCookie, UINT eUIProcessID);
typedef void (*PY_OUTPUT_TEXT)(LPCTSTR lpszStr, UINT nCookie, UINT eUITextID);

struct IUIInterface
{
    IUIInterface()
    {
        pPyOutputText           = NULL;
        pPyUpdateProgress       = NULL;
        pPyTransferData         = NULL;

        pIUI_Output_Text        = NULL;
        pIUI_Update_Progress    = NULL;
        pIUI_Transfer_Data      = NULL;
        pUserData               = NULL;
    }

    PY_OUTPUT_TEXT              pPyOutputText;
    PY_UPDATE_PROGRESS          pPyUpdateProgress;
    PY_TRANSFER_DATA            pPyTransferData;

    IUI_Output_Text            pIUI_Output_Text;
    IUI_Update_Progress        pIUI_Update_Progress;
    IUI_Transfer_Data          pIUI_Transfer_Data;
    LPVOID                     pUserData;
};

typedef struct _BUF_INFO
{
    BYTE* pBuf;
    DWORD dwBufSize;
    DWORD dwReturned;
    _BUF_INFO()
    {
        memset(this,0, sizeof(_BUF_INFO));
    }

}BUF_INFO,*PBUF_INFO_PTR;

typedef struct _GAMMA_TEST_DATA
{
    float fPointX;
    float fx;
    float fy;
    float fLv;
    _GAMMA_TEST_DATA()
    {
        memset(this,0, sizeof(_GAMMA_TEST_DATA));
    }

}GAMMA_TEST_DATA;


typedef struct _LUT_CALI_VERIFY_T_
{
    int pattern;
    double x;
    double y;
} LUT_CALI_VERIFY_T;

typedef struct _LUT_CALI_PARAM_T_
{
    float fTargetX;
    float fTargetY;
    float fTargetGamma;

    double fTargetXDef;
    double fTargetYDef;
    double fTargetXStd;
    double fTargetYStd;

    int   nStep;
    int   nAutoTargrtLv;
    int   nLutNum;

    BOOL  bEnableVerifyLog;
    BOOL  bVerify;
    float fVerifyX;
    float fVerifyY;
    float fVerifyLv;

    float fRInitPct;
    float fRStepPct;
    int nRTimes;

    int nVerifyCnt;
    LUT_CALI_VERIFY_T szVerify[256];


    _LUT_CALI_PARAM_T_()
    {
        memset(this, 0, sizeof(_LUT_CALI_PARAM_T_));
        nStep = 1;
    }

} LUT_CALI_PARAM;


typedef struct _LUT_TEST_DATA_T
{
    float fPointX;
    float fRed;
    float fGreen;
    float fBlue;
    _LUT_TEST_DATA_T()
    {
        memset(this,0, sizeof(_LUT_TEST_DATA_T));
    }

}LUT_TEST_DATA;

typedef struct _MSR_TEST_DATA_T
{
    int index;
    DWORD dwColor;
    float fX;
    float fY;
    float fLv;
    _MSR_TEST_DATA_T()
    {
        memset(this,0, sizeof(_MSR_TEST_DATA_T));
    }

} MSR_TEST_DATA;

typedef struct _CHECK_DATA_T
{
	int R;
	int G;
	int B;
	_CHECK_DATA_T()
	{
		memset(this, 0, sizeof(_CHECK_DATA_T));
	}
} CHECK_DATA_T;

typedef struct _COLORCALI_TEST_DATA_T
{
    int nIndex;
    int nResultType;
    DWORD dwTargetRgb;
    DWORD dwFinalRgb;
    float fMinDeltaE;
    _COLORCALI_TEST_DATA_T()
    {
        memset(this,0, sizeof(_COLORCALI_TEST_DATA_T));
    }
} COLORCALI_TEST_DATA;

#pragma pack(pop)

enum CALI_TYPE
{
    E_GAMMA_CALI         = 0,
    E_MEASURE,
};

enum LUT_TYPE
{
    E_RED_LUT = 0,
    E_GREEN_LUT,
    E_BLUE_LUT,
    E_LUT_LAST
};

class IPQKernel
{
public:  
    virtual~IPQKernel() = 0;
    virtual void    RegisterUIInterface(IUIInterface *pUIInterface) = 0;
    virtual UINT    Initialize(LPVOID pDutArgument, BOOL bConnectCa = TRUE) = 0;
    virtual UINT    InitializeCa(UINT uPortType = 0, int nCaType = 0) = 0;
    virtual UINT    InitializeDut(LPVOID pDutArgument) = 0;
    virtual LPVOID  GetMemory( ULONG ulSize) = 0;
    virtual void    FreeData(LPVOID lpData) = 0;

    virtual int     CheckPreStation(LPCSTR lpszCurrStation, LPCSTR lpszPrevStation) = 0;
    virtual int     UpdateCurStation(LPCSTR lpszCurrStation, BOOL bPASS, LPCSTR lpszFailDescription) = 0;
    virtual BOOL    GetDutInfo(BUF_INFO* pRcv) = 0;
    virtual BOOL    SetPattern(DWORD dwGray) = 0;
    virtual BOOL    ReadRegByAddr(DWORD dwRegAddr,DWORD* pRegData) = 0;
    virtual BOOL    WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData) = 0;

    /* Tuning file operation */
    virtual UINT    ReadTuningFile(LPCTSTR lpFile) = 0;
    virtual UINT    WriteTuningFile(LPCTSTR lpFile) = 0;

    ///* LUT operation */
    //virtual BOOL    ReadLUT(BUF_INFO* pRcv) = 0;
    //virtual BOOL    WriteLUT(LPBYTE lpBuf,DWORD dwLen) = 0;

    ///* HSV operation */
    //virtual BOOL    ReadHSV(BUF_INFO* pRcv) = 0;
    //virtual BOOL    WriteHSV(LPBYTE lpBuf,DWORD dwLen) = 0;

    /* Common Tuning Module operation */
    virtual BOOL    ReadTuningModule(TUNING_MODULE_E e_module,BUF_INFO* pRcv, CMD_PKT_TYPE eCmdKptType = BSL_CMD_READ_TUNING_MODULE) = 0;
    virtual BOOL    WriteTuningModule(TUNING_MODULE_E e_module,LPBYTE lpBuf,DWORD dwLen, CMD_PKT_TYPE eCmdKptType = BSL_CMD_WRITE_TUNING_MODULE) = 0;

    /* Ambient Light */
    virtual BOOL    ReadAmbientLight(BUF_INFO* pRcv) = 0;
    //Calibration
    virtual void    Cali(int eCaliType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT) = 0;

    virtual void    SetPonit(CALI_TYPE eCaliType, DWORD* pPionts, DWORD dwPointCount) = 0;
    virtual BOOL    StartCali(CALI_TYPE eCaliType, LPVOID lpPara = NULL) = 0;
    virtual void    StopCali(CALI_TYPE eCaliType) = 0;

    virtual void Uninitialize() = 0;
	virtual void	UninitializeCa() = 0;
    virtual void Log(LPCTSTR lpszLog) = 0;
    //virtual void* GetHandle() = 0;
};

PQKERNEL_API BOOL CreateKernel( IPQKernel** pKernel);

PQKERNEL_API void ReleaseKernel( IPQKernel* pKernel);

#endif // _IPQ_KERNEL_H_
