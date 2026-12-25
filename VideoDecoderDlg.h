#if !defined(AFX_VIDEODECODERDLG_H__1167D6B3_7F5F_444C_A947_C2513674832F__INCLUDED_)
#define AFX_VIDEODECODERDLG_H__1167D6B3_7F5F_444C_A947_C2513674832F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderDlg.h : header file
//
#define ITEM_ALL -1

#define COMMON_SEL_NORMAL		0
#define COMMON_SEL_CURRENT_GET	1

#define VD_TAB_SEL_IMAGE_ENHANCE 0
#define VD_TAB_SEL_MARGIN_LINEAR 1
#define VD_TAB_SEL_FILTER_ADJUST 2
#define VD_TAB_SEL_COLOR_SHARP 3
#define VD_TAB_SEL_DEBUG_MODE 4
#define VD_TAB_SEL_N443_PAL60 5
#define VD_TAB_SEL_SECAM 6
#define VD_TAB_SEL_MISC_CONTROL 7
#define VD_TAB_SEL_ADV_SETUP 8
#define VD_TAB_SEL_LUMA_ADJUST 9
#define VD_TAB_SEL_CHROMA_ENHANCE 10
#define VD_TAB_SEL_MISC 11
#define VD_TAB_SEL_DEMESH 12
#define VD_TAB_SEL_SAD_WEIGHT 13
#define VD_TAB_SEL_HISTOGRAM 14

#define VD_TAB_NORMAL_SEL_NUM 5
#define VD_TAB_N443PAL60_SEL_NUM 5
#define VD_TAB_SECAM_SEL_NUM 3//secam, color sharp, debug mode

#define CURRENT_GET 1
#define COMMON 1
#define RING_LINEAR_ITEM 17
#define RING_LINEAR_CASE 6
#define MARGIN_LINEAR_ITEM 17
#define MARGIN_LINEAR_CASE 6

#define DBG_TEMP_ADDR 0x28b10383

//IMAGE_ENHANCE
#define IMAGE_LOW_RING_REDUCE_ADDR 0x28b1046c //[1:0]
#define IMAGE_LOW_BLACK_RING_REDUCE_ADDR 0x28b103b7 //[3:0] Range:0~8
#define IMAGE_LOW_WHITE_RING_REDUCE_ADDR 0x28b103b7 //[7:4] Range:0~8
#define IMAGE_MID_RING_REDUCE_ADDR 0x28b103ba //[1:0]
#define IMAGE_MID_BLACK_RING_REDUCE_ADDR 0x28b103b8 //[3:0] Range:0~8
#define IMAGE_MID_WHITE_RING_REDUCE_ADDR 0x28b103b8 //[7:4] Range:0~8
#define IMAGE_HIGH_RING_REDUCE_ADDR 0x28b103ba //[3:2]
#define IMAGE_HIGH_BLACK_RING_REDUCE_ADDR 0x28b103c2 //[3:0] Range:0~8
#define IMAGE_HIGH_WHITE_RING_REDUCE_ADDR 0x28b103c2 //[7:4] Range:0~8
#define IMAGE_BLACK_ST_ENHANCE_ADDR 0x28b1038b //[3:0] Range:0~15
#define IMAGE_WHITE_ST_ENHANCE_ADDR 0x28b1038b //[7:4] Range:0~15
#define IMAGE_BLACK_DY_ENHANCE_ADDR 0x28b1038c //[3:0] Range:0~15
#define IMAGE_WHITE_DY_ENHANCE_ADDR 0x28b1038c //[7:4] Range:0~15
#define IMAGE_RING_LINEAR_ADDR 0x28b1042f

//MARGIN_LINEAR
#define MARGIN_LINEAR_BLACK_EDGE_ADDR 0x28b1041d
#define MARGIN_LINEAR_WHITE_EDGE_ADDR 0x28b1040c

//COMB_FILTER_ADJUST
#define FILTER_DYST_BALANCE_WHOLE_ADDR 0x28b100b4 //[4:0] Range:1~10
#define FILTER_DYST_BALANCE_LOCAL_ADDR 0x28b1027b //[7:0] Range:1~20
#define FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR1 0x28b10499 //[7:0] Range:5~30
#define FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR2 0x28b1049a //[7:0] Range:5~30
#define FILTER_DYST_BALANCE_DY_WEIGHTED_ADDR 0x28b10498 //[6:0] Range:0~120
#define FILTER_DYST_BALANCE_COLOR_ADDR 0x28b1024e //[6:0] Range:0~25
#define FILTER_NET_REDUCE_FREQ_DETECT_ADDR1 0x28b10288 //[7:0] Range:0~40
#define FILTER_NET_REDUCE_FREQ_DETECT_ADDR2 0x28b10287 //[0], 0:when[0288]= 0, not 0:when[0288]=1
#define FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR1 0x28b102c0 //[6:0] Range:30~120
#define FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR2 0x28b102e1 //[6:0] Range:30~120
#define FILTER_NET_REDUCE_DC_VARIATION_ADDR 0x28b102bf //[6:0] Range:10~120
#define FILTER_NET_REDUCE_COLOR_LESS_ADDR 0x28b1029f //[6:0] Range:0~40
#define FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR1 0x28b1031f //[6:0] Range:1~16
#define FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR2 0x28b10320 //[6:0] value=64-(31f)*2
#define FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR1 0x28b10321 //[6:0] Range:1~16
#define FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR2 0x28b10322 //[6:0] value=64-(321)*2
#define FILTER_NON3D_SIG_VERTICAL_BRIGHT_ADDR 0x28b100b0 //[7:0] Range:0~64
#define FILTER_NON3D_SIG_VERTICAL_COLOR_THICK_ADDR 0x28b100ae //[7:0] Range:0~64
#define FILTER_NON3D_SIG_VERTICAL_COLOR_VAR_ADDR 0x28b10234 //[5:0] Range:0~63
#define FILTER_NON3D_SIG_HORIZONTAL_DETAIL_ADDR 0x28b100b1 //[7:0] Range:0~64
#define FILTER_TEST_ENTER_DYST_ADDR1 0x28b1018f
#define FILTER_TEST_ENTER_DYST_ADDR2 0x28b10003
#define FILTER_POST_MODIFICATION_EN_1D_ADDR 0x28b105b4 //[4] 
#define FILTER_POST_MODIFICATION_EN_2D_ADDR 0x28b105b4 //[0] 
#define FILTER_POST_MODIFICATION_VER_LUMA_CHANGE_ADDR 0x28b105b1 //[7:0]
#define FILTER_POST_MODIFICATION_VER_CHROMA_SATURATION_ADDR 0x28b105b3 //[5:0]
#define FILTER_POST_MODIFICATION_VER_CHROMA_CHANGE_ADDR 0x28b105b0 //[7:0]
#define FILTER_POST_MODIFICATION_HOR_LUMA_DETAIL_ADDR 0x28b105b2 //[7:0]

