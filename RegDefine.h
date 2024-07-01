/*
*SPDX-FileContributor:  define register address
*/
#ifndef VIP_REG
#define VIP_REG

// ADI
#define	reg_adix_exts_offset_hs		0x5840fd10//[11:0]
#define	reg_adix_exts_offset_he		0x5840fd14//[11:0]
#define	reg_adix_exts_offset_vs		0x5840fd08//[9:0]
#define	reg_adix_exts_offset_ve		0x5840fd0c//[9:0]
#define	reg_adix_exts_total_r		0x5840fd20//[31:0]
#define	reg_adix_exts_total_g		0x5840fd24//[31:0]
#define	reg_adix_exts_total_b		0x5840fd28//[31:0]
#define	reg_adix_exts_max_r			0x5840fd2c//[9:0]
#define	reg_adix_exts_max_g			0x5840fd30//[9:0]
#define	reg_adix_exts_max_b			0x5840fd34//[9:0]
#define	reg_adix_exts_min_r			0x5840fd38//[9:0]
#define	reg_adix_exts_min_g			0x5840fd3c//[9:0]
#define	reg_adix_exts_min_b			0x5840fd40//[9:0]
#define	reg_adix_exts_offset_cnt	0x5840fd44//[21:0]
#define	reg_adix_exts_offset_win_en	0x5840fc8f//[2]

#define	reg_adix_ihs        	0x5840fc58//[11..0]
#define	reg_adix_ivs        	0x5840fc5c//[10..0]
#define	reg_adix_ihe        	0x5840fc60//[11..0]
#define	reg_adix_ive        	0x5840fc64//[10..0]

#define	reg_adix_exts_offset_dtmode	0x5840fe65//[0]

#define reg_adix_chs		0x5840fcc0
#define reg_adix_cvs		0x5840fcc4
#define reg_adix_che		0x5840fcc8
#define reg_adix_cve		0x5840fccc
#define reg_adix_src_sel	0x5840fff0
#define reg_adi_exts_vid_in	0x5840fc34 //0x5840fc34[8]
#define reg_adi_exts_vid601	0x5840fc34 //0x5840fc34[9]
#define reg_adi_hdmi_vid_in	0x5840fc34 //0x5840fc34[24]]
#define reg_adi_hdmi_vid601	0x5840fc34 //0x5840fc34[25]
#define reg_adi_cvd2_vid601	0x5840fc38 //0x5840fc38[2]
#define reg_adix_x			0x5840fd18
#define reg_adix_y			0x5840fd1c
#define reg_adix_pix		0x5840fc8c //used to be 0x5840fc8f, include mark,color_enable
#define reg_adi_dummy1		0x5840f0ec		//F0EC  bit 1
#define Reg_adi_sch_top		0x5840f0e4 //0x5840f0e4[8]
#define sta_xp_adi_pix_gcolor	0x5840fd4c
#define sta_xp_adi_pix_bcolor	0x5840fe50
#define sta_xp_adi_pix_rcolor	0x5840fd48

#define reg_adix_colorfil_en	0x5840fc8b
#define reg_adix_blkr			0x5840fc78
#define reg_adix_blkg			0x5840fc7c
#define reg_adix_blkb			0x5840fc80

#define sta_exts_hs_lcnt		0x5840f010
#define sta_exts_vs_lcnt		0x5840f014
#define sta_cvd2_hs_lcnt		0x5840f020
#define sta_cvd2_vs_lcnt		0x5840f024
#define sta_mpga_hs_lcnt		0x5840f030
#define sta_mpga_vs_lcnt		0x5840f034
#define sta_hdmi_hs_lcnt		0x5840f060
#define sta_hdmi_vs_lcnt		0x5840f064


// GFX
#define reg_gfx_enable		0x58404001
#define reg_gfx_vdi_addr	0x58404014
#define reg_gfx_start_y_f0	0x58404054
#define reg_gfx_start_uv_f0	0x58404070
#define reg_gfx_y_offset	0x58404068 //0x58404068[9:0]
#define reg_gfx_y_size		0x5840406c
#define reg_gfx_uv_offset	0x58404084 //0x58404084[9:0]
#define reg_gfx_line		0x58404010
#define reg_gfx_444_10bit	0x58404030 //0x58404030[0]
#define reg_gfx_444_c8bit	0x58404030 //0x58404030[8]
#define reg_gfx_422_10bit	0x58404030 //0x58404030[16]
#define reg_gfx_422_c8bit	0x58404030 //0x58404030[24]
#define reg_gfx_w422		0x5840c404

// VDI
#define reg_vdi_6000		0x58406000
#define reg_vdi_bot_freeze	0x584061a5
#define reg_vdi_top_freeze	0x584061a6
#define reg_vdi_bot_y_f0	0x584061b8
#define reg_vdi_top_y_f0	0x584061c4
#define reg_vdi_bot_uv_f0	0x584061d0
#define reg_vdi_top_uv_f0	0x584061dc
#define reg_vdi_y_offset	0x584061b0 //0x584061b0[1:0]
#define reg_vdi_y_size		0x584061b1
#define reg_vdi_uv_offset	0x584061b0 //0x584061b0[17:16]
#define reg_vdi_line		0x584061a0
#define	reg_vdi_hsize_2pix	0x5840621c
#define reg_vdi_mad_pixel32_thd	0x584060cc
#define reg_vdi_mode			0x584061a4

// PICX
#define	reg_picx_line		0x5840801c

