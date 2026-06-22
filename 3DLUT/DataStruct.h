#pragma once
#include "basetsd.h"

/// <summary>
/// HSV整数
/// </summary>
//typedef struct lut_3d_hsv {
//	UINT32 info_lut[1024];
//}Lut3DHsv;

/// <summary>
/// HSV Tuning数据拆分
/// </summary>
typedef struct lut_3d_hsv_tuning_info {
	INT32 hue_idx;
	INT32 sat_idx;
	INT32 luma_idx;
	float hue_offset;
	float sat;
	float luma;
	float sat_composated;
}Lut3DHsvTuningInfo;

//typedef struct lut_3d_hsv_tuning {
//	Lut3DHsvTuningInfo tuning_info[1024];
//} Lut3DHsvTuning;

typedef struct lut_3d_color_protect {
	float hue_th1;
	float hue_th2;
	float sat_th1;
	float sat_th2;
	float luma_th1;
	float luma_th2;
	float sat_slope1;
	float sat_slope2;
	float luma_slope1;
	float luma_slope2;
}Lut3DColorProtect;

typedef struct lut_3d_common {
	INT32 calibration_enable;
	INT32 hsv_enable;
	INT32 protect_enable;
} Lut3DCommom;

typedef struct lut_3d_info{
	UINT32 hsv[1024];
	Lut3DHsvTuningInfo tuning_info[1024];
	Lut3DColorProtect color_protect;
	Lut3DCommom common;
}Lut3DInfo;

// Email Define ==========
typedef struct dpy_3d_lut {
	UINT16 r;
	UINT16 g;
	UINT16 b;
}Dpy3DLut;

typedef struct dpy_3d_lut_data_t {
	Dpy3DLut lut0[512];
	Dpy3DLut lut1[576];
	Dpy3DLut lut2[576];
	Dpy3DLut lut3[648];
	Dpy3DLut lut4[576];
	Dpy3DLut lut5[648];
	Dpy3DLut lut6[648];
	Dpy3DLut lut7[729];
	UINT16 reserved; // 写入寄存器需被4整除
}Dpy3DLutData;

// All ==========
typedef struct lut_3d_main {
	Dpy3DLutData lut_tables;
	Lut3DInfo info;
}Lut3DMain;

/// <summary>
/// Luma Bin 0~3页签真实数据
/// </summary>
typedef struct lut_3d_hsv_item_data {
	float dx;
	float value;
} Lut3DHsvItemData;

typedef struct lut_3d_hsv_32 {
	Lut3DHsvItemData data[32];
} Lut3DHsv_32;

/// <summary>
/// Hue Offset页签数据，该图形是整数
/// </summary>
typedef struct lut_3d_hsv_item_data_offsethue {
	int dx;
	int value;
} Lut3DHsvItemDataOffsetHue;

typedef struct lut_3d_hsv_32_offset_hue {
	Lut3DHsvItemDataOffsetHue data[32];
} Lut3DHsvOffsetHue_32;