//MISC_CONTROL
#define MISC_EDGE_DETECT_STD_ADDR 0x28b10286 //[7:0] Range:1~30
#define MISC_EDGE_DETECT_COEF_ADDR 0x28b1027f //[4:0] Range:1~16
#define MISC_PLANE_DETECT_STD_ADDR 0x28b1022a //[7:0] Range:1~30
#define MISC_PLANE_DETECT_COEF_ADDR 0x28b1022b //[4:0] Range:1~16
#define MISC_ENV_VARIATION_STD_ADDR 0x28b10409 //[6:0] Range:1~30
#define MISC_ENV_VARIATION_COEF_ADDR 0x28b1040a //[4:0] Range:1~16
#define MISC_DY_COMPENSATION_IF_ADDR1 0x28b103c4 //[3:0] Range:1~15
#define MISC_DY_COMPENSATION_IF_ADDR2 0x28b103da //[3:0] Range:1~15, [7:4] Range:1~15
#define MISC_DY_COMPENSATION_IF_ADDR3 0x28b10391 //[7:4]:value=16-3da[3:0]
#define MISC_DY_COMPENSATION_FSC_ADDR1 0x28b103e6 //[7:4] Range:1~15, [3:0]:value=16-3e6[7:4]
#define MISC_DY_COMPENSATION_FSC_ADDR2 0x28b10299 //[7:4] Range:1~15, [3:0]:value=16-299[7:4]
#define MISC_DY_COMPENSATION_SIMULARITY_ADDR 0x28b10400 //[4:0] Range:1~16
#define MISC_ST_LOW_FREQ_DOWN_ADDR 0x28b10183 //[7:0] Range:0~255
#define MISC_ST_LOW_FREQ_UP_ADDR 0x28b1018c //[7:0] Range:0~255
#define MISC_ST_WHOLE_FREQ_DOWN_ADDR 0x28b1018b //[7:0] Range:0~255
#define MISC_ST_WHOLE_FREQ_UP_ADDR 0x28b1018d //[7:0] Range:0~255
#define MISC_FALSE_COLOR_REDUCTION_MODE_ADDR 0x28b104ab //[2:0]
#define MISC_FALSE_COLOR_REDUCTION_LUMA_TH_ADDR 0x28b104ac //[7:0]
#define MISC_FALSE_COLOR_REDUCTION_CHROMA_TH_ADDR 0x28b104ad //[7:0]
#define MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR 0x28b104ae //[3:0] range:0 ~ 15, [7:4] range : 0 ~ 15
#define MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR 0x28b104af //[3:0] range:0 ~ 8, [7:4] range : 0 ~ 8
#define MISC_FALSE_COLOR_REDUCTION_MOT_DLY_ADDR 0x28b104b1 //[7:0]
#define MISC_SECAM_VIRTICAL_FILTER_ADDR 0x28b104b2 //[0]
#define MISC_SECAM_VIRTICAL_FILTER_FIELD_DIFF_THADDR 0x28b104b3 //[7:0]
#define MISC_SECAM_VIRTICAL_FILTER_FRAME_DIFF_THADDR 0x28b104b4 //[7:0]
#define MISC_FALSE_COLOR_REDUCTION_CONER_DIFF_TH_ADDR 0x28b105c4 //[7:0]
#define MISC_FALSE_COLOR_REDUCTION_CONER_HOR_C_TH_ADDR 0x28b105c5 //[7:0]

//DEBUG_MODE
#define DEBUG_LOCK_STATUS_ADDR 0x28b1003a
#define DEBUG_ACCNONSTD_STATUS_ADDR 0x28b10065
#define DEBUG_VHNONSTD_STATUS_ADDR 0x28b1003b
#define DEBUG_NOCOLOR_STATUS_ADDR 0x28b102c9 //[5]:AV, [6]:SV
#define DEBUG_COLOR_SYS_ADDR1 0x28b10000 //[4:1] [4] 0:no 625, 1:yes
#define DEBUG_COLOR_SYS_ADDR2 0x28b10003 //[7]
#define DEBUG_NOISE_STATUS_ADDR 0x28b1023e
#define DEBUG_DYST_BALANCE_WHOLE_ADDR 0x28b10252 //[7:5] Range:0~4
#define DEBUG_ST_NOISE_REDUCE_ADDR 0x28b103f8 //[7:4] Range:0~15
#define DEBUG_MISC_ENV_VARIATION_ADDR 0x28b10455 //[4:0] Range:0~16
#define DEBUG_MARK_MODE_ADDR1 0x28b10251 //[7:3]
#define DEBUG_MARK_MODE_ADDR2 0x28b1027d //[4]
#define DEBUG_MARK_MODE_ADDR3 0x28b10313 //[7:6]
//DERING FILTER
#define DERING_FILTER_VAR_SCALE 0x28b10497 //[3:0]:Var scale,
#define DERING_FILTER_MISC_ADDR 0x28b10574 // [3]:force all, [2]:highlight
#define DERING_FILTER_GAIN_W 0x28b10575 //[7:0]
#define DERING_FILTER_GAIN_B 0x28b10576 //[7:0]
#define DERING_FILTER_GAIN_M 0x28b10657 //[3:0]:VAR Gain, [7:4]:Filter Gain
#define DERING_FILTER_C_DIFF_TH 0x28b10577 //[7:0]
#define DERING_FILTER_C_DIFF_TH_LO 0x28b10656 //[7:0]
#define DERING_FILTER_VAR_TH_EN 0x28b10578 //[7:0]
#define DERING_FILTER_VAR_TH_IIR 0x28b1057a //[7:0]
#define DERING_FILTER_MOT_DLY 0x28b10579 //[7:0]
#define DERING_FILTER_B_W_TH 0x28b1057b //[3:0]:B/M TH, [7:4]:M/W TH
#define DERING_FILTER_DIFF_TH_S 0x28b1057c //[7:0]
#define DERING_FILTER_DIFF_TH_L 0x28b1057d //[7:0]


//N443PAL60_ADJUST
#define N443PAL60_NEW_MODE_ADDR 0x28b1045a
#define N443PAL60_COLOR_VAR_THRESHOLD_ADDR 0x28b10465 //[7:0] Range:0~255

//SECAM_ADJUST
#define SECAM_FILTER1_ADDR 0x28b10445 //[7:0] Range:0~255(real value=0x7f(0)->0(127)->0x80(128)->0xff(255)
#define SECAM_FILTER2_ADDR 0x28b10443 //[7:0] Range:0~255(real value=0x7f(0)->0(127)->0x80(128)->0xff(255)
#define SECAM_FILTER3_ADDR 0x28b10444 //[7:0] Range:0~255(real value=0x7f(0)->0(127)->0x80(128)->0xff(255)
#define SECAM_NET_DETAIL_VAR_ADDR 0x28b10001 //[5:4] Range:0~3
#define SECAM_MID_COLBAR_RING_REDUCE_ADDR 0x28b101ef //[1:0]
#define SECAM_MID_COLBAR_BLACK_RING_REDUCE_ADDR 0x28b102ae //[3:0] Range:0~8
#define SECAM_MID_COLBAR_WHITE_RING_REDUCE_ADDR 0x28b102ae //[7:4] Range:0~8
#define SECAM_MID_NORMAL_RING_REDUCE_ADDR 0x28b101ef //[7:6]
#define SECAM_MID_NORMAL_BLACK_RING_REDUCE_ADDR 0x28b102af //[3:0] Range:0~8
#define SECAM_MID_NORMAL_WHITE_RING_REDUCE_ADDR 0x28b102af //[7:4] Range:0~8

