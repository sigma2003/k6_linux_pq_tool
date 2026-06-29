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
#include "StdAfx.h"
#include "HsvRgbLutConvert.h"
extern "C"
{
#include "hsv_rgb_lut_conversion_dll.h"
#include "hsv_rgb_lut_conversion_dll_data.h"
#include "auto_gamut_calibration_dll.h"
#include "auto_gamut_calibration_dll_data.h"
}
typedef void (*p_init)(COLOR_CALIBRATION_PARA_T* pt_para, COLOR_CALIBRATION_BUFF_T* pt_buff);


#define RGB10Bit(r,g,b)          ((((r)|((WORD)((g))<<10))|(((DWORD)(b))<<20)))
#define Get10BitRValue(rgb)      (LOWORD(rgb)&0x03FF)
#define Get10BitGValue(rgb)      (LOWORD((rgb)>>10)&0x03FF)
#define Get10BitBValue(rgb)      (LOWORD((rgb)>>20)&0x03FF)
#define Get8BitRValue(rgb)       (LOWORD(rgb)&0xFF)
#define Get8BitGValue(rgb)       (LOWORD((rgb)>>8)&0xFF)
#define Get8BitBValue(rgb)       (LOWORD((rgb)>>16)&0xFF)


#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "IPQKernel.h"

void load_external_hsv_tuning_info(const char *file_name, DATA_HSV_ELEMENT_T *pt_hsv_element, PARA_HSV_RGB_LUT_T *pt_para)
{
    int i;
    FILE *fpt;

    fpt = fopen(file_name, "rb");
    if(fpt==NULL)
    {
        printf("Cannot open LUT file\n");
        return;
    }

    for(i=0;i<(pt_para->hue_num*pt_para->sat_num*pt_para->lum_num);i++)
    {
        fscanf(fpt, "%d %d %d %f %f %f\n", &pt_hsv_element[i].hue_idx, &pt_hsv_element[i].sat_idx, &pt_hsv_element[i].lum_idx, 
            &pt_hsv_element[i].hue_offset, &pt_hsv_element[i].sat, &pt_hsv_element[i].luma);
    }

    fclose(fpt);
}

void write_rgb_3d_lut(const char *file_name, int *pt_rgb_lut, PARA_HSV_RGB_LUT_T *pt_para)
{
    int i;
    FILE *fpt;

    fpt = fopen(file_name, "wb");
    if(fpt==NULL)
    {
        printf("Cannot open LUT file\n");
        return;
    }

    for(i=0;i<(pt_para->rgb_lut_lvl*pt_para->rgb_lut_lvl*pt_para->rgb_lut_lvl);i++)
    {
        fprintf(fpt, "%d\n", pt_rgb_lut[i]);
    }

    fclose(fpt);
}

void load_external_calibration_data(const char *file_name, DATA_RGB_NORMAL_T *pt_rgb_calibration, PARA_HSV_RGB_LUT_T *pt_para)
{
    int i;
    FILE *fpt;

    fpt = fopen(file_name, "rb");
    if(fpt==NULL)
    {
        printf("Cannot open LUT file\n");
        return;
    }

    for(i=0;i<(pt_para->rgb_calibration_data_lvl*pt_para->rgb_calibration_data_lvl*pt_para->rgb_calibration_data_lvl);i++)
    {
        fscanf(fpt, "%f %f %f\n", &pt_rgb_calibration[i].r, &pt_rgb_calibration[i].g, &pt_rgb_calibration[i].b);
    }

    fclose(fpt);
}

void load_skin_color_protection_table(const char *file_name, int *num_targe_color, DATA_RGB_INT_T *pt_targe_color_table)
{
    FILE *fpt;
    int i = 0;

    fpt = fopen(file_name, "rb");
    if(fpt==NULL)
    {
        printf("Cannot open color protection table file\n");
        return;
    }

    while(1)
    {
        if(feof(fpt))
        {
            break;
        }

        fscanf(fpt, "%d %d %d\n", &pt_targe_color_table[i].R, &pt_targe_color_table[i].G, &pt_targe_color_table[i].B);
        i++;
    }
    *num_targe_color = i;

    fclose(fpt);
}

CHsvRgbLutConvert::CHsvRgbLutConvert(void)
{
}

CHsvRgbLutConvert::~CHsvRgbLutConvert(void)
{
}

