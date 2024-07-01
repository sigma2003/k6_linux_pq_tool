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
#include "global_def.h"

#if _MSC_VER > 1000
#pragma region GSM
#endif

//////////////////////////////////////////////////////////////////////////
/// GSM
typedef enum 
{
    FREQ_LEVEL_LOWER = 0,
    FREQ_LEVEL_LOW,
    FREQ_LEVEL_MIDDLE,
    FREQ_LEVEL_HIGH,
    FREQ_LEVEL_HIGHER,
    NUM_FREQ_LEVEL

} FREQ_LEVEL_E;

///
#define MAX_GSM_PCL                             (  16 )
#define MAX_GSM_TDMA_SLOT                       (  8  )

#define NUM_GSM_TX_LEVEL                       MAX_GSM_PCL
#define MAX_GSM_RX_COMPENSATION_CHANNEL         ( 75  )

#define MIN_GSM_TX_FACTOR                       (  1  )
#define MAX_GSM_TX_FACTOR                       (32767)

#if _MSC_VER > 1000
#pragma endregion
#endif

//////////////////////////////////////////////////////////////////////////
/// WCDMA
#if _MSC_VER > 1000
#pragma region WCDMA
#endif

#if _MSC_VER > 1000
#pragma endregion
#endif


//////////////////////////////////////////////////////////////////////////
/// LTE
#if _MSC_VER > 1000
#pragma region LTE
#endif
//////////////////////////////////////////////////////////////////////////
//MGB
#define AGC_LNA_LEVEL_FOURTH	4

enum LTE_SURRONDING_SETTING
{
	OUT_DOOR,
	IN_DOOR,

	MAX_SETTINGS
};

enum LTE_ANT_E
{
    LTE_ANT_MAIN,
    LTE_ANT_DIV,

    MAX_LTE_ANT
};

enum LTE_MODE_E
{
    LTE_APC,
    LTE_AGC,
    LTE_AFC,
    LTE_LMT,
	LTE_PDT,
    MAX_LTE_MODE
};

enum LTE_ANT_FLAG_E
{
    LTE_ANT_FLAG_MAIN = 1,
    LTE_ANT_FLAG_DIV = 2,
};

enum LTE_CA_E
{
    LTE_CA_PCC,
    LTE_CA_SCC,
    MAX_LTE_CA,
	LTE_CA_DUAL_PCC = 0x100,
	LTE_CA_DUAL_SCC,
	LTE_CA_CON_DUAL_PCC = 0x200,
	LTE_CA_CON_DUAL_SCC,
};

enum LTE_CARRIER_SUPPRESSION_VER
{
	LTE_CARRIER_SUPPRESSION_IRR = 1,
	LTE_CARRIER_SUPPRESSION_FDIQ,

	MAX_LTE_CARRIER_SUPPRESSION_VERSION
};

enum LTE_CA_FLAG_E
{
    LTE_CA_FLAG_PCC = 1,
    LTE_CA_FLAG_SCC = 2,
};

enum LTE_TRX_E
{
    LTE_TRX_TX,
    LTE_TRX_RX
};

enum LTE_RB_POSITION_E
{
    LTE_RB_POSITION_LOW  = 0,
    LTE_RB_POSITION_HIGH,
    LTE_RB_POSITION_MIDDLE,

    MAX_LTE_RB_POSITION
};

enum LTE_TPC_E
{
    LTE_TPC_MAX_POWER  = 0,
    LTE_TPC_MIN_POWER,
    LTE_TPC_CLOSELOOP,

    MAX_LTE_TPC
};

enum LTE_BW_E
{
    LTE_BW_1_4M = 0,
    LTE_BW_3M,
    LTE_BW_5M,
    LTE_BW_10M,
    LTE_BW_15M,
    LTE_BW_20M,   
    MAX_LTE_BW
};

enum LTE_BAND_E
{
    LTE_INVALID_BAND = -1,
    LTE_BAND1,
    LTE_BAND2,
    LTE_BAND3,
    LTE_BAND4,
    LTE_BAND5,
    LTE_BAND6,
    LTE_BAND7,
    LTE_BAND8,
    LTE_BAND9,
    LTE_BAND10,
    LTE_BAND11,
    LTE_BAND12,
    LTE_BAND13,
    LTE_BAND14,
    LTE_BAND17,
    LTE_BAND18,
    LTE_BAND19,
    LTE_BAND20,
    LTE_BAND21,
    LTE_BAND22,
    LTE_BAND23,
    LTE_BAND24,
    LTE_BAND25,
	LTE_BAND26,
    LTE_BAND28,
    LTE_BAND33,
    LTE_BAND34,
    LTE_BAND35,
    LTE_BAND36,
    LTE_BAND37,
    LTE_BAND38,
    LTE_BAND39,
    LTE_BAND40,
    LTE_BAND41,
    LTE_BAND42,
    LTE_BAND43,
    LTE_BAND45,    
    LTE_BAND59,
    LTE_BAND41_100M,
    LTE_BAND28_A,
    LTE_BAND28_B,
    LTE_BAND3_35M,
    LTE_BAND66,
    LTE_BAND41_120M,
    MAX_LTE_BAND
};

