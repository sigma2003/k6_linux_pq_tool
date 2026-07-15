#ifndef _CDECONTOUR_XML_H_
#define _CDECONTOUR_XML_H_
#pragma once
#include "pugixml.hpp"
#include <string.h>
#include <stdio.h>

#define XML_ITEM_MAX_VALUE 20

// 结构体定义
typedef struct cdd_mapping_table {
    char name[100];
    unsigned int value;
} CDD_MAP_ITEM, * LP_CDD_MAPITEM;

typedef struct cdd_mode_general {
    int reg_dpy_dctr_dbg;
    int reg_dpy_dctr_en;
} MODE_GENERAL, * LP_MODE_GENERAL;

typedef struct cdd_mode_dctr {
    // Difference gains
    uint32_t reg_dpy_dctr_intp_diff_gain;
    uint32_t reg_dpy_dctr_grid_diff_gain;
    uint32_t reg_dpy_dctr_pixl_diff_gain;
    uint32_t reg_dpy_dctr_ctr_diff_gain;
    uint32_t reg_dpy_dctr_dta_diff_gain;

    // Thresholds
    uint32_t reg_dpy_dctr_ctr_pxl_thr;
    uint32_t reg_dpy_dctr_ctr_var_thr;
    uint32_t reg_dpy_dctr_med_iter;

    // Mix parameters
    uint32_t reg_dpy_dctr_mix_th1;
    uint32_t reg_dpy_dctr_mix_gain1;
    uint32_t reg_dpy_dctr_mix_gain2;
    uint32_t reg_dpy_dctr_mix_slope;

    // Luma parameters
    uint32_t reg_dpy_dctr_luma_th1;
    uint32_t reg_dpy_dctr_luma_gain1;
    uint32_t reg_dpy_dctr_luma_gain2;
    uint32_t reg_dpy_dctr_luma_slope;

    // Global parameters
    uint32_t reg_dpy_dctr_global_th1;
    uint32_t reg_dpy_dctr_global_gain1;
    uint32_t reg_dpy_dctr_global_gain2;
    uint32_t reg_dpy_dctr_global_slope;

    // Iterative parameters
    uint32_t reg_dpy_dctr_iter_th1;
    uint32_t reg_dpy_dctr_iter_gain1;
    uint32_t reg_dpy_dctr_iter_gain2;
    uint32_t reg_dpy_dctr_iter_slope;

    // Accumulation and flatness
    uint32_t reg_dpy_dctr_idiff_acc_gain;
    uint32_t reg_dpy_dctr_gflat_cnt_gain;
    uint32_t reg_dpy_dctr_glow_cnt_th;
    uint32_t reg_dpy_dctr_med_flat_th;
    uint32_t reg_dpy_dctr_med_glow_th;
    uint32_t reg_dpy_dctr_med_ghigh_th;

    // Coring parameters
    uint32_t reg_dpy_dctr_coring_th1;
    uint32_t reg_dpy_dctr_coring_gain1;
    uint32_t reg_dpy_dctr_coring_gain2;
    uint32_t reg_dpy_dctr_coring_slope;

    // Grid coring parameters
    uint32_t reg_dpy_dctr_grid_coring_th1;
    uint32_t reg_dpy_dctr_grid_coring_gain1;
    uint32_t reg_dpy_dctr_grid_coring_gain2;
    uint32_t reg_dpy_dctr_grid_coring_slope;

    // Coring additional gains
    uint32_t reg_dpy_dctr_coring_gain_mmdiff;
    uint32_t reg_dpy_dctr_coring_gain_luma;
    uint32_t reg_dpy_dctr_intp_cor_th;
    uint32_t reg_dpy_dctr_mmdiff_cor_th;

    // Grid parameters
    uint32_t reg_dpy_dctr_grid_th1;
    uint32_t reg_dpy_dctr_grid_gain1;
    uint32_t reg_dpy_dctr_grid_gain2;
    uint32_t reg_dpy_dctr_grid_slope;

    // Median mix and scene stability
    uint32_t reg_dpy_dctr_med_mix_th1;
    uint32_t reg_dpy_dctr_med_mix_th2;
    uint32_t reg_dpy_dctr_scn_stb_th;
    uint32_t reg_dpy_dctr_scn_cnt_mode;

    // Sobel edge detection
    uint32_t reg_dpy_dctr_sobel_th1;
    uint32_t reg_dpy_dctr_sobel_th2;
    uint32_t reg_dpy_dctr_edge_cnt_th1;
    uint32_t reg_dpy_dctr_edge_cnt_th2;

    // Flat region and map thresholds
    uint32_t reg_dpy_dctr_cnt_flat_th;
    uint32_t reg_dpy_dctr_map_flat_th;

    // Bi-difference parameters
    uint32_t reg_dpy_dctr_avg_bi_diff_th;
    uint32_t reg_dpy_dctr_bi_diff_ubnd;
    uint32_t reg_dpy_dctr_bi_diff_adap_th1;
    uint32_t reg_dpy_dctr_bi_diff_adap_gain1;
    uint32_t reg_dpy_dctr_bi_diff_adap_gain2;
    uint32_t reg_dpy_dctr_bi_diff_adap_slope;
    uint32_t reg_dpy_dctr_bi_diff_mot_th1;
    uint32_t reg_dpy_dctr_bi_diff_mot_gain1;
    uint32_t reg_dpy_dctr_bi_diff_mot_gain2;
    uint32_t reg_dpy_dctr_bi_diff_mot_slope;
    uint32_t reg_dpy_dctr_bi_diff_map_gain1;
    uint32_t reg_dpy_dctr_bi_diff_map_gain2;

    // Coring variance penalty
    uint32_t reg_dpy_dctr_coring_var_pen;
} MODE_DCTR, * LP_MODE_DCTR;

