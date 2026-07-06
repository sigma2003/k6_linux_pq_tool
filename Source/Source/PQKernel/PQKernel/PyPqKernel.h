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
#pragma once
#include "PQKernelImp.h"

#define DLL_EXPORT extern "C" _declspec(dllexport) 

#define INVALID_DATA_VALUE (-1)
#define MAX_XML_FILE_SIZE  (0x400000)	// 4MB


typedef struct _HUE_ITEM_DATA
{
   float dx;
   float hue;

} HUE_ITEM_DATA;

typedef struct _GAMALUT_ITEM_DATA
{
	float dx;
	float value;

} GAMALUT_ITEM_DATA;

typedef struct
{
    double        gamma;
    HUE_ITEM_DATA data[256];
} GAMMA_TEST_RESULT;


DLL_EXPORT void Initialize();
DLL_EXPORT void UnInitialize();
DLL_EXPORT bool RegisterUIInterface(PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData);
DLL_EXPORT bool ConnectDut(LPVOID pDutArgument);
DLL_EXPORT bool ConnectCa(int nCaType);
DLL_EXPORT void DisConnectDut();
DLL_EXPORT void DisConnectCa();
DLL_EXPORT bool GetDutInfo(LPVOID pDutInfo);
DLL_EXPORT int  ReadTuningModule(int nPQModule, int nCmdPktType, LPVOID pReadBuf, int nReadBufLen);
DLL_EXPORT BOOL WriteTuningModule(int nPQModule, int nCmdPktType, LPVOID pWriteBuf, int nWriteBufLen);
DLL_EXPORT int  ReadTuningXML(int nPQModule, int nCmdPktType, LPVOID lpFilePath);
DLL_EXPORT bool WriteTuningXML(int nPQModule, int nCmdPktType, LPVOID lpFilePath);
DLL_EXPORT BOOL	ReadRegByAddr(DWORD dwRegAddr,DWORD* pRegData);
DLL_EXPORT BOOL	WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData);

// calibration
DLL_EXPORT void Cali(int eCaliType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT);
//DLL_EXPORT void keystoeSwTop(LPVOID cfg_keystone, LPVOID reg_out);
DLL_EXPORT void SetPonit(int nType, LPVOID lpPoints, int nCount);
DLL_EXPORT bool StartCali(int nType, LPVOID lpPara);
DLL_EXPORT void StopCali(int nType);

DLL_EXPORT void CalibrateHsvRgbLutN6pro(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut);
DLL_EXPORT void CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut);

DLL_EXPORT void Openbin(LPVOID pBuf, int bintype);