void flush_output_data(char *file_name, COLOR_DATA_OUT_T *data_array, int lut_lvl)
{
    int i,j,k;
    int R_s, G_s, B_s;
    int R_d, G_d, B_d;
    float R_f, G_f, B_f;
    FILE* fpt;

    fpt = fopen(file_name, "wb");
    if(fpt==NULL)
    {
        exit(-2);
    }

    for(i=0;i<lut_lvl;i++)
    {
        for(j=0;j<lut_lvl;j++)
        {
            for(k=0;k<lut_lvl;k++)
            {   
                R_s = (int)floor(data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].r_src*255.0);
                G_s = (int)floor(data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].g_src*255.0);
                B_s = (int)floor(data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].b_src*255.0);

                R_d = (int)floor(data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].r_dst*255.0);
                G_d = (int)floor(data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].g_dst*255.0);
                B_d = (int)floor(data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].b_dst*255.0);

                R_d = _CLIP(R_d, 0, 255);  
                G_d = _CLIP(G_d, 0, 255);
                B_d = _CLIP(B_d, 0, 255);

                R_f = data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].r_dst;
                G_f = data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].g_dst;
                B_f = data_array[i*lut_lvl*lut_lvl+j*lut_lvl+k].b_dst;

                fprintf(fpt, "%4f %4f %4f\n", R_f, G_f, B_f); 
            }
        }
    }

    fclose(fpt);
}