//ADV_ADJUST
#define ADVADJ_NON3D_COMB_COLOR_LOW_BOUND_ADDR 0x28b102f9 //[7:0] Range:1~100
#define ADVADJ_NON3D_COMB_COLOR_LOW_ADDR 0x28b1030a //[7:0] Range:1~15
#define ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR 0x28b103a5 //[1:0]:normal, [7:6]:nstd
#define ADVADJ_NON3D_COMB_COLOR_MID_ADDR 0x28b1030b //[7:0] Range:1~15
#define ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR 0x28b103a6 //[1:0]:normal, [7:6]:nstd
#define ADVADJ_NON3D_COMB_COLOR_HIGH_BOUND_ADDR 0x28b10309 //[7:0] Range:1~100
#define ADVADJ_NON3D_COMB_COLOR_HIGH_ADDR 0x28b1030c //[7:0] Range:1~15
#define ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR 0x28b103a7 //[1:0]:normal, [7:6]:nstd
#define ADVADJ_NON3D_COMB_COLOR_LESS_ADDR 0x28b103a8 //[7:0] Range:1~15
#define ADVADJ_NON3D_COMB_COLOR_NORMAL_ADDR 0x28b103a9 //[7:0] Range:1~15
#define ADVADJ_SW_ST_NOISE_SMALL_ADDR 0x28b102fc //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_ST_NOISE_SMALL_NEW_ADDR 0x28b1027b //[7:0] Range:0~255, since 6710
#define ADVADJ_SW_ST_NOISE_MID_ADDR 0x28b102fd //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_ST_NOISE_MID_NEW_ADDR 0x28b104e4 //[7:0] Range:0~255, since 6710
#define ADVADJ_SW_ST_NOISE_BIG_ADDR 0x28b102fe //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_ST_NOISE_BIG_NEW_ADDR 0x28b104e3 //[7:0] Range:0~255, since 6710
#define ADVADJ_SW_ST_NOISE_STRONG_ADDR 0x28b102ff //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_ST_NOISE_STRONG_NEW_ADDR 0x28b104e2 //[7:0] Range:0~255, since 6710
#define ADVADJ_SW_COLOR_NOISE_SMALL_ADDR 0x28b103a1 //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_COLOR_NOISE_SMALL_NEW_ADDR 0x28b1024e //[6:0] Range:0~255, since 6710
#define ADVADJ_SW_COLOR_NOISE_MID_ADDR 0x28b103a2 //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_COLOR_NOISE_MID_NEW_ADDR 0x28b104ed //[7:0] Range:0~255, since 6710
#define ADVADJ_SW_COLOR_NOISE_BIG_ADDR 0x28b103a3 //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_COLOR_NOISE_BIG_NEW_ADDR 0x28b104eb //[7:0] Range:0~255, since 6710
#define ADVADJ_SW_COLOR_NOISE_STRONG_ADDR 0x28b103a4 //[7:0] Range:0~255, before 6710
#define ADVADJ_SW_COLOR_NOISE_STRONG_NEW_ADDR 0x28b104e9 //[7:0] Range:0~255, since 6710
#define ADVADJ_DC3D_NORMAL_COLOR_THRESHOLD_ADDR 0x28b103bc //[7:0] Range:0~255
#define ADVADJ_DC3D_COLORLESS_THRESHOLD_ADDR 0x28b104a5 //[7:0] Range:0~255
#define ADVADJ_DC3D_COLOR_CONTI_EDGE_ADDR 0x28b103ce //[7:0]
#define ADVADJ_DC3D_COLOR_LOW_FREQ_ADDR 0x28b1049e //[6:0] Range:0~127
#define ADVADJ_DC3D_COLOR_HIGH_FREQ_ADDR 0x28b1049d //[6:0] Range:0~127
#define ADVADJ_DC3D_COLOR_FREQ_ENABLE_ADDR 0x28b1049d //[7]
#define ADVADJ_SW_COLORFUL_ADJ_ADDR 0x28b102fa //[7:0] Range:0~100
#define ADVADJ_UV_INTERVAL_ENABLE_ADDR 0x28b101f9 //[7]
#define ADVADJ_REDUCE_WRONG_COLOR_ENABLE_ADDR 0x28b10243 //[6]
#define ADVADJ_SECAM_COLOR_AVERAGE_AMPLITUDE_ADDR 0x28b1046a //[7:0] Range:8~60
#define ADVADJ_SECAM_COLOR_IMMEDIATE_AMPLITUDE_ADDR 0x28b1046b //[7:0] Range:4~50
#define ADVADJ_SECAM_COLOR_DY_AVERAGE_AMPLITUDE_ADDR 0x28b102b0 //[3:0] Range:0~15
#define ADVADJ_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE_ADDR 0x28b102b0 //[7:4] Range:0~15
#define ADVADJ_FALSE_COLOR_COMPEN_ENABLE_ADDR 0x28b103fd //[7]
#define ADVADJ_FALSE_COLOR_COMPEN_INTENSITY_ADDR 0x28b103fd //[3:0] Range:0~15
#define ADVADJ_NTSC_MOTION_STATIC_LACK_COLOR_ADDR 0x28b1037e //[4:0] Range:1~10
#define ADVADJ_NTSC_MOTION_STATIC_NORMAL_ADDR 0x28b1037f //[4:0] Range:1~10
#define ADVADJ_NTSC_LACK_COLOR_CHROMA_CHANGE_ADDR 0x28b10380 //[6:0] Range:0~127
#define ADVADJ_NTSC_LACK_COLOR_FLAT_COUNTER_ADDR 0x28b10381 //[3:0] Range:0~15
#define ADVADJ_NTSC_LACK_COLOR_FLAT_TH_ADDR 0x28b10382 //[7:0] Range:0~255
#define ADVADJ_NTSC_NORMAL_CHROMA_CHANGE_ADDR 0x28b10383 //[6:0] Range:0~127
#define ADVADJ_NTSC_NORMAL_FLAT_COUNTER_ADDR 0x28b1047a //[3:0] Range:0~15
#define ADVADJ_NTSC_NORMAL_FLAT_TH_ADDR 0x28b102ad //[7:0] Range:0~255

//COLOR_SHARP
#define COLOR_CR_FIRST_ADDR 0x28b1016f //[6:4]&[2:0] Range:0~3
#define COLOR_CB_FIRST_ADDR 0x28b101c2 //[6:4]&[2:0] Range:0~3
#define COLOR_CR_SECOND_ADDR1 0x28b10170 //[7:0] Range:0~255
#define COLOR_CB_SECOND_ADDR2 0x28b10171 //[7:0] Range:0~255
#define COLOR_CB_SECOND_ADDR1 0x28b101c3 //[7:0] Range:0~255
#define COLOR_CR_SECOND_ADDR2 0x28b101c4 //[7:0] Range:0~255
#define COLOR_CBCR_THIRD_ADDR 0x28b104a8 // CR:[5]&[3:2], CB:[4]&[1:0] Range:0~4, 4a8[4]:reg_pcb_2nd_peak_en, 4a8[5]:reg_pcr_2nd_peak_en
#define COLOR_UVDELAY_CBCR_SLOPE_ADDR 0x28b101fc //CB:[3:2], CR:[1:0] Range:0~3
#define COLOR_UVDELAY_CBCR_INTERVAL_ADDR 0x28b101ff //CB:[6:4], CR:[2:0] Range:0~7
#define COLOR_SIG_CB_WIDTH_ADDR1 0x28b10174 //[3:0]&[7:4] Range:0~9
#define COLOR_SIG_CB_WIDTH_ADDR2 0x28b10173 //[7:4] Range:0~9
#define COLOR_SIG_CR_WIDTH_ADDR1 0x28b10172 //[3:0]&[7:4] Range:0~9
#define COLOR_SIG_CR_WIDTH_ADDR2 0x28b10173 //[3:0] Range:0~9
#define COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR 0x28b1056b //CB:[6:4], CR:[2:0] Range:0~7
#define COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR 0x28b1056c //CB:[6:4], CR:[2:0] Range:0~7
#define COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR 0x28b1056d //CB:[6:4], CR:[2:0] Range:0~7
#define COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR 0x28b1056e //CB:[6:4], CR:[2:0] Range:0~7
#define COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR 0x28b1056f //CB:[6:4], CR:[2:0] Range:0~7
#define COLOR_LOW_SATURATION_SCENE_ADDR 0x28b10570 
#define COLOR_BYP_BW_ADDR 0x28b10571 //byp-bw [3], byp-bw(length)[1:0], axis-sw[2]
#define CBCR_DELAY_STAGE_2_MODE_ADDR 0x28b104bb 
#define CBCR_DELAY_STAGE_2_ENABLE_ADDR 0x28b105f7
#define CBCR_DELAY_STAGE_2_COLOR_RANGE_ADDR 0x28b105f8
#define CBCR_DELAY_STAGE_2_THRESHOLD_ADDR 0x28b10572

