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
#ifndef __GLOBAL__H_
#define __GLOBAL__H_


#define  CONVERT_SHORT(Src,Dst) {(Dst) = MAKEWORD(HIBYTE(Src),LOBYTE(Src));}


#define  CONVERT_INT(Src,Dst)   {\
                                 (Dst)  = MAKELONG(MAKEWORD(HIBYTE(HIWORD(Src)),LOBYTE(HIWORD(Src))),\
                                                   MAKEWORD(HIBYTE(LOWORD(Src)),LOBYTE(LOWORD(Src))));\
                                }

#define SAFE_DELETE(p)  \
	do \
{\
    if (p != NULL) \
    {\
	delete p; \
	   p=NULL;\
	}\
} while(0) 

#define SAFE_DELETE_ARRAY(p)  \
	do \
{\
    if (p != NULL) {\
	delete []p; \
	   p=NULL;\
	}\
} while(0) 

#define SAFE_CLOSE_HANDLE(p)  \
	do \
{\
    if (p != NULL) \
    {\
	CloseHandle(p) ; \
	   p=NULL;\
	}\
} while(0) 

#define SAFE_UNMAP_FILE(p)  \
	do \
{\
    if (p != NULL) \
    {\
	   ::UnmapViewOfFile( p ) ; \
	   p=NULL;\
	}\
} while(0) 


typedef enum _PATTERN_TYPE_E 
{
	PATTERN_W = 0,  		// W pattern
	PATTERN_R,      		// R pattern
	PATTERN_G,				// G pattern
	PATTERN_B,				// B pattern
	PATTERN_C,				// C pattern
	PATTERN_M,				// M pattern
	PATTERN_Y,				// Y pattern
	PATTERN_UNDEFINE	= 0xFFFFFFFF
} PATTERN_TYPE_E;

static const TCHAR* PatternNames[] = { _T("W"),_T("R"),_T("G"),_T("B"),_T("C"),_T("M"),_T("Y"),_T("*") };

typedef struct _SATURATION_INFO_T
{
	unsigned int nPatternType;	// PATTERN_TYPE_E;
	float	fLv;
	float	fx;
	float	fy;
	_SATURATION_INFO_T ()
	{
		memset(this,0, sizeof(_SATURATION_INFO_T));
	}
} SATURATION_INFO_T;

#pragma pack(push,4)
#define MAX_NAME_LEN (64)
typedef struct _RESOLUTION_T
{
	unsigned int HPixel;	
	unsigned int VPixel;
}RESOLUTION_T;

typedef struct _DUT_INFO_T
{
	_DUT_INFO_T()
	{
		memset(this,0,sizeof(_DUT_INFO_T));
		nSize = sizeof(_DUT_INFO_T);
		nVersion = 1;
	}
	unsigned int nSize;				// size of this struct itself
	unsigned int nVersion;			// the version of struct itself
	char szModelName[MAX_NAME_LEN];	// Model name,such as SC7731.
	char szChipName[MAX_NAME_LEN];	// Chip model ,such as 7731
	RESOLUTION_T stResolution;		// Resolution
	float	fLcdInch;					// LcdInch

	void Clear()
	{
		memset(this,0,sizeof(_DUT_INFO_T));
	}
}DUT_INFO_T;
#pragma pack(pop)


// enum LUT_TYPE
// {
// 	E_RED_LUT = 0,
// 	E_GREEN_LUT,
// 	E_BLUE_LUT,
// 	E_LUT_LAST
// };
typedef unsigned int  t_cmd;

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

// ENGPC CMD
typedef enum _TUNING_MODULE_E
{
	E_MAINVERSION = 0,
	E_GAMMA,
	E_ColorLut,
	E_UNDEFINE_MODULE = 0xFFFF
}TUNING_MODULE_E;

class CAutoCS
{
public:
	CAutoCS( CRITICAL_SECTION &cs ) 
	{ 
		m_pCS = &cs; 
		EnterCriticalSection( m_pCS ); 
	}

	~CAutoCS( ) { LeaveCriticalSection( m_pCS ); }
private:
	CRITICAL_SECTION * m_pCS;
};

#endif //__GLOBAL__H_