typedef struct _decontour_data_ {
    MODE_DCTR structDctr;
    MODE_GENERAL structGeneral;
} MODE_DECONTOUR_DT, * LP_MODE_DECONTOUR_DT;

typedef struct _cdd_xml_data {
    int decontour_num;
    int map_num;
    CDD_MAP_ITEM map_item[XML_ITEM_MAX_VALUE];
    MODE_DECONTOUR_DT structDec[3][XML_ITEM_MAX_VALUE];
} DEC_XML_DATA, * LP_DEC_XML_DATA;

// CDecontourXml类定义
class CDecontourXml {
public:
    CDecontourXml();
    ~CDecontourXml();

    // 读取XML文件
    int ReadFromFile(const char* filename);

    // 写入XML文件
    int WriteToFile(const char* filename);

    // 获取数据
    LP_DEC_XML_DATA GetData();

    // 设置数据
    void SetData(LP_DEC_XML_DATA pData);

    // 清除数据
    void ClearData();

    // 获取错误信息
    const char* GetLastError() const;

    // 获取table数量
    int GetDecontourCount() const;

    // 获取mapping item数量
    int GetMapItemCount() const;

    // 获取指定的decontour数据
    LP_MODE_DECONTOUR_DT GetDecontourData(int lv,int index);

    // 获取指定的mapping item
    LP_CDD_MAPITEM GetMapItem(int index);

    // 添加mapping item
    int AddMapItem(const char* name, unsigned int value);

    // 添加decontour数据
    int AddDecontourData(LP_MODE_DECONTOUR_DT pData);

    // 删除mapping item
    int RemoveMapItem(int index);

    // 删除decontour数据
    int RemoveDecontourData(int index);

    // 修改mapping item
    int ModifyMapItem(int index, const char* name, unsigned int value);

    // 修改decontour数据
    int ModifyDecontourData(int weight ,int index, LP_MODE_DECONTOUR_DT pData);

private:
    DEC_XML_DATA m_xmlData;
    char m_lastError[256];

    // 辅助函数：从param节点获取DecValue
    uint32_t GetParamValue(pugi::xml_node param_node, const char* param_name);

    // 辅助函数：设置param节点的DecValue
    void SetParamValue(pugi::xml_node parent_node, const char* param_name, uint32_t value);

    // 从XML读取MODE_DCTR结构体
    void ReadDctrFromXml(pugi::xml_node dctr_node, LP_MODE_DCTR dctr);

    // 写入MODE_DCTR到XML
    void WriteDctrToXml(pugi::xml_node dctr_node, LP_MODE_DCTR dctr);

    // 读取general节点
    void ReadGeneralFromXml(pugi::xml_node general_node, LP_MODE_GENERAL general);

    // 写入general节点
    void WriteGeneralToXml(pugi::xml_node general_node, LP_MODE_GENERAL general);

    // 读取mapping table
    int ReadMappingTable(pugi::xml_node root);

    // 写入mapping table
    void WriteMappingTable(pugi::xml_node root);

    // 读取所有table数据
    int ReadAllTables(pugi::xml_node root);

    // 写入所有table数据
    void WriteAllTables(pugi::xml_node root);

    // 设置错误信息
    void SetError(const char* error);
};

#endif // _CDECONTOUR_XML_H_