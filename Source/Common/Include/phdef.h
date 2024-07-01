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
#ifndef _PHASE_CHECK_STRUCTURE_DEFINITION_H_CCC75ADF_01F4_4C32_B346_90708106C30A_
#define _PHASE_CHECK_STRUCTURE_DEFINITION_H_CCC75ADF_01F4_4C32_B346_90708106C30A_

#include "global_def.h"
// ------------------------------------------------------------------------------
//  File Name  : phdef.h
//  Description: phase check structure definition header file
//
//
// ------------------------------------------------------------------------------
//lint ++flb
typedef enum
{
    SPAUTO,
    SP05,
    SP09,
    SP15        /// Bug 449541

}SPPH_MAGIC;


#define MAX_SN_LEN              (24)
/* ***************************************************************************
                    
                      SP15 phase check structure Bug: 449541

   *************************************************************************** */ 
#pragma pack(4)

//
#define SP15_MAX_SN_LEN 				    (64)
#define SP15_MAX_STATION_NUM		   	    (20)
#define SP15_MAX_STATION_NAME_LEN		    (15)
#define SP15_SPPH_MAGIC_NUMBER              (0X53503135)    // "SP15"
#define SP15_MAX_LAST_DESCRIPTION_LEN       (32)

//
typedef struct _tagSP15_PHASE_CHECK
{
    uint32  Magic;                
    CHAR    SN1[SP15_MAX_SN_LEN];       
    CHAR    SN2[SP15_MAX_SN_LEN];       
    int32   StationNum;                 
    CHAR    StationName[SP15_MAX_STATION_NUM][SP15_MAX_STATION_NAME_LEN];
    uint8   Reserved[13];              
    uint8   SignFlag;                  
    CHAR    szLastFailDescription[SP15_MAX_LAST_DESCRIPTION_LEN];
    uint32  iTestSign;          
    uint32  iItem;                 
                                   
}SP15_PHASE_CHECK_T, *LPSP15_PHASE_CHECK_T;

//
const size_t SP15_MAX_PHASE_BUFF_SIZE = sizeof(SP15_PHASE_CHECK_T);

#pragma pack()


/* ***************************************************************************
                    
                      SP09 phase check structure

   *************************************************************************** */ 
#pragma pack(4)


//
#define SP09_MAX_SN_LEN 				    MAX_SN_LEN
#define SP09_MAX_STATION_NUM		   	    (15)
#define SP09_MAX_STATION_NAME_LEN		    (10)
#define SP09_SPPH_MAGIC_NUMBER              (0X53503039)    // "SP09"
#define SP09_MAX_LAST_DESCRIPTION_LEN       (32)

typedef enum
{
    PASS_1_FAIL_0  = 0x00,      // 1: pass, 0: fail   //lint !e769
    PASS_0_FAIL_1  = 0x01      // 1: fail, 0: pass

}SP09_SIGN_FLAG;

//
typedef struct _tagSP09_PHASE_CHECK
{
    uint32  Magic;                // "SP09"   (老接口为SP05)
    CHAR    SN1[SP09_MAX_SN_LEN];       // SN , SN_LEN=24
    CHAR    SN2[SP09_MAX_SN_LEN];       // add for Mobile
    int32   StationNum;                 // the test station number of the testing
    char    StationName[SP09_MAX_STATION_NUM][SP09_MAX_STATION_NAME_LEN];
    uint8   Reserved[13];               // 固定为0
    uint8   SignFlag;                   // internal flag 
    CHAR    szLastFailDescription[SP09_MAX_LAST_DESCRIPTION_LEN];
    uint16  iTestSign;          // Bit0~Bit14 ---> station0~station 14  if tested. 0: tested, 1: not tested 
    uint16  iItem;              // part1: Bit0~ Bit_14 indicate test Station, 0: Pass, 1: fail    
                                        // part2: Bit15 标志位置成0 	
}SP09_PHASE_CHECK_T, *LPSP09_PHASE_CHECK_T;

