// CMnrDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
//#include "afxdialogex.h"
#include "CMnrDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
#include "NoiseReductionDlg.h"
using namespace pugi;
int getKValue(int x0, int x1, int y0, int y1,int index) {
	if ((x1 - x0 )!= 0) {
		if (index >= 0 && index < 2) {
			return (((y1 - y0)) * 128) / (x1 - x0);
		}
		else {
			return (((y1 - y0)) * 256) / (x1 - x0);
		}

	}else {
        return 0;
	}
}
// CMnrDlg 对话框
extern CFrmConnect* g_CFrmConnect;
IMPLEMENT_DYNAMIC(CMnrDlg, CDialog)

extern CNoiseReductionDlg* g_pNoiseReduction; //NR_TAB_SEL_NR
CMnrDlg::CMnrDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_MNR, pParent)
{
	

	InitWinStrLutCtrlIds();
	// 声明变量
	m_nCurveType = 0;
	m_nCbIndex = 0;
	m_nCurCurveIndex = 0;
	// 逐个字段赋值
	m_structMNRCur.mnr_en = 1;
	m_structMNRCur.strength = 15;
	m_structMNRCur.demo_en = 0;
	m_structMNRCur.demo_mode = 1;
	m_structMNRCur.demo_pos = 360;
	m_structMNRCur.debug_mode_en = 0;
	m_structMNRCur.debug_mode = 0;
	m_structMNRCur.ls_str = 16;
	m_structMNRCur.exmt_range = 1;
	m_structMNRCur.det_range = 3;
	m_structMNRCur.ls_grad_ratio = 160;
	m_structMNRCur.flt_out_lmt = 32;

	// grad_s
	m_structMNRCur.grad_s.gain = 8;
	m_structMNRCur.grad_s.core = 32;

	// grad_l
	m_structMNRCur.grad_l.gain = 8;
	m_structMNRCur.grad_l.core = 120;

	// sg
	m_structMNRCur.sg.gain = 32;
	m_structMNRCur.sg.core = 0;

	// sg2idx
	m_structMNRCur.sg2idx.map_x[0] = 0;
	m_structMNRCur.sg2idx.map_x[1] = 4;
	m_structMNRCur.sg2idx.map_x[2] = 16;
	m_structMNRCur.sg2idx.map_x[3] = 37;
	m_structMNRCur.sg2idx.map_x[4] = 64;
	m_structMNRCur.sg2idx.map_k[0] = 64;
	m_structMNRCur.sg2idx.map_k[1] = 85;
	m_structMNRCur.sg2idx.map_k[2] = 128;
	m_structMNRCur.sg2idx.map_k[3] = 0;
	m_structMNRCur.sg2idx.map_y[0] = 0;
	m_structMNRCur.sg2idx.map_y[1] = 2;
	m_structMNRCur.sg2idx.map_y[2] = 10;
	m_structMNRCur.sg2idx.map_y[3] = 31;
	m_structMNRCur.sg2idx.map_y[4] = 31;
	m_structMNRCur.sg2idx.map_min = 0;
	m_structMNRCur.sg2idx.map_max = 31;

	// lg
	m_structMNRCur.lg.gain = 16;
	m_structMNRCur.lg.core = 0;

	// lg2idx
	m_structMNRCur.lg2idx.map_x[0] = 1;
	m_structMNRCur.lg2idx.map_x[1] = 4;
	m_structMNRCur.lg2idx.map_x[2] = 13;
	m_structMNRCur.lg2idx.map_x[3] = 26;
	m_structMNRCur.lg2idx.map_x[4] = 37;
	m_structMNRCur.lg2idx.map_k[0] = 43;
	m_structMNRCur.lg2idx.map_k[1] = 85;
	m_structMNRCur.lg2idx.map_k[2] = 128;
	m_structMNRCur.lg2idx.map_k[3] = 128;
	m_structMNRCur.lg2idx.map_y[0] = 0;
	m_structMNRCur.lg2idx.map_y[1] = 1;
	m_structMNRCur.lg2idx.map_y[2] = 7;
	m_structMNRCur.lg2idx.map_y[3] = 20;
	m_structMNRCur.lg2idx.map_y[4] = 31;
	m_structMNRCur.lg2idx.map_min = 0;
	m_structMNRCur.lg2idx.map_max = 31;

	// grad2wt
	m_structMNRCur.grad2wt.map_x[0] = 1;
	m_structMNRCur.grad2wt.map_x[1] = 17;
	m_structMNRCur.grad2wt.map_x[2] = 33;
	m_structMNRCur.grad2wt.map_x[3] = 49;
	m_structMNRCur.grad2wt.map_x[4] = 64;
	m_structMNRCur.grad2wt.map_k[0] = -256;
	m_structMNRCur.grad2wt.map_k[1] = -128;
	m_structMNRCur.grad2wt.map_k[2] = -64;
	m_structMNRCur.grad2wt.map_k[3] = -51;
	m_structMNRCur.grad2wt.map_y[0] = 31;
	m_structMNRCur.grad2wt.map_y[1] = 15;
	m_structMNRCur.grad2wt.map_y[2] = 7;
	m_structMNRCur.grad2wt.map_y[3] = 3;
	m_structMNRCur.grad2wt.map_y[4] = 0;
	m_structMNRCur.grad2wt.map_min = 0;
	m_structMNRCur.grad2wt.map_max = 31;

	// dir_str
	m_structMNRCur.dir_str.map_x[0] = 7;
	m_structMNRCur.dir_str.map_x[1] = 15;
	m_structMNRCur.dir_str.map_x[2] = 33;
	m_structMNRCur.dir_str.map_x[3] = 49;
	m_structMNRCur.dir_str.map_x[4] = 64;
	m_structMNRCur.dir_str.map_k[0] = 32;
	m_structMNRCur.dir_str.map_k[1] = 85;
	m_structMNRCur.dir_str.map_k[2] = 128;
	m_structMNRCur.dir_str.map_k[3] = 0;
	m_structMNRCur.dir_str.map_y[0] = 0;
	m_structMNRCur.dir_str.map_y[1] = 1;
	m_structMNRCur.dir_str.map_y[2] = 7;
	m_structMNRCur.dir_str.map_y[3] = 15;
	m_structMNRCur.dir_str.map_y[4] = 15;
	m_structMNRCur.dir_str.map_min = 0;
	m_structMNRCur.dir_str.map_max = 15;

	// LR参数
	m_structMNRCur.lr_en = 1;
	m_structMNRCur.lr_dstb_thd0 = 8;
	m_structMNRCur.lr_dstb_thd1 = 16;
	m_structMNRCur.lr_dstb_thd2 = 24;
	m_structMNRCur.lr_grad_core = 3;
	m_structMNRCur.lr_grad_thd0 = 7;
	m_structMNRCur.lr_grad_thd1 = 30;
	m_structMNRCur.lr_grad_thd2 = 40;
	m_structMNRCur.lr_sml_min0 = 0;
	m_structMNRCur.lr_sml_min1 = 1;
	m_structMNRCur.lr_sml_max0 = 15;
	m_structMNRCur.lr_grad_x_gain = 160;
	m_structMNRCur.lr_grad_y_gain = 128;

	// lr_map_lut
	m_structMNRCur.lr_map_lut[0] = 0;
	m_structMNRCur.lr_map_lut[1] = 1;
	m_structMNRCur.lr_map_lut[2] = 2;
	m_structMNRCur.lr_map_lut[3] = 3;
	m_structMNRCur.lr_map_lut[4] = 4;
	m_structMNRCur.lr_map_lut[5] = 4;
	m_structMNRCur.lr_map_lut[6] = 4;
	m_structMNRCur.lr_map_lut[7] = 4;

	// winstr_map_lut
	m_structMNRCur.winstr_map_lut[0][0] = 2;
	m_structMNRCur.winstr_map_lut[0][1] = 0;
	m_structMNRCur.winstr_map_lut[0][2] = 0;
	m_structMNRCur.winstr_map_lut[0][3] = 0;
	m_structMNRCur.winstr_map_lut[0][4] = 0;
	m_structMNRCur.winstr_map_lut[0][5] = 0;
	m_structMNRCur.winstr_map_lut[0][6] = 0;
	m_structMNRCur.winstr_map_lut[0][7] = 0;

	m_structMNRCur.winstr_map_lut[1][0] = 6;
	m_structMNRCur.winstr_map_lut[1][1] = 8;
	m_structMNRCur.winstr_map_lut[1][2] = 6;
	m_structMNRCur.winstr_map_lut[1][3] = 2;
	m_structMNRCur.winstr_map_lut[1][4] = 0;
	m_structMNRCur.winstr_map_lut[1][5] = 0;
	m_structMNRCur.winstr_map_lut[1][6] = 0;
	m_structMNRCur.winstr_map_lut[1][7] = 0;

	m_structMNRCur.winstr_map_lut[2][0] = 10;
	m_structMNRCur.winstr_map_lut[2][1] = 14;
	m_structMNRCur.winstr_map_lut[2][2] = 10;
	m_structMNRCur.winstr_map_lut[2][3] = 5;
	m_structMNRCur.winstr_map_lut[2][4] = 1;
	m_structMNRCur.winstr_map_lut[2][5] = 0;
	m_structMNRCur.winstr_map_lut[2][6] = 0;
	m_structMNRCur.winstr_map_lut[2][7] = 0;

	m_structMNRCur.winstr_map_lut[3][0] = 12;
	m_structMNRCur.winstr_map_lut[3][1] = 14;
	m_structMNRCur.winstr_map_lut[3][2] = 14;
	m_structMNRCur.winstr_map_lut[3][3] = 11;
	m_structMNRCur.winstr_map_lut[3][4] = 8;
	m_structMNRCur.winstr_map_lut[3][5] = 4;
	m_structMNRCur.winstr_map_lut[3][6] = 1;
	m_structMNRCur.winstr_map_lut[3][7] = 0;

	// 细节参数
	m_structMNRCur.detail_ptt_en = 1;
	m_structMNRCur.detail_type = 255;
	m_structMNRCur.hline_cnt = 8;
	m_structMNRCur.hline_grad_thd = 10;
	m_structMNRCur.hline_pxl_thd = 4;
	m_structMNRCur.vline_cnt = 7;
	m_structMNRCur.vline_cnt1 = 3;
	m_structMNRCur.vline_grad_min = 16;
	m_structMNRCur.vline_grad_max = 32;
	m_structMNRCur.vline_pxl_thd = 4;
	m_structMNRCur.vline_hit_thd = 3;
	m_structMNRCur.vline_pxl_low_thd = 24;
	m_structMNRCur.vline_pxl_high_thd =64;
	m_structMNRCur.vline_cnt_thd = 3;
	m_structMNRCur.uv_update_en = 0;

	// para数组
	m_structMNRCur.para[0].cb_stt_idx = 127;
	m_structMNRCur.para[0].cb_end_idx = 130;
	m_structMNRCur.para[0].cr_stt_idx = 127;
	m_structMNRCur.para[0].cr_end_idx = 130;
	m_structMNRCur.para[0].uv_bld_str = 8;
	m_structMNRCur.para[0].uv_ls_en = 1;
	m_structMNRCur.para[0].uv_lr_en = 0;

	m_structMNRCur.para[1].cb_stt_idx = 0;
	m_structMNRCur.para[1].cb_end_idx = 0;
	m_structMNRCur.para[1].cr_stt_idx = 0;
	m_structMNRCur.para[1].cr_end_idx = 0;
	m_structMNRCur.para[1].uv_bld_str = 8;
	m_structMNRCur.para[1].uv_ls_en = 0;
	m_structMNRCur.para[1].uv_lr_en = 0;

	m_structMNRCur.para[2].cb_stt_idx = 0;
	m_structMNRCur.para[2].cb_end_idx = 0;
	m_structMNRCur.para[2].cr_stt_idx = 0;
	m_structMNRCur.para[2].cr_end_idx = 0;
	m_structMNRCur.para[2].uv_bld_str = 8;
	m_structMNRCur.para[2].uv_ls_en = 0;
	m_structMNRCur.para[2].uv_lr_en = 0;

	m_structMNRCur.para[3].cb_stt_idx = 0;
	m_structMNRCur.para[3].cb_end_idx = 0;
	m_structMNRCur.para[3].cr_stt_idx = 0;
	m_structMNRCur.para[3].cr_end_idx = 0;
	m_structMNRCur.para[3].uv_bld_str = 8;
	m_structMNRCur.para[3].uv_ls_en = 0;
	m_structMNRCur.para[3].uv_lr_en = 0;
	m_pCurveParams = &m_structMNRCur.sg2idx;
	m_pCbCruvParams = &m_structMNRCur.para[0];
}
void CMnrDlg::InitWinStrLutCtrlIds()
{
	m_nLutCtrId[0] = IDC_EDIT_MAP_LUT0;
	m_nLutCtrId[1] = IDC_EDIT_MAP_LUT1;
	m_nLutCtrId[2] = IDC_EDIT_MAP_LUT2;
	m_nLutCtrId[3] = IDC_EDIT_MAP_LUT3;
	m_nLutCtrId[4] = IDC_EDIT_MAP_LUT4;
	m_nLutCtrId[5] = IDC_EDIT_MAP_LUT5;
	m_nLutCtrId[6] = IDC_EDIT_MAP_LUT6;
	m_nLutCtrId[7] = IDC_EDIT_MAP_LUT7;

	// 第 0 行: IDC_EDIT_LUT00 ~ IDC_EDIT_LUT07
	m_nWinStrLutCtrId[0][0] = IDC_EDIT_LUT00;
	m_nWinStrLutCtrId[0][1] = IDC_EDIT_LUT01;
	m_nWinStrLutCtrId[0][2] = IDC_EDIT_LUT02;
	m_nWinStrLutCtrId[0][3] = IDC_EDIT_LUT03;
	m_nWinStrLutCtrId[0][4] = IDC_EDIT_LUT04;
	m_nWinStrLutCtrId[0][5] = IDC_EDIT_LUT05;
	m_nWinStrLutCtrId[0][6] = IDC_EDIT_LUT06;
	m_nWinStrLutCtrId[0][7] = IDC_EDIT_LUT07;

	// 第 1 行: IDC_EDIT_LUT10 ~ IDC_EDIT_LUT17
	m_nWinStrLutCtrId[1][0] = IDC_EDIT_LUT10;
	m_nWinStrLutCtrId[1][1] = IDC_EDIT_LUT11;
	m_nWinStrLutCtrId[1][2] = IDC_EDIT_LUT12;
	m_nWinStrLutCtrId[1][3] = IDC_EDIT_LUT13;
	m_nWinStrLutCtrId[1][4] = IDC_EDIT_LUT14;
	m_nWinStrLutCtrId[1][5] = IDC_EDIT_LUT15;
	m_nWinStrLutCtrId[1][6] = IDC_EDIT_LUT16;
	m_nWinStrLutCtrId[1][7] = IDC_EDIT_LUT17;

	// 第 2 行: IDC_EDIT_LUT20 ~ IDC_EDIT_LUT27
	m_nWinStrLutCtrId[2][0] = IDC_EDIT_LUT20;
	m_nWinStrLutCtrId[2][1] = IDC_EDIT_LUT21;
	m_nWinStrLutCtrId[2][2] = IDC_EDIT_LUT22;
	m_nWinStrLutCtrId[2][3] = IDC_EDIT_LUT23;
	m_nWinStrLutCtrId[2][4] = IDC_EDIT_LUT24;
	m_nWinStrLutCtrId[2][5] = IDC_EDIT_LUT25;
	m_nWinStrLutCtrId[2][6] = IDC_EDIT_LUT26;
	m_nWinStrLutCtrId[2][7] = IDC_EDIT_LUT27;

	// 第 3 行: IDC_EDIT_LUT30 ~ IDC_EDIT_LUT37
	m_nWinStrLutCtrId[3][0] = IDC_EDIT_LUT30;
	m_nWinStrLutCtrId[3][1] = IDC_EDIT_LUT31;
	m_nWinStrLutCtrId[3][2] = IDC_EDIT_LUT32;
	m_nWinStrLutCtrId[3][3] = IDC_EDIT_LUT33;
	m_nWinStrLutCtrId[3][4] = IDC_EDIT_LUT34;
	m_nWinStrLutCtrId[3][5] = IDC_EDIT_LUT35;
	m_nWinStrLutCtrId[3][6] = IDC_EDIT_LUT36;
	m_nWinStrLutCtrId[3][7] = IDC_EDIT_LUT37;
}
CMnrDlg::~CMnrDlg()
{
	m_pCurveParams = NULL;
}

void CMnrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_CURVE_TYPE, m_cmbCurveType);
	DDX_Control(pDX, IDC_COMBO_CB_INDEX, m_cmbCbCruvIndex);
	//DDX_Control(pDX, IDC_COMBO_NR_SRC_INDEX, m_cmbMnrSRC_Index);
}


BEGIN_MESSAGE_MAP(CMnrDlg, CDialog)
	//ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CMnrDlg::OnBnClickedBtnSetValue)
	//ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CMnrDlg::OnBnClickedBtnGetValue)
	ON_WM_HSCROLL()
	ON_CBN_SELCHANGE(IDC_COMBO_CB_INDEX, &CMnrDlg::OnCbnSelchangeComboCbIndex)
	ON_CBN_SELCHANGE(IDC_COMBO_CURVE_TYPE, &CMnrDlg::OnCbnSelchangeComboCurveType)
	ON_WM_PAINT()
	//ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC_INDEX, &CMnrDlg::OnCbnSelchangeComboNrSrcIndex)
	//ON_BN_CLICKED(IDC_BTN_NR_ImportValue, &CMnrDlg::OnBnClickedBtnNrImportvalue)
	//ON_BN_CLICKED(IDC_BTN_NR_ExportValue, &CMnrDlg::OnBnClickedBtnNrExportvalue)
END_MESSAGE_MAP()
void CMnrDlg::InitCtrl() {

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X0))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X3))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X4))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y0))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y3))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y4))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K0))->SetScrollRange(-1024, 1024);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K1))->SetScrollRange(-1024, 1024);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K2))->SetScrollRange(-1024, 1024);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->SetScrollRange(-1024, 1024);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->SetScrollRange(-1024, 1024);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_MAP_MIN))->SetScrollRange(-1024, 1024);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_MAP_MAX))->SetScrollRange(-1024, 1024);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X0))->SetScrollPos(m_pCurveParams->map_x[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X1))->SetScrollPos(m_pCurveParams->map_x[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X2))->SetScrollPos(m_pCurveParams->map_x[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X3))->SetScrollPos(m_pCurveParams->map_x[3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X4))->SetScrollPos(m_pCurveParams->map_x[4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y0))->SetScrollPos(m_pCurveParams->map_y[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y1))->SetScrollPos(m_pCurveParams->map_y[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y2))->SetScrollPos(m_pCurveParams->map_y[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y3))->SetScrollPos(m_pCurveParams->map_y[3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y4))->SetScrollPos(m_pCurveParams->map_y[4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K0))->SetScrollPos(m_pCurveParams->map_k[0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K1))->SetScrollPos(m_pCurveParams->map_k[1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K2))->SetScrollPos(m_pCurveParams->map_k[2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K3))->SetScrollPos(m_pCurveParams->map_k[3]);

	SetDlgItemInt(IDC_EDIT_MNR_X0, m_pCurveParams->map_x[0]);
	SetDlgItemInt(IDC_EDIT_MNR_X1, m_pCurveParams->map_x[1]);
	SetDlgItemInt(IDC_EDIT_MNR_X2, m_pCurveParams->map_x[2]);
	SetDlgItemInt(IDC_EDIT_MNR_X3, m_pCurveParams->map_x[3]);
	SetDlgItemInt(IDC_EDIT_MNR_X4, m_pCurveParams->map_x[4]);


	SetDlgItemInt(IDC_EDIT_MNR_Y0, m_pCurveParams->map_y[0]);
	SetDlgItemInt(IDC_EDIT_MNR_Y1, m_pCurveParams->map_y[1]);
	SetDlgItemInt(IDC_EDIT_MNR_Y2, m_pCurveParams->map_y[2]);
	SetDlgItemInt(IDC_EDIT_MNR_Y3, m_pCurveParams->map_y[3]);
	SetDlgItemInt(IDC_EDIT_MNR_Y4, m_pCurveParams->map_y[4]);

	SetDlgItemInt(IDC_EDIT_MNR_K0, m_pCurveParams->map_k[0]);
	SetDlgItemInt(IDC_EDIT_MNR_K1, m_pCurveParams->map_k[1]);
	SetDlgItemInt(IDC_EDIT_MNR_K2, m_pCurveParams->map_k[2]);
	SetDlgItemInt(IDC_EDIT_MNR_K3, m_pCurveParams->map_k[3]);
	//((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->SetScrollPos(m_pCurveParams->);
	if (m_nCurCurveIndex == 0) {
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->SetScrollPos(m_structMNRCur.sg.gain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->SetScrollPos(m_structMNRCur.sg.core);
	}
	else if (m_nCurCurveIndex == 1) {
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->SetScrollPos(m_structMNRCur.lg.gain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->SetScrollPos(m_structMNRCur.lg.core);
	}
	else if (m_nCurCurveIndex == 2) {
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->SetScrollPos(m_structMNRCur.grad_s.gain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->SetScrollPos(m_structMNRCur.grad_s.core);
	}
	else if (m_nCurCurveIndex == 3) {
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->SetScrollPos(m_structMNRCur.grad_l.gain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->SetScrollPos(m_structMNRCur.grad_l.core);
	}
	SetDlgItemInt(IDC_EDIT_MNR_GAIN, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->GetScrollPos());
	SetDlgItemInt(IDC_EDIT_MNR_CORE, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->GetScrollPos());

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_MAP_MIN))->SetScrollPos(m_pCurveParams->map_min);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_MAP_MAX))->SetScrollPos(m_pCurveParams->map_max);
	SetDlgItemInt(IDC_EDIT_MNR_MAP_MIN, m_pCurveParams->map_min);
	SetDlgItemInt(IDC_EDIT_MNR_MAP_MAX, m_pCurveParams->map_max);

}

void CMnrDlg::UpdateUI() {
	ComputeData();
	ComputeSlope();
	InitCtrl();
	InitGernal();
	InitCbCruv();
	InitLut();
    InitLR();
	InitVline();
	//OnCbnSelchangeComboCurveType();
	m_cmbCurveType.SetCurSel(m_nCurCurveIndex);

}