// SLR
#define reg_slr_config		0x5840d004
#define reg_slr_hfactor		0x5840d008
#define reg_slr_hfactor_4w	0x5840d00c
#define reg_slr_vfactor		0x5840d010
#define	reg_slr_coeff_addr		0x5840d060//[5..0]
#define	reg_slr_coeff_sel		0x5840d062//[2:0]
#define	reg_slr_coeff_data2		0x5840d064//[31..0]
#define	reg_slr_coeff_data1		0x5840d068//[31..0]
#define	reg_slr_coeff_data0		0x5840d06c//[31..0]

#define reg_slr_mesh_all		0x5840d059
#define reg_slr_bob_all			0x5840d05b
#define reg_slr_mesh_filter_en	0x5840d094

#define sta_xp_hvalid_cnt	0x5840fd00
#define sta_xp_vvalid_cnt	0x5840fd04

// DPY
#define reg_dpy_hds			0x5840c400
#define reg_dpy_vds			0x5840c404
#define reg_dpy_hde			0x5840c408
#define reg_dpy_vde			0x5840c40c

#define reg_dpy_hist_en		0x5840c6ba
#define reg_dpy_hist_dyn_bp	0x5840c6c0
#define reg_dpy_hist_user_en	0x5840c6bc
#define reg_dpy_hist_chroma_en	0x5840c2b8
#define reg_dpy_hist_bin0bin15_disable	0x5840c53d

#define reg_dpy_rg0_detect_en	0x5840c6a3
#define reg_dpy_rg1_detect_en	0x5840c6a4
#define reg_dpy_rg2_detect_en	0x5840c6a5
#define reg_dpy_rg3_detect_en	0x5840c6a6
#define reg_dpy_rg4_detect_en	0x5840c6a7
#define reg_dpy_rg5_detect_en	0x5840c6a8
#define reg_dpy_fl_detect_en	0x5840c6ac

#define reg_dpy_rg0_calc_bypass 0x5840c531
#define reg_dpy_rg1_calc_bypass 0x5840c571
#define reg_dpy_rg2_calc_bypass 0x5840c5b1
#define reg_dpy_rg3_calc_bypass 0x5840c5f1
#define reg_dpy_rg4_calc_bypass 0x5840c631
#define reg_dpy_rg5_calc_bypass 0x5840c671
#define reg_dpy_fl_calc_bypass	0x5840c6b8

#define reg_pnl_hds			0x5840c040
#define reg_pnl_vds			0x5840c044
#define reg_pnl_hde			0x5840c048
#define reg_pnl_vde			0x5840c04c

#define reg_dpy_hist_hds	0x5840c6c4
#define reg_dpy_hist_hde	0x5840c6c8
#define reg_dpy_hist_vds	0x5840c6cc
#define reg_dpy_hist_vde	0x5840c6d0

#define sta_fmlck_fail		0x5840c020
#define reg_pnl_fmlck_rate	0x5840c022 //[7:0]
#define reg_pnl_fmlck_c023	0x5840c023 //[0]: reg_pnl_fmlck_he [1]: reg_pnl_fmlck_ve [2]: reg_pnl_2xfrm [3]: reg_pnl_2xfrm_memc
									   //[4]: reg_pnl_fmlck_monitor [7]: reg_pnl_fmclk_fail_strict
#define reg_pnl_fmlck_den	0x5840c026
#define reg_pnl_fmlck_num	0x5840c027

#define reg_dpy_ypp				0x5840c6ab
#define reg_dpy_matrix_bypass	0x5840c6ad


#define	reg_dpy_filter_y_h1			0x5840c800
#define	reg_dpy_filter_y_h2			0x5840c801
#define	reg_dpy_filter_y_h3			0x5840c802
#define	reg_dpy_filter_y_h4			0x5840c803
#define	reg_dpy_filter_v1			0x5840c812
#define	reg_dpy_filter_chroma		0x5840c821
	
#define	reg_dpy_filter_hl_pivotx	0x5840c804
#define	reg_dpy_filter_hl_pivoty	0x5840c805
#define	reg_dpy_filter_hl_smooth	0x5840c806
#define	reg_dpy_filter_hl_sharp		0x5840c807
#define	reg_dpy_filter_hl_trans1	0x5840c420
#define	reg_dpy_filter_hl_trans2	0x5840c424
#define	reg_dpy_filter_hl_limit		0x5840c80a
#define	reg_dpy_filter_hl_green_limit		0x5840c9fe
#define	reg_dpy_filter_hc_pivotx	0x5840c80b
#define	reg_dpy_filter_hc_pivoty	0x5840c80c
#define	reg_dpy_filter_hc_smooth	0x5840c80d
#define	reg_dpy_filter_hc_sharp		0x5840c80e
#define	reg_dpy_filter_hc_trans1	0x5840c428
#define	reg_dpy_filter_hc_trans2	0x5840c42c
#define	reg_dpy_filter_hc_limit		0x5840c811
#define	reg_dpy_filter_vl_pivotx	0x5840c813
#define	reg_dpy_filter_vl_pivoty	0x5840c814
#define	reg_dpy_filter_vl_smooth	0x5840c815
#define	reg_dpy_filter_vl_sharp		0x5840c816
#define	reg_dpy_filter_vl_trans1	0x5840c817
#define	reg_dpy_filter_vl_trans2	0x5840c818
#define	reg_dpy_filter_vl_limit		0x5840c819
#define	reg_dpy_filter_vc_pivotx	0x5840c81a
#define	reg_dpy_filter_vc_pivoty	0x5840c81b
#define	reg_dpy_filter_vc_smooth	0x5840c81c
#define	reg_dpy_filter_vc_sharp		0x5840c81d
#define	reg_dpy_filter_vc_trans1	0x5840c81e
#define	reg_dpy_filter_vc_trans2	0x5840c81f
#define	reg_dpy_filter_vc_limit		0x5840c820

#define reg_dpy_rgn_int				0x5840c6b5

