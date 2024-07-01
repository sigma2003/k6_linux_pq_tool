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
#include "Thread.h"
#include <process.h>
#include <assert.h>

//////////////////////////////////////////////////////////////////////////
CThread::~CThread(void)
{
    if (NULL != m_hThread)
    {
        ::CloseHandle(m_hThread);
        m_hThread = NULL;
    }

    if (NULL != m_lpRunner)
    {
        delete m_lpRunner;
        m_lpRunner = NULL;
    }
}

BOOL CThread::start(void)
{
    if (NULL != m_hThread)
    {
        return TRUE;
    }
    
    ThreadArgs* lpArgs = NULL;
    try
    {
        lpArgs = new ThreadArgs(this); 
    }
    catch (const std::bad_alloc& /*e*/)
    {
        lpArgs = NULL;
    }

    if (NULL == lpArgs)
    {
        assert(0);
        return FALSE;
    }

    m_hThread = reinterpret_cast<HANDLE>(_beginthreadex(0, 0, CThread::getThreadProc, (void* )lpArgs, 0, &m_nID));
    if (NULL == m_hThread)
    {
        delete lpArgs;
        return FALSE;
    }

    ::WaitForSingleObject(lpArgs->hEvent, INFINITE);
    delete lpArgs;

    return TRUE;
}

void CThread::join(DWORD dwTimeOut/* = INFINITE */)
{
    if (NULL == m_hThread)
    {
        return ;
    }

    for ( ; ; )
    {
        switch(::MsgWaitForMultipleObjects(1, &m_hThread, FALSE, dwTimeOut, QS_ALLINPUT))
        {
        case WAIT_OBJECT_0:
            {
                ::CloseHandle(m_hThread);
                m_hThread = NULL;
            }
            break;
        case WAIT_OBJECT_0 + 1:
            {
                MSG msg;
                if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
                {
                    ::TranslateMessage(&msg);
                    ::DispatchMessage(&msg);
                }
            }
            continue;
        default:
            break;
        }

        break;
    }
}

unsigned int __stdcall CThread::getThreadProc(void* pParam)
{
    ThreadArgs* lpArgs = static_cast<ThreadArgs* >(pParam);
    assert(lpArgs);
    CThread*    lpThis = static_cast<CThread* >(lpArgs->pThis);
    assert(lpThis);

    /// Notify thread is running
    ::SetEvent(lpArgs->hEvent);

    lpThis->_threadProc();

    return 0;
}

void CThread::_threadProc(void)
{
    if (NULL != m_lpRunner)
    {
        m_lpRunner->run();
    }
    else
    {
        run();
    }

    /// Thread is finished, free handle
    ::CloseHandle(m_hThread);
    m_hThread = NULL;
}