void CMnrDlg::InitGernal() {
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRENGTH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_POS))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_MODE))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_STR))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EXMT_RANGE))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DET_RANGE))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_GRAD_RATIO))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FLT_OUT_LMT))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DETAIL_TYPE))->SetScrollRange(0, 255);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRENGTH))->SetScrollPos(m_structMNRCur.strength);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_POS))->SetScrollPos(m_structMNRCur.demo_pos);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_MODE))->SetScrollPos(m_structMNRCur.debug_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_STR))->SetScrollPos(m_structMNRCur.ls_str);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EXMT_RANGE))->SetScrollPos(m_structMNRCur.exmt_range);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DET_RANGE))->SetScrollPos(m_structMNRCur.det_range);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_GRAD_RATIO))->SetScrollPos(m_structMNRCur.ls_grad_ratio);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FLT_OUT_LMT))->SetScrollPos(m_structMNRCur.flt_out_lmt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DETAIL_TYPE))->SetScrollPos(m_structMNRCur.detail_type);

    SetDlgItemInt(IDC_EDIT_STRENGTH, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRENGTH))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_DEMO_POS, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_POS))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_DEMO_MODE, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_MODE))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_LS_STR, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_STR))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_EXMT_RANGE, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EXMT_RANGE))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_DET_RANGE, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DET_RANGE))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_LS_GRAD_RATIO, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_GRAD_RATIO))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_FLT_OUT_LMT, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FLT_OUT_LMT))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_DETAIL_TYPE, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DETAIL_TYPE))->GetScrollPos());

	((CButton*)GetDlgItem(IDC_CHECK_MNR_EN))->SetCheck(m_structMNRCur.mnr_en);
    ((CButton*)GetDlgItem(IDC_CHECK_DEMO_EN))->SetCheck(m_structMNRCur.demo_en);
    ((CButton*)GetDlgItem(IDC_CHECK_LR_EN))->SetCheck(m_structMNRCur.lr_en);
    ((CButton*)GetDlgItem(IDC_CHECK_PTT_EN))->SetCheck(m_structMNRCur.detail_ptt_en);
    ((CButton*)GetDlgItem(IDC_CHECK_MODE_EN))->SetCheck(m_structMNRCur.debug_mode_en);
    ((CButton*)GetDlgItem(IDC_CHECK_UV_EN))->SetCheck(m_structMNRCur.uv_update_en);

	((CButton*)GetDlgItem(IDC_CHECK_UV_LS_EN))->SetCheck(m_pCbCruvParams->uv_ls_en);
	((CButton*)GetDlgItem(IDC_CHECK_UV_LR_EN))->SetCheck(m_pCbCruvParams->uv_lr_en);
}
void  CMnrDlg::InitLR() {
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD0))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_CORE))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH0))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_X_GAIN))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN0))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MAX0))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_Y_GAIN))->SetScrollRange(0, 255);


	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD0))->SetScrollPos(m_structMNRCur.lr_dstb_thd0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD1))->SetScrollPos(m_structMNRCur.lr_dstb_thd1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD2))->SetScrollPos(m_structMNRCur.lr_dstb_thd2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_CORE))->SetScrollPos(m_structMNRCur.lr_grad_core);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH0))->SetScrollPos(m_structMNRCur.lr_grad_thd0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_X_GAIN))->SetScrollPos(m_structMNRCur.lr_grad_x_gain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH1))->SetScrollPos(m_structMNRCur.lr_grad_thd1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH2))->SetScrollPos(m_structMNRCur.lr_grad_thd2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN0))->SetScrollPos(m_structMNRCur.lr_sml_min0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN1))->SetScrollPos(m_structMNRCur.lr_sml_min1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MAX0))->SetScrollPos(m_structMNRCur.lr_sml_max0);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_Y_GAIN))->SetScrollPos(m_structMNRCur.lr_grad_y_gain);
	SetDlgItemInt(IDC_EDIT_DSTB_THD0, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD0))->GetScrollPos());
	SetDlgItemInt(IDC_EDIT_DSTB_THD1, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD1))->GetScrollPos());
	SetDlgItemInt(IDC_EDIT_DSTB_THD2, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD2))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_GRAD_CORE, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_CORE))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_GRAD_TH0, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH0))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_GRAD_X_GAIN, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_X_GAIN))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_GRAD_TH1, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH1))->GetScrollPos());
	SetDlgItemInt(IDC_EDIT_GRAD_TH2, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH2))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_SML_MIN0, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN0))->GetScrollPos());
	SetDlgItemInt(IDC_EDIT_SML_MIN1, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN1))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_SML_MAX0, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MAX0))->GetScrollPos());
    SetDlgItemInt(IDC_EDIT_GRAD_Y_GAIN, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_Y_GAIN))->GetScrollPos());


	SetDlgItemInt(IDC_EDIT_MAP_LUT0, m_structMNRCur.lr_map_lut[0]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT1, m_structMNRCur.lr_map_lut[1]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT2, m_structMNRCur.lr_map_lut[2]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT3, m_structMNRCur.lr_map_lut[3]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT4, m_structMNRCur.lr_map_lut[4]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT5, m_structMNRCur.lr_map_lut[5]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT6, m_structMNRCur.lr_map_lut[6]);
	SetDlgItemInt(IDC_EDIT_MAP_LUT7, m_structMNRCur.lr_map_lut[7]);
	
}
void  CMnrDlg::InitLut() {
	for (int row = 0; row < 4; row++) {
		for (int col = 0; col < 8; col++) {
			SetDlgItemInt(m_nWinStrLutCtrId[row][col], m_structMNRCur.winstr_map_lut[row][col]);
		}
	}
	/*
	SetDlgItemInt(IDC_EDIT_LUT00, m_structMNRCur.winstr_map_lut[0][0]);
	SetDlgItemInt(IDC_EDIT_LUT01, m_structMNRCur.winstr_map_lut[0][1]);
	SetDlgItemInt(IDC_EDIT_LUT02, m_structMNRCur.winstr_map_lut[0][2]);
	SetDlgItemInt(IDC_EDIT_LUT03, m_structMNRCur.winstr_map_lut[0][3]);
	SetDlgItemInt(IDC_EDIT_LUT04, m_structMNRCur.winstr_map_lut[0][4]);
	SetDlgItemInt(IDC_EDIT_LUT05, m_structMNRCur.winstr_map_lut[0][5]);
	SetDlgItemInt(IDC_EDIT_LUT06, m_structMNRCur.winstr_map_lut[0][6]);
	SetDlgItemInt(IDC_EDIT_LUT07, m_structMNRCur.winstr_map_lut[0][7]);

	SetDlgItemInt(IDC_EDIT_LUT10, m_structMNRCur.winstr_map_lut[1][0]);
	SetDlgItemInt(IDC_EDIT_LUT11, m_structMNRCur.winstr_map_lut[1][1]);
	SetDlgItemInt(IDC_EDIT_LUT12, m_structMNRCur.winstr_map_lut[1][2]);
	SetDlgItemInt(IDC_EDIT_LUT13, m_structMNRCur.winstr_map_lut[1][3]);
	SetDlgItemInt(IDC_EDIT_LUT14, m_structMNRCur.winstr_map_lut[1][4]);
	SetDlgItemInt(IDC_EDIT_LUT15, m_structMNRCur.winstr_map_lut[1][5]);
	SetDlgItemInt(IDC_EDIT_LUT16, m_structMNRCur.winstr_map_lut[1][6]);
	SetDlgItemInt(IDC_EDIT_LUT17, m_structMNRCur.winstr_map_lut[1][7]);

	SetDlgItemInt(IDC_EDIT_LUT20, m_structMNRCur.winstr_map_lut[2][0]);
	SetDlgItemInt(IDC_EDIT_LUT21, m_structMNRCur.winstr_map_lut[2][1]);
	SetDlgItemInt(IDC_EDIT_LUT22, m_structMNRCur.winstr_map_lut[2][2]);
	SetDlgItemInt(IDC_EDIT_LUT23, m_structMNRCur.winstr_map_lut[2][3]);
	SetDlgItemInt(IDC_EDIT_LUT24, m_structMNRCur.winstr_map_lut[2][4]);
	SetDlgItemInt(IDC_EDIT_LUT25, m_structMNRCur.winstr_map_lut[2][5]);
	SetDlgItemInt(IDC_EDIT_LUT26, m_structMNRCur.winstr_map_lut[2][6]);
	SetDlgItemInt(IDC_EDIT_LUT27, m_structMNRCur.winstr_map_lut[2][7]);

	SetDlgItemInt(IDC_EDIT_LUT30, m_structMNRCur.winstr_map_lut[3][0]);
	SetDlgItemInt(IDC_EDIT_LUT31, m_structMNRCur.winstr_map_lut[3][1]);
	SetDlgItemInt(IDC_EDIT_LUT32, m_structMNRCur.winstr_map_lut[3][2]);
	SetDlgItemInt(IDC_EDIT_LUT33, m_structMNRCur.winstr_map_lut[3][3]);
	SetDlgItemInt(IDC_EDIT_LUT34, m_structMNRCur.winstr_map_lut[3][4]);
	SetDlgItemInt(IDC_EDIT_LUT35, m_structMNRCur.winstr_map_lut[3][5]);
	SetDlgItemInt(IDC_EDIT_LUT36, m_structMNRCur.winstr_map_lut[3][6]);
	SetDlgItemInt(IDC_EDIT_LUT37, m_structMNRCur.winstr_map_lut[3][7]);*/
}
void  CMnrDlg::InitCbCruv() {
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CB_STT_IDX))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_STATIC_CR_STT_IDX))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CB_END_IDX))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CR_END_IDX))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UV_BLD_STR))->SetScrollRange(0, 255);
	((CButton*)GetDlgItem(IDC_CHECK_UV_LS_EN))->SetCheck(m_pCbCruvParams->uv_ls_en);
	((CButton*)GetDlgItem(IDC_CHECK_UV_LR_EN))->SetCheck(m_pCbCruvParams->uv_lr_en);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CB_STT_IDX))->SetScrollPos(m_pCbCruvParams->cb_stt_idx);
	((CScrollBar*)GetDlgItem(IDC_STATIC_CR_STT_IDX))->SetScrollPos(m_pCbCruvParams->cr_stt_idx);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CB_END_IDX))->SetScrollPos(m_pCbCruvParams->cb_end_idx);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CR_END_IDX))->SetScrollPos(m_pCbCruvParams->cr_end_idx);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UV_BLD_STR))->SetScrollPos(m_pCbCruvParams->uv_bld_str);
	
	SetDlgItemInt(IDC_EDIT_CB_STT_IDX, m_pCbCruvParams->cb_stt_idx);
    SetDlgItemInt(IDC_EDIT_CR_STT_IDX, m_pCbCruvParams->cr_stt_idx);
    SetDlgItemInt(IDC_EDIT_CB_END_IDX, m_pCbCruvParams->cb_end_idx);
    SetDlgItemInt(IDC_EDIT_CR_END_IDX, m_pCbCruvParams->cr_end_idx);
    SetDlgItemInt(IDC_EDIT_UV_BLD_STR, m_pCbCruvParams->uv_bld_str);

	
}

