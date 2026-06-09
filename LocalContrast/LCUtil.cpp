#include "stdafx.h"
#include "LCUtil.h"

LocalContrastPara LCUtil::m_lcParamCompare;

void LCUtil::InitCompareBase(LocalContrastPara lcPara)
{
	LCUtil::m_lcParamCompare = lcPara;
}

CString LCUtil::DumpRegDiffFromLastChange(LocalContrastPara lcPara)
{
	CString diffMsg;
	diffMsg += DiffInteger("hw_para_common.lc_enable", m_lcParamCompare.hw_para_common.lc_enable, lcPara.hw_para_common.lc_enable);
	diffMsg += DiffInteger("hw_para_common.lc_bypass", m_lcParamCompare.hw_para_common.lc_bypass, lcPara.hw_para_common.lc_bypass);
	diffMsg += DiffInteger("hw_para_common.lc_bl_zone_hor_num", m_lcParamCompare.hw_para_common.lc_bl_zone_hor_num, lcPara.hw_para_common.lc_bl_zone_hor_num);
	diffMsg += DiffInteger("hw_para_common.lc_bl_zone_ver_num", m_lcParamCompare.hw_para_common.lc_bl_zone_ver_num, lcPara.hw_para_common.lc_bl_zone_ver_num);
	diffMsg += DiffInteger("hw_para_common.reg_chroma_prove_en", m_lcParamCompare.hw_para_common.reg_chroma_prove_en, lcPara.hw_para_common.reg_chroma_prove_en);
	diffMsg += DiffInteger("hw_para_common.lc_chroma_gain_min", m_lcParamCompare.hw_para_common.lc_chroma_gain_min, lcPara.hw_para_common.lc_chroma_gain_min);
	diffMsg += DiffInteger("hw_para_common.lc_chroma_gain_max", m_lcParamCompare.hw_para_common.lc_chroma_gain_max, lcPara.hw_para_common.lc_chroma_gain_max);
	diffMsg += DiffInteger("hw_para_common.reg_chroma_prove_x0", m_lcParamCompare.hw_para_common.reg_chroma_prove_x0, lcPara.hw_para_common.reg_chroma_prove_x0);
	diffMsg += DiffInteger("hw_para_common.reg_chroma_prove_x1", m_lcParamCompare.hw_para_common.reg_chroma_prove_x1, lcPara.hw_para_common.reg_chroma_prove_x1);
	diffMsg += DiffInteger("hw_para_common.reg_chroma_prove_s0", m_lcParamCompare.hw_para_common.reg_chroma_prove_s0, lcPara.hw_para_common.reg_chroma_prove_s0);
	diffMsg += DiffInteger("hw_para_common.reg_chroma_prove_s1", m_lcParamCompare.hw_para_common.reg_chroma_prove_s1, lcPara.hw_para_common.reg_chroma_prove_s1);
	diffMsg += DiffInteger("hw_para_common.lc_before_eq", m_lcParamCompare.hw_para_common.lc_before_eq, lcPara.hw_para_common.lc_before_eq);
	diffMsg += DiffInteger("hw_para_common.decrease_luma_c_enhance_en", m_lcParamCompare.hw_para_common.decrease_luma_c_enhance_en, lcPara.hw_para_common.decrease_luma_c_enhance_en);
	diffMsg += DiffInteger("hw_para_common.hist_filter_en", m_lcParamCompare.hw_para_common.hist_filter_en, lcPara.hw_para_common.hist_filter_en);
	diffMsg += DiffInteger("hw_para_common.hist_filter_num", m_lcParamCompare.hw_para_common.hist_filter_num, lcPara.hw_para_common.hist_filter_num);
	diffMsg += DiffInteger("hw_para_common.hist_denominator_bit0", m_lcParamCompare.hw_para_common.hist_denominator_bit0, lcPara.hw_para_common.hist_denominator_bit0);
	diffMsg += DiffInteger("hw_para_common.hist_denominator_bit1", m_lcParamCompare.hw_para_common.hist_denominator_bit1, lcPara.hw_para_common.hist_denominator_bit1);
	diffMsg += DiffInteger("hw_para_common.hist_denominator_bit2", m_lcParamCompare.hw_para_common.hist_denominator_bit2, lcPara.hw_para_common.hist_denominator_bit2);
	diffMsg += DiffInteger("hw_para_common.hist_denominator_bit3", m_lcParamCompare.hw_para_common.hist_denominator_bit3, lcPara.hw_para_common.hist_denominator_bit3);

	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 15; j++) {
			CString tmpMsg;
			tmpMsg.Format("hw_para_common.curve_lope[%d][%d]", i, j);
			diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.hw_para_common.curve_lope.curve_slope[i][j], lcPara.hw_para_common.curve_lope.curve_slope[i][j]);
		}
	}

	diffMsg += DiffInteger("hw_param_mode[0].reg_luma_level", m_lcParamCompare.hw_para_mode[0].reg_luma_level, lcPara.hw_para_mode[0].reg_luma_level);
	diffMsg += DiffInteger("hw_param_mode[1].reg_luma_level", m_lcParamCompare.hw_para_mode[1].reg_luma_level, lcPara.hw_para_mode[1].reg_luma_level);
	diffMsg += DiffInteger("hw_param_mode[2].reg_luma_level", m_lcParamCompare.hw_para_mode[2].reg_luma_level, lcPara.hw_para_mode[2].reg_luma_level);
	diffMsg += DiffInteger("reg_luma_level_selected", m_lcParamCompare.reg_luma_level_selected, lcPara.reg_luma_level_selected);

	/*
	for (int i = 0; i < 6; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.LC_Ratio[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.LC_Ratio[i], lcPara.sw_para_common.LC_Ratio[i]);
	}

	for (int i = 0; i < 8; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.VarCondEn[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.VarCondEn[i], lcPara.sw_para_common.VarCondEn[i]);
	}

	for (int i = 0; i < 5; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.LC_Factor[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.LC_Factor[i], lcPara.sw_para_common.LC_Factor[i]);
	}

	diffMsg += DiffInteger("sw_para_common.LC_Filter_Alpha_Temporal", m_lcParamCompare.sw_para_common.LC_Filter_Alpha_Temporal, lcPara.sw_para_common.LC_Filter_Alpha_Temporal);
	diffMsg += DiffInteger("sw_para_common.LC_Filter_Temporal_Diff_Max", m_lcParamCompare.sw_para_common.LC_Filter_Temporal_Diff_Max, lcPara.sw_para_common.LC_Filter_Temporal_Diff_Max);
	diffMsg += DiffInteger("sw_para_common.LC_Filter_Temporal_Diff_Min", m_lcParamCompare.sw_para_common.LC_Filter_Temporal_Diff_Min, lcPara.sw_para_common.LC_Filter_Temporal_Diff_Min);
	diffMsg += DiffInteger("sw_para_common.LC_Filter_Alpha_Spatial", m_lcParamCompare.sw_para_common.LC_Filter_Alpha_Spatial, lcPara.sw_para_common.LC_Filter_Alpha_Spatial);
	diffMsg += DiffInteger("sw_para_common.LC_BLK_Spatial_Filter_En", m_lcParamCompare.sw_para_common.LC_BLK_Spatial_Filter_En, lcPara.sw_para_common.LC_BLK_Spatial_Filter_En);
	diffMsg += DiffInteger("sw_para_common.LC_BLK_Spatial_Filter_N", m_lcParamCompare.sw_para_common.LC_BLK_Spatial_Filter_N, lcPara.sw_para_common.LC_BLK_Spatial_Filter_N);
	diffMsg += DiffInteger("sw_para_common.LC_BLK_Pure_Color_Filter_En", m_lcParamCompare.sw_para_common.LC_BLK_Pure_Color_Filter_En, lcPara.sw_para_common.LC_BLK_Pure_Color_Filter_En);
	diffMsg += DiffInteger("sw_para_common.LC_BLK_Pure_Color_Filter_N", m_lcParamCompare.sw_para_common.LC_BLK_Pure_Color_Filter_N, lcPara.sw_para_common.LC_BLK_Pure_Color_Filter_N);

	for (int i = 0; i < 3; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.LC_BLK_Pure_Gain[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.LC_BLK_Pure_Gain[i], lcPara.sw_para_common.LC_BLK_Pure_Gain[i]);
	}

	for (int i = 0; i < 4; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.LC_BLK_Pure_Luma_Th[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.LC_BLK_Pure_Luma_Th[i], lcPara.sw_para_common.LC_BLK_Pure_Luma_Th[i]);
	}

	diffMsg += DiffInteger("sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En", m_lcParamCompare.sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En, lcPara.sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En);

	for (int i = 0; i < 2; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.LC_BLK_Pure_Color_Th[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.LC_BLK_Pure_Color_Th[i], lcPara.sw_para_common.LC_BLK_Pure_Color_Th[i]);
	}

	for (int i = 0; i < 2; i++) {
		CString tmpMsg;
		tmpMsg.Format("sw_para_common.LC_BLK_Pure_Color_Global_Alpha[%d]", i);
		diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_common.LC_BLK_Pure_Color_Global_Alpha[i], lcPara.sw_para_common.LC_BLK_Pure_Color_Global_Alpha[i]);
	}

	diffMsg += DiffInteger("sw_para_common.Default_Contrast_En", m_lcParamCompare.sw_para_common.Default_Contrast_En, lcPara.sw_para_common.Default_Contrast_En);
	diffMsg += DiffInteger("sw_para_common.Dark_Th", m_lcParamCompare.sw_para_common.Dark_Th, lcPara.sw_para_common.Dark_Th);
	diffMsg += DiffInteger("sw_para_common.Bright_Th", m_lcParamCompare.sw_para_common.Bright_Th, lcPara.sw_para_common.Bright_Th);
	diffMsg += DiffInteger("sw_para_common.Dark_Alpha", m_lcParamCompare.sw_para_common.Dark_Alpha, lcPara.sw_para_common.Dark_Alpha);
	diffMsg += DiffInteger("sw_para_common.Bright_Alpha", m_lcParamCompare.sw_para_common.Bright_Alpha, lcPara.sw_para_common.Bright_Alpha);
	diffMsg += DiffInteger("sw_para_common.Blk_SC_Detect_En", m_lcParamCompare.sw_para_common.Blk_SC_Detect_En, lcPara.sw_para_common.Blk_SC_Detect_En);
	diffMsg += DiffInteger("sw_para_common.BLK_Use_Global_Scene_Alpha_En", m_lcParamCompare.sw_para_common.BLK_Use_Global_Scene_Alpha_En, lcPara.sw_para_common.BLK_Use_Global_Scene_Alpha_En);
	diffMsg += DiffInteger("sw_para_common.Global_Use_Global_Scene_Alpha_En", m_lcParamCompare.sw_para_common.Global_Use_Global_Scene_Alpha_En, lcPara.sw_para_common.Global_Use_Global_Scene_Alpha_En);
	diffMsg += DiffInteger("sw_para_common.BLK_Brightness_Adj_En", m_lcParamCompare.sw_para_common.BLK_Brightness_Adj_En, lcPara.sw_para_common.BLK_Brightness_Adj_En);
	diffMsg += DiffInteger("sw_para_common.Global_Brightness_Adj_en", m_lcParamCompare.sw_para_common.Global_Brightness_Adj_en, lcPara.sw_para_common.Global_Brightness_Adj_en);

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 4; j++) {
			CString tmpMsg;
			tmpMsg.Format("sw_para_mode[%d].Default_Contrast_Alpha[%d]", i, j);
			diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_mode[i].Default_Contrast_Alpha[j], lcPara.sw_para_mode[i].Default_Contrast_Alpha[j]);
		}
	}

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 4; j++) {
			CString tmpMsg;
			tmpMsg.Format("sw_para_mode[%d].BLK_EQ_Strength[%d]", i, j);
			diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_mode[i].BLK_EQ_Strength[j], lcPara.sw_para_mode[i].BLK_EQ_Strength[j]);
		}
	}

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 4; j++) {
			CString tmpMsg;
			tmpMsg.Format("sw_para_mode[%d].Global_EQ_Strength[%d]", i, j);
			diffMsg += DiffInteger(tmpMsg, m_lcParamCompare.sw_para_mode[i].Global_EQ_Strength[j], lcPara.sw_para_mode[i].Global_EQ_Strength[j]);
		}
	}*/

	m_lcParamCompare = lcPara;

	return diffMsg;
}

CString LCUtil::DiffInteger(CString memberName, UINT32 valueOld, UINT32 valueNew)
{
	//if (valueOld == valueNew)
	//{
	//	return _T("");
	//}

	CString msg;
	msg.Format(_T("%s=%d,"), memberName, valueNew);
	return msg;
}