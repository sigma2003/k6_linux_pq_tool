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
#include "GammaFitting.h"
#include <math.h>
#define  MAX_GRAY_POINT_NUMBER (256)
#define  MAX_HSV_POINT_NUMBER (360)
#define CLIP3(X ,MIN ,MAX) (X)=(X)<(MIN)?(MIN):(X)>(MAX)?(MAX):(X)

CGammaFitting::CGammaFitting(void)
{
}

CGammaFitting::~CGammaFitting(void)
{
}

double CGammaFitting::ConvertGammaLine(LPBYTE lpBuf, DWORD dwLen, DATA_OUT &data_out)
{
    int nCount = dwLen/sizeof(GAMMA_TEST_DATA);
    DATA_IN data_in;
    int data_num_in ;
    int data_num_out ;
    data_num_in = nCount;
    data_num_out = MAX_GRAY_POINT_NUMBER;
    int i = 0;
    int j = 0;
    float fMaxLv = 0.0;
    float fMinLv = 0.0;
    double dGamma = -1;
    CString strOut;
    do 
    {
        data_in.rgb_sample_in        = (int (*)[COMPONENT])malloc(data_num_in*sizeof(int)*COMPONENT);
        data_in.rgb_sample_off_in    = (float (*)[COMPONENT])malloc(data_num_in*sizeof(float)*COMPONENT);
        data_in.rgb_in               = (int (*)[COMPONENT])malloc(data_num_out*sizeof(int)*COMPONENT);
        data_out.rgb_off_out         = (float (*)[COMPONENT])malloc(data_num_out*sizeof(float)*COMPONENT);
        if (NULL == data_in.rgb_sample_in || NULL == data_in.rgb_sample_off_in || NULL == data_in.rgb_in || NULL == data_out.rgb_off_out)
        {
            break;
        }
        //计算 min max
        for (i=0; i<nCount; ++i)
        {
            GAMMA_TEST_DATA* pGammaData = (GAMMA_TEST_DATA*)(lpBuf + i*sizeof(GAMMA_TEST_DATA));
            int nX = (int) pGammaData->fPointX;
            float fLv = pGammaData->fLv;
            data_in.rgb_sample_in[i][0] = data_in.rgb_sample_in[i][1] = data_in.rgb_sample_in[i][2] = nX;
            fMinLv = min(fMinLv,fLv);
            fMaxLv = max(fMaxLv,fLv);
        }
        if (fMaxLv - fMinLv == 0.0)
        {
            break;
        }
        //归一化
        for (i=0; i<nCount; ++i)
        {
            GAMMA_TEST_DATA* pGammaData = (GAMMA_TEST_DATA*)(lpBuf + i*sizeof(GAMMA_TEST_DATA));
            float fLv = pGammaData->fLv;
            data_in.rgb_sample_off_in[i][0] = data_in.rgb_sample_off_in[i][1] = data_in.rgb_sample_off_in[i][2] = (fLv -fMinLv)/(fMaxLv-fMinLv);
        }

        //计算gamma
        double dTotalGamma = 0.0;
        for( i = 1; i <nCount -1; ++i )
        {
            double dTmpGamma = 0.0;
            GAMMA_TEST_DATA* pGammaData = (GAMMA_TEST_DATA*)(lpBuf + i*sizeof(GAMMA_TEST_DATA));
            dTmpGamma = log((double)data_in.rgb_sample_off_in[i][0])/log( (double)i/(nCount) );
            dTotalGamma += dTmpGamma;
        }
        dGamma = dTotalGamma/(nCount-2);

        //拟合gamma
        for ( i =0; i< MAX_GRAY_POINT_NUMBER; ++i)
        {
            data_in.rgb_in[i][0] =  data_in.rgb_in[i][1] =  data_in.rgb_in[i][2] = i;
        }

        for(i=0 ; i < data_num_in; i++)
        {
            for(j=0 ; j< COMPONENT; j++)
            {
                data_in.rgb_sample_off_in[i][j] *= 1000;
            }
        }

        cubic_spline_interplation_monotone_data(data_num_in, data_num_out, &data_in, &data_out);

        for(i=0 ; i < data_num_out; i++)
        {
            for(j=0 ; j< COMPONENT; j++)
            {
                CLIP3(data_out.rgb_off_out[i][j] , 0 , 1000);
                data_out.rgb_off_out[i][j] /= 1000;
            }
        }

    } while (0);

    if(data_in.rgb_sample_in)
    {
        free(data_in.rgb_sample_in);
    }
    if(data_in.rgb_sample_off_in)
    {
        free(data_in.rgb_sample_off_in);
    }
    if(data_in.rgb_in)
    {
        free(data_in.rgb_in);
    }

    //log
    return dGamma;

}

