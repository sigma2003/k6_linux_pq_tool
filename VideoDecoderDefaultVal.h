#ifndef VIDEO_DECODER_DEFAULT_VAL
#define VIDEO_DECODER_DEFAULT_VAL

//NTSC
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*st_b, st_w, dy_b, dy_w*/ /*ring_linear_case, ring_linear_value*/
#define NTSC_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define NTSC_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define NTSC_FilterAdjust {5,10,12,40,10,  10,60,60,10,  16,3,3,44,16,12}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define NTSC_MiscControl {12,10,5,12,16,14,  8,3,11,  3,5,3,5,  0, 0, 0, 0,    0, 0, 0, 0}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define NTSC_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define NTSC_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50 }
#define NTSC_LumaAdjust {4, 0x12, 3, 0, 7,      4, 7, 4, 7, 4,        0, 0, 5, 8, 5,          8, 5, 8, 5, 0x50,        7, 0x50, 7, 0x20, 0x30,       21, 5, 8, 0x30, 8,          5, 13, 0, 0, 0,        0, 0, 0, 0, 0,        0, 0, 0, 0, 0,      0, 0, 0, 0, 0,        0, 0}
#define NTSC_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50,          0x50, 0x50, 0x50, 0x50, 0,     0, 0, 0, 0, 0x20,       0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define NTSC_MiscControlExt {0, 0, 0x1f, 5, 0x17, 0, 0}
#define NTSC_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define NTSC_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~NTSC

//NTSC443
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*ring_linear_case, ring_linear_value*/
#define N443_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define N443_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define N443_FilterAdjust {0,0,0,0,0,  0,0,0,0,  16,3, 0,8,0xd9,0x20}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define N443_MiscControl {10,11,8,12,14,10,  1,1,6,  0,0,0,0,  0, 0, 0, 0,    0, 0, 0, 0}
/*new_mode_value, color_var_th*/
#define N443_Adjust {0,22}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define N443_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define N443_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50  }
#define N443_LumaAdjust {4, 0x12, 3, 0, 7,    4, 7, 4, 7, 4,     0, 0, 5, 8, 5,    8, 5, 8, 5, 0x50,    7, 0x50, 7, 0x20, 0x30,     21, 5, 8, 0x30, 8,     5, 13, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
#define N443_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0, 0, 0, 0, 0, 0x20, 0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define N443_MiscControlExt {0, 0, 0, 5, 0, 0, 0}
#define N443_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define N443_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~NTSC443

//PAL
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*ring_linear_case, ring_linear_value*/
#define PAL_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define PAL_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define PAL_FilterAdjust {4,3,16,80,3,  0,100,80,10,  16,3,3,42,2,24}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define PAL_MiscControl {16,12,5,13,16,14,  8,2,11,  5,10,5,10,  0, 0, 0, 0,    0, 0, 0, 0}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define PAL_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define PAL_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50  }
#define PAL_LumaAdjust {4, 0x12, 3, 0, 7, 4, 7, 4, 7, 4, 0, 0, 5, 8, 5, 8, 5, 8, 5, 0x50, 7, 0x50, 7, 0x20, 0x30, 21, 5, 8, 0x30, 8, 5, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
#define PAL_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0, 0, 0, 0, 0, 0x20, 0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define PAL_MiscControlExt {0, 0, 0x1f, 5, 0x17, 0, 0}
#define PAL_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define PAL_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~PAL

//PAL60
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*ring_linear_case, ring_linear_value*/
#define PAL60_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define PAL60_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define PAL60_FilterAdjust {0,0,0,0,0,  0,0,0,0,  16,3,16,32,25,32}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define PAL60_MiscControl {10,11,8,12,14,10,  1,1,6,  0,0,0,0,  0, 0, 0, 0,    0, 0, 0, 0}
/*new_mode_value, color_var_th*/
#define PAL60_Adjust {0,22}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define PAL60_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define PAL60_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50  }
#define PAL60_LumaAdjust {4, 0x12, 3, 0, 7, 4, 7, 4, 7, 4, 0, 0, 5, 8, 5, 8, 5, 8, 5, 0x50, 7, 0x50, 7, 0x20, 0x30, 21, 5, 8, 0x30, 8, 5, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
#define PAL60_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0, 0, 0, 0, 0, 0x20, 0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define PAL60_MiscControlExt {0, 0, 0, 5, 0x17, 0, 0}
#define PAL60_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define PAL60_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~PAL60