#define reg_dpy_hsv					0x5840c6b6
#define reg_dpy_sat					0x5840c4ec
#define	sta_dpy_dyn_sat				0x5840c6a0
#define	reg_dpy_sat_max				0x5840c82c

#define reg_dpy_rgb_int				0x5840c6b2
#define reg_dpy_yuv_int				0x5840c6b3
#define reg_dpy_hist_int			0x5840c6b4
#define reg_dpy_rgn_int				0x5840c6b5

// Add After 365
#define	reg_dpy_hist_avgy_dyn_th	0x5840c8cc
#define	reg_dpy_hist_avgy_max		0x5840c8cd
#define	reg_dpy_hist_avgy_min		0x5840c8ce
#define	reg_dpy_hist_chroma_gain_min	0x5840c8cf
#define	reg_dpy_hist_max_slope_lmt	0x5840c8d0
#define reg_dpy_hist_max_slope01	0x5840c8e0
#define reg_dpy_hist_max_slope01_en	0x5840c8e4
#define reg_dpy_hist_slr_en			0x5840c6bc

#define reg_slr_fetch_hds	0x5840c980
#define reg_slr_fetch_vds	0x5840c984
#define reg_slr_fetch_hde	0x5840c988
#define reg_slr_fetch_vde	0x5840c98c

#define reg_slr_ds_dark_sharp_en		0x5840d800 //[0]
#define reg_slr_ds_dark_sharp_th0		0x5840d804 //[9:0]
#define reg_slr_ds_dark_sharp_th1		0x5840d808 //[9:0]
#define reg_slr_ds_dark_sharp_th2		0x5840d80c //[9:0]
#define reg_slr_ds_dark_sharp_th3		0x5840d810 //[9:0]
#define reg_slr_ds_dark_sharp_fac0		0x5840d814 //[9:0]
#define reg_slr_ds_dark_sharp_fac1		0x5840d818 //[9:0]
#define reg_slr_ds_dark_sharp_fac2		0x5840d81c //[9:0]
#define reg_slr_ds_dark_sharp_fac3		0x5840d820 //[9:0]
#define reg_slr_ds_dark_sharp_slope0	0x5840d824 //[7:0]
#define reg_slr_ds_dark_sharp_slope1	0x5840d828 //[7:0]
#define reg_slr_ds_dark_sharp_slope2	0x5840d82c //[7:0]
#define reg_slr_ds_dark_sharp_slope3	0x5840d830 //[7:0]
#define reg_slr_ds_dark_sharp_slope4	0x5840d834 //[7:0]

#define reg_slr_hor_dark_sharp_en		0x5840da00 //[0]
#define reg_slr_hor_dark_sharp_th0		0x5840da04 //[9:0]
#define reg_slr_hor_dark_sharp_th1		0x5840da08 //[9:0]
#define reg_slr_hor_dark_sharp_th2		0x5840da0c //[9:0]
#define reg_slr_hor_dark_sharp_th3		0x5840da10 //[9:0]
#define reg_slr_hor_dark_sharp_fac0		0x5840da14 //[9:0]
#define reg_slr_hor_dark_sharp_fac1		0x5840da18 //[9:0]
#define reg_slr_hor_dark_sharp_fac2		0x5840da1c //[9:0]
#define reg_slr_hor_dark_sharp_fac3		0x5840da20 //[9:0]
#define reg_slr_hor_dark_sharp_slope0	0x5840da24 //[7:0]
#define reg_slr_hor_dark_sharp_slope1	0x5840da28 //[7:0]
#define reg_slr_hor_dark_sharp_slope2	0x5840da2c //[7:0]
#define reg_slr_hor_dark_sharp_slope3	0x5840da30 //[7:0]
#define reg_slr_hor_dark_sharp_slope4	0x5840da34 //[7:0]