void CGammaFitting::Test(DATA_OUT &data_out,BOOL bGammaLine /*= TRUE*/)
{
	DATA_IN data_in;
	int data_num_in ;
	int data_num_out ;
	int i , j;

	// initial inputs
	data_num_in = 5;
	data_num_out = 257;

	data_in.rgb_sample_in        = (int (*)[COMPONENT])malloc(data_num_in*sizeof(int)*COMPONENT);
	data_in.rgb_sample_off_in    = (float (*)[COMPONENT])malloc(data_num_in*sizeof(float)*COMPONENT);
	data_in.rgb_in               = (int (*)[COMPONENT])malloc(data_num_out*sizeof(int)*COMPONENT);
	data_out.rgb_off_out         = (float (*)[COMPONENT])malloc(data_num_out*sizeof(float)*COMPONENT);

	data_in.rgb_sample_in[0][0] =  data_in.rgb_sample_in[0][1] =  data_in.rgb_sample_in[0][2] = 0;  
	data_in.rgb_sample_in[1][0] =  data_in.rgb_sample_in[1][1] =  data_in.rgb_sample_in[1][2] = 32;
	data_in.rgb_sample_in[2][0] =  data_in.rgb_sample_in[2][1] =  data_in.rgb_sample_in[2][2] = 128;
	data_in.rgb_sample_in[3][0] =  data_in.rgb_sample_in[3][1] =  data_in.rgb_sample_in[3][2] = 192;
	data_in.rgb_sample_in[4][0] =  data_in.rgb_sample_in[4][1] =  data_in.rgb_sample_in[4][2] = 256;

	data_in.rgb_sample_off_in[0][0] = 0.000;
	data_in.rgb_sample_off_in[0][1] = 0.000;
	data_in.rgb_sample_off_in[0][2] = 0.000;
	data_in.rgb_sample_off_in[1][0] = 0.001;
	data_in.rgb_sample_off_in[1][1] = 0.001;
	data_in.rgb_sample_off_in[1][2] = 0.001;
	data_in.rgb_sample_off_in[2][0] = 0.218;
	data_in.rgb_sample_off_in[2][1] = 0.218;
	data_in.rgb_sample_off_in[2][2] = 0.218;
	data_in.rgb_sample_off_in[3][0] = 0.531;
	data_in.rgb_sample_off_in[3][1] = 0.531;
	data_in.rgb_sample_off_in[3][2] = 0.531;
	data_in.rgb_sample_off_in[4][0] = 1;
	data_in.rgb_sample_off_in[4][1] = 1;
	data_in.rgb_sample_off_in[4][2] = 1;

	for ( i =0; i<=256; ++i)
	{
		data_in.rgb_in[i][0] =  data_in.rgb_in[i][1] =  data_in.rgb_in[i][2] = i;
	}

	if (bGammaLine)
	{
		
		for(i=0 ; i < data_num_in; i++)
		{
			for(j=0 ; j< COMPONENT; j++)
			{
				data_in.rgb_sample_off_in[i][j] *= 1000;
			}
		}
		
	}
	cubic_spline_interplation_monotone_data(data_num_in, data_num_out,&data_in, &data_out);

	if (bGammaLine)
	{
		for(i=0 ; i < data_num_out; i++)
		{
			for(j=0 ; j< COMPONENT; j++)
			{
				CLIP3(data_out.rgb_off_out[i][j] , 0 , 1000);
				data_out.rgb_off_out[i][j] /= 1000;
			}
		}
	}

	if(!bGammaLine)
	{
		for(i=0 ; i < data_num_out; i++)
		{
			for(j=0 ; j< COMPONENT; j++)
			{
				CLIP3(data_out.rgb_off_out[i][j] , 0 , 1024); 
				data_out.rgb_off_out[i][j] = (int)(data_out.rgb_off_out[i][j] + 0.5);
			}
		}
	}
	free(data_in.rgb_sample_in);
	free(data_in.rgb_sample_off_in);
	free(data_in.rgb_in);

}

