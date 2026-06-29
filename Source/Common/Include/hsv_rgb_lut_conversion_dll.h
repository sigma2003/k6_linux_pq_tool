#ifndef HSV_RGB_LUT_CONVERSION_DLL_API  
#define HSV_RGB_LUT_CONVERSION_DLL_API _declspec(dllexport)  
#else  
#define HSV_RGB_LUT_CONVERSION_DLL_API _declspec(dllimport)  
#endif

#include "hsv_rgb_lut_conversion_dll_data.h"

HSV_RGB_LUT_CONVERSION_DLL_API void HSV_RGB_LUT_Conversion(INTERFACE_HSV_RGB_LUT_CONV_T *pt_interface);

HSV_RGB_LUT_CONVERSION_DLL_API void HSV_RGB_LUT_mem_init(INTERFACE_HSV_RGB_LUT_CONV_T *pt_interface);

HSV_RGB_LUT_CONVERSION_DLL_API void HSV_RGB_LUT_mem_free(INTERFACE_HSV_RGB_LUT_CONV_T *pt_interface);