template<class T>
void Out(CString name, T tValue, CString strFormat)
{
    CString strOut;
    strOut.Format(strFormat, name, tValue);
    OutputDebugString(strOut);
}
typedef void(*Auto_Color_Calibration_ProcessA)(COLOR_CALIBRATION_PARA_T* pt_para, COLOR_CALIBRATION_BUFF_T* pt_buff);
typedef void(*Init_Auto_Color_Calibration_MemoryA)(COLOR_CALIBRATION_PARA_T* pt_para, COLOR_CALIBRATION_BUFF_T* pt_buff);
typedef void(*Free_Auto_Color_Calibration_MemoryA)(COLOR_CALIBRATION_PARA_T* pt_para, COLOR_CALIBRATION_BUFF_T* pt_buff);
void CHsvRgbLutConvert::CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut)
{
    OutputDebugString(_T("CalibrateHsvRgb Start"));
    /*HMODULE hModule = LoadLibrary(_T("AGC_dll.dll"));
    if (hModule == NULL) {
        MessageBox(GetActiveWindow(), _T("AGC_dll load fail!"), _T("error"), 0);
        return;
    }
    Init_Auto_Color_Calibration_MemoryA initProc = (Init_Auto_Color_Calibration_MemoryA)GetProcAddress(hModule, "Init_Auto_Color_Calibration_Memory");
    if (initProc == NULL) {
        MessageBox(GetActiveWindow(), _T("Init_Auto_Color_Calibration_Memory load fail!"), _T("error"), 0);
        return;
    }
    Free_Auto_Color_Calibration_MemoryA freeProc = (Free_Auto_Color_Calibration_MemoryA)GetProcAddress(hModule, "Free_Auto_Color_Calibration_Memory");
    if (freeProc == NULL) {
        MessageBox(GetActiveWindow(), _T("Free_Auto_Color_Calibration_Memory load fail!"), _T("error"), 0);
        return;
    }
    Auto_Color_Calibration_ProcessA processProc = (Auto_Color_Calibration_ProcessA)GetProcAddress(hModule, "Auto_Color_Calibration_Process");
    if (processProc == NULL) {
        MessageBox(GetActiveWindow(), _T("Auto_Color_Calibration_Process load fail!"), _T("error"), 0);
        return;
    }*/
    COLOR_CALIBRATION_PARA_T AGC_para;
    COLOR_CALIBRATION_BUFF_T AGC_buff;

    //读取AGC参数设定文件
    //load_AGC_config_file("AGC_config.cfg", &AGC_para);
    MSR_TEST_DATA *pMsrDatalist = (MSR_TEST_DATA*)pMeasureBuf;
    AGC_para.panel_native_R.x = pMsrDatalist[0].fX;
    //Out(_T("AGC_para.panel_native_R.x"), AGC_para.panel_native_R.x, _T("%s: %.6f"));

    AGC_para.panel_native_R.y = pMsrDatalist[0].fY;
    //Out(_T("AGC_para.panel_native_R.y"), AGC_para.panel_native_R.y, _T("%s: %.6f"));

    AGC_para.panel_native_G.x = pMsrDatalist[1].fX;
    //Out(_T("AGC_para.panel_native_G.x"), AGC_para.panel_native_G.x, _T("%s: %.6f"));

    AGC_para.panel_native_G.y = pMsrDatalist[1].fY;
    //Out(_T("AGC_para.panel_native_G.y"), AGC_para.panel_native_G.y, _T("%s: %.6f"));

    AGC_para.panel_native_B.x = pMsrDatalist[2].fX;
    //Out(_T("AGC_para.panel_native_B.x"), AGC_para.panel_native_B.x, _T("%s: %.6f"));

    AGC_para.panel_native_B.y = pMsrDatalist[2].fY;
    //Out(_T("AGC_para.panel_native_B.y"), AGC_para.panel_native_B.y, _T("%s: %.6f"));

    AGC_para.panel_native_W.x = pMsrDatalist[3].fX;
    //Out(_T("AGC_para.panel_native_W.x"), AGC_para.panel_native_W.x, _T("%s: %.6f"));

    AGC_para.panel_native_W.y = pMsrDatalist[3].fY;
    //Out(_T("AGC_para.panel_native_W.x"), AGC_para.panel_native_W.y, _T("%s: %.6f"));

    AGC_para.panel_native_W.CY = pMsrDatalist[3].fLv;
    //Out(_T("AGC_para.panel_native_W.CY"), AGC_para.panel_native_W.CY, _T("%s: %.6f"));

    RGB_CALI_DATA_IN *pRgbCaliDataIn = (RGB_CALI_DATA_IN*)pTargetBuf;

    AGC_para.sample_lvl         = pRgbCaliDataIn->sample_level;
    //Out(_T("AGC_para.sample_lvl"), AGC_para.sample_lvl, _T("%s: %d"));

    AGC_para.output_LUT_lvl     = pRgbCaliDataIn->output_LUT_lvl;
    //Out(_T("AGC_para.output_LUT_lvl"), AGC_para.output_LUT_lvl, _T("%s: %d"));

	AGC_para.calib_mode         = pRgbCaliDataIn->calib_mode;
	//Out(_T("AGC_para.calib_mode"), AGC_para.calib_mode, _T("%s: %d"));

	AGC_para.fast_mode_cp_num   = pRgbCaliDataIn->fast_mode_cp_num;
	//Out(_T("AGC_para.fast_mode_cp_num"), AGC_para.fast_mode_cp_num, _T("%s: %d"));

    AGC_para.target_gamma       = pRgbCaliDataIn->target_gamma;
    //Out(_T("AGC_para.target_gamma "), AGC_para.target_gamma, _T("%s: %.2f"));

    AGC_para.target_R.x         = pRgbCaliDataIn->target_red_x;
    //Out(_T("AGC_para.target_R.x"), AGC_para.target_R.x, _T("%s: %.6f"));

    AGC_para.target_R.y         = pRgbCaliDataIn->target_red_y;
    //Out(_T("AGC_para.target_R.y"), AGC_para.target_R.y, _T("%s: %.6f"));

    AGC_para.target_G.x         = pRgbCaliDataIn->target_green_x;
    //Out(_T("AGC_para.target_G.x"), AGC_para.target_G.x, _T("%s: %.6f"));

    AGC_para.target_G.y         = pRgbCaliDataIn->target_green_y;
    //Out(_T("AGC_para.target_G.y"), AGC_para.target_G.y, _T("%s: %.6f"));

    AGC_para.target_B.x         = pRgbCaliDataIn->target_blue_x;
    //Out(_T("AGC_para.target_B.x "), AGC_para.target_B.x , _T("%s: %.6f"));

    AGC_para.target_B.y         = pRgbCaliDataIn->target_blue_y;
    //Out(_T("AGC_para.target_B.y"), AGC_para.target_B.y, _T("%s: %.6f"));

    AGC_para.target_W.x         = pRgbCaliDataIn->target_white_x;
    //Out(_T("AGC_para.target_W.x"), AGC_para.target_W.x, _T("%s: %.6f"));

    AGC_para.target_W.y         = pRgbCaliDataIn->target_white_y;
    //Out(_T("AGC_para.target_W.y"), AGC_para.target_W.y, _T("%s: %.6f"));

	AGC_para.JNCD_thr           = pRgbCaliDataIn->JNCD_thr;
	//Out(_T("AGC_para.JNCD_thr"), AGC_para.JNCD_thr, _T("%s: %f"));

	AGC_para.CT_thr             = pRgbCaliDataIn->CT_thr;
	//Out(_T("AGC_para.CT_thr"), AGC_para.CT_thr, _T("%s: %f"));

	AGC_para.target_CT          = pRgbCaliDataIn->target_CT;
	//Out(_T("AGC_para.target_CT "), AGC_para.target_CT, _T("%s: %.f"));

    AGC_para.alpha              = pRgbCaliDataIn->alpha;
    AGC_para.check_flag         = pRgbCaliDataIn->check_flag;
    Out(_T("AGC_para.check_flag "), AGC_para.check_flag, _T("%s: %d"));
    AGC_para.coef00 = pRgbCaliDataIn->coef00;
    AGC_para.coef01 = pRgbCaliDataIn->coef01;
    AGC_para.coef02 = pRgbCaliDataIn->coef02;
    AGC_para.coef10 = pRgbCaliDataIn->coef10;
    AGC_para.coef11 = pRgbCaliDataIn->coef11;
    AGC_para.coef12 = pRgbCaliDataIn->coef12;
    AGC_para.coef20 = pRgbCaliDataIn->coef20;
    AGC_para.coef21 = pRgbCaliDataIn->coef21;
    AGC_para.coef22 = pRgbCaliDataIn->coef22;
    //MessageBox(GetActiveWindow(), _T("testsssssss"),_T("ssssssss"),0);
    Out(_T("AGC_para.coef00 "), AGC_para.coef00, _T("%s: %d"));
    Out(_T("AGC_para.coef01 "), AGC_para.coef01, _T("%s: %d"));
    Out(_T("AGC_para.coef02 "), AGC_para.coef02, _T("%s: %d"));
    Out(_T("AGC_para.coef10 "), AGC_para.coef10, _T("%s: %d"));
    Out(_T("AGC_para.coef11 "), AGC_para.coef11, _T("%s: %d"));
    Out(_T("AGC_para.coef12 "), AGC_para.coef12, _T("%s: %d"));
    Out(_T("AGC_para.coef20 "), AGC_para.coef20, _T("%s: %d"));
    Out(_T("AGC_para.coef21 "), AGC_para.coef21, _T("%s: %d"));
    Out(_T("AGC_para.coef22 "), AGC_para.coef22, _T("%s: %d"));
    //initProc(&AGC_para, &AGC_buff);
    Init_Auto_Color_Calibration_Memory(&AGC_para, &AGC_buff);

    //读取色度仪测量得到的数据
    //load_input_data("AGC_data_in.txt", AGC_para.sample_lvl*AGC_para.sample_lvl*AGC_para.sample_lvl, AGC_buff.pt_input_data);
    for (int i = 4; i < nMeasureCount; i++)
    {
        DWORD dwColor = pMsrDatalist[i].dwColor;
        AGC_buff.pt_input_data[i-4].r = (float)GetRValue(dwColor)/255.0f;
        AGC_buff.pt_input_data[i-4].g = (float)GetGValue(dwColor)/255.0f;
        AGC_buff.pt_input_data[i-4].b = (float)GetBValue(dwColor)/255.0f;

        AGC_buff.pt_input_data[i-4].value[0] = pMsrDatalist[i].fX;
        AGC_buff.pt_input_data[i-4].value[1] = pMsrDatalist[i].fY;
        AGC_buff.pt_input_data[i-4].value[2] = pMsrDatalist[i].fLv;
    }

	CHECK_DATA_T *pCheckDatalist = (CHECK_DATA_T*)pCheckBuf;
	for (int num = 0; num<AGC_para.fast_mode_cp_num; num++)
	{
		AGC_buff.pt_check_point[num].R = pCheckDatalist[num].R;
		AGC_buff.pt_check_point[num].G = pCheckDatalist[num].G;
		AGC_buff.pt_check_point[num].B = pCheckDatalist[num].B;
	}

    //OutputDebugString(_T("Auto_Color_Calibration_Process Start"));
    Auto_Color_Calibration_Process(&AGC_para, &AGC_buff);
    //memset(&AGC_para, 0, sizeof(AGC_para));
    //memset(&AGC_buff, 0, sizeof(AGC_buff));
    //processProc(&AGC_para, &AGC_buff);
    //OutputDebugString(_T("Auto_Color_Calibration_Process End"));
    
    // 直接输出校正后的浮点数据
    OutputDebugString(_T("After Auto_Color_Calibration_Process Start"));

    //flush_output_data("AGC_rgb_calibration_data.txt", AGC_buff.pt_output_data, AGC_para.output_LUT_lvl);
    int lut_lvl = AGC_para.output_LUT_lvl;
    int R_s = 0;
    int G_s = 0;
    int B_s = 0;
    int R_d = 0;
    int G_d = 0;
    int B_d = 0;
    RGB_CALI_DATA_OUT *pRgbCaliOutlist = (RGB_CALI_DATA_OUT*)pDataOut;

    int index = 0;
    for (int i = 0; i < lut_lvl; i++)
    {
        for (int j = 0; j < lut_lvl; j++)
        {
            for (int k = 0; k < lut_lvl; k++)
            {   
                R_s = (int)floor(AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].r_src*255.0);
                G_s = (int)floor(AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].g_src*255.0);
                B_s = (int)floor(AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].b_src*255.0);

                R_d = (int)floor(AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].r_dst*255.0);
                G_d = (int)floor(AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].g_dst*255.0);
                B_d = (int)floor(AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].b_dst*255.0);

                R_d = _CLIP(R_d, 0, 255);  
                G_d = _CLIP(G_d, 0, 255);
                B_d = _CLIP(B_d, 0, 255);
                if (index % 20 == 0)
                {
                    G_d = _CLIP(G_d, 0, 255);
                }

                pRgbCaliOutlist[index].caliR = AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].r_dst;
                pRgbCaliOutlist[index].caliG = AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].g_dst;
                pRgbCaliOutlist[index].caliB = AGC_buff.pt_output_data[i*lut_lvl*lut_lvl+j*lut_lvl+k].b_dst;

                //CString strOut;
                //strOut.Format(_T("%.6f %.6f %.6f"), pRgbCaliOutlist[index].caliR, pRgbCaliOutlist[index].caliG, pRgbCaliOutlist[index].caliB);
                //OutputDebugString(strOut);

                index++; 
            }
        }
    }
    // flush_output_data("D:\\AGC_rgb_calibration_data.txt", AGC_buff.pt_output_data, AGC_para.output_LUT_lvl);

    OutputDebugString(_T("After Auto_Color_Calibration_Process End"));
    //memcpy(pDataOut, stRgbCaliOutlist, sizeof(RGB_CALI_DATA_OUT)*lut_lvl*lut_lvl*lut_lvl);
    Free_Auto_Color_Calibration_Memory(&AGC_para, &AGC_buff);
    //freeProc(&AGC_para, &AGC_buff);
    //OutputDebugString(_T("CalibrateHsvRgb End"));
    //FreeLibrary(hModule);
}