BOOL CGammaFitting::ConvertLutLine(LPBYTE lpBuf, DWORD dwLen, DATA_OUT &data_out)
{
	BOOL bRet = FALSE;
    DATA_IN data_in = {0};
    do 
	{
        int nCount       = dwLen/(sizeof(float)*2);
        int data_num_in  = nCount;
        int data_num_out = MAX_GRAY_POINT_NUMBER;

        data_in.rgb_sample_in        = (int   (*)[COMPONENT])malloc(data_num_in*sizeof(int)*COMPONENT);
		data_in.rgb_sample_off_in    = (float (*)[COMPONENT])malloc(data_num_in*sizeof(float)*COMPONENT);
		data_in.rgb_in               = (int   (*)[COMPONENT])malloc(data_num_out*sizeof(int)*COMPONENT);
		data_out.rgb_off_out         = (float (*)[COMPONENT])malloc(data_num_out*sizeof(float)*COMPONENT);
		if (NULL == data_in.rgb_sample_in || NULL == data_in.rgb_sample_off_in || NULL == data_in.rgb_in || NULL == data_out.rgb_off_out)
		{
			break;
		}

        // cubic_spline_interplation_monotone_data 0 and 255 and others
        int nSampleIndex = 0;
        //data_in.rgb_sample_in[nSampleIndex][0] = nSampleIndex;
        //data_in.rgb_sample_in[nSampleIndex][1] = nSampleIndex;
        //data_in.rgb_sample_in[nSampleIndex][2] = nSampleIndex;
        //data_in.rgb_sample_off_in[nSampleIndex][0] = 0;
        //data_in.rgb_sample_off_in[nSampleIndex][1] = 0;
        //data_in.rgb_sample_off_in[nSampleIndex][2] = 0;
        //nSampleIndex++;

        BOOL b255Exists = FALSE;
		for (int i = 0; i < nCount; i++, nSampleIndex++)
		{
			int nX = (int) (*(float*)(lpBuf + i*sizeof(float)*2));
            //if (nX == 255)
            //    b255Exists = TRUE;

			data_in.rgb_sample_in[nSampleIndex][0] = nX;
            data_in.rgb_sample_in[nSampleIndex][1] = nX;
            data_in.rgb_sample_in[nSampleIndex][2] = nX;

            data_in.rgb_sample_off_in[nSampleIndex][0] = *(float*)(lpBuf + i*sizeof(float)*2 + 4);
            data_in.rgb_sample_off_in[nSampleIndex][1] = *(float*)(lpBuf + i*sizeof(float)*2 + 4);
            data_in.rgb_sample_off_in[nSampleIndex][2] = *(float*)(lpBuf + i*sizeof(float)*2 + 4);
            
            // TRACE(_T("ConvertLutLine rgb_sample_in = %d, rgb_sample_off_in = %f\n"), nX, *(float*)(lpBuf + i*sizeof(float)*2+4));
		}

        //if (!b255Exists)
        //{
        //    data_in.rgb_sample_in[nSampleIndex][0] = 255;
        //    data_in.rgb_sample_in[nSampleIndex][1] = 255;
        //    data_in.rgb_sample_in[nSampleIndex][2] = 255;

        //    data_in.rgb_sample_off_in[nSampleIndex][0] = 1023;
        //    data_in.rgb_sample_off_in[nSampleIndex][1] = 1023;
        //    data_in.rgb_sample_off_in[nSampleIndex][2] = 1023;
        //}
        

		// 拟合gamma
		for (int i = 0; i < MAX_GRAY_POINT_NUMBER; i++)
		{
			data_in.rgb_in[i][0] =  data_in.rgb_in[i][1] =  data_in.rgb_in[i][2] = i;
		}

		cubic_spline_interplation_monotone_data(data_num_in, data_num_out, &data_in, &data_out);

		for(int i = 0; i < data_num_out; i++)
		{

            //TRACE(_T("%f\t%f\t%f\n"), data_out.rgb_off_out[i][0], data_out.rgb_off_out[i][1], data_out.rgb_off_out[i][2]);

			for(int j = 0 ; j< COMPONENT; j++)
			{
				CLIP3(data_out.rgb_off_out[i][j] , 0 , 1023);  
				data_out.rgb_off_out[i][j] = (int)(data_out.rgb_off_out[i][j] + 0.5);
			}
		}
		bRet = TRUE;

	}while(0);


	if (data_in.rgb_sample_in)
	{
		free(data_in.rgb_sample_in);
	}
	if (data_in.rgb_sample_off_in)
	{
		free(data_in.rgb_sample_off_in);
	}
	if(data_in.rgb_in)
	{
		free(data_in.rgb_in);
	}

	if (!bRet && data_out.rgb_off_out)
	{
		free(data_out.rgb_off_out);
	}
	return bRet;
}