void  CMnrDlg::InitVline() {
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VLINE_CNT))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VLINE_CNT1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_MAX))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PXL_THD))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIT_THD))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_THD))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_THD))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CNT_THD))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_MIN))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_CNT))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_GRAD_THD))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_PXL_THD))->SetScrollRange(0, 255);


	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VLINE_CNT))->SetScrollPos(m_structMNRCur.vline_cnt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VLINE_CNT1))->SetScrollPos(m_structMNRCur.vline_cnt1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_MAX))->SetScrollPos(m_structMNRCur.vline_grad_max);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PXL_THD))->SetScrollPos(m_structMNRCur.vline_pxl_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIT_THD))->SetScrollPos(m_structMNRCur.vline_hit_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_THD))->SetScrollPos(m_structMNRCur.vline_pxl_low_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_THD))->SetScrollPos(m_structMNRCur.vline_pxl_high_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CNT_THD))->SetScrollPos(m_structMNRCur.vline_cnt_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_MIN))->SetScrollPos(m_structMNRCur.vline_grad_min);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_CNT))->SetScrollPos(m_structMNRCur.hline_cnt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_GRAD_THD))->SetScrollPos(m_structMNRCur.hline_grad_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_PXL_THD))->SetScrollPos(m_structMNRCur.hline_pxl_thd);

	SetDlgItemInt(IDC_EDIT_VLINE_CNT, m_structMNRCur.vline_cnt);
    SetDlgItemInt(IDC_EDIT_VLINE_CNT1, m_structMNRCur.vline_cnt1);
    SetDlgItemInt(IDC_EDIT_GRAD_MAX, m_structMNRCur.vline_grad_max);
    SetDlgItemInt(IDC_EDIT_PXL_THD, m_structMNRCur.vline_pxl_thd);
    SetDlgItemInt(IDC_EDIT_HIT_THD, m_structMNRCur.vline_hit_thd);
    SetDlgItemInt(IDC_EDIT_LOW_THD, m_structMNRCur.vline_pxl_low_thd);
    SetDlgItemInt(IDC_EDIT_HIGH_THD, m_structMNRCur.vline_pxl_high_thd);
    SetDlgItemInt(IDC_EDIT_CNT_THD, m_structMNRCur.vline_cnt_thd);
    SetDlgItemInt(IDC_EDIT_GRAD_MIN, m_structMNRCur.vline_grad_min);
    SetDlgItemInt(IDC_EDIT_HLINE_CNT, m_structMNRCur.hline_cnt);
    SetDlgItemInt(IDC_EDIT_HLINE_GRAD_THD, m_structMNRCur.hline_grad_thd);
    SetDlgItemInt(IDC_EDIT_HLINE_PXL_THD, m_structMNRCur.hline_pxl_thd);

}
void CMnrDlg::GetUIData()
{
	// 1. 获取通用参数 (General)
	m_structMNRCur.strength = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_STRENGTH))->GetScrollPos();
	m_structMNRCur.demo_pos = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_POS))->GetScrollPos();
	// 注意：原代码 InitGernal 中 demo_mode 对应的是 debug_mode 的 ScrollBar，这里保持一致
	m_structMNRCur.debug_mode = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMO_MODE))->GetScrollPos();
	m_structMNRCur.ls_str = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_STR))->GetScrollPos();
	m_structMNRCur.exmt_range = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EXMT_RANGE))->GetScrollPos();
	m_structMNRCur.det_range = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DET_RANGE))->GetScrollPos();
	m_structMNRCur.ls_grad_ratio = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LS_GRAD_RATIO))->GetScrollPos();
	m_structMNRCur.flt_out_lmt = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FLT_OUT_LMT))->GetScrollPos();
	m_structMNRCur.detail_type = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DETAIL_TYPE))->GetScrollPos();

		// 获取 CheckBox 状态
		m_structMNRCur.mnr_en = ((CButton*)GetDlgItem(IDC_CHECK_MNR_EN))->GetCheck();
		m_structMNRCur.demo_en = ((CButton*)GetDlgItem(IDC_CHECK_DEMO_EN))->GetCheck();
		m_structMNRCur.lr_en = ((CButton*)GetDlgItem(IDC_CHECK_LR_EN))->GetCheck();
		m_structMNRCur.detail_ptt_en = ((CButton*)GetDlgItem(IDC_CHECK_PTT_EN))->GetCheck();
		m_structMNRCur.debug_mode_en = ((CButton*)GetDlgItem(IDC_CHECK_MODE_EN))->GetCheck();
		m_structMNRCur.uv_update_en = ((CButton*)GetDlgItem(IDC_CHECK_UV_EN))->GetCheck();

	
	// 2. 获取当前选中的曲线参数 (Curve Params: sg2idx, lg2idx, etc.)
	// map_x, map_y, map_k, map_min, map_max
	for (int i = 0; i < 5; i++) {
		switch (i) {
		case 0: m_pCurveParams->map_x[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X0))->GetScrollPos(); break;
		case 1: m_pCurveParams->map_x[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X1))->GetScrollPos(); break;
		case 2: m_pCurveParams->map_x[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X2))->GetScrollPos(); break;
		case 3: m_pCurveParams->map_x[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X3))->GetScrollPos(); break;
		case 4: m_pCurveParams->map_x[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_X4))->GetScrollPos(); break;
		}
	}

	for (int i = 0; i < 5; i++) {
		switch (i) {
		case 0: m_pCurveParams->map_y[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y0))->GetScrollPos(); break;
		case 1: m_pCurveParams->map_y[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y1))->GetScrollPos(); break;
		case 2: m_pCurveParams->map_y[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y2))->GetScrollPos(); break;
		case 3: m_pCurveParams->map_y[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y3))->GetScrollPos(); break;
		case 4: m_pCurveParams->map_y[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_Y4))->GetScrollPos(); break;
		}
	}

	for (int i = 0; i < 4; i++) {
		switch (i) {
		case 0: m_pCurveParams->map_k[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K0))->GetScrollPos(); break;
		case 1: m_pCurveParams->map_k[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K1))->GetScrollPos(); break;
		case 2: m_pCurveParams->map_k[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K2))->GetScrollPos(); break;
		case 3: m_pCurveParams->map_k[i] = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_K3))->GetScrollPos(); break;
		}
	}

	m_pCurveParams->map_min = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_MAP_MIN))->GetScrollPos();
	m_pCurveParams->map_max = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_MAP_MAX))->GetScrollPos();

	// 根据当前选择的曲线类型，更新对应的 Gain/Core 结构体
	int gainPos = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->GetScrollPos();
	int corePos = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->GetScrollPos();
	
	if (m_nCurCurveIndex == 0) { // sg2idx -> sg
		m_structMNRCur.sg.gain = gainPos;
		m_structMNRCur.sg.core = corePos;
	}
	else if (m_nCurCurveIndex == 1) { // lg2idx -> lg
		m_structMNRCur.lg.gain = gainPos;
		m_structMNRCur.lg.core = corePos;
	}
	else if (m_nCurCurveIndex == 2) { // grad2wt -> grad_s
		m_structMNRCur.grad_s.gain = gainPos;
		m_structMNRCur.grad_s.core = corePos;
	}
	else if (m_nCurCurveIndex == 3) { // dir_str -> grad_l
		m_structMNRCur.grad_l.gain = gainPos;
		m_structMNRCur.grad_l.core = corePos;
	}

	// 3. 获取 LR (Long Range) 参数
	m_structMNRCur.lr_dstb_thd0 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD0))->GetScrollPos();
	m_structMNRCur.lr_dstb_thd1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD1))->GetScrollPos();
	m_structMNRCur.lr_dstb_thd2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DSTB_THD2))->GetScrollPos();
	m_structMNRCur.lr_grad_core = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_CORE))->GetScrollPos();
	m_structMNRCur.lr_grad_thd0 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH0))->GetScrollPos();
	m_structMNRCur.lr_grad_thd1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH1))->GetScrollPos();
	m_structMNRCur.lr_grad_thd2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_TH2))->GetScrollPos();
	m_structMNRCur.lr_sml_min0 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN0))->GetScrollPos();
	m_structMNRCur.lr_sml_min1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MIN1))->GetScrollPos();
	m_structMNRCur.lr_sml_max0 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SML_MAX0))->GetScrollPos();
	m_structMNRCur.lr_grad_x_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_X_GAIN))->GetScrollPos();
	m_structMNRCur.lr_grad_y_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_Y_GAIN))->GetScrollPos();

	// 4. 获取 VLine / HLine 参数
	m_structMNRCur.vline_cnt = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VLINE_CNT))->GetScrollPos();
	m_structMNRCur.vline_cnt1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_VLINE_CNT1))->GetScrollPos();
	m_structMNRCur.vline_grad_max = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_MAX))->GetScrollPos();
	m_structMNRCur.vline_pxl_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PXL_THD))->GetScrollPos();
	m_structMNRCur.vline_hit_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIT_THD))->GetScrollPos();
	m_structMNRCur.vline_pxl_low_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_THD))->GetScrollPos();
	m_structMNRCur.vline_pxl_high_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_THD))->GetScrollPos();
	m_structMNRCur.vline_cnt_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CNT_THD))->GetScrollPos();
	m_structMNRCur.vline_grad_min = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRAD_MIN))->GetScrollPos();

	m_structMNRCur.hline_cnt = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_CNT))->GetScrollPos();
	m_structMNRCur.hline_grad_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_GRAD_THD))->GetScrollPos();
	m_structMNRCur.hline_pxl_thd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HLINE_PXL_THD))->GetScrollPos();

	// 5. 获取 CbCr UV 参数 (当前选中的 Index)
	if (m_pCbCruvParams) {
		m_pCbCruvParams->cb_stt_idx = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CB_STT_IDX))->GetScrollPos();
		m_pCbCruvParams->cr_stt_idx = ((CScrollBar*)GetDlgItem(IDC_STATIC_CR_STT_IDX))->GetScrollPos(); // 注意：IDC_STATIC_CR_STT_IDX 在 InitCbCruv 中被当作 ScrollBar 使用
		m_pCbCruvParams->cb_end_idx = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CB_END_IDX))->GetScrollPos();
		m_pCbCruvParams->cr_end_idx = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CR_END_IDX))->GetScrollPos();
		m_pCbCruvParams->uv_bld_str = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UV_BLD_STR))->GetScrollPos();

		// Check Boxes
		m_pCbCruvParams->uv_ls_en = ((CButton*)GetDlgItem(IDC_CHECK_UV_LS_EN))->GetCheck();
		m_pCbCruvParams->uv_lr_en = ((CButton*)GetDlgItem(IDC_CHECK_UV_LR_EN))->GetCheck();
		memcpy(&m_structMNRCur.para[m_cmbCbCruvIndex.GetCurSel()], m_pCbCruvParams, sizeof(cbcruv_para));
	}

	// 6. 获取 LUT 参数 (从 Edit Control 读取，因为没有对应的 ScrollBar)
	// LR Map LUT
	for (int i = 0; i < 8; i++) {
	
		m_structMNRCur.lr_map_lut[i] = GetDlgItemInt(m_nLutCtrId[i]);
	}

	// Winstr Map LUT [4][8]
	for (int row = 0; row < 4; row++) {
		for (int col = 0; col < 8; col++) {

			m_structMNRCur.winstr_map_lut[row][col] = GetDlgItemInt(m_nWinStrLutCtrId[row][col]);
		}
	}

	memcpy(&m_structMNRXml[g_pNoiseReduction->m_nNRMapIdxSel] ,&m_structMNRCur , sizeof(MNR));

}
void CMnrDlg::SetValue() {
	GetUIData();
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_MNR, BSL_CMD_WRITE_TUNING_MODULE, &m_structMNRCur, sizeof(MNR));
	if (!bRet)
	{
		AfxMessageBox("Write MNR parameter Failed!");
	}
	else
	{
		AfxMessageBox("Write MNR parameter Successed!");
	}
}
void CMnrDlg::GetValue() {
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_MNR, BSL_CMD_READ_TUNING_MODULE, &m_structMNRCur, sizeof(MNR));

	if (nRet != sizeof(MNR))
	{
		AfxMessageBox("Read MNR parameter Failed!");
	}
	else
	{
		UpdateUI();
		OnCbnSelchangeComboCurveType();
		AfxMessageBox("Read MNR parameter Successed!");
		
	}
}


void CMnrDlg::OnBnClickedBtnSetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	SetValue();

}


void CMnrDlg::OnBnClickedBtnGetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
	}
	GetValue();

}


void CMnrDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	if (pScrollBar != NULL)
	{
		int iPos = pScrollBar->GetScrollPos();
		int iID = pScrollBar->GetDlgCtrlID();

		// 计算新的位置
		switch (nSBCode)
		{
		case SB_LINERIGHT:
		case SB_PAGERIGHT:
			iPos += 1;
			break;
		case SB_LINELEFT:
		case SB_PAGELEFT:
			iPos -= 1;
			break;
		case SB_THUMBTRACK:
			iPos = nPos;
			break;
		case SB_ENDSCROLL:
			break;
		default:
			;
		}

		// 限制范围并设置位置 (可选，取决于是否需要严格限制在 ScrollRange 内)
		// SCROLLINFO si = { sizeof(SCROLLINFO), SIF_RANGE | SIF_POS };
		// pScrollBar->GetScrollInfo(&si);
		// if (iPos < si.nMin) iPos = si.nMin;
		// if (iPos > si.nMax) iPos = si.nMax;

		pScrollBar->SetScrollPos(iPos);

		// 获取最终确认的位置用于更新数据和显示
		int finalPos = pScrollBar->GetScrollPos();
		CString strText;
		strText.Format(_T("%d"), finalPos);

		switch (iID)
		{
			// --- 1. 通用参数 (General) ---
		case IDC_SCROLLBAR_STRENGTH:
			m_structMNRCur.strength = finalPos;
			SetDlgItemText(IDC_EDIT_STRENGTH, strText);
			break;
		case IDC_SCROLLBAR_DEMO_POS:
			m_structMNRCur.demo_pos = finalPos;
			SetDlgItemText(IDC_EDIT_DEMO_POS, strText);
			break;
		case IDC_SCROLLBAR_DEMO_MODE:
			m_structMNRCur.debug_mode = finalPos;
			SetDlgItemText(IDC_EDIT_DEMO_MODE, strText);
			break;
		case IDC_SCROLLBAR_LS_STR:
			m_structMNRCur.ls_str = finalPos;
			SetDlgItemText(IDC_EDIT_LS_STR, strText);
			break;
		case IDC_SCROLLBAR_EXMT_RANGE:
			m_structMNRCur.exmt_range = finalPos;
			SetDlgItemText(IDC_EDIT_EXMT_RANGE, strText);
			break;
		case IDC_SCROLLBAR_DET_RANGE:
			m_structMNRCur.det_range = finalPos;
			SetDlgItemText(IDC_EDIT_DET_RANGE, strText);
			break;
		case IDC_SCROLLBAR_LS_GRAD_RATIO:
			m_structMNRCur.ls_grad_ratio = finalPos;
			SetDlgItemText(IDC_EDIT_LS_GRAD_RATIO, strText);
			break;
		case IDC_SCROLLBAR_FLT_OUT_LMT:
			m_structMNRCur.flt_out_lmt = finalPos;
			SetDlgItemText(IDC_EDIT_FLT_OUT_LMT, strText);
			break;
		case IDC_SCROLLBAR_DETAIL_TYPE:
			m_structMNRCur.detail_type = finalPos;
			SetDlgItemText(IDC_EDIT_DETAIL_TYPE, strText);
			break;

			// --- 2. 曲线参数 (Curve Params: X, Y, K, Min, Max) ---
		case IDC_SCROLLBAR_MNR_X0: m_pCurveParams->map_x[0] = finalPos; SetDlgItemText(IDC_EDIT_MNR_X0, strText); break;
		case IDC_SCROLLBAR_MNR_X1: m_pCurveParams->map_x[1] = finalPos; SetDlgItemText(IDC_EDIT_MNR_X1, strText); break;
		case IDC_SCROLLBAR_MNR_X2: m_pCurveParams->map_x[2] = finalPos; SetDlgItemText(IDC_EDIT_MNR_X2, strText); break;
		case IDC_SCROLLBAR_MNR_X3: m_pCurveParams->map_x[3] = finalPos; SetDlgItemText(IDC_EDIT_MNR_X3, strText); break;
		case IDC_SCROLLBAR_MNR_X4: m_pCurveParams->map_x[4] = finalPos; SetDlgItemText(IDC_EDIT_MNR_X4, strText); break;

		case IDC_SCROLLBAR_MNR_Y0: m_pCurveParams->map_y[0] = finalPos; SetDlgItemText(IDC_EDIT_MNR_Y0, strText); break;
		case IDC_SCROLLBAR_MNR_Y1: m_pCurveParams->map_y[1] = finalPos; SetDlgItemText(IDC_EDIT_MNR_Y1, strText); break;
		case IDC_SCROLLBAR_MNR_Y2: m_pCurveParams->map_y[2] = finalPos; SetDlgItemText(IDC_EDIT_MNR_Y2, strText); break;
		case IDC_SCROLLBAR_MNR_Y3: m_pCurveParams->map_y[3] = finalPos; SetDlgItemText(IDC_EDIT_MNR_Y3, strText); break;
		case IDC_SCROLLBAR_MNR_Y4: m_pCurveParams->map_y[4] = finalPos; SetDlgItemText(IDC_EDIT_MNR_Y4, strText); break;

		case IDC_SCROLLBAR_MNR_K0: m_pCurveParams->map_k[0] = finalPos; SetDlgItemText(IDC_EDIT_MNR_K0, strText); break;
		case IDC_SCROLLBAR_MNR_K1: m_pCurveParams->map_k[1] = finalPos; SetDlgItemText(IDC_EDIT_MNR_K1, strText); break;
		case IDC_SCROLLBAR_MNR_K2: m_pCurveParams->map_k[2] = finalPos; SetDlgItemText(IDC_EDIT_MNR_K2, strText); break;
		case IDC_SCROLLBAR_MNR_K3: m_pCurveParams->map_k[3] = finalPos; SetDlgItemText(IDC_EDIT_MNR_K3, strText); break;

		case IDC_SCROLLBAR_MNR_MAP_MIN: m_pCurveParams->map_min = finalPos; SetDlgItemText(IDC_EDIT_MNR_MAP_MIN, strText); break;
		case IDC_SCROLLBAR_MNR_MAP_MAX: m_pCurveParams->map_max = finalPos; SetDlgItemText(IDC_EDIT_MNR_MAP_MAX, strText); break;

			// Gain/Core 依赖于当前选择的曲线类型
		case IDC_SCROLLBAR_MNR_GAIN:
		case IDC_SCROLLBAR_MNR_CORE:
		{
			int gainPos = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_GAIN))->GetScrollPos();
			int corePos = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MNR_CORE))->GetScrollPos();

			CString strGain, strCore;
			strGain.Format(_T("%d"), gainPos);
			strCore.Format(_T("%d"), corePos);

			SetDlgItemText(IDC_EDIT_MNR_GAIN, strGain);
			SetDlgItemText(IDC_EDIT_MNR_CORE, strCore);

			if (m_nCurCurveIndex == 0) { // sg
				m_structMNRCur.sg.gain = gainPos;
				m_structMNRCur.sg.core = corePos;
			}
			else if (m_nCurCurveIndex == 1) { // lg
				m_structMNRCur.lg.gain = gainPos;
				m_structMNRCur.lg.core = corePos;
			}
			else if (m_nCurCurveIndex == 2) { // grad_s
				m_structMNRCur.grad_s.gain = gainPos;
				m_structMNRCur.grad_s.core = corePos;
			}
			else if (m_nCurCurveIndex == 3) { // grad_l
				m_structMNRCur.grad_l.gain = gainPos;
				m_structMNRCur.grad_l.core = corePos;
			}
			break;
		}

		// --- 3. LR 参数 ---
		case IDC_SCROLLBAR_DSTB_THD0: m_structMNRCur.lr_dstb_thd0 = finalPos; SetDlgItemText(IDC_EDIT_DSTB_THD0, strText); break;
		case IDC_SCROLLBAR_DSTB_THD1: m_structMNRCur.lr_dstb_thd1 = finalPos; SetDlgItemText(IDC_EDIT_DSTB_THD1, strText); break;
		case IDC_SCROLLBAR_DSTB_THD2: m_structMNRCur.lr_dstb_thd2 = finalPos; SetDlgItemText(IDC_EDIT_DSTB_THD2, strText); break;
		case IDC_SCROLLBAR_GRAD_CORE: m_structMNRCur.lr_grad_core = finalPos; SetDlgItemText(IDC_EDIT_GRAD_CORE, strText); break;
		case IDC_SCROLLBAR_GRAD_TH0: m_structMNRCur.lr_grad_thd0 = finalPos; SetDlgItemText(IDC_EDIT_GRAD_TH0, strText); break;
		case IDC_SCROLLBAR_GRAD_TH1: m_structMNRCur.lr_grad_thd1 = finalPos; SetDlgItemText(IDC_EDIT_GRAD_TH1, strText); break;
		case IDC_SCROLLBAR_GRAD_TH2: m_structMNRCur.lr_grad_thd2 = finalPos; SetDlgItemText(IDC_EDIT_GRAD_TH2, strText); break;
		case IDC_SCROLLBAR_SML_MIN0: m_structMNRCur.lr_sml_min0 = finalPos; SetDlgItemText(IDC_EDIT_SML_MIN0, strText); break;
		case IDC_SCROLLBAR_SML_MIN1: m_structMNRCur.lr_sml_min1 = finalPos; SetDlgItemText(IDC_EDIT_SML_MIN1, strText); break;
		case IDC_SCROLLBAR_SML_MAX0: m_structMNRCur.lr_sml_max0 = finalPos; SetDlgItemText(IDC_EDIT_SML_MAX0, strText); break;
		case IDC_SCROLLBAR_GRAD_X_GAIN: m_structMNRCur.lr_grad_x_gain = finalPos; SetDlgItemText(IDC_EDIT_GRAD_X_GAIN, strText); break;
		case IDC_SCROLLBAR_GRAD_Y_GAIN: m_structMNRCur.lr_grad_y_gain = finalPos; SetDlgItemText(IDC_EDIT_GRAD_Y_GAIN, strText); break;

			// --- 4. VLine / HLine 参数 ---
		case IDC_SCROLLBAR_VLINE_CNT: m_structMNRCur.vline_cnt = finalPos; SetDlgItemText(IDC_EDIT_VLINE_CNT, strText); break;
		case IDC_SCROLLBAR_VLINE_CNT1: m_structMNRCur.vline_cnt1 = finalPos; SetDlgItemText(IDC_EDIT_VLINE_CNT1, strText); break;
		case IDC_SCROLLBAR_GRAD_MAX: m_structMNRCur.vline_grad_max = finalPos; SetDlgItemText(IDC_EDIT_GRAD_MAX, strText); break;
		case IDC_SCROLLBAR_PXL_THD: m_structMNRCur.vline_pxl_thd = finalPos; SetDlgItemText(IDC_EDIT_PXL_THD, strText); break;
		case IDC_SCROLLBAR_HIT_THD: m_structMNRCur.vline_hit_thd = finalPos; SetDlgItemText(IDC_EDIT_HIT_THD, strText); break;
		case IDC_SCROLLBAR_LOW_THD: m_structMNRCur.vline_pxl_low_thd = finalPos; SetDlgItemText(IDC_EDIT_LOW_THD, strText); break;
		case IDC_SCROLLBAR_HIGH_THD: m_structMNRCur.vline_pxl_high_thd = finalPos; SetDlgItemText(IDC_EDIT_HIGH_THD, strText); break;
		case IDC_SCROLLBAR_CNT_THD: m_structMNRCur.vline_cnt_thd = finalPos; SetDlgItemText(IDC_EDIT_CNT_THD, strText); break;
		case IDC_SCROLLBAR_GRAD_MIN: m_structMNRCur.vline_grad_min = finalPos; SetDlgItemText(IDC_EDIT_GRAD_MIN, strText); break;

		case IDC_SCROLLBAR_HLINE_CNT: m_structMNRCur.hline_cnt = finalPos; SetDlgItemText(IDC_EDIT_HLINE_CNT, strText); break;
		case IDC_SCROLLBAR_HLINE_GRAD_THD: m_structMNRCur.hline_grad_thd = finalPos; SetDlgItemText(IDC_EDIT_HLINE_GRAD_THD, strText); break;
		case IDC_SCROLLBAR_HLINE_PXL_THD: m_structMNRCur.hline_pxl_thd = finalPos; SetDlgItemText(IDC_EDIT_HLINE_PXL_THD, strText); break;

			// --- 5. CbCr UV 参数 ---
		case IDC_SCROLLBAR_CB_STT_IDX:
			if (m_pCbCruvParams) { m_pCbCruvParams->cb_stt_idx = finalPos; SetDlgItemText(IDC_EDIT_CB_STT_IDX, strText); }
			break;
		case IDC_STATIC_CR_STT_IDX:
			if (m_pCbCruvParams) { m_pCbCruvParams->cr_stt_idx = finalPos; SetDlgItemText(IDC_EDIT_CR_STT_IDX, strText); }
			break;
		case IDC_SCROLLBAR_CB_END_IDX:
			if (m_pCbCruvParams) { m_pCbCruvParams->cb_end_idx = finalPos; SetDlgItemText(IDC_EDIT_CB_END_IDX, strText); }
			break;
		case IDC_SCROLLBAR_CR_END_IDX:
			if (m_pCbCruvParams) { m_pCbCruvParams->cr_end_idx = finalPos; SetDlgItemText(IDC_EDIT_CR_END_IDX, strText); }
			break;
		case IDC_SCROLLBAR_UV_BLD_STR:
			if (m_pCbCruvParams) { m_pCbCruvParams->uv_bld_str = finalPos; SetDlgItemText(IDC_EDIT_UV_BLD_STR, strText); }
			break;

		default:
			break;
		}
		//ComputeSlope();
		//ComputeData();
		DrawCurve();
		UpdateUI();
		OnCbnSelchangeComboCurveType();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CMnrDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_cmbCurveType.AddString("sg2idx");
	m_cmbCurveType.AddString("lg2idx");
	m_cmbCurveType.AddString("grad2wt");
	m_cmbCurveType.AddString("dir_str");
	m_cmbCurveType.SetCurSel(0);
	m_cmbCbCruvIndex.AddString("0");
	m_cmbCbCruvIndex.AddString("1");
	m_cmbCbCruvIndex.AddString("2");
	m_cmbCbCruvIndex.AddString("3");
	m_cmbCbCruvIndex.SetCurSel(0);
	/*m_cmbMnrSRC_Index.AddString("0");
	m_cmbMnrSRC_Index.AddString("1");
	m_cmbMnrSRC_Index.AddString("2");
	m_cmbMnrSRC_Index.AddString("3");
	m_cmbMnrSRC_Index.AddString("4");
	m_cmbMnrSRC_Index.AddString("5");
	m_cmbMnrSRC_Index.SetCurSel(0);*/
	UpdateUI();
	OnCbnSelchangeComboCurveType();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void CMnrDlg::OnCbnSelchangeComboCbIndex()
{

	m_nCbIndex = m_cmbCbCruvIndex.GetCurSel();
	m_pCbCruvParams = &m_structMNRCur.para[m_cmbCbCruvIndex.GetCurSel()];
	InitCbCruv();
}


void CMnrDlg::OnCbnSelchangeComboCurveType()