//Luma Adjust
#define LUMAADJ_VER_COL_RAMP_DET_DEBUG_ADDR  0x28b10140
#define LUMAADJ_COLOR_SATURATION_ADDR  0x28b1021c
#define LUMAADJ_NOISE_LEVEL_23E_STATUS_ADDR  0x28b1023e
#define LUMAADJ_TREND_DEBUG_ADDR  0x28b10251
#define LUMAADJ_HOR_COL_EDGE_DET_NORMAL_HI_ADDR 0x28b104f3
#define LUMAADJ_HOR_COL_EDGE_DET_NORMAL_LO_ADDR 0x28b104f4
#define LUMAADJ_1D_COMPENSATE_CHROMA_ADDR 0x28b104f5
#define LUMAADJ_HOR_COL_EDGE_DET_R1R4_ADDR 0x28b104f6
#define LUMAADJ_HOR_COL_EDGE_DET_R_ADDR 0x28b104f7
#define LUMAADJ_3D_COMPENSATE_EN_ADDR 0x28b104f8
#define LUMAADJ_EDGEMODIFY_ADDR 0x28b104f9
#define LUMAADJ_COLOR_SATURATION_TH_1_ADDR 0x28b104ff
#define LUMAADJ_COLOR_SATURATION_TH_2_ADDR 0x28b104fe
#define LUMAADJ_EDGEMODIFY_EN_ADDR 0x28b10500
#define LUMAADJ_TREND_MODE_ADDR  0x28b10501
#define LUMAADJ_1D_COMPENSATE_C_DIFF_ADDR 0x28b10524
#define LUMAADJ_1D_COMPENSATE_ADDR 0x28b10525
#define LUMAADJ_1D_COMPENSATE_LOWSAT_ADDR 0x28b10526
#define LUMAADJ_1D_COMPENSATE_MIDSAT_ADDR 0x28b10527
#define LUMAADJ_1D_COMPENSATE_HIGHSAT_ADDR 0x28b10528
#define LUMAADJ_VER_COL_RAMP_DET_P_DIFF_ADDR 0x28b1052b
#define LUMAADJ_VER_COL_RAMP_DET_L_DIFF_ADDR 0x28b1052c
#define LUMAADJ_VER_COL_RAMP_DET_SAT_ADDR 0x28b1052d
#define LUMAADJ_NOISE_LEVEL_TH_ADDR 0x28b1052f
#define LUMAADJ_HOR_COL_EDGE_DET_NOISY_HI_ADDR 0x28b10532
#define LUMAADJ_HOR_COL_EDGE_DET_NOISY_LO_ADDR 0x28b10533
#define LUMAADJ_TREND_LOWSAT_ADDR  0x28b10534
#define LUMAADJ_TREND_MIDSAT_ADDR  0x28b10535
#define LUMAADJ_TREND_HIGHSAT_ADDR  0x28b10536
#define LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR  0x28b10537
#define LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR  0x28b10538
#define LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR  0x28b10539

//Chroma Enhance
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DEBUG_CTI_ADDR 0x28b101c5
#define HROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C_STATUS_ADDR 0x28b1021c
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_1_ADDR 0x28b10251
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_DEBUG_2_ADDR 0x28b10501
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_TH_1_ADDR 0x28b10544
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_TH_2_ADDR 0x28b10545
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_LOW_SAT_S_ADDR 0x28b1053e
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_LOW_SAT_T_ADDR 0x28b10541
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_MID_SAT_S_ADDR 0x28b1053f
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_MID_SAT_T_ADDR 0x28b10542
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_HIGH_SAT_S_ADDR 0x28b10540
#define CHROMA_ENHANCE_FALSE_COLOR_ELIMINATE_HIGH_SAT_T_ADDR 0x28b10543
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ENABLE_ADDR 0x28b10548
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_RANGE_H_ADDR 0x28b1054a
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_RANGE_V_ADDR 0x28b10549
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_PRI_ADDR 0x28b10546
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_DELAY_SEC_ADDR 0x28b10547
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_WIDTH_ADDR 0x28b10548
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_1_ADDR 0x28b1054b
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_2_ADDR 0x28b1054c
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_3_ADDR 0x28b1054d
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_4_ADDR 0x28b1054e
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_5_ADDR 0x28b1054f
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_6_ADDR 0x28b10550
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_7_ADDR 0x28b10551
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY_8_ADDR 0x28b10552
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_1_ADDR 0x28b10553
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_2_ADDR 0x28b10554
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_3_ADDR 0x28b10555
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_4_ADDR 0x28b10556
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_5_ADDR 0x28b10557
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_6_ADDR 0x28b10558
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_7_ADDR 0x28b10559
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY_8_ADDR 0x28b1055a
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_MISC_ADDR 0x28b1055b
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_1_ADDR 0x28b1055c
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_2_ADDR 0x28b1055d
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_3_ADDR 0x28b1055e
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_ANGLE_LEVEL_4_ADDR 0x28b1055f
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_1_ADDR 0x28b10561
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_2_ADDR 0x28b10562
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_3_ADDR 0x28b10563
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY_4_ADDR 0x28b10564
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_1_ADDR 0x28b10564
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_2_ADDR 0x28b10565
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_3_ADDR 0x28b10566
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_4_ADDR 0x28b10567
#define CHROMA_ENHANCE_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY_5_ADDR 0x28b10568


//MISC_EXT
#define MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_DC_ADDR 0x28b104fa //[7:4] off : 0, 1 - 4 = 1 -4, A = a, b = b, c = c, force = f 
#define MISCEXT_2D_DOT_SUPRESS_MODE_RANGE_SAT_ADDR 0x28b104fc
#define MISCEXT_2D_DOT_SUPRESS_MODE_EN_ADDR 0x28b10500
#define MISCEXT_DEBUG_ADDR 0x28b10501
#define MISCEXT_DEBUG2_ADDR 0x28b10251
#define MISCEXT_P_CARD_DET_RANGE_ADDR 0x28b1052e
//#define MISCEXT_PSEUDO_LB_MODE_ADDR 0x28b1053b
//#define MISCEXT_PSEUDO_LB_SOL_ADDR 0x28b1053c
#define MISCEXT_BLACK_FLAG_SETTING_NOISE_STATUS_ADDR 0x28b1023e
#define MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH1_ADDR 0x28b104e7
#define MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH2_ADDR 0x28b104e6
#define MISCEXT_BLACK_FLAG_SETTING_NOISE_LEVEL_TH3_ADDR 0x28b104e5
#define MISCEXT_BLACK_FLAG_SETTING_LOW_THRESHOLD_ADDR 0x28b1027b
#define MISCEXT_BLACK_FLAG_SETTING_MIDDLE_THRESHOLD_ADDR 0x28b104e4
#define MISCEXT_BLACK_FLAG_SETTING_BIG_THRESHOLD_ADDR 0x28b104e3
#define MISCEXT_BLACK_FLAG_SETTING_HUGE_THRESHOLD_ADDR 0x28b104e2
#define MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH1_ADDR 0x28b104ec
#define MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH2_ADDR 0x28b104ea
#define MISCEXT_FRAME_CYCLE_SETTING_NOISE_LEVEL_TH3_ADDR 0x28b104e8
#define MISCEXT_FRAME_CYCLE_SETTING_LOW_THRESHOLD_ADDR 0x28b1024e
#define MISCEXT_FRAME_CYCLE_SETTING_MIDDLE_THRESHOLD_ADDR 0x28b104ed
#define MISCEXT_FRAME_CYCLE_SETTING_BIG_THRESHOLD_ADDR 0x28b104eb
#define MISCEXT_FRAME_CYCLE_SETTING_HUGE_THRESHOLD_ADDR 0x28b104e9