BOOL CGammaFitting::ConvertLutLine(LUT_TEST_DATA* ppLutData, DWORD dwCount, DATA_OUT &data_out)
{
	BOOL bRet = FALSE;
	DATA_IN data_in;
	int data_num_in ;
	int data_num_out ;
	data_num_in = dwCount+2;
	data_num_out = MAX_GRAY_POINT_NUMBER;

	int i = 0;
	do 
	{
		data_in.rgb_sample_in        = (int (*)[COMPONENT])malloc(data_num_in*sizeof(int)*COMPONENT);
		data_in.rgb_sample_off_in    = (float (*)[COMPONENT])malloc(data_num_in*sizeof(float)*COMPONENT);
		data_in.rgb_in               = (int (*)[COMPONENT])malloc(data_num_out*sizeof(int)*COMPONENT);
		data_out.rgb_off_out         = (float (*)[COMPONENT])malloc(data_num_out*sizeof(float)*COMPONENT);
		if (NULL == data_in.rgb_sample_in || NULL == data_in.rgb_sample_off_in || NULL == data_in.rgb_in || NULL == data_out.rgb_off_out)
		{
			break;
		}

        // cubic_spline_interplation_monotone_data 0 and 255 and others
        CString strLog;
        int nSampleIndex = 0;
        data_in.rgb_sample_in[nSampleIndex][0] = nSampleIndex;
        data_in.rgb_sample_in[nSampleIndex][1] = nSampleIndex;
        data_in.rgb_sample_in[nSampleIndex][2] = nSampleIndex;
        data_in.rgb_sample_off_in[nSampleIndex][0] = 0;
        data_in.rgb_sample_off_in[nSampleIndex][1] = 0;
        data_in.rgb_sample_off_in[nSampleIndex][2] = 0;
        nSampleIndex++;

        BOOL b255Exists = FALSE;
        for (i=0; i<dwCount; ++i, nSampleIndex++)
		{
			LUT_TEST_DATA* pItem = ppLutData + i;
			int nX = (int) (pItem->fPointX);
            if (nX == 255)
                b255Exists = TRUE;
			data_in.rgb_sample_in[nSampleIndex][0] = nX;
            data_in.rgb_sample_in[nSampleIndex][1] = nX;
            data_in.rgb_sample_in[nSampleIndex][2] = nX;

			data_in.rgb_sample_off_in[nSampleIndex][0] = pItem->fRed;
			data_in.rgb_sample_off_in[nSampleIndex][1] = pItem->fGreen;
			data_in.rgb_sample_off_in[nSampleIndex][2] = pItem->fBlue;
		}

        if (!b255Exists)
        {
            data_in.rgb_sample_in[nSampleIndex][0] = 255;
            data_in.rgb_sample_in[nSampleIndex][1] = 255;
            data_in.rgb_sample_in[nSampleIndex][2] = 255;
            data_in.rgb_sample_off_in[nSampleIndex][0] = 1023;
            data_in.rgb_sample_off_in[nSampleIndex][1] = 1023;
            data_in.rgb_sample_off_in[nSampleIndex][2] = 1023;
        }
        

		//拟合gamma
		for ( i =0; i<MAX_GRAY_POINT_NUMBER; ++i)
		{
			data_in.rgb_in[i][0] =  data_in.rgb_in[i][1] =  data_in.rgb_in[i][2] = i;
		}

		cubic_spline_interplation_monotone_data(data_num_in, data_num_out,&data_in, &data_out);

		for(i=0 ; i < data_num_out; i++)
		{
			for(int j=0 ; j< COMPONENT; j++)
			{
				CLIP3(data_out.rgb_off_out[i][j] , 0 , 1024);  
				data_out.rgb_off_out[i][j] = (int)(data_out.rgb_off_out[i][j] + 0.5);
			}
		}
		bRet = TRUE;
	}while(0);


	if(data_in.rgb_sample_in)
	{
		free(data_in.rgb_sample_in);
	}
	if(data_in.rgb_sample_off_in)
	{
		free(data_in.rgb_sample_off_in);
	}
	if(data_in.rgb_in)
	{
		free(data_in.rgb_in);
	}

	if (!bRet && data_out.rgb_off_out)
	{
		free(data_out.rgb_off_out);
	}
	return bRet;
}

