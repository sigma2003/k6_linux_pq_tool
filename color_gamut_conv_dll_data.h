#ifndef _GAMUT_MAPPING_DLL_DATA_H_
#define _GAMUT_MAPPING_DLL_DATA_H_
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>


/* -----------------------------------------------------------------------
** Standard Types
** ----------------------------------------------------------------------- */


typedef unsigned char           BOOLEAN;
typedef unsigned char           Bool;
typedef unsigned char           uint8;
typedef uint8                   uint8_t;
typedef unsigned short          uint16;
typedef uint16                  uint16_t;
typedef unsigned int            uint32;
typedef uint32                  uint32_t;
typedef unsigned long long int  uint64;

typedef long long int           int64;

typedef unsigned int            uint;
typedef signed char             int8;
typedef int8                    int8_t;
typedef signed short            int16;
typedef int16                   int16_t;
typedef signed int              int32;
typedef int32                   int32_t;

#define  MAX( _x, _y ) ( ((_x) > (_y)) ? (_x) : (_y) )
#define  MIN( _x, _y ) ( ((_x) < (_y)) ? (_x) : (_y) )
#define  CLIP(x, top, bottom)   (MIN(MAX(x,bottom),top))
#define N                                   3 










typedef struct config_data_s
{
	int hdr_type;
	int degamma_type;
	int regamma_type;
	int gamut_mapping_en;
	int regamma_en;
	int degamma_en;
	float gamut_coef[4][2];
	float gamut_coef_s[4][2];
	int regamma_step1;
	int regamma_step2;
	int regamma_step3;
	int regamma_step4;
	int regamma_l_step1;
	int regamma_l_step2;
	int regamma_l_step3;
	int regamma_l_step4;
}CONFIG_DATA_T;



typedef struct position_tag
{
	float x;
	float y;
} POS_T;
typedef struct  chroma_tag
{
	POS_T red;
	POS_T green;
	POS_T blue;
	POS_T white;
} CHROMA_T;





//void init_gamut_conv_bufs(GAMUT_CONV_PARA *gamut_conv_para);
//void dinit_gamut_conv_bufs(GAMUT_CONV_PARA *gamut_conv_para);


typedef struct gamut_conv_paras
{
	// lut 
	int degamma_lut[1024];
	int degamma_lut_t[1024];
	float regamma_lut[1025];
	int regamma_lut_t[1025];
	// matrix

	int gamut_coeffs_t[3][3];
} GAMUT_CONV_PARA;//equal to SDR2HDR_PARAMS_HW








#endif