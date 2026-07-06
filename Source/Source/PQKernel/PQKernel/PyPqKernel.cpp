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
#include "StdAfx.h"
#include "PyPqKernel.h"
#include <iostream>
#include <fstream>

#include "PyPqKernel.h"
#include "PQKernelImp.h"
#include "GammaFitting.h"
#include "KeyStone.h"
#include "HsvRgbLutConvert.h"

//TO-DO include (de)compress header
//#include "XXXX.h"

IPQKernel    *pKernel       = NULL;
IUIInterface *pUIInterface  = NULL;

void Initialize()
{
    pKernel         = new CPQKernelImp();
    pUIInterface    = new IUIInterface();
}

void UnInitialize()
{
    if (pKernel != NULL)
    {
        delete pKernel;
    }

    if (pUIInterface != NULL)
    {
        delete pUIInterface;
    }
}

//bool RegisterUIInterface(IUI_Output_Text fOutputText/*, IUI_Update_Progress fUpdateProgress, IUI_Transfer_Data fReceiveData*/, LPVOID pUserData)
bool RegisterUIInterface(PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData)
{
    if (pUIInterface != NULL)
    {
        pUIInterface->pPyOutputText = pPyOutputText;
        pUIInterface->pPyUpdateProgress = pPyUpdateProgress;
        pUIInterface->pPyTransferData = pPyTransferData;
        pKernel->RegisterUIInterface(pUIInterface);
        return true;
    }
    return false;
}

bool ConnectDut(LPVOID pDutArgument)
{
    return (E_SUCCEED == pKernel->InitializeDut(pDutArgument));
}

bool ConnectCa(int nCaType)
{
    return (E_SUCCEED == pKernel->InitializeCa(0, nCaType));
}

void DisConnectDut()
{
	pKernel->Uninitialize();
}

void DisConnectCa()
{
	pKernel->UninitializeCa();
}

bool GetDutInfo(LPVOID pDutInfo)
{
    BUF_INFO tRcv;
    if (pKernel->GetDutInfo(&tRcv))
    {
        memcpy(pDutInfo, tRcv.pBuf, tRcv.dwReturned);  
        return true;
    }
    
    return false;
}

// void keystoeSwTop(LPVOID cfg_keystone, LPVOID reg_out)
// {
// 	CKeyStone KeyStone;
// 	KeyStone.keystoeSwTop(cfg_keystone, reg_out);
// }

void SetPonit(int nType, LPVOID lpPoints, int nCount)
{
    pKernel->SetPonit((CALI_TYPE)nType, (DWORD*)lpPoints, nCount);
}

void Cali(int nType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT)
{
	pKernel->Cali(nType,dwGray,pdx,pdy,pdY,lT);
}

bool StartCali(int nType, LPVOID lpPara)
{
    if (pKernel->StartCali((CALI_TYPE)nType, lpPara))
        return true;

    return false;
}

void StopCali(int nType)
{
    pKernel->StopCali((CALI_TYPE)nType);
}

BOOL ReadRegByAddr(DWORD dwRegAddr, DWORD* pRegData)
{
	BOOL bRet = pKernel->ReadRegByAddr(dwRegAddr, pRegData);
	return bRet;
}

BOOL WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData)
{
	BOOL bRet = pKernel->WriteRegByAddr(dwRegAddr, dwRegData);
	return bRet;
}

int ReadTuningModule(int nPQModule, int nCmdPktType, LPVOID pReadBuf, int nReadBufLen)
{
    BUF_INFO stRecv;
    BOOL bRet = pKernel->ReadTuningModule((TUNING_MODULE_E)nPQModule, &stRecv, (CMD_PKT_TYPE)nCmdPktType);
    if (bRet)
    {
        memcpy(pReadBuf, stRecv.pBuf, nReadBufLen);
        pKernel->FreeData(stRecv.pBuf);
        return stRecv.dwReturned;
    }
    return -1;
}

BOOL WriteTuningModule(int nPQModule, int nCmdPktType, LPVOID pWriteBuf, int nWriteBufLen)
{
    LPBYTE lpBuf = (LPBYTE)pKernel->GetMemory(nWriteBufLen);
    memcpy(lpBuf, pWriteBuf, nWriteBufLen);

    BOOL bRet = pKernel->WriteTuningModule((TUNING_MODULE_E)nPQModule, lpBuf, nWriteBufLen, (CMD_PKT_TYPE)nCmdPktType);
    pKernel->FreeData(lpBuf);

    return bRet;
}

