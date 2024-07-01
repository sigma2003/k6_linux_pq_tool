
/*
*SPDX-FileContributor:  StructDefine
*/
#ifndef GLOBAL_STRUCT
#define GLOBAL_STRUCT

// Color
typedef struct _COLOR_RGB_TAG
{
	double dR;
	double dG;
	double dB;
} COLORRGB, *LPCOLORRGB;

// XYZ
typedef struct _COLOR_CIE_TAG
{
	double dX;
	double dY;
	double dZ;
} COLORCIE, *LPCOLORCIE;

// Chromaticity
typedef struct _CHROMATICITY_TAG
{
	double dx;
	double dy;
	double dY;
	long lT;
} CHROMATICITY, *LPCHROMATICITY;

// YCC
typedef struct _COLOR_YUV_TAG
{
	double dY;
	double dU;
	double dV;
} COLORYUV, *LPCOLORYUV;


typedef struct _COLOR_YUV_PT_TAG
{
	//	double dY;
	//	double dU;
	//	double dV;
	COLORYUV crYUV;
	UINT nx;
	UINT ny;
	UINT nVDIMode;
	UINT nFrame;
	BOOL bMMC;
} COLORYUVPT, *LPCOLORYUVPT;

typedef struct _TEST_TAG
{
	int dY;
	int dU;
	int dV;
} TEST, *LPTEST;

typedef struct _COLOR_RGB_REG_TAG
{
	int gammaBit;
	COLORRGB crRGB[1024];
} COLORRGBREG;
// Point of type double


typedef struct _YUV_TRIPLE
{
	UINT Y,U,V;
} YUV_TRIPLE;


// Memory DC
typedef struct _MEM_DC
{
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
} MEMDC;

typedef struct _PIC_BASE
{
	double Brit;
	double Xast;
	double Shap;
	double Colr;
	double Tint;
	double Tone;
	double Gama;
	double Blex;
	double Wlex;
} PIC_BASE, *LPPCI_BASE;

typedef struct _CT_BASE
{
	double Rgain;
	double Ggain;
	double Bgain;
	double Roffset;
	double Goffset;
	double Boffset;
	double GammaTable;
} CT_BASE, *LPCT_BASE;

typedef struct _RC_BASE
{
	double RC0;
	double RC1;
	double RC2;
	double RC3;
	double RC4;
	double RC5;
} RC_BASE, *LPRC_BASE;

typedef struct _SVD_BASE
{
	double Brit;
	double Xast;
	double Satu;
	double Hue;
	double PriCti;
	double SecCti;
	double Lti;
	double Ldly;
	double Filter;
	double Comb3D;
	double Hp;
	double Vp;
} SVD_BASE, *LPSVD_BASE;

typedef struct _OVERSCAN_BASE
{
	double Hos;
	double Vos;
	double Hpos;
	double Vpos;
} OVERSCAN_BASE, *LPOVERSCAN_BASE;

typedef struct _SVD_MODE
{
	SVD_BASE Ntsc, Ntsc_443, Pal_IBGDH, Pal_M, Pal_CN, Pal_60, Secam;
} SVD_MODE, *LPSVD_MODE;

typedef struct _SRC_BASE
{
	PIC_BASE Vivid, StdPic, Movie, UserPIC, StdPic480i, StdPic480p, StdPic576i, StdPic576p, StdPic720p, StdPic1035i, StdPic1080i, StdPic1080p30, StdPic1080p;
	CT_BASE Warm, StdCT, Cool, UserCT, StdCT480i, StdCT480p, StdCT576i, StdCT576p, StdCT720p, StdCT1035i, StdCT1080i, StdCT1080p30, StdCT1080p;
	RC_BASE RegionColor;
	double DynXast;
	OVERSCAN_BASE OverScan;
	SVD_MODE SVD;
} SRC_BASE, *LPSRC_BASE;