//[SLR]
#define reg_slr_2d_sel_sp   0x5840d750 //[0]
#define reg_sharpness_peaking_2d_off 0x5840d751 //[0]
#define reg_slr_sharpness_en 0x5840d752 //[0]
#define reg_sharpness_mode_sharp_sel 0x5840d753 //[0]
#define reg_slr_sharpness_peak_en 0x5840d754 //Y:[0], Cb:[1], Cr:[2]
#define reg_slr_sharpness_lti_en 0x5840d755 //Y:[0], Cb:[1], Cr:[2]
#define reg_slr_sharpness_max_min_method 0x5840d756  //[0]
#define reg_slr_sharpness_max_min_2d_en 0x5840d757 //[0]
#define reg_sharpness_flat_th 0x5840d758 // [7:0]
#define reg_sharpness_max_min_lr_tap 0x5840d759// [2:0]
#define reg_sharpness_max_min_h_lr_tap  0x5840d75a // [2:0]
#define reg_sharpness_max_min_hs_lr_tap 0x5840d75b  // Y:[2:0], Cb Cr:[5:3]
#define reg_sharpness_max_min_v_lr_tap 0x5840d75c  // [1:0]
#define reg_sharpness_max_min_vs_lr_tap 0x5840d75d  // Y:[1:0], Cb Cr:[3:2]
#define reg_sharpness_filter_mode_peak1d 0x5840d75f  // [0]
#define reg_sharpness_low_pass_peak1d 0x5840d760 // Y:[0], Cb:[1], Cr:[2]
#define reg_sharpness_bp_sel_peak1d 0x5840d761 // Y:[0], Cb:[1], Cr:[2]
#define reg_sharpness_ep_sel_peak1d 0x5840d762 // Y:[0], Cb:[1], Cr:[2]
#define reg_sharpness_hp_sel_peak1d 0x5840d763 // Y:[0], Cb:[1], Cr:[2]
#define reg_sharpness_gain_bp_peak1d 0x5840d764 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_ep_peak1d 0x5840d765 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_hp_peak1d 0x5840d766 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_prog_fil_c0 0x5840d768 // [7:0]
#define reg_sharpness_prog_fil_c1 0x5840d769 // [7:0]
#define reg_sharpness_prog_fil_c2 0x5840d76a // [7:0]
#define reg_sharpness_prog_fil_c3 0x5840d76b // [7:0]
#define reg_sharpness_prog_fil_c4 0x5840d76c // [7:0]
#define reg_sharpness_prog_fil_c5 0x5840d76d // [7:0]
#define reg_sharpness_prog_fil_c6 0x5840d76e // [7:0]
#define reg_sharpness_prog_fil_gain 0x5840d76f // [3:0]
#define reg_sharpness_low_pass_lti 0x5840d770 // [0]
#define reg_sharpness_bp_sel_lti 0x5840d771 // [0]
#define reg_sharpness_ep_sel_lti 0x5840d772 // Y:[0], Cb:[1], Cr[2]
#define reg_sharpness_hp_sel_lti 0x5840d773 // [0]
#define reg_sharpness_st_sel 0x5840d774 // Y:[1:0], Cb:[3:2], Cr:[5:4]
#define reg_sharpness_gain_bp_lti 0x5840d775 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_ep_lti 0x5840d776 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_hp_lti 0x5840d777 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_bp0_peak2d 0x5840d778 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_bp1_peak2d 0x5840d779 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_hp0_peak2d 0x5840d77a // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_hp1_peak2d 0x5840d77b // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_hp_v31 0x5840d77c // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_gain_hp_v51 0x5840d77d // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_abs_lp_en_peak 0x5840d780 // [0]
#define reg_sharpness_gain_neg_peak 0x5840d791 // Y:[3:0], Cb Cr:[7:4]
#define reg_sharpness_deovst_new_method_peak 0x5840d792 // Y:[0], Cb:[1], Cr:[2]
#define reg_sharpness_abs_lp_en_lti 0x5840d798 // [0]
#define reg_sharpness_deovst_new_method_lti 0x5840d7a9 // Y : [0], Cb:[1], Cr:[2]
#define reg_sharpness_coring_peaks 0x5840d7af // [7:0]
#define reg_sharpness_gain_hp_sn31 0x5840d7d4 // [3:0]
#define reg_sharpness_gain_hp_sp31 0x5840d7d5 // [3:0]
#define reg_sharpness_gain_hp_sn51 0x5840d7d6 // [3:0]
#define reg_sharpness_gain_hp_sp51 0x5840d7d7 // [3:0]
#define reg_sharpness_max_min_lr_tap_lti 0x5840d7d8 // [2:0]
#define reg_sharpness_max_min_h_lr_tap_lti 0x5840d7d9 // [2:0]
#define reg_sharpness_max_min_hs_lr_tap_lti 0x5840d7da // Y:[2:0], Cb, Cr:[5:3]
#define reg_sharpness_lti_gain_neg_peak 0x5840d9c4 // Y:[3:0], Cb Cr:[7:4]

////  Y
#define reg_sharpness_xp0_peak 0x5840d781  // [7:0]
#define reg_sharpness_xp1_peak 0x5840d782  // [7:0]
#define reg_sharpness_xp2_peak 0x5840d783  // [7:0]
#define reg_sharpness_xp3_peak 0x5840d784  // [7:0]
#define reg_sharpness_yp0_peak 0x5840d785  // [7:0]
#define reg_sharpness_yp1_peak 0x5840d786  // [7:0]
#define reg_sharpness_yp2_peak 0x5840d787  // [7:0]
#define reg_sharpness_mp1_peak 0x5840d788 // [11:0]
#define reg_sharpness_mp2_peak 0x5840d78c // [11:0]
#define reg_sharpness_xp0_lti 0x5840d799 // [7:0]
#define reg_sharpness_xp1_lti 0x5840d79a // [7:0]
#define reg_sharpness_xp2_lti 0x5840d79b // [7:0]
#define reg_sharpness_xp3_lti 0x5840d79c // [7:0]
#define reg_sharpness_yp0_lti 0x5840d79d // [7:0]
#define reg_sharpness_yp1_lti 0x5840d79e // [7:0]
#define reg_sharpness_yp2_lti 0x5840d79f //  [7:0]
#define reg_sharpness_mp1_lti 0x5840d7a0  // [11:0]
#define reg_sharpness_mp2_lti 0x5840d7a4  // [11:0]
#define reg_sharpness_coring_peak1d 0x5840d767 // [7:0]
#define reg_sharpness_coring_peak 0x5840d790 // [7:0]
#define reg_sharpness_coring_peakv 0x5840d77e // [7:0]
#define reg_sharpness_coring_peak2d 0x5840d77f // [7:0]
#define reg_sharpness_coring_lti 0x5840d7a8 // [7:0]
#define reg_sharpness_over_max_peak 0x5840d795 // [7:0]
#define reg_sharpness_over_min_peak 0x5840d796 // [7:0]
#define reg_sharpness_over_max_lti 0x5840d7ac // [7:0]
#define reg_sharpness_over_min_lti 0x5840d7ad // [7:0]
#define reg_sharpness_adjcent_diff_th 0x5840d75e  // [7:0]
#define reg_sharpness_hi_coring_peak 0x5840d797 // [6:0]
#define reg_sharpness_hi_coring_lti 0x5840d7ae // [6:0]
#define reg_sharpness_ovst_gain_max_peak 0x5840d793 // [2:0]
#define reg_sharpness_ovst_gain_min_peak 0x5840d794 // [2:0]
#define reg_sharpness_ovst_gain_max_lti 0x5840d7aa // [2:0]
#define reg_sharpness_ovst_gain_min_lti 0x5840d7ab // [2:0]