int ReadTuningXML(int nPQModule, int nCmdPktType, LPVOID lpFilePath)
{
    int nRet = INVALID_DATA_VALUE;
    do 
    {
        BUF_INFO stRecv;

        BOOL bRet = pKernel->ReadTuningModule((TUNING_MODULE_E)nPQModule, &stRecv, (CMD_PKT_TYPE)nCmdPktType);
        if (bRet && lpFilePath)
        {            
            DWORD dwSize = 0;
            BYTE  abyData[MAX_PQ_PKG_SIZE] = {0};

            dwSize = min(MAX_PQ_PKG_SIZE, stRecv.dwReturned);
            memcpy(abyData, stRecv.pBuf, dwSize);

            // TO-DO decompress XML file data
            DWORD _dwSize = 0;
            BYTE  _abyData[MAX_XML_FILE_SIZE] = {0};

            // create XML temp file
            HANDLE hFile = CreateFile((LPCTSTR)lpFilePath,
                                      GENERIC_WRITE,
                                      FILE_SHARE_READ,        // Exclusive Open
                                      NULL,                   // Can't Be inherited
                                      CREATE_ALWAYS,          // Create always
                                      FILE_ATTRIBUTE_NORMAL,
                                      NULL);
            if(INVALID_HANDLE_VALUE == hFile)
            {
                CString strErr;
                strErr.Format(_T("Create file [%s] failed, [ErrorCode:0x%X]."), (LPCTSTR)lpFilePath, ::GetLastError());
                OutputDebugString(strErr);

                break;
            }
            else
            {
                // write to file
                DWORD dwWrite = 0;
                if(!WriteFile(hFile, _abyData, _dwSize, &dwWrite, NULL) || _dwSize != dwWrite)
                {
                    CString strErr;
                    strErr.Format(_T("Read decompressed XML data to write file failed, [ErrorCode:0x%X]."), ::GetLastError());
                    OutputDebugString(strErr);

                    CloseHandle(hFile);
                    ::DeleteFile((LPCTSTR)lpFilePath);
                    break;
                }

                CloseHandle(hFile);
            }

            nRet = stRecv.dwReturned;
            pKernel->FreeData(stRecv.pBuf);
        }

    } while (0);    

    return nRet;
}

bool WriteTuningXML(int nPQModule, int nCmdPktType, LPVOID lpFilePath)
{
    bool bRet = false;
    do 
    {
        if (lpFilePath)
        {
            HANDLE hFile = CreateFile((LPCTSTR)lpFilePath,
                                      GENERIC_READ,
                                      FILE_SHARE_READ,           //Exclusive Open
                                      NULL,                      //Can't Be inherited
                                      OPEN_EXISTING,             //If not existing then failed
                                      FILE_ATTRIBUTE_READONLY,   //Read Only
                                      NULL);
            if(INVALID_HANDLE_VALUE == hFile)
            {
                CString strErr;
                strErr.Format(_T("Open file [%s] failed, [ErrorCode:0x%X]."), lpFilePath, ::GetLastError());
                OutputDebugString(strErr);

                break;
            }
            else
            {
                DWORD _dwSize = 0;
                BYTE  _abyData[MAX_XML_FILE_SIZE] = {0};

                if(!::ReadFile(hFile, _abyData, MAX_XML_FILE_SIZE, &_dwSize, NULL) || 0 == _dwSize)
                {
                    CString strErr;
                    strErr.Format(_T("Read file fail,ErrorCode = 0x%08X."), ::GetLastError());
                    OutputDebugString(strErr);

                    break;
                }       

                // TO-DO compress XML file data with encryption
                DWORD dwSize = 0;
                BYTE  abyData[MAX_PQ_PKG_SIZE] = {0};                

                bRet = pKernel->WriteTuningModule((TUNING_MODULE_E)nPQModule, abyData, dwSize, (CMD_PKT_TYPE)nCmdPktType) ? true : false;
            }
        }

    } while (0);
    
    return bRet;
}

void CalibrateHsvRgbLutN6pro(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut)
{
	CHsvRgbLutConvert convert;
	convert.ConvertHsvRgbLutN6PRO(pFlag, pHSV, pCali, pSCP, pLut);
}
void CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut)
{
    CHsvRgbLutConvert convert;
    convert.CalibrateHsvRgb(pMeasureBuf, nMeasureCount, pTargetBuf, pCheckBuf, pDataOut);
}

void Openbin(LPVOID pBuf, int bintype)
{
    TCHAR binPath[MAX_PATH] = { 0 };
    _tcscpy(binPath, Utils::GetModuleDir(FALSE).operator LPCTSTR());
    void* pData = (void*)pBuf;
    int dwlen = 0;
    if (bintype == 0)
    {
        _tcscat(binPath, _T("\\cfg\\LoopLut\\HSVTuningLut.bin"));
        LOOP_3D_LUT_DATA* pData = (LOOP_3D_LUT_DATA*)pBuf;
        dwlen = sizeof(LOOP_3D_LUT_DATA);
    }
    else if (bintype == 1)
    {
        _tcscat(binPath, _T("\\cfg\\LoopLut\\N6proHSVTuningLut.bin"));
        LOOP_3D_LUT_DATA_N6PRO* pData = (LOOP_3D_LUT_DATA_N6PRO*)pBuf;
        dwlen = sizeof(LOOP_3D_LUT_DATA_N6PRO);
    }
    std::ifstream inF(binPath, std::ios::binary);
    inF.read(reinterpret_cast<char*>(pData), dwlen);
    inF.close();
}