void CHsvRgbLutConvert::ConvertHsvRgbLut(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut)
{
    //OutputDebugString(_T("ConvertHsvRgbLut Start"));
    
    FLAG_MERGE tFlag = {0};
    memcpy(&tFlag, pFlag, sizeof(FLAG_MERGE));

    INTERFACE_HSV_RGB_LUT_CONV_T itf_LUT_conversion;

    itf_LUT_conversion.para_conversion.hue_num                  = 32;
    itf_LUT_conversion.para_conversion.sat_num                  = 8 ;
    itf_LUT_conversion.para_conversion.lum_num                  = 4 ;
    itf_LUT_conversion.para_conversion.rgb_lut_lvl              = 9 ;
    itf_LUT_conversion.para_conversion.rgb_lut_bit_depth        = 10;
    itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl = 9 ;

    //=========================================================================//
    {
        CString strMsg;
        strMsg.Format(_T("flag_merge_calibration[%d], flag_merge_hsv_tuning[%d], flag_merge_skin_protection[%d]"), 
            tFlag.flag_merge_calibration, tFlag.flag_merge_hsv_tuning, tFlag.flag_merge_skin_protection);
        OutputDebugString(strMsg);
    }    
    //=========================================================================//

    itf_LUT_conversion.para_conversion.flag_merge_calibration   = tFlag.flag_merge_calibration;
    itf_LUT_conversion.para_conversion.flag_merge_hsv_tuning    = tFlag.flag_merge_hsv_tuning;
    itf_LUT_conversion.para_conversion.flag_merge_skin_protection = tFlag.flag_merge_skin_protection;    

    HSV_RGB_LUT_mem_init(&itf_LUT_conversion);
    
    DATA_HSV_ELEMENT_T hsv_data_in[1024];
    memcpy(hsv_data_in, pHSV, sizeof(DATA_HSV_ELEMENT_T)*1024);
    for (int i = 0; i < (itf_LUT_conversion.para_conversion.hue_num*itf_LUT_conversion.para_conversion.sat_num*itf_LUT_conversion.para_conversion.lum_num); i++)
    {

        itf_LUT_conversion.pt_hsv_element[i].hue_idx    = hsv_data_in[i].hue_idx;
        itf_LUT_conversion.pt_hsv_element[i].sat_idx    = hsv_data_in[i].sat_idx;
        itf_LUT_conversion.pt_hsv_element[i].lum_idx    = hsv_data_in[i].lum_idx;
        itf_LUT_conversion.pt_hsv_element[i].hue_offset = hsv_data_in[i].hue_offset;
        itf_LUT_conversion.pt_hsv_element[i].sat        = hsv_data_in[i].sat * (hsv_data_in[i].sat_idx + 1) * 0.125;
        itf_LUT_conversion.pt_hsv_element[i].luma       = hsv_data_in[i].luma;
    }

    DATA_RGB_NORMAL_T rgb_data_in[729];
    memcpy(rgb_data_in, pCali, sizeof(DATA_RGB_NORMAL_T)*729);
    for (int i = 0; i < (itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl*itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl*itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl); i++)
    {
        itf_LUT_conversion.pt_calibration_data[i].r = rgb_data_in[i].r;
        itf_LUT_conversion.pt_calibration_data[i].g = rgb_data_in[i].g;
        itf_LUT_conversion.pt_calibration_data[i].b = rgb_data_in[i].b;
    }


    PARA_SKIN_PROTECT tSCP = {0};
    memcpy(&tSCP, pSCP, sizeof(PARA_SKIN_PROTECT));

    //itf_LUT_conversion.para_conversion.skin_color_pattern_num = tSCP.skin_color_pattern_num;
    itf_LUT_conversion.para_skin = tSCP;
    //=========================================================================//
    /* {
        CString strMsg;
        strMsg.Format(_T("tSCP.skin_color_pattern_num[%d]"), itf_LUT_conversion.para_conversion.skin_color_pattern_num);
        OutputDebugString(strMsg);

        for (int i = 0;i < itf_LUT_conversion.para_conversion.skin_color_pattern_num;i++)
        {
            CString _strMsg;
            _strMsg.Format(_T("%d %d %d"), itf_LUT_conversion.pt_skin_color[i].R, itf_LUT_conversion.pt_skin_color[i].G, itf_LUT_conversion.pt_skin_color[i].B);
            OutputDebugString(_strMsg);
        }
    }*/
    //=========================================================================//
    
    //load_external_hsv_tuning_info("D:\\hsv_tuning_info.txt", itf_LUT_conversion.pt_hsv_element, &itf_LUT_conversion.para_conversion);
    //load_external_calibration_data("D:\\rgb_calibration_data.txt", itf_LUT_conversion.pt_calibration_data, &itf_LUT_conversion.para_conversion);

    HSV_RGB_LUT_Conversion(&itf_LUT_conversion);

    RGB_LUT rgb_data_out;
    for (int i = 0; i < (itf_LUT_conversion.para_conversion.rgb_lut_lvl*itf_LUT_conversion.para_conversion.rgb_lut_lvl*itf_LUT_conversion.para_conversion.rgb_lut_lvl); i++)
    {
        rgb_data_out.b[i] = Get10BitRValue(itf_LUT_conversion.pt_rgb_lut[i]);
        rgb_data_out.g[i] = Get10BitGValue(itf_LUT_conversion.pt_rgb_lut[i]);
        rgb_data_out.r[i] = Get10BitBValue(itf_LUT_conversion.pt_rgb_lut[i]);
        //DWORD x = rgb_data_out.r[i]*81 + rgb_data_out.g[i]*9 + rgb_data_out.b[i];
        //CString strOut;
        //strOut.Format(_T("%d : %d %d %d"), itf_LUT_conversion.pt_rgb_lut[i], rgb_data_out.r[i], rgb_data_out.g[i], rgb_data_out.b[i]);
        //OutputDebugString(strOut);
    }
    memcpy(pLut, &rgb_data_out, sizeof(RGB_LUT));

    write_rgb_3d_lut("D:\\hsv_tuning_rgb_3d_lut_dll_test.txt", itf_LUT_conversion.pt_rgb_lut, &itf_LUT_conversion.para_conversion);
    HSV_RGB_LUT_mem_free(&itf_LUT_conversion);
    //OutputDebugString(_T("ConvertHsvRgbLut End"));
}

