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
// Communication port type
#define PORT_USB 0
#define PORT_COM1 1
#define PORT_COM2 2
#define PORT_COM3 3
#define PORT_COM4 4
#define PORT_COM5 5
#define PORT_COMMAX 255

// CA Display mode
#define DSP_LXY 0
#define DSP_DUV 1
#define DSP_ANL 2
#define DSP_ANLG 3
#define DSP_ANLR 4
#define DSP_PUV 5
#define DSP_FMA 6
#define DSP_XYZC 7
#define DSP_JEITA 8
#define DSP_XYZ 9

// CA Sync. mode
#define SYNC_NTSC 0
#define SYNC_PAL 1
#define SYNC_EXT 2
#define SYNC_UNIV 3
#define SYNC_INT 4

// CA Display digits
#define DIGT_3 0
#define DIGT_4 1

// CA FAST/SLOW Setting
#define AVRG_SLOW 0 
#define AVRG_FAST 1
#define AVRG_AUTO 2

// CA Luminance unit
#define BUNIT_FL 0 
#define BUNIT_CD 1

// Minolta calibration standards
#define CAL_D65 1 
#define CAL_9300 2
#define CAL_CA100 3

// CA Type
#define CATYPE_210 0
#define CATYPE_210S 1
#define CATYPE_100PLUS 2 
#define CATYPE_200 3 

// Probe Type
#define PROBETYPE_CA100PLUS 1001
#define PROBETYPE_CA100PLUSH 1002
#define PROBETYPE_CA210 2100
#define PROBETYPE_CA210S 2101

// Remote Mode
#define REMOTE_OFF 0 
#define REMOTE_ON 1 
#define REMOTE_LOCK 2 

// Color Calibration
#define CAL_RED 0 
#define CAL_GREEN 1 
#define CAL_BLUE 2 
#define CAL_WHITE 3 

//Copyright (c) 2002-2013 KONICA MINOLTA, INC. 
