#ifndef GAMUT_MAPPING_DLL_API
#define GAMUT_MAPPING_DLL_API _declspec(dllexport)  
#else  
#define _COLOR_GAMUT_CONV_CORE_H_ _declspec(dllimport)  
#endif

#include "color_gamut_conv_dll_data.h"
GAMUT_MAPPING_DLL_API int degamma_lut_generate(CONFIG_DATA_T* config, GAMUT_CONV_PARA* gamut_conv_paras);
GAMUT_MAPPING_DLL_API int regamma_lut_generate(CONFIG_DATA_T* config, GAMUT_CONV_PARA* gamut_conv_paras);
GAMUT_MAPPING_DLL_API void gamut_matrix_generate(CONFIG_DATA_T* config, GAMUT_CONV_PARA* gamut_conv_paras);