//SECAM
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*ring_linear_case, ring_linear_value*/
#define SECAM_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define SECAM_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define SECAM_FilterAdjust {0,0,0,0,0,  0,0,0,0,  0,0,0,0,0,0}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define SECAM_MiscControl {0,0,0,0,0,0,  0,0,0,  0,0,0,0,  0, 0, 0, 0,    0, 0, 0, 0}
/*filter1, filter2, filter3, net_detail_var*/ /*mid_colorbar_ring_reduce_value, mid_colorbar_black_ring_reduce, mid_colorbar_white_ring_reduce, mid_normal_ring_reduce_value, mid_normal_black_ring_reduce, mid_normal_white_ring_reduce*/
#define SECAM_Adjust {0x30,0x90,0x20,0,  3,0,0,3,0,0, 0, 0, 0}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define SECAM_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define SECAM_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50  }
#define SECAM_LumaAdjust {4, 0x12, 3, 0, 7, 4, 7, 4, 7, 4, 0, 0, 5, 8, 5, 8, 5, 8, 5, 0x50, 7, 0x50, 7, 0x20, 0x30, 21, 5, 8, 0x30, 8, 5, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
#define SECAM_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0, 0, 0, 0, 0, 0x20, 0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define SECAM_MiscControlExt {0, 0, 0, 5, 0x17, 0, 0}
#define SECAM_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define SECAM_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~SECAM

//PAL_M
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*ring_linear_case, ring_linear_value*/
#define PAL_M_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define PAL_M_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define PAL_M_FilterAdjust {4,3,16,80,3,  0,100,80,10,  16,3,3,42,2,24}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define PAL_M_MiscControl {16,12,5,13,16,14,  8,2,11,  5,10,5,10,  0, 0, 0, 0,    0, 0, 0, 0}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define PAL_M_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define PAL_M_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50  }
#define PAL_M_LumaAdjust {4, 0x12, 3, 0, 7, 4, 7, 4, 7, 4, 0, 0, 5, 8, 5, 8, 5, 8, 5, 0x50, 7, 0x50, 7, 0x20, 0x30, 21, 5, 8, 0x30, 8, 5, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
#define PAL_M_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0, 0, 0, 0, 0, 0x20, 0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define PAL_M_MiscControlExt {0, 0, 0x1f, 5, 0x17, 0, 0}
#define PAL_M_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define PAL_M_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~PAL_M

//PAL_N
/*low_ring_reduce, low_b, low_w, mid_ring_reduce, mid_b, mid_w, high_ring_reduce, high_b, high_w*/ /*ring_linear_case, ring_linear_value*/
#define PAL_N_ImageEnhance {3,0,0,3,0,0,3,0,0,  8,8,8,8,  2,{{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},{0}}}
/*black_edge_case, white_edge_case, black_edge_value, white_edge_value*/
#define PAL_N_MarginLinear {2,2, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}, {{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},{0}}}
/*whole, local, dy_threshold, dy_weighted, color*/ /*freq_detect, point_circular, dc_variation, color_less*/ /*comb_filter_h, comb_filter_v, sig_v_bright, sig_v_color_thick, sig_v_color_var, sig_h_detail*/
#define PAL_N_FilterAdjust {4,3,16,80,3,  0,100,80,10,  16,3,3,42,2,24}
/*edge_std, edge_coef, plane_std, plane_coef, env_std, env_coef*/ /*dy_comp_if, dy_comp_fsc, dy_comp_simularity*/ /*low_freq_down, low_freq_up, whole_freq_down, st_whole_freq_up*/
#define PAL_N_MiscControl {16,12,5,13,16,14,  8,2,11,  5,10,5,10,  0, 0, 0, 0,    0, 0, 0, 0}
/*color_low_bound, color_low, color_low_thick_normal, color_low_thick_nstd, color_mid, color_mid_thick_normal, color_mid_thick_nstd, color_high_bound, color_high, color_high_thick_normal, color_high_thick_nstd, color_less, color_normal*/ /*sw_st_small, sw_st_mid, sw_st_big, sw_st_strong*/
/*sw_color_small, sw_color_mid, sw_color_big, sw_color_strong*/ /*dc3d_normal_color_th, dc3d_colorless_th, dc3d_color_conti_edge, dc3d_color_low_freq, dc3d_color_high_freq, dc3d_color_freq_enable*/ /*sw_colorful_adj, uv_interval_enable, reduce_wrong_color_enable*/
/*secam_color_average_amplitude, secam_color_immediate_amplitude, secam_color_dy_average_amplitude, secam_color_dy_immediate_amplitude*/ /*false_color_compen_enable, false_color_compen_intensity*/ /*ntsc_motion_static_lack_color, ntsc_motion_static_normal*/
/*ntsc_lack_color_chroma_change, ntsc_lack_color_flat_counter, ntsc_lack_color_flat_th, ntsc_normal_chroma_change, ntsc_normal_flat_counter, ntsc_normal_flat_th*/
#define PAL_N_AdvAdjust {34,4,1,1,8,1,1,50,12,3,3,4,15,  5,7,10,14,  3,6,10,16,  0x30,0x30,0,100,5,0,  0x32,0,0,  0x28,0x1c,0,0,  0,12,  5,1,  0xa,0x3,0x3,0x3,0x7,0x7}
/*cb_first, cr_first, cb_second, cr_second, cb_third_option, cb_third_value, cr_third_option, cr_third_value*/ /*uvdelay_cb_slope, uvdelay_cr_slope, uvdelay_cb_interval, uvdelay_cr_interval*/ /*color_cb_sig_width, color_cr_sig_width*/
#define PAL_N_ColorSharp {0,0,0,0,0,{0,0},0,{0,0},  0,0,0,0,  7,7,    0,0,0,0, 0,0,0,0,  0,0,0,0,   0,0,0,0,   0,  0, 0, 0x50, 0x50  }
#define PAL_N_LumaAdjust {4, 0x12, 3, 0, 7, 4, 7, 4, 7, 4, 0, 0, 5, 8, 5, 8, 5, 8, 5, 0x50, 7, 0x50, 7, 0x20, 0x30, 21, 5, 8, 0x30, 8, 5, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
#define PAL_N_ChromaEnhance {0, 0xf0, 0xff, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0, 0, 0, 0, 0, 0x20, 0x30, 0x45, 0x5f, 0xa, {5, 0x10, 0x40, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7},  {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}, {1, 0, 6, 3, 3, 3, 3, 4, 4, 7}, {0x10, 0x20, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x70, 0xff}}
#define PAL_N_MiscControlExt {0, 0, 0x1f, 5, 0x17, 0, 0}
#define PAL_N_DeMesh {0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0,     0, 0, 0, 0, 0}
#define PAL_N_SADWeight {0,1, {{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},{0}}}
//~PAL_N