////  cb
#define reg_sharpness_xp0_peak_cb 0x5840d980  // [7:0]
#define reg_sharpness_xp1_peak_cb 0x5840d981  // [7:0]
#define reg_sharpness_xp2_peak_cb 0x5840d982  // [7:0]
#define reg_sharpness_xp3_peak_cb 0x5840d983  // [7:0]
#define reg_sharpness_yp0_peak_cb 0x5840d984  // [7:0]
#define reg_sharpness_yp1_peak_cb 0x5840d985  // [7:0]
#define reg_sharpness_yp2_peak_cb 0x5840d986  // [7:0]
#define reg_sharpness_mp1_peak_cb 0x5840d7f0  // [11:0]
#define reg_sharpness_mp2_peak_cb 0x5840d7f4  // [11:0]
#define reg_sharpness_xp0_lti_cb 0x5840d998 // [7:0]
#define reg_sharpness_xp1_lti_cb 0x5840d999 // [7:0]
#define reg_sharpness_xp2_lti_cb 0x5840d99a // [7:0]
#define reg_sharpness_xp3_lti_cb 0x5840d99b // [7:0]
#define reg_sharpness_yp0_lti_cb 0x5840d99c // [7:0]
#define reg_sharpness_yp1_lti_cb 0x5840d99d // [7:0]
#define reg_sharpness_yp2_lti_cb 0x5840d99e // [7:0]
#define reg_sharpness_mp1_lti_cb 0x5840d970  // [11:0]
#define reg_sharpness_mp2_lti_cb 0x5840d974  // [11:0]
#define reg_sharpness_coring_peak1d_cb 0x5840d966 // [7:0]
#define reg_sharpness_coring_peak_cb 0x5840d96c // [7:0]
#define reg_sharpness_coring_peakv_cb 0x5840d968 // [7:0]
#define reg_sharpness_coring_peak2d_cb 0x5840d96a // [7:0]
#define reg_sharpness_coring_lti_cb 0x5840d9a6 // [7:0]
#define reg_sharpness_over_max_peak_cb 0x5840d990 // [7:0]
#define reg_sharpness_over_min_peak_cb 0x5840d991 // [7:0]
#define reg_sharpness_over_max_lti_cb 0x5840d9a9 // [7:0]
#define reg_sharpness_over_min_lti_cb 0x5840d9aa // [7:0]
#define reg_sharpness_adjcent_diff_th_cb 0x5840d964  // [7:0]
#define reg_sharpness_hi_coring_peak_cb 0x5840d992 // [6:0]
#define reg_sharpness_hi_coring_lti_cb 0x5840d9ab // [6:0]
#define reg_sharpness_ovst_gain_max_peak_cb 0x5840d98e // [2:0]
#define reg_sharpness_ovst_gain_min_peak_cb 0x5840d98f // [2:0]
#define reg_sharpness_ovst_gain_max_lti_cb 0x5840d9a7 // [2:0]
#define reg_sharpness_ovst_gain_min_lti_cb 0x5840d9a8 // [2:0]

////  cr
#define reg_sharpness_xp0_peak_cr 0x5840d987  // [7:0]
#define reg_sharpness_xp1_peak_cr 0x5840d988  // [7:0]
#define reg_sharpness_xp2_peak_cr 0x5840d989  // [7:0]
#define reg_sharpness_xp3_peak_cr 0x5840d98a  // [7:0]
#define reg_sharpness_yp0_peak_cr 0x5840d98b  // [7:0]
#define reg_sharpness_yp1_peak_cr 0x5840d98c  // [7:0]
#define reg_sharpness_yp2_peak_cr 0x5840d98d  // [7:0]
#define reg_sharpness_mp1_peak_cr 0x5840d7f8  // [11:0]
#define reg_sharpness_mp2_peak_cr 0x5840d7fc  // [11:0]
#define reg_sharpness_xp0_lti_cr 0x5840d99f // [7:0]
#define reg_sharpness_xp1_lti_cr 0x5840d9a0 // [7:0]
#define reg_sharpness_xp2_lti_cr 0x5840d9a1 // [7:0]
#define reg_sharpness_xp3_lti_cr 0x5840d9a2 // [7:0]
#define reg_sharpness_yp0_lti_cr 0x5840d9a3 // [7:0]
#define reg_sharpness_yp1_lti_cr 0x5840d9a4 // [7:0]
#define reg_sharpness_yp2_lti_cr 0x5840d9a5 // [7:0]
#define reg_sharpness_mp1_lti_cr 0x5840d978  // [11:0]
#define reg_sharpness_mp2_lti_cr 0x5840d97c  // [11:0]
#define reg_sharpness_coring_peak1d_cr 0x5840d967 // [7:0]
#define reg_sharpness_coring_peak_cr 0x5840d96d // [7:0]
#define reg_sharpness_coring_peakv_cr 0x5840d969 // [7:0]
#define reg_sharpness_coring_peak2d_cr 0x5840d96b // [7:0]
#define reg_sharpness_coring_lti_cr 0x5840d9ac // [7:0]
#define reg_sharpness_over_max_peak_cr 0x5840d995 // [7:0]
#define reg_sharpness_over_min_peak_cr 0x5840d996 // [7:0]
#define reg_sharpness_over_max_lti_cr 0x5840d9af // [7:0]
#define reg_sharpness_over_min_lti_cr 0x5840d9b0 // [7:0]
#define reg_sharpness_adjcent_diff_th_cr 0x5840d965  // [7:0]
#define reg_sharpness_hi_coring_peak_cr 0x5840d997 // [6:0]
#define reg_sharpness_hi_coring_lti_cr 0x5840d9b1 // [6:0]
#define reg_sharpness_ovst_gain_max_peak_cr 0x5840d993 // [2:0]
#define reg_sharpness_ovst_gain_min_peak_cr 0x5840d994 // [2:0]
#define reg_sharpness_ovst_gain_max_lti_cr 0x5840d9ad // [2:0]
#define reg_sharpness_ovst_gain_min_lti_cr 0x5840d9ae // [2:0]
////