enum LTE_RB_TYPE_E
{
    LTE_ONE_RB = 0,
    LTE_PARTAIL_RB,
    LTE_FULL_RB,
    MAX_LTE_RB_TYPE
} ;

enum LTE_NS_STATUS_E
{
    QPSK_1RB_L_MAX,
    QPSK_1RB_R_MAX,
    QPSK_PRB_L_MAX,
    QPSK_PRB_R_MAX,
    QPSK_FULLRB_MAX,
    QAM16_PRB_L_MAX,
    QAM16_PRB_R_MAX,
    QAM16_FULLRB_MAX,
    QPSK_PRB_L_32,
    QPSK_PRB_R_32,
    QPSK_PRB_L_F268,
    QPSK_PRB_R_F268,
    QPSK_FULLRB_MIN,
    QPSK_PRB_L_F368,
    QPSK_PRB_R_F368,
    QPSK_FULLRB_F368,
    QAM16_PRB_L_F368,
    QAM16_PRB_R_F368,
    QAM16_FULLRB_F368,
    MAX_LTE_NS_STATUS
};

enum LTE_RB_E
{
    QPSK_1RB_L,
    QPSK_1RB_R,
    QPSK_PRB_L,
    QPSK_PRB_R,
    QPSK_FULLRB,
    QAM16_PRB_L,
    QAM16_PRB_R,
    QAM16_FULLRB,
    RB_NUM,
};

enum LTE_SIG_TPC_E
{
    MIN_POWER,
    MAX_POWER,
    CLOSELOOP_32,  //
    CLOSELOOP_MINUS_268,
    CLOSELOOP_MINUS_368,
    CLOSELOOP_173,//max input
    CLOSELOOP_MINUS_86,//pvt
    CLOSELOOP_MINUS_56,//pvt
    CLOSELOOP_MINUS_39,//pvt
    CLOSELOOP_MINUS_26,//pvt
    TPC_NUM
};

//
enum NVOBJTYPE
{
	GEN_NV,
	GEN_RSRP,
	GEN_SATPOWER,
	GEN_NVAPT,
	GEN_CA,
	GEN_CDMA_V1
};

//
enum NR_BAND_E
{
    NR_INVALID_BAND = -1,
    NR_BAND1,
    NR_BAND2,
    NR_BAND3,
    NR_BAND5,
    NR_BAND7,
    NR_BAND8,
    NR_BAND20,
    NR_BAND28,
    NR_BAND38,
    NR_BAND41,
    NR_BAND50,
    NR_BAND51,
    NR_BAND66,
    NR_BAND70,
    NR_BAND71,
    NR_BAND74,
    NR_BAND75,
    NR_BAND76,
    NR_BAND77,
    NR_BAND78,
    NR_BAND79,
    NR_BAND80,
    NR_BAND81,
    NR_BAND82,
    NR_BAND83,
    NR_BAND84,
    NR_BAND86,
    MAX_NR_BAND
};

typedef enum 
{
    NR_BAND_IDENT_1  = 1,
    NR_BAND_IDENT_2  = 2,
    NR_BAND_IDENT_3  = 3,
    NR_BAND_IDENT_5  = 5,
    NR_BAND_IDENT_7  = 7,
    NR_BAND_IDENT_8  = 8,
    NR_BAND_IDENT_20 = 20,
    NR_BAND_IDENT_28 = 28,
    NR_BAND_IDENT_38 = 38,
    NR_BAND_IDENT_41 = 41,
    NR_BAND_IDENT_50 = 50,
    NR_BAND_IDENT_51 = 51,
    NR_BAND_IDENT_66 = 66,
    NR_BAND_IDENT_70 = 70,
    NR_BAND_IDENT_71 = 71,
    NR_BAND_IDENT_74 = 74,
    NR_BAND_IDENT_75 = 75,
    NR_BAND_IDENT_76 = 76,
    NR_BAND_IDENT_77 = 77,
    NR_BAND_IDENT_78 = 78,
    NR_BAND_IDENT_79 = 79,
    NR_BAND_IDENT_80 = 80,
    NR_BAND_IDENT_81 = 81,
    NR_BAND_IDENT_82 = 82,
    NR_BAND_IDENT_83 = 83,
    NR_BAND_IDENT_84 = 84,
    NR_BAND_IDENT_86 = 86
} NR_BAND_IDENT_E;

enum NR_MODE
{
    TDD,
    FDD,
    SUL,
    SDL
};

typedef enum
{
    NR_SCS_15K,
    NR_SCS_30K,
    NR_SCS_60K,
    MAX_NR_SCS
} NR_SCS_E;

typedef enum
{
    NR_ANT0,
    NR_ANT1,
    NR_ANT2,
    NR_ANT3,
    MAX_NR_ANT
} NR_ANT_E;

