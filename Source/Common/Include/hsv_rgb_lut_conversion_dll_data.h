#ifndef _HSV_RGB_LUT_CONVERSION_DLL_DATA_H_
#define _HSV_RGB_LUT_CONVERSION_DLL_DATA_H_

#define _MAX(a,b)    (((a) > (b)) ? (a) : (b))
#define _MIN(a,b)    (((a) < (b)) ? (a) : (b))
#define _CLIP(x,a,b) _MIN(_MAX(x,a),b)
#define _PI           3.1415926 
#define _ABS(a)      (((a) >= 0) ? (a) : (-a))
#define VERSION_5_0 3
#define VERSION_4_0 2
#define VERSION_3_0 1
#define VERSION_2_0 0
#define ALGO_VERSION	VERSION_4_0
#define SAT_CURVE_SMOOTH 1
//#define GAMMA 2.2
//#define CCT_FIX 0
//#define CCT_FIX_D 0
//#define DIFF_MAX 0.005
//#define SAT_MAX_GAIN 1.2
#define DEBUG_PRINT 1
//#define SMOOTH_DIFF 0.5
//#define SKIN_ALPHA 0.5
//#define COLOR_PROTECT 1

typedef struct data_rgb_normal_s
{
    float r;
    float g;
    float b;
}DATA_RGB_NORMAL_T;

typedef struct	data_hsv_normal_s
{
    float   h;
	float	s;
	float	v;
} DATA_HSV_NORMAL_T;

typedef struct data_rgb_int_s
{
    int R; 
    int G;
    int B;
}DATA_RGB_INT_T;

typedef struct	data_hsv_element_s
{
    int hue_idx;
	int	sat_idx;
	int	lum_idx;

	float   hue_offset;
	float	sat;
    float   luma;

    float   sat_composated;
} DATA_HSV_ELEMENT_T;

typedef struct para_hsv_rgb_lut_s
{
    int hue_num;
    int sat_num;
    int lum_num;

    int rgb_lut_lvl;
    int rgb_lut_bit_depth;

    int flag_merge_calibration;
    int flag_merge_hsv_tuning;
    int flag_merge_skin_protection;

    int rgb_calibration_data_lvl;
    int skin_color_pattern_num;
} PARA_HSV_RGB_LUT_T;

typedef struct para_skin_peotect_s
{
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
}PARA_SKIN_PROTECT;
typedef struct interface_hsv_rgb_lut_conv_s
{
	DATA_HSV_ELEMENT_T *pt_hsv_element;
	int                *pt_rgb_lut;
	DATA_RGB_NORMAL_T  *pt_calibration_data;
	DATA_RGB_NORMAL_T  *pt_internal_rgb_buf;

   // DATA_RGB_INT_T pt_skin_color[128];
    PARA_HSV_RGB_LUT_T  para_conversion;
	PARA_SKIN_PROTECT  para_skin;
} INTERFACE_HSV_RGB_LUT_CONV_T;
#endif