// Hdr Reg Addr
#define reg_hdr_rd10		0x5840cd10 // reg_hdr_avg_en : [20], reg_hdr_csc1_cl_en[19], reg_hdr_gamut_map_en:[18], reg_hdr_force_in_range_csc3:[17], reg_hdr_force_in_range_csc1:[16], reg_hdr_bypass_csc3 :[13], reg_hdr_bypass_gamma :[12], reg_hdr_maxcll_gain_bypass :[11], reg_hdr_bypass_csc2 :[10], reg_hdr_bypass_degamma :[9], reg_hdr_bypass_csc1 :[8], reg_hdr_slp :[0]
#define reg_hdr_rd14		0x5840cd14 // reg_hdr_sat_thr : [23: 8], reg_hdr_alpha_gain[7:0]
#define reg_hdr_rd18		0x5840cd18 // reg_hdr_csc1_ucr : [31: 16], reg_hdr_csc1_ycr : [15: 0]
#define reg_hdr_rd1c		0x5840cd1c // reg_hdr_csc1_ycg : [31: 16], reg_hdr_csc1_vcr : [15: 0]
#define	reg_hdr_rd20		0x5840dd20 // reg_hdr_csc1_vcg : [31: 16], reg_hdr_csc1_ucg : [15: 0]
#define	reg_hdr_rd24		0x5840dd24 // reg_hdr_csc1_ucb : [31: 16], reg_hdr_csc1_ycb : [15: 0]
#define	reg_hdr_rd28		0x5840dd28 // reg_hdr_csc1_vcb : [15: 0]
#define	reg_hdr_rd2c		0x5840dd2c // reg_hdr_csc1_vcr2 : [31: 16], reg_hdr_csc1_ucb2 : [15: 0]
#define	reg_hdr_rd30		0x5840dd30 // reg_hdr_csc1_vls : [29: 20], reg_hdr_csc1_uls : [19: 10], reg_hdr_csc1_yls : [9: 0]
#define	reg_hdr_rd34		0x5840dd34 // reg_hdr_dgmlut_addr : [9: 0]
#define	reg_hdr_rd38		0x5840dd38 // reg_hdr_dgmlut_data : [9: 0]
#define	reg_hdr_rd3c		0x5840dd3c // reg_hdr_rgmlut_data : [9: 0]
#define	reg_hdr_rd40		0x5840dd40 // reg_hdr_csc2_c12 : [31: 16], reg_hdr_csc2_c11 : [15: 0]
#define	reg_hdr_rd44		0x5840dd44 // reg_hdr_csc2_c21 : [31: 16], reg_hdr_csc2_c13 : [15: 0]
#define	reg_hdr_rd48		0x5840dd48 // reg_hdr_csc2_c23 : [31: 16], reg_hdr_csc2_c22 : [15: 0]
#define	reg_hdr_rd4c		0x5840dd4c // reg_hdr_csc2_c32 : [31: 16], reg_hdr_csc2_c31 : [15: 0]
#define	reg_hdr_rd50		0x5840dd50 // reg_hdr_csc2_c11_2 : [31: 16], reg_hdr_csc2_c33 : [15: 0]
#define	reg_hdr_rd54		0x5840dd54 // reg_hdr_csc2_c13_2 : [31: 16], reg_hdr_csc2_c12_2 : [15: 0]
#define	reg_hdr_rd58		0x5840dd58 // reg_hdr_csc2_c22_2 : [31: 16], reg_hdr_csc2_c21_2 : [15: 0]
#define	reg_hdr_rd5c		0x5840dd5c // reg_hdr_csc2_c31_2 : [31: 16], reg_hdr_csc2_c23_2 : [15: 0]
#define	reg_hdr_rd60		0x5840dd60 // reg_hdr_csc2_c33_2 : [31: 16], reg_hdr_csc2_c32_2 : [15: 0]
#define	reg_hdr_rd64		0x5840dd64 // reg_hdr_csc2_offset_g : [31: 16], reg_hdr_csc2_offset_r : [15: 0]
#define	reg_hdr_rd68		0x5840dd68 // reg_hdr_csc2_offset_b : [15: 0]
#define	reg_hdr_rd6c		0x5840dd6c // reg_hdr_csc2_gain : [15: 0]
#define	reg_hdr_rd70		0x5840dd70 // reg_hdr_rg_step4 : [28: 24], reg_hdr_rg_step3 : [20: 16], reg_hdr_rg_step2 : [12: 8], reg_hdr_rg_step1 : [4: 0]
#define	reg_hdr_rd74		0x5840dd74 // reg_hdr_diff_sat_thr : [23: 0]
#define	reg_hdr_rd78		0x5840dd78 // reg_hdr_tm_force_rw_cur : [24], reg_hdr_tm_use_sel : [21:19], reg_hdr_tm_rw_sel : [18:16], reg_hdr_tm_force_in_range : [8], reg_hdr_tm_bypass : [0]
#define	reg_hdr_rd7c		0x5840dd7c // reg_hdr_tm_step4 : [28: 24], reg_hdr_tm_step3 : [20: 16], reg_hdr_tm_step2 : [12: 8], reg_hdr_tm_step1 : [4: 0]
#define	reg_hdr_rd80		0x5840dd80 // reg_hdr_tm1_beta_gain : [31: 16], reg_hdr_tm_norm_gain : [15: 0]
#define	reg_hdr_rd84		0x5840dd84 // reg_hdr_tm3_beta_gain : [31: 16], reg_hdr_tm2_beta_gain : [15: 0]
#define	reg_hdr_rd88		0x5840dd88 // reg_hdr_tmlut_data : [9:0]
#define	reg_hdr_rd8c		0x5840dd8c // reg_hdr_csc3_a12 : [27: 16], reg_hdr_csc3_a11 : [11: 0]
#define	reg_hdr_rd90		0x5840dd90 // reg_hdr_csc3_a21 : [27: 16], reg_hdr_csc3_a13 : [11: 0]
#define	reg_hdr_rd94		0x5840dd94 // reg_hdr_csc3_a23 : [27: 16], reg_hdr_csc3_a22 : [11: 0]
#define	reg_hdr_rd98		0x5840dd98 // reg_hdr_csc3_a32 : [27: 16], reg_hdr_csc3_a31 : [11: 0]
#define	reg_hdr_rd9c		0x5840dd9c // reg_hdr_csc3_a33 : [11: 0]
#define	reg_hdr_rda0		0x5840dda0 // reg_hdr_rgmlut_addr : [10: 0]
#define	reg_hdr_rda4		0x5840dda4 // reg_hdr_tmlut_addr : [10: 0]