//DeMesh
#define DEMESH_STRENGTH_PRE_ADDR 0x28b10567
#define DEMESH_STRENGTH_POST_ADDR 0x28b10568
#define DEMESH_STRENGTH_PRE_VER2_ADDR 0x28b10569
#define DEMESH_STRENGTH_POST_VER2_ADDR 0x28b1056a
#define DEMESH_STRENGTH_MOTION_ADDR 0x28b10590 //[6:0]
#define DEMESH_STRENGTH_FLAG_MODE_ADDR 0x28b10590 //[7]
#define DEMESH_STRENGTH_PIPE_DELAY_ADDR 0x28b10591 //[7:0]
#define COMB_DEMESH_HFY_LOW_SAT_1D_TH_ADDR 0x28b10593 //[7:0]
#define COMB_DEMESH_HFY_MID_SAT_1D_TH_ADDR 0x28b10597 //[7:0]
#define COMB_DEMESH_HFY_HIGH_SAT_1D_TH_ADDR 0x28b1059b //[7:0]
#define COMB_DEMESH_HFY_LOW_SAT_2D_TH_ADDR 0x28b10592 //[7:0]
#define COMB_DEMESH_HFY_MID_SAT_2D_TH_ADDR 0x28b10596 //[7:0]
#define COMB_DEMESH_HFY_HIGH_SAT_2D_TH_ADDR 0x28b1059a //[7:0]
#define COMB_DEMESH_HFY_LOW_SAT_3D_TH_ADDR 0x28b10594
#define COMB_DEMESH_HFY_MID_SAT_3D_TH_ADDR 0x28b10598
#define COMB_DEMESH_HFY_HIGH_SAT_3D_TH_ADDR 0x28b1059c
#define COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH_ADDR 0x28b10595
#define COMB_DEMESH_HFY_MID_SAT_CHROMA_TH_ADDR 0x28b10599
#define COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH_ADDR 0x28b1059d
#define COMB_DEMESH_HFY_LOW_SAT_GAIN_ADDR 0x28b105ac //[3:0]
#define COMB_DEMESH_HFY_MID_SAT_GAIN_ADDR 0x28b105ad //[3:0]
#define COMB_DEMESH_HFY_HIGH_SAT_GAIN_ADDR 0x28b105ae //[3:0]
#define COMB_DEMESH_DC_LOW_SAT_1D_TH_ADDR 0x28b1059f //[7:0]
#define COMB_DEMESH_DC_MID_SAT_1D_TH_ADDR 0x28b105a3 //[7:0]
#define COMB_DEMESH_DC_HIGH_SAT_1D_TH_ADDR 0x28b105a7 //[7:0]
#define COMB_DEMESH_DC_LOW_SAT_2D_TH_ADDR 0x28b1059e //[7:0]
#define COMB_DEMESH_DC_MID_SAT_2D_TH_ADDR 0x28b105a2 //[7:0]
#define COMB_DEMESH_DC_HIGH_SAT_2D_TH_ADDR 0x28b105a6 //[7:0]
#define COMB_DEMESH_DC_LOW_SAT_3D_TH_ADDR 0x28b105a0
#define COMB_DEMESH_DC_MID_SAT_3D_TH_ADDR 0x28b105a4
#define COMB_DEMESH_DC_HIGH_SAT_3D_TH_ADDR 0x28b105a8
#define COMB_DEMESH_DC_LOW_SAT_CHROMA_TH_ADDR 0x28b105a1
#define COMB_DEMESH_DC_MID_SAT_CHROMA_TH_ADDR 0x28b105a5
#define COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH_ADDR 0x28b105a9
#define COMB_DEMESH_TH1_ADDR 0x28b105aa
#define COMB_DEMESH_TH2_ADDR 0x28b105ab
#define COMB_DEMESH_DC_LOW_SAT_GAIN_ADDR 0x28b105ac //[7:4]
#define COMB_DEMESH_DC_MID_SAT_GAIN_ADDR 0x28b105ad //[7:4]
#define COMB_DEMESH_DC_HIGH_SAT_GAIN_ADDR 0x28b105ae //[7:4]
#define COMB_DEMESH_HFY_MODE_ADDR 0x28b105af //[1:0]
#define COMB_DEMESH_HFY_DEBUG_1_ADDR 0x28b10501 //[3:0]
#define COMB_DEMESH_HFY_DEBUG_2_ADDR 0x28b10251 //[7:3]
#define DEMESH_STRENGTH_PRE_COLOR_THRESHOLD_ADDR 0x28b105f9
#define DEMESH_STRENGTH_POST_COLOR_THRESHOLD_ADDR 0x28b105fa

//SAD Weight
#define SAD_WEIGHT_EN_ADDR 0x28b104c6
#define SAD_WEIGHT_ADDR 0x28b104c7

//Histogram
#define HISTOGRA_STAGE_SELECTION_ADDR 0x28b1058b // [4]

enum
{
	TIMING_NTSCPAL,
	TIMING_N443PAL60,
	TIMING_SECAM,
	TIMING_NUM
};

typedef struct _IMAGE_ENHANCE
{
	BYTE low_ring_reduce_value;
	BYTE low_black_ring_reduce;
	BYTE low_white_ring_reduce;
	BYTE mid_ring_reduce_value;
	BYTE mid_black_ring_reduce;
	BYTE mid_white_ring_reduce;
	BYTE high_ring_reduce_value;
	BYTE high_black_ring_reduce;
	BYTE high_white_ring_reduce;
	BYTE black_st_enhance;
	BYTE white_st_enhance;
	BYTE black_dy_enhance;
	BYTE white_dy_enhance;
	BYTE ring_linear_case;//0~5(5:�ۭq)
	BYTE ring_linear_value[2][RING_LINEAR_ITEM];//0:�ײv0,2,4,6,8, 1:�ۭq
}IMAGE_ENHANCE;

typedef struct _MARGIN_LINEAR
{
	BYTE black_edge_case;//1~5(5:�ۭq)
	BYTE white_edge_case;//1~5(5:�ۭq)
	BYTE black_edge_value[2][MARGIN_LINEAR_ITEM];//0:�ײv0,2,4,6,8, 1:�ۭq
	BYTE white_edge_value[2][MARGIN_LINEAR_ITEM];//0:�ײv0,2,4,6,8, 1:�ۭq
}MARGIN_LINEAR;
/////
typedef struct _SAD_WEIGHT_PLAN
{
	BYTE bSADWeightEn;
	BYTE bSADWeightPlanCase; // 1~4(4:�ۭq)
	BYTE bSADWeightValue[2][MARGIN_LINEAR_ITEM];//0:suggest plan 1, suggest plan 2, suggest plan 3,    1:�ۭq
}SAD_WEIGHT_PLAN;
/////
enum
{
	TEST_ENTER_DY,
	TEST_ENTER_NORMAL,
	TEST_ENTER_ST,
	TEST_DYST_NUM
};

typedef struct _COMB_FILTER_ADJUST
{
	BYTE dyst_balance_whole; // 1
	BYTE dyst_balance_local;
	BYTE dyst_balance_dy_threshold;
	BYTE dyst_balance_dy_weighted;
	BYTE dyst_balance_color; // 5
	BYTE net_reduce_freq_detect;
	BYTE net_reduce_point_circular;
	BYTE net_reduce_dc_variation;
	BYTE net_reduce_color_less;
	BYTE non3d_comb_filter_horizontal; // 10
	BYTE non3d_comb_filter_vertical;
	BYTE non3d_sig_vertical_bright;
	BYTE non3d_sig_vertical_color_thick;
	BYTE non3d_sig_vertical_color_var;
	BYTE non3d_sig_horizontal_detail;
	BYTE test_enter_dyst_option;// 20170628, henry, Static, 003[5:4] = 0x2; motion 003[5:4] = 0x0, normal 003[5:4] = 0x1
	BYTE test_enter_dyst_value[2];
      BYTE Post_Modification_En_1D;
      BYTE Post_Modification_En_2D;
      BYTE Post_Modification_Ver_Luma_Change;
      BYTE Post_Modification_Ver_Chroma_Saturation;
      BYTE Post_Modification_Ver_Chroma_Change;
      BYTE Post_Modification_Hor_Luma_Detail;
}COMB_FILTER_ADJUST;

typedef struct _MISC_CONTROL
{
	BYTE edge_detect_std;
	BYTE edge_detect_coef;
	BYTE plane_detect_std;
	BYTE plane_detect_coef;
	BYTE env_variation_std;
	BYTE env_variation_coef;
	BYTE dy_compensation_if;
	BYTE dy_compensation_fsc;
	BYTE dy_compensation_simularity;
	BYTE st_low_freq_down;
	BYTE st_low_freq_up;
	BYTE st_whole_freq_down;
	BYTE st_whole_freq_up;
	BYTE bFalse_Color_Reduction_Mode;
	BYTE bFalse_Color_Reduction_Luma_TH;
	BYTE bFalse_Color_Reduction_Chroma_TH;
	BYTE bFalse_Color_Reduction_L_Var_Scale;
	BYTE bFalse_Color_Reduction_C_Var_Scale;
	BYTE bFalse_Color_Reduction_Cb_Gain;
	BYTE bFalse_Color_Reduction_Cr_Gain;
	BYTE bFalse_Color_Reduction_Mot_DLY;
      BYTE bFalse_Color_Coner_Diff_TH;
      BYTE bFalse_Color_Hor_C_TH;
      BYTE bFalse_Color_Blend_Mode;
      
}MISC_CONTROL;

