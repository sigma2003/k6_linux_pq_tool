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

typedef struct lut_3d_info {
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

/// <summary>
/// Hue Offset页签数据，该图形是整数
/// </summary>
typedef struct lut_3d_hsv_item_data_offsethue {
	int dx;
	int value;
} Lut3DHsvItemDataOffsetHue;

/// <summary>
/// RGB Measure
/// </summary>
typedef struct measure_recv_item {
	UINT index;
	ULONG color;
	float x;
	float y;
	float lv;
} MeasureRecvItem;

typedef struct rgb_cali_data_in {
	double target_red_x;
	double target_red_y;
	double target_green_x;
	double target_green_y;
	double target_blue_x;
	double target_blue_y;
	double target_white_x;
	double target_white_y;
	float target_gamma;
	int sample_level;

	int output_LUT_lvl;
	int calib_mode;
	int fast_mode_cp_num;
	float JNCD_thr;
	float CT_thr;
	float target_CT;
	float alpha;

	int check_flag;

	int coef00;
	int coef01;
	int coef02;
	int coef10;
	int coef11;
	int coef12;
	int coef20;
	int coef21;
	int coef22;
} RgbCaliDataIn;

typedef struct color_space
{
	RgbCaliDataIn rgbCaliDataIn;
	int colorSpace;
} ColorSpace;

typedef struct rgb_int_t
{
	int r;
	int g;
	int b;
} RgbIntT;

typedef struct check_point
{
	RgbIntT	check_color[1024];
} CheckPoint;


typedef struct flag_merge
{
	int flag_merge_calibration;
	int flag_merge_hsv_tuning;
	int flag_merge_skin_protection;
}FlagMerge;

// 4917 = 4 + 17 * 17 * 17
#define MEASURE_RESV_ITEM_LEN 4917

/// <summary>
/// 线程参数
/// </summary>
typedef struct hsv_calibration_thread_param {
	MeasureRecvItem measureResultList[MEASURE_RESV_ITEM_LEN];
	int measureResultListCount;
	RgbCaliDataIn rgbCaliDataIn;
	Lut3DHsvTuningInfo tuning_info[1024];
	Lut3DColorProtect color_protect;
	CheckPoint checkPoint;
	FlagMerge flagMerge;

	// 缓存特有参数
	int colorSpace;

	// 缓存特有参数
	int checkPointNum;

	// 用于发送消息
	HWND hWnd;
}HsvCalibrationThreadParam;

typedef struct rgb_cali_data_out {
	float cali_r;
	float cali_g;
	float cali_b;
}RgbCaliDataOut;

// 4913 = 17 * 17 * 17
#define RGB_LUT_DATA_LENGTH 4913

typedef struct data_3d_lut_n6pro
{
	short r[RGB_LUT_DATA_LENGTH];
	short g[RGB_LUT_DATA_LENGTH];
	short b[RGB_LUT_DATA_LENGTH];
}Data3DLutN6pro;

/* Loop HSV Tuning Begin */

#define LOOP_LUT_DATA_LENGTH 729

typedef struct loop_data_3d_lut
{
	UINT16 r[LOOP_LUT_DATA_LENGTH];
	UINT16 g[LOOP_LUT_DATA_LENGTH];
	UINT16 b[LOOP_LUT_DATA_LENGTH];
} LoopData3DLut;

typedef struct loop_data_3d_lut_8
{
	LoopData3DLut lut3ds[8];
}LoopData3DLut8;

typedef struct loop_3d_lut_data_n6_pro
{
	LoopData3DLut8 LoopData[45];
}LoopData3DLutDataN6Pro;

/* Loop HSV Tuning End */