SVD_TIMING NTSC_SVD_TIMING = {
	NTSC_ImageEnhance,
	NTSC_MarginLinear,
	NTSC_FilterAdjust,
	NTSC_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	{0},//N443PAL60Adjust
	{0},//SECAMAdjust
	NTSC_AdvAdjust,
	NTSC_ColorSharp,
	NTSC_LumaAdjust,
	NTSC_ChromaEnhance,
	NTSC_MiscControlExt,
	NTSC_DeMesh,
	NTSC_SADWeight
};

SVD_TIMING N443_SVD_TIMING = {
	N443_ImageEnhance,
	N443_MarginLinear,
	N443_FilterAdjust,
	N443_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	N443_Adjust,//N443PAL60Adjust
	{0},//SECAMAdjust
	N443_AdvAdjust,
	N443_ColorSharp,
	N443_LumaAdjust,
	N443_ChromaEnhance,
	N443_MiscControlExt,
	N443_DeMesh,
	N443_SADWeight
};

SVD_TIMING PAL_SVD_TIMING = {
	PAL_ImageEnhance,
	PAL_MarginLinear,
	PAL_FilterAdjust,
	PAL_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	{0},//N443PAL60Adjust
	{0},//SECAMAdjust
	PAL_AdvAdjust,
	PAL_ColorSharp,
	PAL_LumaAdjust,
	PAL_ChromaEnhance,
	PAL_MiscControlExt,
	PAL_DeMesh,
	PAL_SADWeight
};

SVD_TIMING PAL60_SVD_TIMING = {
	PAL60_ImageEnhance,
	PAL60_MarginLinear,
	PAL60_FilterAdjust,
	PAL60_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	PAL60_Adjust,//N443PAL60Adjust
	{0},//SECAMAdjust
	PAL60_AdvAdjust,
	PAL60_ColorSharp,
	PAL60_LumaAdjust,
	PAL60_ChromaEnhance,
	PAL60_MiscControlExt,
	PAL60_DeMesh,
	PAL60_SADWeight
};

SVD_TIMING SECAM_SVD_TIMING = {
	SECAM_ImageEnhance,
	SECAM_MarginLinear,
	SECAM_FilterAdjust,
	SECAM_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	{0},//N443PAL60Adjust
	SECAM_Adjust,//SECAMAdjust
	SECAM_AdvAdjust,
	SECAM_ColorSharp,
	SECAM_LumaAdjust,
	SECAM_ChromaEnhance,
	SECAM_MiscControlExt,
	SECAM_DeMesh,
	SECAM_SADWeight
};

SVD_TIMING PAL_M_SVD_TIMING = {
	PAL_M_ImageEnhance,
	PAL_M_MarginLinear,
	PAL_M_FilterAdjust,
	PAL_M_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	{0},//N443PAL60Adjust
	{0},//SECAMAdjust
	PAL_M_AdvAdjust,
	PAL_M_ColorSharp,
	PAL_M_LumaAdjust,
	PAL_M_ChromaEnhance,
	PAL_M_MiscControlExt,
	PAL_M_DeMesh,
	PAL_M_SADWeight
};

SVD_TIMING PAL_N_SVD_TIMING = {
	PAL_N_ImageEnhance,
	PAL_N_MarginLinear,
	PAL_N_FilterAdjust,
	PAL_N_MiscControl,
	{0, {0, 0, 0}, 0 , 0, 0, 0, 0, 0 ,0, 0, 1, 1, 1, 0, 0 , 0 ,0, 0, 0, 0, 0, 0, 0, 0},//debugMode
	{0},//N443PAL60Adjust
	{0},//SECAMAdjust
	PAL_N_AdvAdjust,
	PAL_N_ColorSharp,
	PAL_N_LumaAdjust,
	PAL_N_ChromaEnhance,
	PAL_N_MiscControlExt,
	PAL_N_DeMesh,
	PAL_N_SADWeight
};

#endif