typedef enum
{
	DEBUG_ST_IMG_WHOLE,
	DEBUG_DYST_BALANCE_WHOLE,
	DEBUG_DYST_BALANCE_LOCAL,
	DEBUG_DYST_BALANCE_COLOR,
	DEBUG_NETRED_FREQ_DETECT,
	DEBUG_NETRED_POINT_CIRCULAR,
	DEBUG_NETRED_DC_VARIATION,
	DEBUG_NETRED_COLOR_LESS,
	DEBUG_ST_NOISE_REDUCE,
	DEBUG_MISC_ENV_VARIATION,
	DEBUG_MISC_EDGE_DETECT,
	DEBUG_MISC_PLANE_DETECT,
	DEBUG_MISC_RING_LINEAR_ADJ,
	DEBUG_FORMAL,
	DEBUG_OPTION_NUM
}DEBUG_OPTION;

typedef enum
{
	COLOR_SYS_NONE,
	COLOR_SYS_NTSC,
	COLOR_SYS_NTSC443,
	COLOR_SYS_PAL,
	COLOR_SYS_PALM,
	COLOR_SYS_PALN,
	COLOR_SYS_PAL60,
	COLOR_SYS_SECAM
}COLOR_SYS;

typedef struct _DEBUG_MODE
{
    BYTE debug_mode_option;
    BYTE debug_mode_adjust_value[3];
    BYTE debug_dyst_whole_balance;
    BYTE debug_st_noise_reduce;
    BYTE debug_misc_env_variation;
    BYTE debug_color_sys;
    BYTE Dering_Filter_Var_Scale;
    BYTE Dering_Filter_Var_Gain_W;
    BYTE Dering_Filter_Var_Gain_B;
    BYTE Dering_Filter_Var_Gain_M;
    BYTE Dering_Filter_Filter_Gain_W;
    BYTE Dering_Filter_Filter_Gain_B;
    BYTE Dering_Filter_Filter_Gain_M;
    BYTE Dering_Filter_C_Diff_TH; // equal to Hi
    BYTE Dering_Filter_C_Diff_TH_Lo;
    BYTE Dering_Filter_Var_TH_EN;
    BYTE Dering_Filter_Var_TH_IIR;
    BYTE Dering_Filter_Mot_DLY;
    BYTE Dering_Filter_B_M_TH;
    BYTE Dering_Filter_M_W_TH;
    BYTE Dering_Filter_Diff_TH_S;
    BYTE Dering_Filter_Diff_TH_L;
    BYTE Dering_Filter_Force_All;
    BYTE Dering_Filter_Highlight;
}DEBUG_MODE;

typedef struct _N443PAL60_ADJUST
{
	BYTE new_mode_value;
	BYTE color_var_threshold;
}N443PAL60_ADJUST;

typedef struct _SECAM_ADJUST
{
	BYTE filter1_value;//Range:0~255(real value=0x7f(0)->0(127)->0x80(128)->0xff(255)
	BYTE filter2_value;//Range:0~255(real value=0x7f(0)->0(127)->0x80(128)->0xff(255)
	BYTE filter3_value;//Range:0~255(real value=0x7f(0)->0(127)->0x80(128)->0xff(255)
	BYTE net_detail_var;
	BYTE mid_colorbar_ring_reduce_value;
	BYTE mid_colorbar_black_ring_reduce;
	BYTE mid_colorbar_white_ring_reduce;
	BYTE mid_normal_ring_reduce_value;
	BYTE mid_normal_black_ring_reduce;
	BYTE mid_normal_white_ring_reduce;
	BYTE bSECAM_Virtical_Filter_En;
	BYTE bSECAM_Virtical_Filter_Field_Diff_TH;
	BYTE bSECAM_Virtical_Filter_Frame_Diff_TH;
}SECAM_ADJUST;

typedef struct _ADV_ADJUST
{
	BYTE non3d_comb_color_low_bound;
	BYTE non3d_comb_color_low;
	BYTE non3d_comb_color_low_thick_normal;
	BYTE non3d_comb_color_low_thick_nstd;
	BYTE non3d_comb_color_mid;
	BYTE non3d_comb_color_mid_thick_normal;
	BYTE non3d_comb_color_mid_thick_nstd;
	BYTE non3d_comb_color_high_bound;
	BYTE non3d_comb_color_high;
	BYTE non3d_comb_color_high_thick_normal;
	BYTE non3d_comb_color_high_thick_nstd;
	BYTE non3d_comb_color_less;
	BYTE non3d_comb_color_normal;
	BYTE sw_st_noise_small;
	BYTE sw_st_noise_mid;
	BYTE sw_st_noise_big;
	BYTE sw_st_noise_strong;
	BYTE sw_color_noise_small;
	BYTE sw_color_noise_mid;
	BYTE sw_color_noise_big;
	BYTE sw_color_noise_strong;
	BYTE dc3d_normal_color_threshold;
	BYTE dc3d_colorless_threshold;
	BYTE dc3d_color_conti_edge;
	BYTE dc3d_color_low_freq;
	BYTE dc3d_color_high_freq;
	BOOL dc3d_color_freq_enable;
	BYTE sw_colorful_adj;
	BOOL uv_interval_enable;
	BOOL reduce_wrong_color_enable;
	BYTE secam_color_average_amplitude;
	BYTE secam_color_immediate_amplitude;
	BYTE secam_color_dy_average_amplitude;
	BYTE secam_color_dy_immediate_amplitude;
	BOOL false_color_compen_enable;
	BYTE false_color_compen_intensity;
	BYTE ntsc_motion_static_lack_color;
	BYTE ntsc_motion_static_normal;
	BYTE ntsc_lack_color_chroma_change;
	BYTE ntsc_lack_color_flat_counter;
	BYTE ntsc_lack_color_flat_th;
	BYTE ntsc_normal_chroma_change;
	BYTE ntsc_normal_flat_counter;
	BYTE ntsc_normal_flat_th;
}ADV_ADJUST;

typedef struct _COLOR_SHARP
{
	BYTE color_cb_first; // 0
	BYTE color_cr_first;
	BYTE color_cb_second;
	BYTE color_cr_second;
	BYTE color_cb_third_option; // 4
	BYTE color_cb_third_value[2]; // 5
	BYTE color_cr_third_option;
	BYTE color_cr_third_value[2];
	BYTE uvdelay_cb_slope;
	BYTE uvdelay_cr_slope; // 9
	BYTE uvdelay_cb_interval;// 10
	BYTE uvdelay_cr_interval;
	BYTE color_cb_sig_width;
	BYTE color_cr_sig_width;// 13
	BYTE uvdelay_scene_cross_cb_G2M;
	BYTE uvdelay_scene_cross_cb_M2G; // 15
	BYTE uvdelay_scene_cross_cb_Y2C;
	BYTE uvdelay_scene_cross_cb_C2Y;
	BYTE uvdelay_scene_cross_cb_R2B;
	BYTE uvdelay_scene_cross_cb_B2R;
	BYTE uvdelay_scene_cross_cr_G2M; // 20
	BYTE uvdelay_scene_cross_cr_M2G;
	BYTE uvdelay_scene_cross_cr_Y2C;
	BYTE uvdelay_scene_cross_cr_C2Y;
	BYTE uvdelay_scene_cross_cr_R2B;
	BYTE uvdelay_scene_cross_cr_B2R; // 25
	BYTE uvdelay_dbg_pixel_delay;
	BYTE color_low_saturation_scene;
	BYTE byp_bw_length;
	BYTE bByp_BW_en;
	BYTE bAxis_SW_en;// 30
      BYTE CbCr_Delay_Satge_2_Mode;
      BYTE CbCr_Delay_Satge_2_Enable;
      BYTE CbCr_Delay_Satge_2_Color_Range;
      BYTE CbCr_Delay_Satge_2_Threshold; //34
}COLOR_SHARP;