void CHsvRgbLutConvert::ConvertHsvRgbLutN5(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut)
{
    //OutputDebugString(_T("ConvertHsvRgbLutN5 Start"));

    FLAG_MERGE tFlag = { 0 };
    memcpy(&tFlag, pFlag, sizeof(FLAG_MERGE));

    INTERFACE_HSV_RGB_LUT_CONV_T itf_LUT_conversion;

    itf_LUT_conversion.para_conversion.hue_num = 32;
    itf_LUT_conversion.para_conversion.sat_num = 8;
    itf_LUT_conversion.para_conversion.lum_num = 4;
    itf_LUT_conversion.para_conversion.rgb_lut_lvl = 9;
    itf_LUT_conversion.para_conversion.rgb_lut_bit_depth = 8;
    itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl = 9;

    //=========================================================================//
    {
        CString strMsg;
        strMsg.Format(_T("flag_merge_calibration[%d], flag_merge_hsv_tuning[%d], flag_merge_skin_protection[%d]"),
            tFlag.flag_merge_calibration, tFlag.flag_merge_hsv_tuning, tFlag.flag_merge_skin_protection);
        OutputDebugString(strMsg);
    }
    //=========================================================================//

    itf_LUT_conversion.para_conversion.flag_merge_calibration = tFlag.flag_merge_calibration;
    itf_LUT_conversion.para_conversion.flag_merge_hsv_tuning = tFlag.flag_merge_hsv_tuning;
    itf_LUT_conversion.para_conversion.flag_merge_skin_protection = tFlag.flag_merge_skin_protection;

    HSV_RGB_LUT_mem_init(&itf_LUT_conversion);

    DATA_HSV_ELEMENT_T hsv_data_in[1024];
    memcpy(hsv_data_in, pHSV, sizeof(DATA_HSV_ELEMENT_T) * 1024);
    for (int i = 0; i < (itf_LUT_conversion.para_conversion.hue_num * itf_LUT_conversion.para_conversion.sat_num * itf_LUT_conversion.para_conversion.lum_num); i++)
    {

        itf_LUT_conversion.pt_hsv_element[i].hue_idx = hsv_data_in[i].hue_idx;
        itf_LUT_conversion.pt_hsv_element[i].sat_idx = hsv_data_in[i].sat_idx;
        itf_LUT_conversion.pt_hsv_element[i].lum_idx = hsv_data_in[i].lum_idx;
        itf_LUT_conversion.pt_hsv_element[i].hue_offset = hsv_data_in[i].hue_offset;
        itf_LUT_conversion.pt_hsv_element[i].sat = hsv_data_in[i].sat * (hsv_data_in[i].sat_idx + 1) * 0.125;
        itf_LUT_conversion.pt_hsv_element[i].luma = hsv_data_in[i].luma;
    }

    DATA_RGB_NORMAL_T rgb_data_in[729];
    memcpy(rgb_data_in, pCali, sizeof(DATA_RGB_NORMAL_T) * 729);
    for (int i = 0; i < (itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl * itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl * itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl); i++)
    {
        itf_LUT_conversion.pt_calibration_data[i].r = rgb_data_in[i].r;
        itf_LUT_conversion.pt_calibration_data[i].g = rgb_data_in[i].g;
        itf_LUT_conversion.pt_calibration_data[i].b = rgb_data_in[i].b;
    }

    PARA_SKIN_PROTECT tSCP = {};
    memcpy(&tSCP, pSCP, sizeof(PARA_SKIN_PROTECT));

    //itf_LUT_conversion.para_conversion.skin_color_pattern_num = tSCP.skin_color_pattern_num;
    itf_LUT_conversion.para_skin = tSCP;
    //memcpy(itf_LUT_conversion.para_skin, &tSCP, sizeof(PARA_SKIN_PROTECT));
    /*
    //=========================================================================//
    {
        CString strMsg;
        strMsg.Format(_T("tSCP.skin_color_pattern_num[%d]"), itf_LUT_conversion.para_conversion.skin_color_pattern_num);
        OutputDebugString(strMsg);

        for (int i = 0; i < itf_LUT_conversion.para_conversion.skin_color_pattern_num; i++)
        {
            CString _strMsg;
            _strMsg.Format(_T("%d %d %d"), itf_LUT_conversion.pt_skin_color[i].R, itf_LUT_conversion.pt_skin_color[i].G, itf_LUT_conversion.pt_skin_color[i].B);
            OutputDebugString(_strMsg);
        }
    }*/
    //=========================================================================//

    //load_external_hsv_tuning_info("D:\\hsv_tuning_info.txt", itf_LUT_conversion.pt_hsv_element, &itf_LUT_conversion.para_conversion);
    //load_external_calibration_data("D:\\rgb_calibration_data.txt", itf_LUT_conversion.pt_calibration_data, &itf_LUT_conversion.para_conversion);

    HSV_RGB_LUT_Conversion(&itf_LUT_conversion);

    RGB_LUT rgb_data_out;
    for (int i = 0; i < (itf_LUT_conversion.para_conversion.rgb_lut_lvl * itf_LUT_conversion.para_conversion.rgb_lut_lvl * itf_LUT_conversion.para_conversion.rgb_lut_lvl); i++)
    {
        rgb_data_out.b[i] = Get8BitRValue(itf_LUT_conversion.pt_rgb_lut[i]);
        rgb_data_out.g[i] = Get8BitGValue(itf_LUT_conversion.pt_rgb_lut[i]);
        rgb_data_out.r[i] = Get8BitBValue(itf_LUT_conversion.pt_rgb_lut[i]);
        //DWORD x = rgb_data_out.r[i]*81 + rgb_data_out.g[i]*9 + rgb_data_out.b[i];
        //CString strOut;
        //strOut.Format(_T("%d : %d %d %d"), itf_LUT_conversion.pt_rgb_lut[i], rgb_data_out.r[i], rgb_data_out.g[i], rgb_data_out.b[i]);
        //OutputDebugString(strOut);
    }
    memcpy(pLut, &rgb_data_out, sizeof(RGB_LUT));

    // write_rgb_3d_lut("D:\\hsv_tuning_rgb_3d_lut_dll_test.txt", itf_LUT_conversion.pt_rgb_lut, &itf_LUT_conversion.para_conversion);
    HSV_RGB_LUT_mem_free(&itf_LUT_conversion);
    //OutputDebugString(_T("ConvertHsvRgbLut End"));
}