typedef struct _MENU_SET
{
	SRC_BASE ATV, DTV, AV, SV, COMP, HDMI, PC, DVI;
} MENU_SET, *LPMENU_SET;

typedef struct _LUT_PT
{
	int nx_Cb;
	int ny_Cr;
	int nz_Y;
} LUT_PT;

typedef struct _LUT_PT_STR
{
	BYTE byCbStr:2;
	BYTE byCbType:1;
	BYTE byCbEn:1;
	BYTE byCrStr:2;
	BYTE byCrType:1;
	BYTE byCrEn:1;
	BYTE byYStr:2;
	BYTE byYType:1;
	BYTE byYEn:1;
	BYTE byReserved:4;
} LUT_PT_STR;

typedef struct _RGB_INT
{
	int nR;
	int nG;
	int nB;
} RGB_INT;

typedef struct _LUT_PT_BOX
{
	LUT_PT pt000;
	LUT_PT pt100;
	LUT_PT pt010;
	LUT_PT pt001;
	LUT_PT pt110;
	LUT_PT pt101;
	LUT_PT pt011;
	LUT_PT pt111;
} LUT_PT_BOX;

typedef struct _INI_KEY
{
	TCHAR szKeyName[MAX_PATH];
	TCHAR szValue[MAX_PATH];
} INI_KEY;

typedef struct _INI_APP
{
	TCHAR szAppName[MAX_PATH];
	CPtrList pKeyList;
} INI_APP;

typedef struct _INI_FILE
{
	TCHAR szFileName[MAX_PATH];
	CPtrList pAppList;
} INI_FILE;

typedef struct _HUE
{
	int nSin;
	int nCos;
} HUE, *LPHUE;

typedef struct _INT_12
{
	int nValue:12;
}INT_12;

typedef struct _INT_14
{
	int nValue:14;
}INT_14;

typedef struct _ST_PQ_CMDSET_CLR_MATRIX
{
	int curMatrix[12]; // before contrast, brightness, ColorTemp, Hue, Sat, Ypp_en compensation
	int iMatrixC[3];
	int iContrast;
	int iBrightness;
	int iCTRGBGain[3]; // R:0, G:1, B:2
	int iCTRGBBias[3]; // R:0, G:1, B:2
	int iHue;
	int iSaturation;
}ST_PQ_CMDSET_CLR_MATRIX;

typedef struct _ST_PQ_CMDSET_CLR_MATRIX_EX
{
	int curMatrix[12]; // before contrast, brightness, ColorTemp, Hue, Sat, Ypp_en compensation
	int iMatrixC[3];
	int iContrast;
	int iBrightness;
	int iCTRGBGain[3]; // R:0, G:1, B:2
	int iCTRGBBias[3]; // R:0, G:1, B:2
	int iHue;
	int iSaturation;
	int iOSDGainBit;
	int iOSDBiasBit;
}ST_PQ_CMDSET_CLR_MATRIX_EX;

typedef struct _ST_SWDC_Param
{
	BYTE  ucSWDC_En;
	BYTE ucSWDC_Var_Cond_En;
	WORD wSWDC_Ratio[6];
	WORD wSWDC_Factor[5];
	WORD wSWDC_Alpha;
	WORD wSWDC_Static_Alpha[4];
	WORD wSWDC_YLevel;
	WORD wSWDC_CLevel;

}ST_SWDC_Param;

typedef struct _ST_SWDC_Slpoe
{
	//WORD SWDC_HistSlop[36][16];
	BYTE SWDC_HistSlop[36][16];

}ST_SWDC_Slope;

typedef struct _ST_SWDC_Chroma
{
	//WORD SWDC_HistChroma[36][16];
	BYTE SWDC_HistChroma[36][16];

}ST_SWDC_Chroma;

typedef struct _ST_SWDC_Info
{
	UINT32 ulHistCaseCur;
}ST_SWDC_Info;

#endif