typedef struct _LUMA_ADJUST
{
	BYTE Color_Saturation_TH_1;// 1
	BYTE Color_Saturation_TH_2;
	BYTE Noise_Level_TH;
	BYTE Trend_Mode;
	BYTE Trend_LowSat_1D;// 5
	BYTE Trend_LowSat_2D;
	BYTE Trend_MidSat_1D;
	BYTE Trend_MidSat_2D;
	BYTE Trend_HighSat_1D;
	BYTE Trend_HighSat_2D;	// 10
	BYTE EdgeModify_Strength_H;
	BYTE EdgeModify_Strength_V;
	BYTE EdgeModify_Sensitive;
	BYTE b3DComp_LowSat_H;
	BYTE b3DComp_LowSat_V;// 15
	BYTE b3DComp_MidSat_H;
	BYTE b3DComp_MidSat_V;
	BYTE b3DComp_HighSat_H;	
	BYTE b3DComp_HighSat_V;
	BYTE H_Col_Edge_Normal_Hi;// 20
	BYTE H_Col_Edge_Normal_Lo;
	BYTE H_Col_Edge_Noisy_Hi;
	BYTE H_Col_Edge_Noisy_Lo;
	BYTE H_Col_Edge_R1R4_Pdiff;
	BYTE V_Col_Ramp_Pdiff;// 25
	BYTE V_Col_Ramp_Ldiff; // 26
	BYTE V_Col_Ramp_Sat;
	BYTE b1D_Comp_Cdiff;
	BYTE b1D_Comp_LowSat;
	BYTE b1D_Comp_MidSat; // 30
	BYTE b1D_Comp_HighSat;	
	BYTE b1D_Comp_Chroma;
	BOOL EdgeModifyEn; // 33
	BOOL b3DCompensate_En_L;
	BOOL b3DCompensate_En_C;
	BOOL H_Col_Edge_R1;	
	BOOL H_Col_Edge_R2;
	BOOL H_Col_Edge_R3;
	BOOL H_Col_Edge_R4;
	BOOL H_Col_Edge_R5;
	BOOL H_Col_Edge_R6;
	BOOL H_Col_Edge_R7;
	BOOL H_Col_Edge_R8;
	BOOL b1D_Compensate_En;
	BOOL b1D_Compensate_PhaseCheck;
	BOOL b1D_Compensate_High_Saturation;
	BOOL b1D_Compensate_Advance_1D_judge;
	BOOL Trend_Debug;
	BYTE EdgeModify_Debug;
	BOOL H_Col_Edge_Debug;
	BYTE V_Col_Ramp_Debug;
	BOOL b1D_Compensate_Debug;
	BYTE Color_Saturation_21C_Status;
	BYTE Noise_Level_23E_Status;
}LUMA_ADJUST;

typedef struct _CHROMA_ENHANCE
{
	BYTE False_Color_Eliminate_Debug;
	BYTE False_Color_Eliminate_Th_1;
	BYTE False_Color_Eliminate_Th_2;
	BYTE False_Color_Eliminate_Range_Low_Sat_S;
	BYTE False_Color_Eliminate_Range_Low_Sat_T;
	BYTE False_Color_Eliminate_Range_Mid_Sat_S;
	BYTE False_Color_Eliminate_Range_Mid_Sat_T;
	BYTE False_Color_Eliminate_Range_High_Sat_S;
	BYTE False_Color_Eliminate_Range_High_Sat_T;
	BYTE Adaptive_Chroma_Sharpness_En;
	BYTE Adaptive_Chroma_Sharpness_Swap;
	BYTE Adaptive_Chroma_Sharpness_Mode2;
	BYTE Adaptive_Chroma_Sharpness_Debug_CTI_0;
	BYTE Adaptive_Chroma_Sharpness_Debug_CTI_1;
	BYTE Adaptive_Chroma_Sharpness_Range_H;
	BYTE Adaptive_Chroma_Sharpness_Range_V;
	BYTE Adaptive_Chroma_Sharpness_Delay_Pri;
	BYTE Adaptive_Chroma_Sharpness_Delay_Sec;
	BYTE Adaptive_Chroma_Sharpness_Width;
	BYTE Adaptive_Chroma_Sharpness_Angle_Level[5];
	BYTE Adaptive_Chroma_Sharpness_Cb_Primary[10];
	BYTE Adaptive_Chroma_Sharpness_Cb_Secondary[10];
	BYTE Adaptive_Chroma_Sharpness_Cr_Primary[10];
	BYTE Adaptive_Chroma_Sharpness_Cr_Secondary[10];

}CHROMA_ENHANCE;

typedef struct _MISC_CONTROL_EXT
{
	//BYTE Pseudo_LB_Mode;
	//BYTE Pseudo_LB_Sol;
	BOOL Pseudo_LB_Debug;
	BYTE P_Card_Det_Range;
	BYTE b2D_Dot_Supress_Mode_Range_DC;
	BYTE b2D_Dot_Supress_Mode_Range_Sat;
	BOOL b2D_Dot_Supress_Mode_Range_En;
	BOOL b2D_Dot_Supress_Mode_Range_Debug;
	BYTE b2D_Dot_Supress_Mode_Mode;
	BYTE Noise_Level_Th_1;      
	BYTE Noise_Level_Th_2;
	BYTE Noise_Level_Th_3;
	BYTE Black_Flag_Setting_Low_Threshold;    
	BYTE Black_Flag_Setting_Middle_Threshold;
	BYTE Black_Flag_Setting_Big_Threshold;
	BYTE Black_Flag_Setting_Huge_Threshold;
	BYTE Frame_Cycle_Th_1;      
	BYTE Frame_Cycle_Th_2;
	BYTE Frame_Cycle_Th_3; 
	BYTE Frame_Cycle_Setting_Low_Threshold;    
	BYTE Frame_Cycle_Setting_Middle_Threshold;
	BYTE Frame_Cycle_Setting_Big_Threshold;
	BYTE Frame_Cycle_Setting_Huge_Threshold;    
}MISC_CONTROL_EXT;

typedef struct _DEMESH
{
	BYTE DeMesh_Strength_Pre; // 0
	BOOL DeMesh_Strength_Pre_En;
	BYTE DeMesh_Strength_Post;
	BOOL DeMesh_Strength_Post_En;
      BYTE DeMesh_Strength_Motion;
      BYTE DeMesh_Strength_Pipe_Delay; // 5
      BOOL DeMesh_Strength_Flag_Mode;
      BYTE Comb_DeMesh_21C_Status;
      BYTE Comb_DeMesh_TH_1;
      BYTE Comb_DeMesh_TH_2;
      BYTE Comb_DeMesh_HFY_Low_Sat_1d_TH; // 10
      BYTE Comb_DeMesh_HFY_Mid_Sat_1d_TH;
      BYTE Comb_DeMesh_HFY_High_Sat_1d_TH;
      BYTE Comb_DeMesh_HFY_Low_Sat_2d_TH;
      BYTE Comb_DeMesh_HFY_Mid_Sat_2d_TH;
      BYTE Comb_DeMesh_HFY_High_Sat_2d_TH;// 15
      BYTE Comb_DeMesh_HFY_Low_Sat_3d_TH;
      BYTE Comb_DeMesh_HFY_Mid_Sat_3d_TH;
      BYTE Comb_DeMesh_HFY_High_Sat_3d_TH;
      BYTE Comb_DeMesh_HFY_Low_Sat_Chroma_TH;
      BYTE Comb_DeMesh_HFY_Mid_Sat_Chroma_TH; // 20
      BYTE Comb_DeMesh_HFY_High_Sat_chroma_TH;
      BYTE Comb_DeMesh_HFY_Low_Sat_Gain;
      BYTE Comb_DeMesh_HFY_Mid_Sat_Gain;
      BYTE Comb_DeMesh_HFY_High_Sat_Gain;
      BYTE Comb_DeMesh_DC_Low_Sat_1d_TH; // 25
      BYTE Comb_DeMesh_DC_Mid_Sat_1d_TH;
      BYTE Comb_DeMesh_DC_High_Sat_1d_TH;
      BYTE Comb_DeMesh_DC_Low_Sat_2d_TH;
      BYTE Comb_DeMesh_DC_Mid_Sat_2d_TH;
      BYTE Comb_DeMesh_DC_High_Sat_2d_TH; // 30
      BYTE Comb_DeMesh_DC_Low_Sat_3d_TH;
      BYTE Comb_DeMesh_DC_Mid_Sat_3d_TH;
      BYTE Comb_DeMesh_DC_High_Sat_3d_TH;
      BYTE Comb_DeMesh_DC_Low_Sat_Chroma_TH;
      BYTE Comb_DeMesh_DC_Mid_Sat_Chroma_TH; // 35
      BYTE Comb_DeMesh_DC_High_Sat_chroma_TH;
      BYTE Comb_DeMesh_DC_Low_Sat_Gain;
      BYTE Comb_DeMesh_DC_Mid_Sat_Gain;
      BYTE Comb_DeMesh_DC_High_Sat_Gain;
      BYTE Comb_DeMesh_HFY_Mode; // 40
      BYTE Comb_DeMesh_HFY_Debug;
      BYTE Comb_DeMesh_DC_En;
      BYTE DeMesh_Strength_Pre_Color_Threshold;  
      BYTE DeMesh_Strength_Post_Color_Threshold; 
}DEMESH;