typedef enum
{
    NR_ANT0_FLAG = 1,
    NR_ANT1_FLAG = 2,
    NR_ANT2_FLAG = 4,
    NR_ANT3_FLAG = 8
} NR_ANT_FLAG_E;

typedef enum
{
    NR_CHANNEL_NONE = -1,
    NR_CHANNEL0,
    NR_CHANNEL1,
    NR_CHANNEL2,
    NR_CHANNEL3,
    MAX_NR_CHANNEL
} NR_CHANNEL_E;


typedef enum
{
    NR_CHANNEL0_FLAG = 1,
    NR_CHANNEL1_FLAG = 2,
    NR_CHANNEL2_FLAG = 4,
    NR_CHANNEL3_FLAG = 8
} NR_CHANNEL_FLAG_E;

typedef enum
{
    NR_OFDM_DFT,
    NR_OFDM_CP
} NR_OFDM_E;

typedef enum
{
    NR_MODULATION_CW,
    NR_MODULATION_BSPK,
    NR_MODULATION_QPSK,
    NR_MODULATION_QAM16,
    NR_MODULATION_QAM64,
    NR_MODULATION_QAM256
} NR_MODULATION_E;

typedef enum
{
    NR_TX_MODE_LOW,
    NR_TX_MODE_MID,
    NR_TX_MODE_HIGH,
    MAX_NR_TX_MODE
} NR_TX_MODE_E;

typedef enum
{
    NR_BW_INVALID = -1,
    NR_BW_5MHz,
    NR_BW_10MHz,
    NR_BW_15MHz,
    NR_BW_20MHz,
    NR_BW_25MHz,
    NR_BW_30MHz,
    NR_BW_40MHz,
    NR_BW_50MHz,
    NR_BW_60MHz,
    NR_BW_80MHz,
    NR_BW_90MHz,
    NR_BW_100MHz,
    MAX_NR_BW
} NR_BW_E;
#if _MSC_VER > 1000
#pragma endregion
#endif
//////////////////////////////////////////////////////////////////////////
/// CDMA2000
#if _MSC_VER > 1000
#pragma region CDMA
#endif
//////////////////////////////////////////////////////////////////////////
#define  CDMA_TX_MAX_APT_NUM (4)
#define  CDMA_RX_MAX_RSSI_NUM (10)

enum CDMA_ANT_E
{
	CDMA_ANT_MAIN,
	CDMA_ANT_DIV,

	MAX_CDMA_ANT
};

enum CDMA_MODE_E
{
	CDMA_APC,
	CDMA_AGC,
	CDMA_NST,
	CDMA_PDT,
	MAX_CDMA_MODE
};

enum RF_CHAIN_E
{
	RF_CHAIN_CC0,
	RF_CHAIN_CC1,
	RF_CHAIN_CC2,
	MAX_RF_CHAIN
};

enum CDMA_TRX_E
{
	CDMA_TRX_TX,
	CDMA_TRX_RX
};

enum CDMA_PA_LVL
{
	CDMA_PA_LVL_HIGH,
	CDMA_PA_LVL_MID,
	CDMA_PA_LVL_LOW,
	CDMA_MAX_PA_LVL
};

enum CDMA_BAND_E
{
	CDMA_INVALID_BAND = -1,
	CDMA_BC0,
	CDMA_BC1,
	CDMA_BC2,
	CDMA_BC3,
	CDMA_BC4,
	CDMA_BC5,
	CDMA_BC6,
	CDMA_BC7,
	CDMA_BC8,
	CDMA_BC9,
	CDMA_BC10,
	CDMA_BC11,
	CDMA_BC12,
	CDMA_BC13,
	CDMA_BC14,
	CDMA_BC15,
	CDMA_BC16,
	CDMA_BC17,
	CDMA_BC18,
	CDMA_BC19,
	CDMA_BC20,
	CDMA_BC21,
	CDMA_BC21A,
	CDMA_BC21B,
	MAX_CDMA_BAND
};
#if _MSC_VER > 1000
#pragma endregion
#endif


//////////////////////////////////////////////////////////////////////////
/// CDMA
#if _MSC_VER > 1000
#pragma region WCDMA
#endif

enum RF_CDMA_TPC_E
{
	CDMA_TPC_MAX_POWER  = 1,
	CDMA_TPC_MIN_POWER,
	CDMA_TPC_CLOSELOOP,

	MAX_CDMA_TPC
};

enum RF_CDMA_RC_E
{
	INVALID_RC = 0,
	CDMA_RC1,
	CDMA_RC2,
	CDMA_RC3,
	CDMA_RC4,
	CDMA_RC5,
	CDMA_RC6,
	CDMA_RC7,
	CDMA_RC8,
	CDMA_RC9,
	CDMA_RC10,
	CDMA_RC11,
	MAX_RC
};
#if _MSC_VER > 1000
#pragma endregion
#endif