int CGammaFitting::GetRightHue(int nHue, int nIndex)
{
    int nRet = nHue;
    int nItemHue = nHue - nIndex;
    if(nItemHue < -30)
    {
        nRet = nHue + 360;
    }
    else if(nItemHue > 30)
    {
        nRet = nHue - 360;
    }

    return nRet;
}

BOOL CGammaFitting::ConvertHSVLine(LPBYTE lpBuf,DWORD dwLen,DATA_OUT &data_out,int nMax)
{
	BOOL bRet = FALSE;
	int nCount = dwLen/(sizeof(float)*2);
	DATA_IN data_in;
	int data_num_in ;
	int data_num_out ;
	data_num_in = nCount;
	data_num_out = MAX_HSV_POINT_NUMBER+1;

	int i = 0;
	do 
	{
		data_in.rgb_sample_in        = (int (*)[COMPONENT])malloc(data_num_in*sizeof(int)*COMPONENT);
		data_in.rgb_sample_off_in    = (float (*)[COMPONENT])malloc(data_num_in*sizeof(float)*COMPONENT);
		data_in.rgb_in               = (int (*)[COMPONENT])malloc(data_num_out*sizeof(int)*COMPONENT);
		data_out.rgb_off_out         = (float (*)[COMPONENT])malloc(data_num_out*sizeof(float)*COMPONENT);
		if (NULL == data_in.rgb_sample_in || NULL == data_in.rgb_sample_off_in || NULL == data_in.rgb_in || NULL == data_out.rgb_off_out)
		{
			break;
		}

		for (i=0; i<nCount; ++i)
		{
			int nX = (int) (*(float*)(lpBuf + i*sizeof(float)*2));
			data_in.rgb_sample_in[i][0] = data_in.rgb_sample_in[i][1] = data_in.rgb_sample_in[i][2] = nX;
		}
		for (i=0; i<nCount; ++i)
		{
			data_in.rgb_sample_off_in[i][0] = data_in.rgb_sample_off_in[i][1] = data_in.rgb_sample_off_in[i][2] = *(float*)(lpBuf + i*sizeof(float)*2+4);
		}

		for ( i =0; i<=MAX_HSV_POINT_NUMBER; ++i)
		{
			data_in.rgb_in[i][0] =  data_in.rgb_in[i][1] =  data_in.rgb_in[i][2] = i;
		}

		cubic_spline_interplation_circular_data(data_num_in, data_num_out,&data_in, &data_out);

		for(i=0 ; i < data_num_out; i++)
		{
			for(int j=0 ; j< COMPONENT; j++)
			{
				CLIP3(data_out.rgb_off_out[i][j] , 0 , nMax);  
				data_out.rgb_off_out[i][j] = (int)(data_out.rgb_off_out[i][j] + 0.5);
			}
		}
		bRet = TRUE;
	}while(0);


	if(data_in.rgb_sample_in)
	{
		free(data_in.rgb_sample_in);
	}
	if(data_in.rgb_sample_off_in)
	{
		free(data_in.rgb_sample_off_in);
	}
	if(data_in.rgb_in)
	{
		free(data_in.rgb_in);
	}

	if (!bRet && data_out.rgb_off_out)
	{
		free(data_out.rgb_off_out);
	}
	return bRet;
}