typedef struct _SVD_TIMING
{
	IMAGE_ENHANCE imageEnhance;
	MARGIN_LINEAR marginLinear;
	COMB_FILTER_ADJUST filterAdjust;
	MISC_CONTROL miscControl;
	DEBUG_MODE debugMode;
	N443PAL60_ADJUST N443PAL60Adjust;
	SECAM_ADJUST SECAMAdjust;
	ADV_ADJUST advAdjust;
	COLOR_SHARP colorSharp;
	LUMA_ADJUST lumaadjust;
	CHROMA_ENHANCE ChromaEnhance;
	MISC_CONTROL_EXT MiscControlExt;
	DEMESH DeMesh;
	SAD_WEIGHT_PLAN SADWeightPlan;
}SVD_TIMING;

typedef struct _SVD_TABLE_BASE
{
	SVD_TIMING timing[CVD2_END_TIME_IN+COMMON+CURRENT_GET];
} SVD_TABLE_BASE;

#include "VideoDecoderNewSub1Dlg.h"
#include "VideoDecoderNewSub2Dlg.h"
#include "VideoDecoderNewSub3Dlg.h"
#include "VideoDecoderNewSub4Dlg.h"
#include "VideoDecoderNewSub5Dlg.h"
#include "VideoDecoderNewSub6Dlg.h"
#include "VideoDecoderNewSub7Dlg.h"
#include "VideoDecoderNewSub8Dlg.h"
#include "VideoDecoderNewSub9Dlg.h"
#include "VideoDecoderLumaAdjust.h"
#include "VideoDecoderChromaEnhance.h"
#include "VideoDecoderMISC.h"
#include "VideoDecoderDeMesh.h"
#include "VideoDecoderSADWeight.h"
#include "VideoDecoderHistogram.h"

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderDlg dialog

class CVideoDecoderDlg : public CDialog
{
// Construction
private:
	BYTE GetCurTiming();
	void ResetSVDTestValue(int timing);
	void ResetSVDValue(int timing);
	CString m_strPassword;
	BOOL m_bDlgShow;

public:
	BOOL m_bHiddenDlgShow;
	CVideoDecoderDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CVideoDecoderNewSub1Dlg; //VD_TAB_SEL_IMAGE_ENHANCE
	friend class CVideoDecoderNewSub2Dlg; //VD_TAB_SEL_MARGIN_LINEAR
	friend class CVideoDecoderNewSub3Dlg; //VD_TAB_SEL_FILTER_ADJUST
	friend class CVideoDecoderNewSub4Dlg; //VD_TAB_SEL_MISC_CONTROL
	friend class CVideoDecoderNewSub5Dlg; //VD_TAB_SEL_DEBUG_MODE
	friend class CVideoDecoderNewSub6Dlg; //VD_TAB_SEL_N443_PAL60
	friend class CVideoDecoderNewSub7Dlg; //VD_TAB_SEL_SECAM
	friend class CVideoDecoderNewSub8Dlg; //VD_TAB_SEL_ADV_SETUP
	friend class CVideoDecoderNewSub9Dlg; //VD_TAB_SEL_COLOR_SHARP
	friend class CVideoDecoderLumaAdjust;
	friend class CVideoDecoderChromaEnhance;
	friend class CVideoDecoderDeMesh;
	friend class CVideoDecoderMISC;
	friend class CVideoDecoderSADWeight;
      friend class VideoDecoderHistogram;

	// For VIP Table
	SVD_TABLE_BASE m_svdBase;
	CDWordArray m_svdScript[CVD2_END_TIME_IN+COMMON+CURRENT_GET];
	int DetectLPFSel(BOOL bLPFOptionEn, unsigned char h1, unsigned char h2, unsigned char h3, unsigned char h4);
	BYTE GetColorSys();
	void SetDebugMode(BYTE debugOpt);
	void CheckRingLinearCase(int timing, BYTE *pRingValue);
	void CheckMarginLinearCase(int timing, BYTE *pMarginBlack, BYTE *pMarginWhite);
	void CheckColorSharp(int timing);
	void CheckSADWeightCase(int timing, BYTE *pRingValue);

	// For sub window
	BOOL m_bSyncScript[CVD2_END_TIME_IN+COMMON+CURRENT_GET];
	BOOL m_bSVDSync;

// Dialog Data
	//{{AFX_DATA(CVideoDecoderDlg)
	enum { IDD = IDD_DIALOG_VIDEODECODER };
	CComboBox	m_cmbSource;
	CTabCtrl	m_ctrlTab;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CVideoDecoderNewSub1Dlg m_dlgSub1; //VD_TAB_SEL_IMAGE_ENHANCE
	CVideoDecoderNewSub2Dlg m_dlgSub2; //VD_TAB_SEL_MARGIN_LINEAR
	CVideoDecoderNewSub3Dlg m_dlgSub3; //VD_TAB_SEL_FILTER_ADJUST
	CVideoDecoderNewSub4Dlg m_dlgSub4; //VD_TAB_SEL_MISC_CONTROL
	CVideoDecoderNewSub5Dlg m_dlgSub5; //VD_TAB_SEL_DEBUG_MODE
	//CVideoDecoderNewSub6Dlg m_dlgSub6; //VD_TAB_SEL_N443_PAL60
	CVideoDecoderNewSub7Dlg m_dlgSub7; //VD_TAB_SEL_SECAM
	CVideoDecoderNewSub8Dlg m_dlgSub8; //VD_TAB_SEL_ADV_SETUP
	CVideoDecoderNewSub9Dlg m_dlgSub9; //VD_TAB_SEL_COLOR_SHARP
	CVideoDecoderLumaAdjust  m_dlgVDLumaAdjust;
	CVideoDecoderChromaEnhance m_dlgVDChromaEnhance;
	CVideoDecoderMISC m_dlgVDMISC;
	CVideoDecoderDeMesh m_dlgVDDeMesh;
	CVideoDecoderSADWeight m_dlgVDSADWeight;
      VideoDecoderHistogram m_dlgVDHistogram;

	int m_nCommonSel;
	int m_nIDTiming;
	int m_nTabSelReal[TIMING_NUM], m_nTabSelIndex[TIMING_NUM];
	
	void ResetDefault(BOOL bRedraw=TRUE);
	void InitSrcComboBox();
	void InitialSVDValue();
	void WriteSVDValue(BYTE colorSys);
	void SetSVDValue();
	void ReadSVDValue();
	void GetSVDValue();
	void ChangeTabSel(int nIndex);
	void InsertSubDlg();
	void CreateSubDlg();
	void UpdateAllUI();
	BOOL SaveDefFile(LPCTSTR lpStrFilePath, LPCTSTR lpStrOutFilePath);
	BOOL LoadDefFile(LPCTSTR lpStrFilePath);
	BOOL LoadDefFile_ext(LPCTSTR lpStrFilePath);
	BOOL SaveDefFileOld(LPCTSTR lpStrFilePath);
	BOOL LoadDefFileOld(LPCTSTR lpStrFilePath);
	void LoadInitialPQTable();          // Auto-load template/PQ_Table.h as CVD2 initial values
	void InvalidateOriginalData();     // Mark m_svdScript as dirty when UI modifies data
	BOOL m_bInitializingUI;            // TRUE during UpdateAllUI/SetSVDValue initialization
	BOOL m_bSvdScriptDirty[CVD2_END_TIME_IN]; // TRUE when data has been modified through UI
	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabTiming(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSvdSet();
	afx_msg void OnSvdGet();
	afx_msg void OnApplyAll();
	afx_msg void OnApplyTo();
	afx_msg void OnReset();
	afx_msg void OnAdvScript();
	afx_msg void OnSaveDefFile();
	afx_msg void OnLoadDefFile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERDLG_H__1167D6B3_7F5F_444C_A947_C2513674832F__INCLUDED_)