//--------SaturationGain ----------------------
#define reg_dpy_sat_gain0 0x5840ca10 //8bit
#define reg_dpy_sat_gain1 0x5840ca11
#define reg_dpy_sat_gain2 0x5840ca12
#define reg_dpy_sat_gain3 0x5840ca13
#define reg_dpy_sat_gain4 0x5840ca14
#define reg_dpy_sat_gain5 0x5840ca15
#define reg_dpy_sat_gain6 0x5840ca16
#define reg_dpy_sat_gain7 0x5840ca17
#define reg_dpy_sat_gain8 0x5840ca18
#define reg_dpy_sat_gain9 0x5840ca19
#define reg_dpy_sat_gain10 0x5840ca1a
#define reg_dpy_sat_gain11 0x5840ca1b
#define reg_dpy_sat_gain12 0x5840ca1c
#define reg_dpy_sat_gain13 0x5840ca1d
#define reg_dpy_sat_gain14 0x5840ca1e
#define reg_dpy_sat_gain15 0x5840ca1f
#define reg_dpy_sat_gain16 0x5840ca20
#define reg_dpy_sat_en     0x5840cb58//[24]
#define reg_dpy_sat_opt    0x5840cb58//[25]
#define reg_dpy_sat_all    0x5840cb54 //[0-7]
#define reg_dpy_hue		   0x5840cb58	//[0-7]

//--------LocalDimming ----------------------
#define reg_00h	0x58610000
#define reg_04h	0x58610004
#define reg_08h	0x58610008
#define reg_0ch	0x5861000c
#define reg_10h	0x58610010
#define reg_14h	0x58610014
#define reg_18h	0x58610018
#define reg_1ch	0x5861001c
#define reg_20h	0x58610020
#define reg_24h	0x58610024
#define reg_28h	0x58610028
#define reg_2ch	0x5861002c
#define reg_30h	0x58610030
#define reg_34h	0x58610034
#define reg_38h	0x58610038
#define reg_3ch	0x5861003c
#define reg_40h	0x58610040
#define reg_44h	0x58400044
#define reg_48h	0x58400048
#define reg_4ch	0x5840004c
#define reg_50h	0x58400050
#define reg_54h	0x58400054
#define reg_58h	0x58400058
#define reg_5ch	0x5840005c
#define reg_60h	0x58400060
#define reg_64h	0x58400064
#define reg_68h	0x58400068
#define reg_6ch	0x5840006c
#define reg_70h	0x58400070
#define reg_74h	0x58400074
#define reg_78h	0x58400078
#define reg_7ch	0x5840007c
#define reg_80h	0x58400080
#define reg_84h	0x58400084
#define reg_88h	0x58400088
#define reg_8ch	0x5840008c
#define reg_90h	0x58400090
#define reg_94h	0x58400094
#define reg_98h	0x58400098
#define reg_9ch	0x5840009c
#define reg_a0h	0x584000a0
#define reg_a4h	0x584000a4
#define reg_a8h	0x584000a8
#define reg_ach	0x584000ac
#define reg_b0h	0x584000b0
#define reg_b4h	0x584000b4
#define reg_b8h	0x584000b8
#define reg_bch	0x584000bc
#define reg_c0h	0x584000c0
#define reg_c4h	0x584000c4
#define reg_c8h	0x584000c8
#define reg_cch	0x584000cc
#define reg_d0h	0x584000d0
#define reg_d4h	0x584000d4
#define reg_d8h	0x584000d8
#define reg_dch	0x584000dc
#define reg_e0h	0x584000e0
#define reg_e4h	0x584000e4
#define reg_e8h	0x584000e8
#define reg_ech	0x584000ec
#define reg_f0h		0x584000f0
#define reg_f4h		0x584000f4
#define reg_f8h		0x584000f8
#define reg_fch		0x584000fc