{
	m_nCurCurveIndex = m_cmbCurveType.GetCurSel();
	if (m_nCurCurveIndex == 0) {
		m_pCurveParams = &m_structMNRCur.sg2idx;
	}
	else if (m_nCurCurveIndex == 1) {
		m_pCurveParams = &m_structMNRCur.lg2idx;
	}
	else if (m_nCurCurveIndex == 2) {
		m_pCurveParams = &m_structMNRCur.grad2wt;
	}
	else if (m_nCurCurveIndex == 3) {
		m_pCurveParams = &m_structMNRCur.dir_str;
	}
	UpdateUI();

	ComputeData();
    DrawCurve();

}
double CMnrDlg::TransferValue(BOOL bPointToValue, double value)
{
	if (bPointToValue)
	{
		if (value <= X_MAXVAL * 2 / 3)//reduce
		{
			value = value * 3 / 4;
		}
		else//enlarge
		{
			value = value - (X_MAXVAL * 2 / 3);
			value = (X_MAXVAL / 2) + (value * 3 / 2);
		}
	}
	else
	{
		if (value <= X_MAXVAL / 2)//enlarge
		{
			value = value * 4 / 3;
		}
		else//reduce
		{
			value = value - ((X_MAXVAL + 1) / 2);
			value = (X_MAXVAL * 2 / 3) + value * 2 / 3;
		}
	}

	return value;
}
void  CMnrDlg::ComputeData() {
	m_ptCurve[0].x = 0;
    m_ptCurve[0].y = m_pCurveParams->map_y[0];
    m_ptCurve[1].x = m_pCurveParams->map_x[0];
    m_ptCurve[1].y = m_pCurveParams->map_y[0];
    m_ptCurve[2].x = m_pCurveParams->map_x[1];
    m_ptCurve[2].y = m_pCurveParams->map_y[1];
    m_ptCurve[3].x = m_pCurveParams->map_x[2];
	m_ptCurve[3].y = m_pCurveParams->map_y[2];
    m_ptCurve[4].x = m_pCurveParams->map_x[3];
    m_ptCurve[4].y = m_pCurveParams->map_y[3];
    m_ptCurve[5].x = m_pCurveParams->map_x[4];
    m_ptCurve[5].y = m_pCurveParams->map_y[4];
	m_ptCurve[6].x = 255;
    m_ptCurve[6].y = m_pCurveParams->map_y[4];


	
}
void CMnrDlg::ComputeSlope() {
	m_pCurveParams->map_k[0] = getKValue(m_pCurveParams->map_x[0], m_pCurveParams->map_x[1], m_pCurveParams->map_y[0], m_pCurveParams->map_y[1], m_nCurCurveIndex);
	m_pCurveParams->map_k[1] = getKValue(m_pCurveParams->map_x[1], m_pCurveParams->map_x[2], m_pCurveParams->map_y[1], m_pCurveParams->map_y[2], m_nCurCurveIndex);
	m_pCurveParams->map_k[2] = getKValue(m_pCurveParams->map_x[2], m_pCurveParams->map_x[3], m_pCurveParams->map_y[2], m_pCurveParams->map_y[3], m_nCurCurveIndex);
	m_pCurveParams->map_k[3] = getKValue(m_pCurveParams->map_x[3], m_pCurveParams->map_x[4], m_pCurveParams->map_y[3], m_pCurveParams->map_y[4], m_nCurCurveIndex);
}

void CMnrDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 在此处添加消息处理程序代码
	// 不为绘图消息调用 CDialog::OnPaint()
	DrawCurve();
}
void CMnrDlg::DrawCurve()
{ 
	CRect rectPoint;
	CPoint pt;
	DPOINT dptValue;
	int i, j, penStyle, penThin, brushSize, tmpValue;
	double thrVal = 0, facVal = 0;
	COLORREF penColor;
	CMemDCEx MemDC(GetDlgItem(IDC_MNR_CURVE), GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.SetCoord(0, 0, X_MAXVAL , X_MAXVAL);
	double yValue[7];
	for (i = 0; i < 7; i++)
	{
		if (m_nSetPtSel == i)
		{
			if (m_bMovePt)
			{
				pt.x = abs(m_ptDropCur.x - m_rectCur.left);
				pt.y = abs(m_ptDropCur.y - m_rectCur.top);
				dptValue = MemDC.PointToValue(pt);
				dptValue.y = TransferValue(TRUE, dptValue.y);
				m_ptCurve[i].y = dptValue.y;
				if (i == 0) {

				}
				if (i > 0)
					m_ptCurve[i].x = dptValue.x;

				if (i == 1 || i == 0)
				{
					m_ptCurve[1].y = m_ptCurve[0].y = dptValue.y;
				}
				if (i == 5 || i ==6)
				{
					m_ptCurve[6].y = m_ptCurve[5].y = dptValue.y;
					

				}

				//m_pDlgTNR[m_nTNRTabSel].CalcSlope(pTNRSet);
			}
			else
			{
				dptValue.x = (double)m_ptCurve[i].x;
				dptValue.y = (double)m_ptCurve[i].y;
				pt = MemDC.ValueToPoint(dptValue.x, TransferValue(FALSE, dptValue.y));
			}

			pt.Offset(-50, -20);
			if (pt.x < 0) pt.x = 0;
			else if (pt.x + 100 > MemDC.m_rect.right) pt.x = MemDC.m_rect.right - 100;
			if (pt.y < 0) pt.y = 0;
			else if (pt.y + 15 > MemDC.m_rect.bottom) pt.x = MemDC.m_rect.bottom - 15;

			TCHAR szText[30] = _T("");
			CMemDCEx magMemDC(GetDlgItem(IDC_MNR_CURVE), CONST_COLOR_Y, CRect(pt, CSize(100, 15)));
			magMemDC.SetAutoBltBack(FALSE);
			magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			if (i == 0)
				sprintf_s(szText, _T("X=%d,Y%d=%d"), 0, i, (DWORD)dptValue.y);
			else
				sprintf_s(szText, _T("X%d=%d,Y%d=%d"), i - 1, (DWORD)dptValue.x, i, (DWORD)dptValue.y);
			magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE, 0);

			BLENDFUNCTION blend;
			blend.BlendOp = AC_SRC_OVER;
			blend.BlendFlags = 0;
			blend.SourceConstantAlpha = 160;
			blend.AlphaFormat = 0;

			AlphaBlend(MemDC.m_hDC, magMemDC.m_rect.left, magMemDC.m_rect.top, magMemDC.m_rect.Width(), magMemDC.m_rect.Height(),
				magMemDC.m_hDC, magMemDC.m_rect.left, magMemDC.m_rect.top, magMemDC.m_rect.Width(), magMemDC.m_rect.Height(), blend);
		}
	}
	{
		penStyle = PS_SOLID;
		penThin = 2;
		brushSize = 3;

		penColor = RGB(145, 44, 238);
		for (j = 0; j < 7; j++)
		{
			yValue[j] = TransferValue(FALSE, m_ptCurve[j].y);

		}
		MemDC.DrawValueColorLine(m_ptCurve[0].x, yValue[0], m_ptCurve[1].x, yValue[1], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(m_ptCurve[1].x, yValue[1], m_ptCurve[2].x, yValue[2], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(m_ptCurve[2].x, yValue[2], m_ptCurve[3].x, yValue[3], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(m_ptCurve[3].x, yValue[3], m_ptCurve[4].x, yValue[4], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(m_ptCurve[4].x, yValue[4], m_ptCurve[5].x, yValue[5], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(m_ptCurve[5].x, yValue[5], m_ptCurve[6].x, yValue[6], penStyle, penThin, penColor);

		MemDC.DrawValueColorLine(m_ptCurve[1].x, 0, m_ptCurve[1].x, yValue[1], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(m_ptCurve[2].x, 0, m_ptCurve[2].x, yValue[2], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(0, yValue[2], m_ptCurve[2].x, yValue[2], PS_DOT, 1, 0);


		MemDC.DrawValueColorLine(m_ptCurve[3].x, 0, m_ptCurve[3].x, yValue[3], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(0, yValue[3], m_ptCurve[3].x, yValue[3], PS_DOT, 1, 0);


		MemDC.DrawValueColorLine(m_ptCurve[4].x, 0, m_ptCurve[4].x, yValue[4], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(0, yValue[4], m_ptCurve[4].x, yValue[4], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(m_ptCurve[5].x, 0, m_ptCurve[5].x, yValue[5], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(0, yValue[5], m_ptCurve[5].x, yValue[5], PS_DOT, 1, 0);
		//MemDC.DrawValueColorLine(pTNRSet->x[3], 0, pTNRSet->x[3], yValue[3], PS_DOT, 1, 0);

		//MemDC.DrawValueColorLine(pTNRSet->x[4], 0, pTNRSet->x[4], yValue[4], PS_DOT, 1, 0);
		//MemDC.DrawValueColorLine(0, yValue[4], pTNRSet->x[4], yValue[4], PS_DOT, 1, 0);
		for (j = 0; j < 7; j++)
		{
			pt = MemDC.ValueToPoint(m_ptCurve[j].x, yValue[j]);
			if (m_ptCurve[j].x == 0)
				rectPoint = CRect(pt.x, pt.y - brushSize, pt.x + brushSize, pt.y + brushSize);
			else if (yValue[j] == X_MAXVAL)
				rectPoint = CRect(pt.x - brushSize, pt.y, pt.x + brushSize, pt.y + brushSize);
			else
				rectPoint = CRect(pt.x - (brushSize - 1), pt.y - (brushSize - 1), pt.x + (brushSize - 1), pt.y + (brushSize - 1));

			MemDC.FillRectColor(rectPoint, penColor);

		}


	}
}
CString CMnrDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("NR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

bool CMnrDlg::ImportXml(const CString& filepath)
{
	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(filepath)) {
		return false;
	}

	xml_node root = doc.child("root");
	if (!root) return false;

	for (int tabidx = 0; tabidx < MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		xml_node tab = root.find_child_by_attribute("table", "Name", tablist[tabidx].c_str());
		if (!tab) continue;

		xml_node mnr = tab.find_child_by_attribute("mode", "Name", "mnr");
		if (!mnr) continue;

		// 获取 "all" 配置节点
		xml_node config_all = mnr.find_child_by_attribute("config", "mode", "all");
		if (!config_all) continue;

		// ========== 1. 解析 para 数据 ==========
		xml_node para = config_all.find_child_by_attribute("data", "type", "para");
		if (para) {
			xml_node param = para.first_child();
			while (param) {
				const char* name = param.attribute("name").value();
				int value = atoi(param.attribute("DecValue").value());

				if (strcmp(name, "mnr_en") == 0)
					m_structMNRXml[tabidx].mnr_en = value;
				else if (strcmp(name, "mnr_demo_en") == 0)
					m_structMNRXml[tabidx].demo_en = value;
				else if (strcmp(name, "mnr_demo_mode") == 0)
					m_structMNRXml[tabidx].demo_mode = value;
				else if (strcmp(name, "debug_mode_en") == 0)
					m_structMNRXml[tabidx].debug_mode_en = value;
				else if (strcmp(name, "debug_mode") == 0)
					m_structMNRXml[tabidx].debug_mode = value;
				else if (strcmp(name, "dm_ls_str") == 0)
					m_structMNRXml[tabidx].ls_str = value;
				else if (strcmp(name, "dm_exmt_range") == 0)
					m_structMNRXml[tabidx].exmt_range = value;
				else if (strcmp(name, "dm_det_range") == 0)
					m_structMNRXml[tabidx].det_range = value;
				else if (strcmp(name, "dm_flt_out_lmt") == 0)
					m_structMNRXml[tabidx].flt_out_lmt = value;
				else if (strcmp(name, "mnr_demo_pos") == 0)
					m_structMNRXml[tabidx].demo_pos = value;
				else if (strcmp(name, "dm_ls_grad_ratio") == 0)
					m_structMNRXml[tabidx].ls_grad_ratio = value;
				else if (strcmp(name, "dm_grad_s_gain") == 0)
					m_structMNRXml[tabidx].grad_s.gain = value;
				else if (strcmp(name, "dm_grad_s_core") == 0)
					m_structMNRXml[tabidx].grad_s.core = value;
				else if (strcmp(name, "dm_grad_l_gain") == 0)
					m_structMNRXml[tabidx].grad_l.gain = value;
				else if (strcmp(name, "dm_grad_l_core") == 0)
					m_structMNRXml[tabidx].grad_l.core = value;

				param = param.next_sibling();
			}
		}

		// ========== 2. 解析 curve 数据 ==========
		xml_node curve = config_all.find_child_by_attribute("data", "type", "curve");
		if (curve) {
			xml_node param = curve.first_child();
			while (param) {
				const char* name = param.attribute("name").value();
				int value = atoi(param.attribute("DecValue").value());

				// sg
				if (strcmp(name, "dm_sg_gain") == 0)
					m_structMNRXml[tabidx].sg.gain = value;
				else if (strcmp(name, "dm_sg_core") == 0)
					m_structMNRXml[tabidx].sg.core = value;
				// sg2idx map
				else if (strcmp(name, "dm_sg2idx_map_x_0") == 0)
					m_structMNRXml[tabidx].sg2idx.map_x[0] = value;
				else if (strcmp(name, "dm_sg2idx_map_x_1") == 0)
					m_structMNRXml[tabidx].sg2idx.map_x[1] = value;
				else if (strcmp(name, "dm_sg2idx_map_x_2") == 0)
					m_structMNRXml[tabidx].sg2idx.map_x[2] = value;
				else if (strcmp(name, "dm_sg2idx_map_x_3") == 0)
					m_structMNRXml[tabidx].sg2idx.map_x[3] = value;
				else if (strcmp(name, "dm_sg2idx_map_x_4") == 0)
					m_structMNRXml[tabidx].sg2idx.map_x[4] = value;
				else if (strcmp(name, "dm_sg2idx_map_k_0") == 0)
					m_structMNRXml[tabidx].sg2idx.map_k[0] = value;
				else if (strcmp(name, "dm_sg2idx_map_k_1") == 0)
					m_structMNRXml[tabidx].sg2idx.map_k[1] = value;
				else if (strcmp(name, "dm_sg2idx_map_k_2") == 0)
					m_structMNRXml[tabidx].sg2idx.map_k[2] = value;
				else if (strcmp(name, "dm_sg2idx_map_k_3") == 0)
					m_structMNRXml[tabidx].sg2idx.map_k[3] = value;
				else if (strcmp(name, "dm_sg2idx_map_y_0") == 0)
					m_structMNRXml[tabidx].sg2idx.map_y[0] = value;
				else if (strcmp(name, "dm_sg2idx_map_y_1") == 0)
					m_structMNRXml[tabidx].sg2idx.map_y[1] = value;
				else if (strcmp(name, "dm_sg2idx_map_y_2") == 0)
					m_structMNRXml[tabidx].sg2idx.map_y[2] = value;
				else if (strcmp(name, "dm_sg2idx_map_y_3") == 0)
					m_structMNRXml[tabidx].sg2idx.map_y[3] = value;
				else if (strcmp(name, "dm_sg2idx_map_y_4") == 0)
					m_structMNRXml[tabidx].sg2idx.map_y[4] = value;
				else if (strcmp(name, "dm_sg2idx_map_min") == 0)
					m_structMNRXml[tabidx].sg2idx.map_min = value;
				else if (strcmp(name, "dm_sg2idx_map_max") == 0)
					m_structMNRXml[tabidx].sg2idx.map_max = value;
				// lg
				else if (strcmp(name, "dm_lg_gain") == 0)
					m_structMNRXml[tabidx].lg.gain = value;
				else if (strcmp(name, "dm_lg_core") == 0)
					m_structMNRXml[tabidx].lg.core = value;
				// lg2idx map
				else if (strcmp(name, "dm_lg2idx_map_x_0") == 0)
					m_structMNRXml[tabidx].lg2idx.map_x[0] = value;
				else if (strcmp(name, "dm_lg2idx_map_x_1") == 0)
					m_structMNRXml[tabidx].lg2idx.map_x[1] = value;
				else if (strcmp(name, "dm_lg2idx_map_x_2") == 0)
					m_structMNRXml[tabidx].lg2idx.map_x[2] = value;
				else if (strcmp(name, "dm_lg2idx_map_x_3") == 0)
					m_structMNRXml[tabidx].lg2idx.map_x[3] = value;
				else if (strcmp(name, "dm_lg2idx_map_x_4") == 0)
					m_structMNRXml[tabidx].lg2idx.map_x[4] = value;
				else if (strcmp(name, "dm_lg2idx_map_k_0") == 0)
					m_structMNRXml[tabidx].lg2idx.map_k[0] = value;
				else if (strcmp(name, "dm_lg2idx_map_k_1") == 0)
					m_structMNRXml[tabidx].lg2idx.map_k[1] = value;
				else if (strcmp(name, "dm_lg2idx_map_k_2") == 0)
					m_structMNRXml[tabidx].lg2idx.map_k[2] = value;
				else if (strcmp(name, "dm_lg2idx_map_k_3") == 0)
					m_structMNRXml[tabidx].lg2idx.map_k[3] = value;
				else if (strcmp(name, "dm_lg2idx_map_y_0") == 0)
					m_structMNRXml[tabidx].lg2idx.map_y[0] = value;
				else if (strcmp(name, "dm_lg2idx_map_y_1") == 0)
					m_structMNRXml[tabidx].lg2idx.map_y[1] = value;
				else if (strcmp(name, "dm_lg2idx_map_y_2") == 0)
					m_structMNRXml[tabidx].lg2idx.map_y[2] = value;
				else if (strcmp(name, "dm_lg2idx_map_y_3") == 0)
					m_structMNRXml[tabidx].lg2idx.map_y[3] = value;
				else if (strcmp(name, "dm_lg2idx_map_y_4") == 0)
					m_structMNRXml[tabidx].lg2idx.map_y[4] = value;
				else if (strcmp(name, "dm_lg2idx_map_min") == 0)
					m_structMNRXml[tabidx].lg2idx.map_min = value;
				else if (strcmp(name, "dm_lg2idx_map_max") == 0)
					m_structMNRXml[tabidx].lg2idx.map_max = value;
				// grad2wt map
				else if (strcmp(name, "dm_grad2wt_map_x_0") == 0)
					m_structMNRXml[tabidx].grad2wt.map_x[0] = value;
				else if (strcmp(name, "dm_grad2wt_map_x_1") == 0)
					m_structMNRXml[tabidx].grad2wt.map_x[1] = value;
				else if (strcmp(name, "dm_grad2wt_map_x_2") == 0)
					m_structMNRXml[tabidx].grad2wt.map_x[2] = value;
				else if (strcmp(name, "dm_grad2wt_map_x_3") == 0)
					m_structMNRXml[tabidx].grad2wt.map_x[3] = value;
				else if (strcmp(name, "dm_grad2wt_map_x_4") == 0)
					m_structMNRXml[tabidx].grad2wt.map_x[4] = value;
				else if (strcmp(name, "dm_grad2wt_map_k_0") == 0)
					m_structMNRXml[tabidx].grad2wt.map_k[0] = value;
				else if (strcmp(name, "dm_grad2wt_map_k_1") == 0)
					m_structMNRXml[tabidx].grad2wt.map_k[1] = value;
				else if (strcmp(name, "dm_grad2wt_map_k_2") == 0)
					m_structMNRXml[tabidx].grad2wt.map_k[2] = value;
				else if (strcmp(name, "dm_grad2wt_map_k_3") == 0)
					m_structMNRXml[tabidx].grad2wt.map_k[3] = value;
				else if (strcmp(name, "dm_grad2wt_map_y_0") == 0)
					m_structMNRXml[tabidx].grad2wt.map_y[0] = value;
				else if (strcmp(name, "dm_grad2wt_map_y_1") == 0)
					m_structMNRXml[tabidx].grad2wt.map_y[1] = value;
				else if (strcmp(name, "dm_grad2wt_map_y_2") == 0)
					m_structMNRXml[tabidx].grad2wt.map_y[2] = value;
				else if (strcmp(name, "dm_grad2wt_map_y_3") == 0)
					m_structMNRXml[tabidx].grad2wt.map_y[3] = value;
				else if (strcmp(name, "dm_grad2wt_map_y_4") == 0)
					m_structMNRXml[tabidx].grad2wt.map_y[4] = value;
				else if (strcmp(name, "dm_grad2wt_map_min") == 0)
					m_structMNRXml[tabidx].grad2wt.map_min = value;
				else if (strcmp(name, "dm_grad2wt_map_max") == 0)
					m_structMNRXml[tabidx].grad2wt.map_max = value;
				// dir_str map
				else if (strcmp(name, "dm_dir_str_map_x_0") == 0)
					m_structMNRXml[tabidx].dir_str.map_x[0] = value;
				else if (strcmp(name, "dm_dir_str_map_x_1") == 0)
					m_structMNRXml[tabidx].dir_str.map_x[1] = value;
				else if (strcmp(name, "dm_dir_str_map_x_2") == 0)
					m_structMNRXml[tabidx].dir_str.map_x[2] = value;
				else if (strcmp(name, "dm_dir_str_map_x_3") == 0)
					m_structMNRXml[tabidx].dir_str.map_x[3] = value;
				else if (strcmp(name, "dm_dir_str_map_x_4") == 0)
					m_structMNRXml[tabidx].dir_str.map_x[4] = value;
				else if (strcmp(name, "dm_dir_str_map_k_0") == 0)
					m_structMNRXml[tabidx].dir_str.map_k[0] = value;
				else if (strcmp(name, "dm_dir_str_map_k_1") == 0)
					m_structMNRXml[tabidx].dir_str.map_k[1] = value;
				else if (strcmp(name, "dm_dir_str_map_k_2") == 0)
					m_structMNRXml[tabidx].dir_str.map_k[2] = value;
				else if (strcmp(name, "dm_dir_str_map_k_3") == 0)
					m_structMNRXml[tabidx].dir_str.map_k[3] = value;
				else if (strcmp(name, "dm_dir_str_map_y_0") == 0)
					m_structMNRXml[tabidx].dir_str.map_y[0] = value;
				else if (strcmp(name, "dm_dir_str_map_y_1") == 0)
					m_structMNRXml[tabidx].dir_str.map_y[1] = value;
				else if (strcmp(name, "dm_dir_str_map_y_2") == 0)
					m_structMNRXml[tabidx].dir_str.map_y[2] = value;
				else if (strcmp(name, "dm_dir_str_map_y_3") == 0)
					m_structMNRXml[tabidx].dir_str.map_y[3] = value;
				else if (strcmp(name, "dm_dir_str_map_y_4") == 0)
					m_structMNRXml[tabidx].dir_str.map_y[4] = value;
				else if (strcmp(name, "dm_dir_str_map_min") == 0)
					m_structMNRXml[tabidx].dir_str.map_min = value;
				else if (strcmp(name, "dm_dir_str_map_max") == 0)
					m_structMNRXml[tabidx].dir_str.map_max = value;

				param = param.next_sibling();
			}
		}

		// ========== 3. 解析 lr 数据 ==========
		xml_node lr = config_all.find_child_by_attribute("data", "type", "lr");
		if (lr) {
			xml_node param = lr.first_child();
			while (param) {
				const char* name = param.attribute("name").value();
				int value = atoi(param.attribute("DecValue").value());

				if (strcmp(name, "dm_lr_en") == 0)
					m_structMNRXml[tabidx].lr_en = value;
				else if (strcmp(name, "dm_lr_grad_core") == 0)
					m_structMNRXml[tabidx].lr_grad_core = value;
				else if (strcmp(name, "dm_lr_sml_min0") == 0)
					m_structMNRXml[tabidx].lr_sml_min0 = value;
				else if (strcmp(name, "dm_lr_sml_min1") == 0)
					m_structMNRXml[tabidx].lr_sml_min1 = value;
				else if (strcmp(name, "dm_lr_sml_max0") == 0)
					m_structMNRXml[tabidx].lr_sml_max0 = value;
				else if (strcmp(name, "dm_lr_grad_x_gain") == 0)
					m_structMNRXml[tabidx].lr_grad_x_gain = value;
				else if (strcmp(name, "dm_lr_grad_y_gain") == 0)
					m_structMNRXml[tabidx].lr_grad_y_gain = value;
				else if (strcmp(name, "dm_lr_dstb_thd0") == 0)
					m_structMNRXml[tabidx].lr_dstb_thd0 = value;
				else if (strcmp(name, "dm_lr_dstb_thd1") == 0)
					m_structMNRXml[tabidx].lr_dstb_thd1 = value;
				else if (strcmp(name, "dm_lr_dstb_thd2") == 0)
					m_structMNRXml[tabidx].lr_dstb_thd2 = value;
				else if (strcmp(name, "dm_lr_grad_thd0") == 0)
					m_structMNRXml[tabidx].lr_grad_thd0 = value;
				else if (strcmp(name, "dm_lr_grad_thd1") == 0)
					m_structMNRXml[tabidx].lr_grad_thd1 = value;
				else if (strcmp(name, "dm_lr_grad_thd2") == 0)
					m_structMNRXml[tabidx].lr_grad_thd2 = value;
				else if (strcmp(name, "dm_lr_map_lut_0") == 0)
					m_structMNRXml[tabidx].lr_map_lut[0] = value;
				else if (strcmp(name, "dm_lr_map_lut_1") == 0)
					m_structMNRXml[tabidx].lr_map_lut[1] = value;
				else if (strcmp(name, "dm_lr_map_lut_2") == 0)
					m_structMNRXml[tabidx].lr_map_lut[2] = value;
				else if (strcmp(name, "dm_lr_map_lut_3") == 0)
					m_structMNRXml[tabidx].lr_map_lut[3] = value;
				else if (strcmp(name, "dm_lr_map_lut_4") == 0)
					m_structMNRXml[tabidx].lr_map_lut[4] = value;
				else if (strcmp(name, "dm_lr_map_lut_5") == 0)
					m_structMNRXml[tabidx].lr_map_lut[5] = value;
				else if (strcmp(name, "dm_lr_map_lut_6") == 0)
					m_structMNRXml[tabidx].lr_map_lut[6] = value;
				else if (strcmp(name, "dm_lr_map_lut_7") == 0)
					m_structMNRXml[tabidx].lr_map_lut[7] = value;

				param = param.next_sibling();
			}
		}

		// ========== 4. 解析 line_para 数据 ==========
		xml_node line = config_all.find_child_by_attribute("data", "type", "line_para");
		if (line) {
			xml_node param = line.first_child();
			while (param) {
				const char* name = param.attribute("name").value();
				int value = atoi(param.attribute("DecValue").value());

				if (strcmp(name, "dm_detail_ptt_en") == 0)
					m_structMNRXml[tabidx].detail_ptt_en = value;
				else if (strcmp(name, "dm_detail_type") == 0)
					m_structMNRXml[tabidx].detail_type = value;
				else if (strcmp(name, "dm_hline_cnt") == 0)
					m_structMNRXml[tabidx].hline_cnt = value;
				else if (strcmp(name, "dm_hline_grad_thd") == 0)
					m_structMNRXml[tabidx].hline_grad_thd = value;
				else if (strcmp(name, "dm_hline_pxl_thd") == 0)
					m_structMNRXml[tabidx].hline_pxl_thd = value;
				else if (strcmp(name, "dm_vline_cnt") == 0)
					m_structMNRXml[tabidx].vline_cnt = value;
				else if (strcmp(name, "dm_vline_cnt1") == 0)
					m_structMNRXml[tabidx].vline_cnt1 = value;
				else if (strcmp(name, "dm_vline_grad_min") == 0)
					m_structMNRXml[tabidx].vline_grad_min = value;
				else if (strcmp(name, "dm_vline_grad_max") == 0)
					m_structMNRXml[tabidx].vline_grad_max = value;
				else if (strcmp(name, "dm_vline_pxl_thd") == 0)
					m_structMNRXml[tabidx].vline_pxl_thd = value;
				else if (strcmp(name, "dm_vline_hit_thd") == 0)
					m_structMNRXml[tabidx].vline_hit_thd = value;
				else if (strcmp(name, "dm_vline_pxl_low_thd") == 0)
					m_structMNRXml[tabidx].vline_pxl_low_thd = value;
				else if (strcmp(name, "dm_vline_pxl_high_thd") == 0)
					m_structMNRXml[tabidx].vline_pxl_high_thd = value;
				else if (strcmp(name, "dm_vline_cnt_thd") == 0)
					m_structMNRXml[tabidx].vline_cnt_thd = value;

				param = param.next_sibling();
			}
		}

		// ========== 5. 解析 winstr 数据 ==========
		xml_node winstr = config_all.find_child_by_attribute("data", "type", "winstr");
		if (winstr) {
			xml_node param = winstr.first_child();
			while (param) {
				const char* name = param.attribute("name").value();
				int value = atoi(param.attribute("DecValue").value());

				// 解析 4x8 的 lut 表
				for (int r = 0; r < 4; r++) {
					for (int c = 0; c < 8; c++) {
						char expected[64];
						sprintf_s(expected, "dm_winstr_map_lut_%d_%d", r, c);
						if (strcmp(name, expected) == 0) {
							m_structMNRXml[tabidx].winstr_map_lut[r][c] = value;
							break;
						}
					}
				}

				param = param.next_sibling();
			}
		}

		// ========== 6. 解析 chroma_para 数据 ==========
		xml_node chroma = config_all.find_child_by_attribute("data", "type", "chroma_para");
		if (chroma) {
			xml_node param = chroma.first_child();
			while (param) {
				const char* name = param.attribute("name").value();
				int value = atoi(param.attribute("DecValue").value());

				if (strcmp(name, "dm_uv_update_en") == 0)
					m_structMNRXml[tabidx].uv_update_en = value;
				else if (strcmp(name, "dm_cb0_stt_idx") == 0)
					m_structMNRXml[tabidx].para[0].cb_stt_idx = value;
				else if (strcmp(name, "dm_cb0_end_idx") == 0)
					m_structMNRXml[tabidx].para[0].cb_end_idx = value;
				else if (strcmp(name, "dm_cr0_stt_idx") == 0)
					m_structMNRXml[tabidx].para[0].cr_stt_idx = value;
				else if (strcmp(name, "dm_cr0_end_idx") == 0)
					m_structMNRXml[tabidx].para[0].cr_end_idx = value;
				else if (strcmp(name, "dm_uv0_bld_str") == 0)
					m_structMNRXml[tabidx].para[0].uv_bld_str = value;
				else if (strcmp(name, "dm_uv0_ls_en") == 0)
					m_structMNRXml[tabidx].para[0].uv_ls_en = value;
				else if (strcmp(name, "dm_uv0_lr_en") == 0)
					m_structMNRXml[tabidx].para[0].uv_lr_en = value;
				else if (strcmp(name, "dm_cb1_stt_idx") == 0)
					m_structMNRXml[tabidx].para[1].cb_stt_idx = value;
				else if (strcmp(name, "dm_cb1_end_idx") == 0)
					m_structMNRXml[tabidx].para[1].cb_end_idx = value;
				else if (strcmp(name, "dm_cr1_stt_idx") == 0)
					m_structMNRXml[tabidx].para[1].cr_stt_idx = value;
				else if (strcmp(name, "dm_cr1_end_idx") == 0)
					m_structMNRXml[tabidx].para[1].cr_end_idx = value;
				else if (strcmp(name, "dm_uv1_bld_str") == 0)
					m_structMNRXml[tabidx].para[1].uv_bld_str = value;
				else if (strcmp(name, "dm_uv1_ls_en") == 0)
					m_structMNRXml[tabidx].para[1].uv_ls_en = value;
				else if (strcmp(name, "dm_uv1_lr_en") == 0)
					m_structMNRXml[tabidx].para[1].uv_lr_en = value;
				else if (strcmp(name, "dm_cb2_stt_idx") == 0)
					m_structMNRXml[tabidx].para[2].cb_stt_idx = value;
				else if (strcmp(name, "dm_cb2_end_idx") == 0)
					m_structMNRXml[tabidx].para[2].cb_end_idx = value;
				else if (strcmp(name, "dm_cr2_stt_idx") == 0)
					m_structMNRXml[tabidx].para[2].cr_stt_idx = value;
				else if (strcmp(name, "dm_cr2_end_idx") == 0)
					m_structMNRXml[tabidx].para[2].cr_end_idx = value;
				else if (strcmp(name, "dm_uv2_bld_str") == 0)
					m_structMNRXml[tabidx].para[2].uv_bld_str = value;
				else if (strcmp(name, "dm_uv2_ls_en") == 0)
					m_structMNRXml[tabidx].para[2].uv_ls_en = value;
				else if (strcmp(name, "dm_uv2_lr_en") == 0)
					m_structMNRXml[tabidx].para[2].uv_lr_en = value;
				else if (strcmp(name, "dm_cb3_stt_idx") == 0)
					m_structMNRXml[tabidx].para[3].cb_stt_idx = value;
				else if (strcmp(name, "dm_cb3_end_idx") == 0)
					m_structMNRXml[tabidx].para[3].cb_end_idx = value;
				else if (strcmp(name, "dm_cr3_stt_idx") == 0)
					m_structMNRXml[tabidx].para[3].cr_stt_idx = value;
				else if (strcmp(name, "dm_cr3_end_idx") == 0)
					m_structMNRXml[tabidx].para[3].cr_end_idx = value;
				else if (strcmp(name, "dm_uv3_bld_str") == 0)
					m_structMNRXml[tabidx].para[3].uv_bld_str = value;
				else if (strcmp(name, "dm_uv3_ls_en") == 0)
					m_structMNRXml[tabidx].para[3].uv_ls_en = value;
				else if (strcmp(name, "dm_uv3_lr_en") == 0)
					m_structMNRXml[tabidx].para[3].uv_lr_en = value;

				param = param.next_sibling();
			}
		}
		/*
		// ========== 7. 解析 weak/medium/strong 的 dm_str ==========
		// weak
		xml_node config_weak = mnr.find_child_by_attribute("config", "mode", "weak");
		if (config_weak) {
			xml_node param = config_weak.first_child();
			while (param) {
				if (strcmp(param.attribute("Name").value(), "dm_str") == 0) {
					m_structMNRXml[tabidx].dm_str_weak = atoi(param.attribute("DecValue").value());
					break;
				}
				param = param.next_sibling();
			}
		}
		*/
		// medium
		xml_node config_medium = mnr.find_child_by_attribute("config", "mode", "medium");
		if (config_medium) {
			xml_node param = config_medium.first_child();
			while (param) {
				if (strcmp(param.attribute("name").value(), "dm_str") == 0) {
					m_structMNRXml[tabidx].strength = atoi(param.attribute("DecValue").value());
					break;
				}
				param = param.next_sibling();
			}
		}
		/*
		// strong
		xml_node config_strong = mnr.find_child_by_attribute("config", "mode", "strong");
		if (config_strong) {
			xml_node param = config_strong.first_child();
			while (param) {
				if (strcmp(param.attribute("Name").value(), "dm_str") == 0) {
					m_structMNRXml[tabidx].dm_str_strong = atoi(param.attribute("DecValue").value());
					break;
				}
				param = param.next_sibling();
			}
		}*/
	}
	memcpy(&m_structMNRCur, &m_structMNRXml[g_pNoiseReduction->m_nNRMapIdxSel], sizeof(MNR));
	m_pCbCruvParams = &m_structMNRCur.para[0];
	//UpdateUI();


	return true;
}


void CMnrDlg::OnCbnSelchangeComboNrSrcIndex()
{

	memcpy(&m_structMNRCur,&m_structMNRXml[g_pNoiseReduction->m_nNRMapIdxSel],sizeof(MNR));
	m_nCurCurveIndex = m_cmbCurveType.GetCurSel();
	if (m_nCurCurveIndex == 0) {
		m_pCurveParams = &m_structMNRCur.sg2idx;
	}
	else if (m_nCurCurveIndex == 1) {
		m_pCurveParams = &m_structMNRCur.lg2idx;
	}
	else if (m_nCurCurveIndex == 2) {
		m_pCurveParams = &m_structMNRCur.grad2wt;
	}
	else if (m_nCurCurveIndex == 3) {
		m_pCurveParams = &m_structMNRCur.dir_str;
	}
    UpdateUI();
	OnCbnSelchangeComboCurveType();
}


void CMnrDlg::OnBnClickedBtnNrImportvalue()
{
	BOOL bRet = FALSE;
	if (g_CFrmConnect->m_bTvConnect) {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);
		//bRet = ImportXml(nSelection);
	}
	else
	{
		//bRet = ImportXml(100);
	}
    if (bRet)
    {

        UpdateUI();
		OnCbnSelchangeComboCurveType();
    }

}


void CMnrDlg::OnBnClickedBtnNrExportvalue()
{
	/*bool ret = ExportXml();
	if (ret) {
		AfxMessageBox("Export MNR Data to xml Success!");
	}
	else {
		AfxMessageBox("Export MNR Data to xml failed!");
	}*/
}
