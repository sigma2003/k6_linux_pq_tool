#ifndef AUTO_GAMUT_CALIBRATION_DLL_API  
#define AUTO_GAMUT_CALIBRATION_DLL_API _declspec(dllexport)  
#else  
#define AUTO_GAMUT_CALIBRATION_DLL_API _declspec(dllimport)  
#endif

#include "auto_gamut_calibration_dll_data.h"

AUTO_GAMUT_CALIBRATION_DLL_API void Auto_Color_Calibration_Process(COLOR_CALIBRATION_PARA_T *pt_para, COLOR_CALIBRATION_BUFF_T *pt_buff);
AUTO_GAMUT_CALIBRATION_DLL_API void Init_Auto_Color_Calibration_Memory(COLOR_CALIBRATION_PARA_T *pt_para, COLOR_CALIBRATION_BUFF_T *pt_buff);
AUTO_GAMUT_CALIBRATION_DLL_API void Free_Auto_Color_Calibration_Memory(COLOR_CALIBRATION_PARA_T *pt_para, COLOR_CALIBRATION_BUFF_T *pt_buff);