void CHsvRgbLutConvert::ConvertHsvRgbLutN6PRO(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut)
{
	//OutputDebugString(_T("ConvertHsvRgbLut Start"));

	FLAG_MERGE tFlag = { 0 };
	memcpy(&tFlag, pFlag, sizeof(FLAG_MERGE));

	INTERFACE_HSV_RGB_LUT_CONV_T itf_LUT_conversion;

	itf_LUT_conversion.para_conversion.hue_num = 32;
	itf_LUT_conversion.para_conversion.sat_num = 8;
	itf_LUT_conversion.para_conversion.lum_num = 4;
	itf_LUT_conversion.para_conversion.rgb_lut_lvl = 17;
	itf_LUT_conversion.para_conversion.rgb_lut_bit_depth = 10;
	itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl = 17;

	//=========================================================================//
	{
		CString strMsg;
		strMsg.Format(_T("flag_merge_calibration[%d], flag_merge_hsv_tuning[%d], flag_merge_skin_protection[%d]"),
			tFlag.flag_merge_calibration, tFlag.flag_merge_hsv_tuning, tFlag.flag_merge_skin_protection);
		OutputDebugString(strMsg);
	}
	//=========================================================================//

	itf_LUT_conversion.para_conversion.flag_merge_calibration = tFlag.flag_merge_calibration;
	itf_LUT_conversion.para_conversion.flag_merge_hsv_tuning = tFlag.flag_merge_hsv_tuning;
	itf_LUT_conversion.para_conversion.flag_merge_skin_protection = tFlag.flag_merge_skin_protection;

	HSV_RGB_LUT_mem_init(&itf_LUT_conversion);

	DATA_HSV_ELEMENT_T hsv_data_in[1024];
	memcpy(hsv_data_in, pHSV, sizeof(DATA_HSV_ELEMENT_T)* 1024);
	for (int i = 0; i < (itf_LUT_conversion.para_conversion.hue_num*itf_LUT_conversion.para_conversion.sat_num*itf_LUT_conversion.para_conversion.lum_num); i++)
	{

		itf_LUT_conversion.pt_hsv_element[i].hue_idx = hsv_data_in[i].hue_idx;
		itf_LUT_conversion.pt_hsv_element[i].sat_idx = hsv_data_in[i].sat_idx;
		itf_LUT_conversion.pt_hsv_element[i].lum_idx = hsv_data_in[i].lum_idx;
		itf_LUT_conversion.pt_hsv_element[i].hue_offset = hsv_data_in[i].hue_offset;
		itf_LUT_conversion.pt_hsv_element[i].sat = hsv_data_in[i].sat * (hsv_data_in[i].sat_idx + 1) * 0.125;
		itf_LUT_conversion.pt_hsv_element[i].luma = hsv_data_in[i].luma;
		itf_LUT_conversion.pt_hsv_element[i].sat_composated = hsv_data_in[i].sat_composated;
	}

	DATA_RGB_NORMAL_T rgb_data_in[4913];
	memcpy(rgb_data_in, pCali, sizeof(DATA_RGB_NORMAL_T)* 4913);
	for (int i = 0; i < (itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl*itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl*itf_LUT_conversion.para_conversion.rgb_calibration_data_lvl); i++)
	{
		itf_LUT_conversion.pt_calibration_data[i].r = rgb_data_in[i].r;
		itf_LUT_conversion.pt_calibration_data[i].g = rgb_data_in[i].g;
		itf_LUT_conversion.pt_calibration_data[i].b = rgb_data_in[i].b;
	}
    PARA_SKIN_PROTECT tSCP = { 0 };
    memcpy(&tSCP, pSCP, sizeof(PARA_SKIN_PROTECT));

    //itf_LUT_conversion.para_conversion.skin_color_pattern_num = tSCP.skin_color_pattern_num;
    itf_LUT_conversion.para_skin = tSCP;
	/*SKIN_COLOR tSCP = {0};
	memcpy(&tSCP, pSCP, sizeof(SKIN_COLOR));

	itf_LUT_conversion.para_conversion.skin_color_pattern_num = tSCP.skin_color_pattern_num;
	memcpy(itf_LUT_conversion.pt_skin_color, tSCP.pt_skin_color, sizeof(itf_LUT_conversion.pt_skin_color));

	//=========================================================================//
	{
		CString strMsg;
		strMsg.Format(_T("tSCP.skin_color_pattern_num[%d]"), itf_LUT_conversion.para_conversion.skin_color_pattern_num);
		OutputDebugString(strMsg);

		for (int i = 0; i < itf_LUT_conversion.para_conversion.skin_color_pattern_num; i++)
		{
			CString _strMsg;
			_strMsg.Format(_T("%d %d %d"), itf_LUT_conversion.pt_skin_color[i].R, itf_LUT_conversion.pt_skin_color[i].G, itf_LUT_conversion.pt_skin_color[i].B);
			OutputDebugString(_strMsg);
		}
	}*/
	//=========================================================================//

	//load_external_hsv_tuning_info("D:\\hsv_tuning_info.txt", itf_LUT_conversion.pt_hsv_element, &itf_LUT_conversion.para_conversion);
	//load_external_calibration_data("D:\\rgb_calibration_data.txt", itf_LUT_conversion.pt_calibration_data, &itf_LUT_conversion.para_conversion);

	HSV_RGB_LUT_Conversion(&itf_LUT_conversion);

	RGB_LUT_N6PRO rgb_data_out;
	for (int i = 0; i < (itf_LUT_conversion.para_conversion.rgb_lut_lvl*itf_LUT_conversion.para_conversion.rgb_lut_lvl*itf_LUT_conversion.para_conversion.rgb_lut_lvl); i++)
	{
		rgb_data_out.b[i] = Get10BitRValue(itf_LUT_conversion.pt_rgb_lut[i]);
		rgb_data_out.g[i] = Get10BitGValue(itf_LUT_conversion.pt_rgb_lut[i]);
		rgb_data_out.r[i] = Get10BitBValue(itf_LUT_conversion.pt_rgb_lut[i]);
		DWORD x = rgb_data_out.r[i]*81 + rgb_data_out.g[i]*9 + rgb_data_out.b[i];
		CString strOut;
		strOut.Format(_T("%d : %d %d %d"), itf_LUT_conversion.pt_rgb_lut[i], rgb_data_out.r[i], rgb_data_out.g[i], rgb_data_out.b[i]);
		OutputDebugString(strOut);
	}
	memcpy(pLut, &rgb_data_out, sizeof(RGB_LUT_N6PRO));

	write_rgb_3d_lut("D:\\hsv_tuning_rgb_3d_lut_dll_test.txt", itf_LUT_conversion.pt_rgb_lut, &itf_LUT_conversion.para_conversion);
	HSV_RGB_LUT_mem_free(&itf_LUT_conversion);
	//OutputDebugString(_T("ConvertHsvRgbLut End"));
}


