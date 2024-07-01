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
#if !defined(AFX_XCHARTDATA_H__DE355290_E345_40DB_8FDE_47730CB91888__INCLUDED_)
#define AFX_XCHARTDATA_H__DE355290_E345_40DB_8FDE_47730CB91888__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dlmalloc.h"

#define MAX_UNIT                ( 64 )    
#define MAX_SECOND_INDEX_COUNT  ( MAX_UNIT*1024 )
#define MAX_FIRST_INDEX_SIZE    ((0x400000/MAX_UNIT)*4 )

typedef struct _XCHART_DATA
{	
	DWORD dwSize;	// 本结构的长度
	double dX;		// x
	DWORD dwUID;	// 数据对应的UID，用于同步
	BOOL  bShowPoint;

	_XCHART_DATA()
	{
		dwSize = sizeof(_XCHART_DATA);
		dX = 0.0;
		dwUID = 0;
		bShowPoint = FALSE;
	}

}XCHART_DATA,*XCHART_DATA_PTR;

class CXChartData  
{
public:
	CXChartData();
	virtual ~CXChartData();
	
    void RemoveAll()
    {			
        EnterCriticalSection(&m_cs);
        if(m_pFirstIndex != NULL)
        {
            DWORD dwFirstIndex = (DWORD)(m_dwTotal/MAX_SECOND_INDEX_COUNT);
            for(DWORD i=0;i<=dwFirstIndex;i++)
            {
                if(m_pFirstIndex[i])
                {
                    dlfree((XCHART_DATA*)m_pFirstIndex[i]);
                    m_pFirstIndex[i] = NULL;
                }
            }
            dlfree(m_pFirstIndex);
            m_pFirstIndex = NULL;
        }
		m_dwTotal = 0;	
		m_stSize = 0;
        LeaveCriticalSection(&m_cs);
    }   

    void GetAt(DWORD dwIndex,XCHART_DATA* pData)
    {
        if(dwIndex >= m_dwTotal)
        {
            return;
        }
        DWORD dwFirstIndex = (DWORD)(dwIndex/MAX_SECOND_INDEX_COUNT);
        DWORD dwSecondIndex = dwIndex % MAX_SECOND_INDEX_COUNT;
        EnterCriticalSection(&m_cs);
        memcpy(pData,((LPBYTE)(m_pFirstIndex[dwFirstIndex])+dwSecondIndex*m_stSize),m_stSize);
        LeaveCriticalSection(&m_cs);   
    }

    void GetAt(DWORD dwIndex,XCHART_DATA &stData)
    {
        EnterCriticalSection(&m_cs);
        if(dwIndex >= m_dwTotal)
        {
            LeaveCriticalSection(&m_cs);
            return;
        }
        DWORD dwFirstIndex = (DWORD)(dwIndex/MAX_SECOND_INDEX_COUNT);
        DWORD dwSecondIndex = dwIndex % MAX_SECOND_INDEX_COUNT;        
        memcpy(&stData,((LPBYTE)(m_pFirstIndex[dwFirstIndex])+dwSecondIndex*m_stSize),sizeof(XCHART_DATA));
        LeaveCriticalSection(&m_cs);   
    }

	void SetAt(DWORD dwIndex,XCHART_DATA* pData)
	{
		if(dwIndex >= m_dwTotal)
		{
			return;
		}
		DWORD dwFirstIndex = (DWORD)(dwIndex/MAX_SECOND_INDEX_COUNT);
		DWORD dwSecondIndex = dwIndex % MAX_SECOND_INDEX_COUNT;
		EnterCriticalSection(&m_cs);
		memcpy(((LPBYTE)(m_pFirstIndex[dwFirstIndex])+dwSecondIndex*m_stSize),pData,m_stSize);
		LeaveCriticalSection(&m_cs);   
	}
    double GetXData(DWORD dwIndex)
    {
        XCHART_DATA stData;
        GetAt(dwIndex,stData);
        return stData.dX;
    }

    DWORD GetUID(DWORD dwIndex)
    {
        XCHART_DATA stData;
        GetAt(dwIndex,stData);
        return stData.dwUID;
    }
    
    /*
    XCHART_DATA* operator [] (DWORD dwIndex)
    {
        return GetAt(dwIndex);
    }
    */

    void Add(XCHART_DATA& data)
    {  
        EnterCriticalSection(&m_cs);
    	if (m_stSize == 0 || !m_pFirstIndex)
    	{
    		Init(data);
            if (m_stSize == 0 || !m_pFirstIndex)
            {
                LeaveCriticalSection(&m_cs);
                return;
            }
    	}
        DWORD dwFirstIndex = (DWORD)(m_dwTotal/MAX_SECOND_INDEX_COUNT);
        DWORD dwSecondIndex = m_dwTotal % MAX_SECOND_INDEX_COUNT;

        if (m_pFirstIndex[dwFirstIndex] == NULL)
        {
            m_pFirstIndex[dwFirstIndex] = (XCHART_DATA*)dlmalloc(MAX_SECOND_INDEX_COUNT*m_stSize);
            if (m_pFirstIndex[dwFirstIndex] == NULL)
            {
                LeaveCriticalSection(&m_cs);
                return;
            }
            memset( m_pFirstIndex[dwFirstIndex],0,MAX_SECOND_INDEX_COUNT*m_stSize);
                     
        }
        memcpy(((LPBYTE)(m_pFirstIndex[dwFirstIndex])+dwSecondIndex*m_stSize),&data,m_stSize);
        m_dwTotal++;
        LeaveCriticalSection(&m_cs);
    }

    DWORD GetSize()
    {
        return m_dwTotal;
    } 

private:
    CRITICAL_SECTION m_cs;
    XCHART_DATA**m_pFirstIndex;
    DWORD m_stSize;
    DWORD  m_dwTotal;

	void Init(XCHART_DATA &data)
    {		
        m_pFirstIndex = (XCHART_DATA**)dlmalloc(MAX_FIRST_INDEX_SIZE);
        if (m_pFirstIndex)
        {
            m_stSize = data.dwSize;
            memset(m_pFirstIndex,0,MAX_FIRST_INDEX_SIZE);
            m_pFirstIndex[0] = (XCHART_DATA*)dlmalloc(MAX_SECOND_INDEX_COUNT*m_stSize);
            if(m_pFirstIndex[0])
            {
		        memset( m_pFirstIndex[0],0,MAX_SECOND_INDEX_COUNT*m_stSize);
            }
        }  
        else
        {
            m_stSize = 0;
        }
        m_dwTotal =0;
    } 
};

#endif // !defined(AFX_XCHARTDATA_H__DE355290_E345_40DB_8FDE_47730CB91888__INCLUDED_)