//--------CPR ----------------------
//Encode
#define reg_wrap_cfg					0x58400000
#define reg_csc_coef0					0x58400014
#define reg_csc_coef1					0x58400018
#define reg_csc_coef2					0x5840001c
#define reg_csc_coef3					0x58400020
#define reg_csc_coef4					0x58400024
#define reg_csc_coef5					0x58400028
#define reg_cpr_cfg						0x58400100
#define reg_cpr_pred					0x58400104
#define reg_budget_packet			0x58400110
#define reg_budget_init_start			0x58400114
#define reg_budget_credits_0_1			0x5840011c
#define reg_budget_credits_2_3			0x58400120
#define reg_budget_credits_4_5			0x58400124
#define reg_budget_credits_6_7			0x58400128
#define reg_curve_qbpp0				0x5840012c
#define reg_curve_qbpp1				0x58400130
#define reg_curve_qbpp2				0x58400134
#define reg_curve_qbpp3				0x58400138
#define reg_curve_qbpp4				0x5840013c
#define reg_curve_qbpp5				0x58400140
#define reg_curve_qbpp6				0x58400144
#define reg_curve_qbpp7				0x58400148
#define reg_curve_trunc0_var0				0x5840014c
#define reg_curve_trunc1_var0				0x58400150
#define reg_curve_trunc2_var0				0x58400154
#define reg_curve_trunc3_var0				0x58400158
#define reg_curve_trunc4_var0				0x5840015c
#define reg_curve_trunc5_var0				0x58400160
#define reg_curve_trunc6_var0				0x58400164
#define reg_curve_trunc7_var0				0x58400168
#define reg_curve_trunc0_var1				0x5840016c
#define reg_curve_trunc1_var1				0x58400170
#define reg_curve_trunc2_var1				0x58400174
#define reg_curve_trunc3_var1				0x58400178
#define reg_curve_trunc4_var1				0x5840017c
#define reg_curve_trunc5_var1				0x58400180
#define reg_curve_trunc6_var1				0x58400184
#define reg_curve_trunc7_var1				0x58400188
#define reg_curve_trunc0_var2				0x5840018c
#define reg_curve_trunc1_var2				0x58400190
#define reg_curve_trunc2_var2				0x58400194
#define reg_curve_trunc3_var2				0x58400198
#define reg_curve_trunc4_var2				0x5840019c
#define reg_curve_trunc5_var2				0x584001a0
#define reg_curve_trunc6_var2				0x584001a4
#define reg_curve_trunc7_var2				0x584001a8
#define reg_varchk_thd							0x584001d8

//Decode
#define reg_wrap_cfg					0x58400400
#define reg_cpr_cfg						0x58400400
#define reg_cpr_pred					0x58400404
#define reg_curve_anchor0			0x58400408
#define reg_curve_anchor1			0x5840040c
#define reg_budget_packet			0x58400410
#define reg_budget_init_start			0x58400414
#define reg_budget_init_end			0x58400418
#define reg_budget_credits_0_1			0x5840041c
#define reg_budget_credits_2_3			0x58400420
#define reg_budget_credits_4_5			0x58400424
#define reg_budget_credits_6_7			0x58400428
#define reg_curve_qbpp0				0x5840042c
#define reg_curve_qbpp1				0x58400430
#define reg_curve_qbpp2				0x58400434
#define reg_curve_qbpp3				0x58400438
#define reg_curve_qbpp4				0x5840043c
#define reg_curve_qbpp5				0x58400440
#define reg_curve_qbpp6				0x58400444
#define reg_curve_qbpp7				0x58400448
#define reg_curve_trunc0_var0				0x5840044c
#define reg_curve_trunc1_var0				0x58400450
#define reg_curve_trunc2_var0				0x58400454
#define reg_curve_trunc3_var0				0x58400458
#define reg_curve_trunc4_var0				0x5840045c
#define reg_curve_trunc5_var0				0x58400460
#define reg_curve_trunc6_var0				0x58400464
#define reg_curve_trunc7_var0				0x58400468
#define reg_curve_trunc0_var1				0x5840046c
#define reg_curve_trunc1_var1				0x58400470
#define reg_curve_trunc2_var1				0x58400474
#define reg_curve_trunc3_var1				0x58400478
#define reg_curve_trunc4_var1				0x5840047c
#define reg_curve_trunc5_var1				0x58400480
#define reg_curve_trunc6_var1				0x58400484
#define reg_curve_trunc7_var1				0x58400488
#define reg_curve_trunc0_var2				0x5840048c
#define reg_curve_trunc1_var2				0x58400490
#define reg_curve_trunc2_var2				0x58400494
#define reg_curve_trunc3_var2				0x58400498
#define reg_curve_trunc4_var2				0x5840049c
#define reg_curve_trunc5_var2				0x584004a0
#define reg_curve_trunc6_var2				0x584004a4
#define reg_curve_trunc7_var2				0x584004a8

//--------Dpy Peaking ----------------------
#define reg_dpy_filter_y_h1				0x5840c840
#define reg_dpy_filter_y_h2				0x5840c844
#define reg_dpy_filter_y_h3				0x5840c848
#define reg_dpy_filter_y_h4				0x5840c84c
#define reg_dpy_filter_y_h5				0x5840cb20
#define reg_dpy_filter_y_h6				0x5840cb24
#define reg_dpy_filter_cb_h1			0x5840c850
#define reg_dpy_filter_cb_h2			0x5840c854
#define reg_dpy_filter_cb_h3			0x5840c858
#define reg_dpy_filter_cb_h4			0x5840c85c
#define reg_dpy_filter_cb_h5			0x5840cbf0
#define reg_dpy_filter_cb_h6			0x5840cbf4
#define reg_dpy_filter_cr_h1				0x5840c860
#define reg_dpy_filter_cr_h2				0x5840c864
#define reg_dpy_filter_cr_h3				0x5840c868
#define reg_dpy_filter_cr_h4				0x5840c86c
#define reg_dpy_filter_cr_h5				0x5840cbf8
#define reg_dpy_filter_cr_h6				0x5840cbfc
#define reg_dpy_hds							0x5840c400
#define reg_dpy_vds							0x5840c404

#endif