//
const size_t SP09_MAX_PHASE_BUFF_SIZE = sizeof(SP09_PHASE_CHECK_T);



#pragma pack()


/* ***************************************************************************
                    
                      SP05 phase check structure

   *************************************************************************** */ 

//  Magic sign...
#define SP05_MAX_SN_LEN 				    MAX_SN_LEN
#define SP05_SPPH_MAGIC_NUMBER              (0X53503035)  // "SP05"
#define SP05_MAX_SUPPORT_STATION            (12)

//
typedef enum 
{
    SP05_TSN_LEN     = 16,
    SP05_TT_LEN      = 4,
    SP05_TS_LEN      = 16,
    SP05_FD_LEN      = 32,
    SP05_LTT_LEN     = 24,
    SP05_MAG_LEN     = 4,
    SP05_SN_LEN      = 24,
    SP05_VER_LEN     = 24,
    SP05_FAC_LEN     = 24,
    SP05_PL_LEN      = SP05_FAC_LEN,
    SP05_RES_LEN1    = 32,
    SP05_RES_LEN2    = MAX_SN_LEN

}SP05_PH_LEN;

// phase check header
typedef struct _tagSP05_PHASE_CHECK_HEADER
{
    uint32 Magic;			                // "SP05"
    uint8  BigEndian;		                // 1
    uint8  StationNum;		                // the test station number of the testing
    uint8  Reserved1[2];
    CHAR   SN[SP05_SN_LEN];			        // SN   
    CHAR   PcbVersion[SP05_VER_LEN];        // PCB version
    CHAR   HardwareVersion[SP05_VER_LEN];	// HW version
    CHAR   SoftwareVersion[SP05_VER_LEN];	// SW version
    CHAR   FactoryName[SP05_FAC_LEN];	    // Factory name of the manufactor
    CHAR   ProductLine[SP05_PL_LEN];		// Product line
    GUID   Guid;						    //add for database  //lint !e768
    CHAR   SN2[SP05_SN_LEN];				//add for Mobile SN jl 090608
    uint8  Reserve[SP05_RES_LEN2];		    // ""    //lint !e768

}SP05_PHASE_CHECK_HEADER, *LPSP05_PHASE_CHECK_HEADER;

// phase check item
typedef struct _tagSP05_PHASE_CHECK_ITEM
{
    CHAR  TestStationName[SP05_TSN_LEN];	// "CFT" or "AT", etc
    CHAR  TestTimes[SP05_TT_LEN];		    //lint !e768// "012"                
    CHAR  FailureTimes[SP05_TT_LEN];		//lint !e768   // "001"               
    CHAR  TestState[SP05_TS_LEN];		    // "PASS", "FAIL" or "DCS_TXP", etc.    //lint !e768
    CHAR  FailDesciption[SP05_FD_LEN];	    // the description of failed reason   //lint !e768
    CHAR  LastTestTime[SP05_LTT_LEN];      //lint !e768
    CHAR  Reserve[SP05_RES_LEN1];		    //lint !e768

}SP05_PHASE_CHECK_ITEM, *LPSP05_PHASE_CHECK_ITEM;

// phase check structure
typedef struct _tagSP05_PHASE_CHECK_T
{
    SP05_PHASE_CHECK_HEADER header;
    SP05_PHASE_CHECK_ITEM   items[SP05_MAX_SUPPORT_STATION];    // Max. number 12

}SP05_PHASE_CHECK_T, *LPSP05_PHASE_CHECK_T;


const size_t SP05_MAX_PHASE_BUFF_SIZE = sizeof(SP05_PHASE_CHECK_T);


//lint --flb
#endif  /* _PHASE_CHECK_STRUCTURE_DEFINITION_H_CCC75ADF_01F4_4C32_B346_90708106C30A_ */