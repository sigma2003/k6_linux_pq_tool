#include "stdafx.h"
#include "CDecontourXml.h"

CDecontourXml::CDecontourXml() {
    memset(&m_xmlData, 0, sizeof(m_xmlData));
    memset(m_lastError, 0, sizeof(m_lastError));
}

CDecontourXml::~CDecontourXml() {
    // 不需要特殊清理
}

void CDecontourXml::SetError(const char* error) {
    strncpy(m_lastError, error, sizeof(m_lastError) - 1);
    m_lastError[sizeof(m_lastError) - 1] = '\0';
}

const char* CDecontourXml::GetLastError() const {
    return m_lastError;
}

uint32_t CDecontourXml::GetParamValue(pugi::xml_node param_node, const char* param_name) {
    pugi::xml_node node = param_node.find_child([param_name](pugi::xml_node n)
    {
        return strcmp(n.name(), "param") == 0 && strcmp(n.attribute("name").value(), param_name) == 0;
        });
    if (node) {
        return node.attribute("DecValue").as_uint();
    }
    return 0;
}

void CDecontourXml::SetParamValue(pugi::xml_node parent_node, const char* param_name, uint32_t value) {
    pugi::xml_node node = parent_node.find_child([param_name](pugi::xml_node n) {
        return strcmp(n.name(), "param") == 0 && strcmp(n.attribute("name").value(), param_name) == 0;
        });
    if (node) {
        node.attribute("DecValue").set_value(value);
    }
}

void CDecontourXml::ReadGeneralFromXml(pugi::xml_node general_node, LP_MODE_GENERAL general) {
    if (!general) return;
    general->reg_dpy_dctr_dbg = GetParamValue(general_node, "reg_dpy_dctr_dbg");
    general->reg_dpy_dctr_en = GetParamValue(general_node, "reg_dpy_dctr_en");
}

void CDecontourXml::WriteGeneralToXml(pugi::xml_node general_node, LP_MODE_GENERAL general) {
    if (!general) return;
    SetParamValue(general_node, "reg_dpy_dctr_dbg", general->reg_dpy_dctr_dbg);
    SetParamValue(general_node, "reg_dpy_dctr_en", general->reg_dpy_dctr_en);
}

void CDecontourXml::ReadDctrFromXml(pugi::xml_node dctr_node, LP_MODE_DCTR dctr) {
    if (!dctr) return;

    dctr->reg_dpy_dctr_intp_diff_gain = GetParamValue(dctr_node, "reg_dpy_dctr_intp_diff_gain");
    dctr->reg_dpy_dctr_grid_diff_gain = GetParamValue(dctr_node, "reg_dpy_dctr_grid_diff_gain");
    dctr->reg_dpy_dctr_pixl_diff_gain = GetParamValue(dctr_node, "reg_dpy_dctr_pixl_diff_gain");
    dctr->reg_dpy_dctr_ctr_diff_gain = GetParamValue(dctr_node, "reg_dpy_dctr_ctr_diff_gain");
    dctr->reg_dpy_dctr_dta_diff_gain = GetParamValue(dctr_node, "reg_dpy_dctr_dta_diff_gain");
    dctr->reg_dpy_dctr_ctr_pxl_thr = GetParamValue(dctr_node, "reg_dpy_dctr_ctr_pxl_thr");
    dctr->reg_dpy_dctr_ctr_var_thr = GetParamValue(dctr_node, "reg_dpy_dctr_ctr_var_thr");
    dctr->reg_dpy_dctr_med_iter = GetParamValue(dctr_node, "reg_dpy_dctr_med_iter");
    dctr->reg_dpy_dctr_mix_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_mix_th1");
    dctr->reg_dpy_dctr_mix_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_mix_gain1");
    dctr->reg_dpy_dctr_mix_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_mix_gain2");
    dctr->reg_dpy_dctr_mix_slope = GetParamValue(dctr_node, "reg_dpy_dctr_mix_slope");
    dctr->reg_dpy_dctr_luma_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_luma_th1");
    dctr->reg_dpy_dctr_luma_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_luma_gain1");
    dctr->reg_dpy_dctr_luma_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_luma_gain2");
    dctr->reg_dpy_dctr_luma_slope = GetParamValue(dctr_node, "reg_dpy_dctr_luma_slope");
    dctr->reg_dpy_dctr_global_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_global_th1");
    dctr->reg_dpy_dctr_global_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_global_gain1");
    dctr->reg_dpy_dctr_global_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_global_gain2");
    dctr->reg_dpy_dctr_global_slope = GetParamValue(dctr_node, "reg_dpy_dctr_global_slope");
    dctr->reg_dpy_dctr_iter_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_iter_th1");
    dctr->reg_dpy_dctr_iter_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_iter_gain1");
    dctr->reg_dpy_dctr_iter_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_iter_gain2");
    dctr->reg_dpy_dctr_iter_slope = GetParamValue(dctr_node, "reg_dpy_dctr_iter_slope");
    dctr->reg_dpy_dctr_idiff_acc_gain = GetParamValue(dctr_node, "reg_dpy_dctr_idiff_acc_gain");
    dctr->reg_dpy_dctr_gflat_cnt_gain = GetParamValue(dctr_node, "reg_dpy_dctr_gflat_cnt_gain");
    dctr->reg_dpy_dctr_glow_cnt_th = GetParamValue(dctr_node, "reg_dpy_dctr_glow_cnt_th");
    dctr->reg_dpy_dctr_med_flat_th = GetParamValue(dctr_node, "reg_dpy_dctr_med_flat_th");
    dctr->reg_dpy_dctr_med_glow_th = GetParamValue(dctr_node, "reg_dpy_dctr_med_glow_th");
    dctr->reg_dpy_dctr_med_ghigh_th = GetParamValue(dctr_node, "reg_dpy_dctr_med_ghigh_th");
    dctr->reg_dpy_dctr_coring_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_coring_th1");
    dctr->reg_dpy_dctr_coring_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_coring_gain1");
    dctr->reg_dpy_dctr_coring_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_coring_gain2");
    dctr->reg_dpy_dctr_coring_slope = GetParamValue(dctr_node, "reg_dpy_dctr_coring_slope");
    dctr->reg_dpy_dctr_grid_coring_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_th1");
    dctr->reg_dpy_dctr_grid_coring_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_gain1");
    dctr->reg_dpy_dctr_grid_coring_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_gain2");
    dctr->reg_dpy_dctr_grid_coring_slope = GetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_slope");
    dctr->reg_dpy_dctr_coring_gain_mmdiff = GetParamValue(dctr_node, "reg_dpy_dctr_coring_gain_mmdiff");
    dctr->reg_dpy_dctr_coring_gain_luma = GetParamValue(dctr_node, "reg_dpy_dctr_coring_gain_luma");
    dctr->reg_dpy_dctr_intp_cor_th = GetParamValue(dctr_node, "reg_dpy_dctr_intp_cor_th");
    dctr->reg_dpy_dctr_mmdiff_cor_th = GetParamValue(dctr_node, "reg_dpy_dctr_mmdiff_cor_th");
    dctr->reg_dpy_dctr_grid_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_grid_th1");
    dctr->reg_dpy_dctr_grid_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_grid_gain1");
    dctr->reg_dpy_dctr_grid_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_grid_gain2");
    dctr->reg_dpy_dctr_grid_slope = GetParamValue(dctr_node, "reg_dpy_dctr_grid_slope");
    dctr->reg_dpy_dctr_med_mix_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_med_mix_th1");
    dctr->reg_dpy_dctr_med_mix_th2 = GetParamValue(dctr_node, "reg_dpy_dctr_med_mix_th2");
    dctr->reg_dpy_dctr_scn_stb_th = GetParamValue(dctr_node, "reg_dpy_dctr_scn_stb_th");
    dctr->reg_dpy_dctr_scn_cnt_mode = GetParamValue(dctr_node, "reg_dpy_dctr_scn_cnt_mode");
    dctr->reg_dpy_dctr_sobel_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_sobel_th1");
    dctr->reg_dpy_dctr_sobel_th2 = GetParamValue(dctr_node, "reg_dpy_dctr_sobel_th2");
    dctr->reg_dpy_dctr_edge_cnt_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_edge_cnt_th1");
    dctr->reg_dpy_dctr_edge_cnt_th2 = GetParamValue(dctr_node, "reg_dpy_dctr_edge_cnt_th2");
    dctr->reg_dpy_dctr_cnt_flat_th = GetParamValue(dctr_node, "reg_dpy_dctr_cnt_flat_th");
    dctr->reg_dpy_dctr_map_flat_th = GetParamValue(dctr_node, "reg_dpy_dctr_map_flat_th");
    dctr->reg_dpy_dctr_avg_bi_diff_th = GetParamValue(dctr_node, "reg_dpy_dctr_avg_bi_diff_th");
    dctr->reg_dpy_dctr_bi_diff_ubnd = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_ubnd");
    dctr->reg_dpy_dctr_bi_diff_adap_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_th1");
    dctr->reg_dpy_dctr_bi_diff_adap_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_gain1");
    dctr->reg_dpy_dctr_bi_diff_adap_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_gain2");
    dctr->reg_dpy_dctr_bi_diff_adap_slope = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_slope");
    dctr->reg_dpy_dctr_bi_diff_mot_th1 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_th1");
    dctr->reg_dpy_dctr_bi_diff_mot_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_gain1");
    dctr->reg_dpy_dctr_bi_diff_mot_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_gain2");
    dctr->reg_dpy_dctr_bi_diff_mot_slope = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_slope");
    dctr->reg_dpy_dctr_bi_diff_map_gain1 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_map_gain1");
    dctr->reg_dpy_dctr_bi_diff_map_gain2 = GetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_map_gain2");
    dctr->reg_dpy_dctr_coring_var_pen = GetParamValue(dctr_node, "reg_dpy_dctr_coring_var_pen");
}

void CDecontourXml::WriteDctrToXml(pugi::xml_node dctr_node, LP_MODE_DCTR dctr) {
    if (!dctr) return;

    SetParamValue(dctr_node, "reg_dpy_dctr_intp_diff_gain", dctr->reg_dpy_dctr_intp_diff_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_diff_gain", dctr->reg_dpy_dctr_grid_diff_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_pixl_diff_gain", dctr->reg_dpy_dctr_pixl_diff_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_ctr_diff_gain", dctr->reg_dpy_dctr_ctr_diff_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_dta_diff_gain", dctr->reg_dpy_dctr_dta_diff_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_ctr_pxl_thr", dctr->reg_dpy_dctr_ctr_pxl_thr);
    SetParamValue(dctr_node, "reg_dpy_dctr_ctr_var_thr", dctr->reg_dpy_dctr_ctr_var_thr);
    SetParamValue(dctr_node, "reg_dpy_dctr_med_iter", dctr->reg_dpy_dctr_med_iter);
    SetParamValue(dctr_node, "reg_dpy_dctr_mix_th1", dctr->reg_dpy_dctr_mix_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_mix_gain1", dctr->reg_dpy_dctr_mix_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_mix_gain2", dctr->reg_dpy_dctr_mix_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_mix_slope", dctr->reg_dpy_dctr_mix_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_luma_th1", dctr->reg_dpy_dctr_luma_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_luma_gain1", dctr->reg_dpy_dctr_luma_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_luma_gain2", dctr->reg_dpy_dctr_luma_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_luma_slope", dctr->reg_dpy_dctr_luma_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_global_th1", dctr->reg_dpy_dctr_global_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_global_gain1", dctr->reg_dpy_dctr_global_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_global_gain2", dctr->reg_dpy_dctr_global_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_global_slope", dctr->reg_dpy_dctr_global_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_iter_th1", dctr->reg_dpy_dctr_iter_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_iter_gain1", dctr->reg_dpy_dctr_iter_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_iter_gain2", dctr->reg_dpy_dctr_iter_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_iter_slope", dctr->reg_dpy_dctr_iter_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_idiff_acc_gain", dctr->reg_dpy_dctr_idiff_acc_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_gflat_cnt_gain", dctr->reg_dpy_dctr_gflat_cnt_gain);
    SetParamValue(dctr_node, "reg_dpy_dctr_glow_cnt_th", dctr->reg_dpy_dctr_glow_cnt_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_med_flat_th", dctr->reg_dpy_dctr_med_flat_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_med_glow_th", dctr->reg_dpy_dctr_med_glow_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_med_ghigh_th", dctr->reg_dpy_dctr_med_ghigh_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_th1", dctr->reg_dpy_dctr_coring_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_gain1", dctr->reg_dpy_dctr_coring_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_gain2", dctr->reg_dpy_dctr_coring_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_slope", dctr->reg_dpy_dctr_coring_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_th1", dctr->reg_dpy_dctr_grid_coring_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_gain1", dctr->reg_dpy_dctr_grid_coring_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_gain2", dctr->reg_dpy_dctr_grid_coring_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_coring_slope", dctr->reg_dpy_dctr_grid_coring_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_gain_mmdiff", dctr->reg_dpy_dctr_coring_gain_mmdiff);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_gain_luma", dctr->reg_dpy_dctr_coring_gain_luma);
    SetParamValue(dctr_node, "reg_dpy_dctr_intp_cor_th", dctr->reg_dpy_dctr_intp_cor_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_mmdiff_cor_th", dctr->reg_dpy_dctr_mmdiff_cor_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_th1", dctr->reg_dpy_dctr_grid_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_gain1", dctr->reg_dpy_dctr_grid_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_gain2", dctr->reg_dpy_dctr_grid_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_grid_slope", dctr->reg_dpy_dctr_grid_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_med_mix_th1", dctr->reg_dpy_dctr_med_mix_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_med_mix_th2", dctr->reg_dpy_dctr_med_mix_th2);
    SetParamValue(dctr_node, "reg_dpy_dctr_scn_stb_th", dctr->reg_dpy_dctr_scn_stb_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_scn_cnt_mode", dctr->reg_dpy_dctr_scn_cnt_mode);
    SetParamValue(dctr_node, "reg_dpy_dctr_sobel_th1", dctr->reg_dpy_dctr_sobel_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_sobel_th2", dctr->reg_dpy_dctr_sobel_th2);
    SetParamValue(dctr_node, "reg_dpy_dctr_edge_cnt_th1", dctr->reg_dpy_dctr_edge_cnt_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_edge_cnt_th2", dctr->reg_dpy_dctr_edge_cnt_th2);
    SetParamValue(dctr_node, "reg_dpy_dctr_cnt_flat_th", dctr->reg_dpy_dctr_cnt_flat_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_map_flat_th", dctr->reg_dpy_dctr_map_flat_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_avg_bi_diff_th", dctr->reg_dpy_dctr_avg_bi_diff_th);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_ubnd", dctr->reg_dpy_dctr_bi_diff_ubnd);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_th1", dctr->reg_dpy_dctr_bi_diff_adap_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_gain1", dctr->reg_dpy_dctr_bi_diff_adap_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_gain2", dctr->reg_dpy_dctr_bi_diff_adap_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_adap_slope", dctr->reg_dpy_dctr_bi_diff_adap_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_th1", dctr->reg_dpy_dctr_bi_diff_mot_th1);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_gain1", dctr->reg_dpy_dctr_bi_diff_mot_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_gain2", dctr->reg_dpy_dctr_bi_diff_mot_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_mot_slope", dctr->reg_dpy_dctr_bi_diff_mot_slope);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_map_gain1", dctr->reg_dpy_dctr_bi_diff_map_gain1);
    SetParamValue(dctr_node, "reg_dpy_dctr_bi_diff_map_gain2", dctr->reg_dpy_dctr_bi_diff_map_gain2);
    SetParamValue(dctr_node, "reg_dpy_dctr_coring_var_pen", dctr->reg_dpy_dctr_coring_var_pen);
}

int CDecontourXml::ReadMappingTable(pugi::xml_node root) {
    pugi::xml_node mapping_node = root.child("mode");
    if (!mapping_node || strcmp(mapping_node.attribute("Name").value(), "input_mapping_table") != 0) {
        SetError("Mapping table node not found");
        return -1;
    }

    m_xmlData.map_num = 0;
    for (pugi::xml_node param : mapping_node.children("param")) {
        if (m_xmlData.map_num >= XML_ITEM_MAX_VALUE) break;

        const char* name = param.attribute("Name").value();
        unsigned int value = param.attribute("DecValue").as_uint();

        strncpy(m_xmlData.map_item[m_xmlData.map_num].name, name,
            sizeof(m_xmlData.map_item[m_xmlData.map_num].name) - 1);
        m_xmlData.map_item[m_xmlData.map_num].name[sizeof(m_xmlData.map_item[m_xmlData.map_num].name) - 1] = '\0';
        m_xmlData.map_item[m_xmlData.map_num].value = value;
        m_xmlData.map_num++;
    }

    return 0;
}

void CDecontourXml::WriteMappingTable(pugi::xml_node root) {
    pugi::xml_node mapping_node = root.append_child("mode");
    mapping_node.append_attribute("Name") = "input_mapping_table";

    for (int i = 0; i < m_xmlData.map_num; i++) {
        pugi::xml_node param = mapping_node.append_child("param");
        param.append_attribute("Name") = m_xmlData.map_item[i].name;
        param.append_attribute("DecValue") = m_xmlData.map_item[i].value;
    }
}

int CDecontourXml::ReadAllTables(pugi::xml_node root) {
    m_xmlData.decontour_num = 0;

    for (pugi::xml_node table_node : root.children("table")) {
        if (m_xmlData.decontour_num >= XML_ITEM_MAX_VALUE) break;

        // 读取general节点
        pugi::xml_node general_node = table_node.child("mode");
        if (general_node && strcmp(general_node.attribute("Name").value(), "general") == 0) {
            ReadGeneralFromXml(general_node, &m_xmlData.structDec[m_xmlData.decontour_num].structGeneral);
        }
        else {
            SetError("General node not found in table");
            return -1;
        }

        // 读取dctr节点
        pugi::xml_node dctr_node = table_node.child("mode");
        while (dctr_node && strcmp(dctr_node.attribute("Name").value(), "dctr") != 0) {
            dctr_node = dctr_node.next_sibling("mode");
        }

        if (dctr_node) {
            ReadDctrFromXml(dctr_node, &m_xmlData.structDec[m_xmlData.decontour_num].structDctr);
        }
        else {
            SetError("Dctr node not found in table");
            return -1;
        }

        m_xmlData.decontour_num++;
    }

    return 0;
}

void CDecontourXml::WriteAllTables(pugi::xml_node root) {
    for (int i = 0; i < m_xmlData.decontour_num; i++) {
        char table_name[32];
        snprintf(table_name, sizeof(table_name), "tab_idx_%d", i);

        pugi::xml_node table_node = root.append_child("table");
        table_node.append_attribute("Name") = table_name;

        // 写入general节点
        pugi::xml_node general_node = table_node.append_child("mode");
        general_node.append_attribute("Name") = "general";

        // 添加general的param节点
        pugi::xml_node param_dbg = general_node.append_child("param");
        param_dbg.append_attribute("Name") = "reg_dpy_dctr_dbg";
        param_dbg.append_attribute("DecValue") = m_xmlData.structDec[i].structGeneral.reg_dpy_dctr_dbg;

        pugi::xml_node param_en = general_node.append_child("param");
        param_en.append_attribute("Name") = "reg_dpy_dctr_en";
        param_en.append_attribute("DecValue") = m_xmlData.structDec[i].structGeneral.reg_dpy_dctr_en;

        // 写入dctr节点
        pugi::xml_node dctr_node = table_node.append_child("mode");
        dctr_node.append_attribute("Name") = "dctr";

        // 添加所有param节点
        auto add_param = [&](const char* name, uint32_t value) {
            pugi::xml_node param = dctr_node.append_child("param");
            param.append_attribute("Name") = name;
            param.append_attribute("DecValue") = value;
            };

        MODE_DCTR* dctr = &m_xmlData.structDec[i].structDctr;

        add_param("reg_dpy_dctr_intp_diff_gain", dctr->reg_dpy_dctr_intp_diff_gain);
        add_param("reg_dpy_dctr_grid_diff_gain", dctr->reg_dpy_dctr_grid_diff_gain);
        add_param("reg_dpy_dctr_pixl_diff_gain", dctr->reg_dpy_dctr_pixl_diff_gain);
        add_param("reg_dpy_dctr_ctr_diff_gain", dctr->reg_dpy_dctr_ctr_diff_gain);
        add_param("reg_dpy_dctr_dta_diff_gain", dctr->reg_dpy_dctr_dta_diff_gain);
        add_param("reg_dpy_dctr_ctr_pxl_thr", dctr->reg_dpy_dctr_ctr_pxl_thr);
        add_param("reg_dpy_dctr_ctr_var_thr", dctr->reg_dpy_dctr_ctr_var_thr);
        add_param("reg_dpy_dctr_med_iter", dctr->reg_dpy_dctr_med_iter);
        add_param("reg_dpy_dctr_mix_th1", dctr->reg_dpy_dctr_mix_th1);
        add_param("reg_dpy_dctr_mix_gain1", dctr->reg_dpy_dctr_mix_gain1);
        add_param("reg_dpy_dctr_mix_gain2", dctr->reg_dpy_dctr_mix_gain2);
        add_param("reg_dpy_dctr_mix_slope", dctr->reg_dpy_dctr_mix_slope);
        add_param("reg_dpy_dctr_luma_th1", dctr->reg_dpy_dctr_luma_th1);
        add_param("reg_dpy_dctr_luma_gain1", dctr->reg_dpy_dctr_luma_gain1);
        add_param("reg_dpy_dctr_luma_gain2", dctr->reg_dpy_dctr_luma_gain2);
        add_param("reg_dpy_dctr_luma_slope", dctr->reg_dpy_dctr_luma_slope);
        add_param("reg_dpy_dctr_global_th1", dctr->reg_dpy_dctr_global_th1);
        add_param("reg_dpy_dctr_global_gain1", dctr->reg_dpy_dctr_global_gain1);
        add_param("reg_dpy_dctr_global_gain2", dctr->reg_dpy_dctr_global_gain2);
        add_param("reg_dpy_dctr_global_slope", dctr->reg_dpy_dctr_global_slope);
        add_param("reg_dpy_dctr_iter_th1", dctr->reg_dpy_dctr_iter_th1);
        add_param("reg_dpy_dctr_iter_gain1", dctr->reg_dpy_dctr_iter_gain1);
        add_param("reg_dpy_dctr_iter_gain2", dctr->reg_dpy_dctr_iter_gain2);
        add_param("reg_dpy_dctr_iter_slope", dctr->reg_dpy_dctr_iter_slope);
        add_param("reg_dpy_dctr_idiff_acc_gain", dctr->reg_dpy_dctr_idiff_acc_gain);
        add_param("reg_dpy_dctr_gflat_cnt_gain", dctr->reg_dpy_dctr_gflat_cnt_gain);
        add_param("reg_dpy_dctr_glow_cnt_th", dctr->reg_dpy_dctr_glow_cnt_th);
        add_param("reg_dpy_dctr_med_flat_th", dctr->reg_dpy_dctr_med_flat_th);
        add_param("reg_dpy_dctr_med_glow_th", dctr->reg_dpy_dctr_med_glow_th);
        add_param("reg_dpy_dctr_med_ghigh_th", dctr->reg_dpy_dctr_med_ghigh_th);
        add_param("reg_dpy_dctr_coring_th1", dctr->reg_dpy_dctr_coring_th1);
        add_param("reg_dpy_dctr_coring_gain1", dctr->reg_dpy_dctr_coring_gain1);
        add_param("reg_dpy_dctr_coring_gain2", dctr->reg_dpy_dctr_coring_gain2);
        add_param("reg_dpy_dctr_coring_slope", dctr->reg_dpy_dctr_coring_slope);
        add_param("reg_dpy_dctr_grid_coring_th1", dctr->reg_dpy_dctr_grid_coring_th1);
        add_param("reg_dpy_dctr_grid_coring_gain1", dctr->reg_dpy_dctr_grid_coring_gain1);
        add_param("reg_dpy_dctr_grid_coring_gain2", dctr->reg_dpy_dctr_grid_coring_gain2);
        add_param("reg_dpy_dctr_grid_coring_slope", dctr->reg_dpy_dctr_grid_coring_slope);
        add_param("reg_dpy_dctr_coring_gain_mmdiff", dctr->reg_dpy_dctr_coring_gain_mmdiff);
        add_param("reg_dpy_dctr_coring_gain_luma", dctr->reg_dpy_dctr_coring_gain_luma);
        add_param("reg_dpy_dctr_intp_cor_th", dctr->reg_dpy_dctr_intp_cor_th);
        add_param("reg_dpy_dctr_mmdiff_cor_th", dctr->reg_dpy_dctr_mmdiff_cor_th);
        add_param("reg_dpy_dctr_grid_th1", dctr->reg_dpy_dctr_grid_th1);
        add_param("reg_dpy_dctr_grid_gain1", dctr->reg_dpy_dctr_grid_gain1);
        add_param("reg_dpy_dctr_grid_gain2", dctr->reg_dpy_dctr_grid_gain2);
        add_param("reg_dpy_dctr_grid_slope", dctr->reg_dpy_dctr_grid_slope);
        add_param("reg_dpy_dctr_med_mix_th1", dctr->reg_dpy_dctr_med_mix_th1);
        add_param("reg_dpy_dctr_med_mix_th2", dctr->reg_dpy_dctr_med_mix_th2);
        add_param("reg_dpy_dctr_scn_stb_th", dctr->reg_dpy_dctr_scn_stb_th);
        add_param("reg_dpy_dctr_scn_cnt_mode", dctr->reg_dpy_dctr_scn_cnt_mode);
        add_param("reg_dpy_dctr_sobel_th1", dctr->reg_dpy_dctr_sobel_th1);
        add_param("reg_dpy_dctr_sobel_th2", dctr->reg_dpy_dctr_sobel_th2);
        add_param("reg_dpy_dctr_edge_cnt_th1", dctr->reg_dpy_dctr_edge_cnt_th1);
        add_param("reg_dpy_dctr_edge_cnt_th2", dctr->reg_dpy_dctr_edge_cnt_th2);
        add_param("reg_dpy_dctr_cnt_flat_th", dctr->reg_dpy_dctr_cnt_flat_th);
        add_param("reg_dpy_dctr_map_flat_th", dctr->reg_dpy_dctr_map_flat_th);
        add_param("reg_dpy_dctr_avg_bi_diff_th", dctr->reg_dpy_dctr_avg_bi_diff_th);
        add_param("reg_dpy_dctr_bi_diff_ubnd", dctr->reg_dpy_dctr_bi_diff_ubnd);
        add_param("reg_dpy_dctr_bi_diff_adap_th1", dctr->reg_dpy_dctr_bi_diff_adap_th1);
        add_param("reg_dpy_dctr_bi_diff_adap_gain1", dctr->reg_dpy_dctr_bi_diff_adap_gain1);
        add_param("reg_dpy_dctr_bi_diff_adap_gain2", dctr->reg_dpy_dctr_bi_diff_adap_gain2);
        add_param("reg_dpy_dctr_bi_diff_adap_slope", dctr->reg_dpy_dctr_bi_diff_adap_slope);
        add_param("reg_dpy_dctr_bi_diff_mot_th1", dctr->reg_dpy_dctr_bi_diff_mot_th1);
        add_param("reg_dpy_dctr_bi_diff_mot_gain1", dctr->reg_dpy_dctr_bi_diff_mot_gain1);
        add_param("reg_dpy_dctr_bi_diff_mot_gain2", dctr->reg_dpy_dctr_bi_diff_mot_gain2);
        add_param("reg_dpy_dctr_bi_diff_mot_slope", dctr->reg_dpy_dctr_bi_diff_mot_slope);
        add_param("reg_dpy_dctr_bi_diff_map_gain1", dctr->reg_dpy_dctr_bi_diff_map_gain1);
        add_param("reg_dpy_dctr_bi_diff_map_gain2", dctr->reg_dpy_dctr_bi_diff_map_gain2);
        add_param("reg_dpy_dctr_coring_var_pen", dctr->reg_dpy_dctr_coring_var_pen);
    }
}

int CDecontourXml::ReadFromFile(const char* filename) {
    if (!filename) {
        SetError("Invalid filename");
        return -1;
    }

    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(filename);

    if (!result) {
        char errorMsg[256];
        snprintf(errorMsg, sizeof(errorMsg), "XML parse error: %s", result.description());
        SetError(errorMsg);
        return -1;
    }

    pugi::xml_node root = doc.child("root");
    if (!root) {
        SetError("Root node 'root' not found");
        return -1;
    }

    // 清除现有数据
    ClearData();

    // 读取mapping table
    if (ReadMappingTable(root) != 0) {
        return -1;
    }

    // 读取所有table数据
    if (ReadAllTables(root) != 0) {
        return -1;
    }

    return 0;
}

int CDecontourXml::WriteToFile(const char* filename) {
    if (!filename) {
        SetError("Invalid filename");
        return -1;
    }

    pugi::xml_document doc;

    // 创建根节点
    pugi::xml_node root = doc.append_child("root");

    // 添加enhance节点
    pugi::xml_node enhance1 = root.append_child("enhance");
    enhance1.append_attribute("major_version") = "17";
    CTime time = CTime::GetCurrentTime();

    // 格式化输出
    CString strTime = time.Format("%Y%m%d%H%M%S");
    pugi::xml_node enhance2 = root.append_child("enhance");
    enhance2.append_attribute("version") = strTime;

    pugi::xml_node enhance3 = root.append_child("enhance");
    enhance3.append_attribute("chip_version") = "UIS6761";

    // 写入mapping table
    WriteMappingTable(root);

    // 写入所有table数据
    WriteAllTables(root);

    // 保存文件
    bool success = doc.save_file(filename, "  ");
    if (!success) {
        SetError("Failed to save XML file");
        return -1;
    }

    return 0;
}

LP_DEC_XML_DATA CDecontourXml::GetData() {
    return &m_xmlData;
}

void CDecontourXml::SetData(LP_DEC_XML_DATA pData) {
    if (pData) {
        memcpy(&m_xmlData, pData, sizeof(DEC_XML_DATA));
    }
}

void CDecontourXml::ClearData() {
    memset(&m_xmlData, 0, sizeof(m_xmlData));
}

int CDecontourXml::GetDecontourCount() const {
    return m_xmlData.decontour_num;
}

int CDecontourXml::GetMapItemCount() const {
    return m_xmlData.map_num;
}

LP_MODE_DECONTOUR_DT CDecontourXml::GetDecontourData(int index) {
    if (index >= 0 && index < m_xmlData.decontour_num) {
        return &m_xmlData.structDec[index];
    }
    return NULL;
}

LP_CDD_MAPITEM CDecontourXml::GetMapItem(int index) {
    if (index >= 0 && index < m_xmlData.map_num) {
        return &m_xmlData.map_item[index];
    }
    return NULL;
}

int CDecontourXml::AddMapItem(const char* name, unsigned int value) {
    if (m_xmlData.map_num >= XML_ITEM_MAX_VALUE) {
        SetError("Maximum map items reached");
        return -1;
    }

    strncpy(m_xmlData.map_item[m_xmlData.map_num].name, name,
        sizeof(m_xmlData.map_item[m_xmlData.map_num].name) - 1);
    m_xmlData.map_item[m_xmlData.map_num].name[sizeof(m_xmlData.map_item[m_xmlData.map_num].name) - 1] = '\0';
    m_xmlData.map_item[m_xmlData.map_num].value = value;
    m_xmlData.map_num++;

    return 0;
}

int CDecontourXml::AddDecontourData(LP_MODE_DECONTOUR_DT pData) {
    if (m_xmlData.decontour_num >= XML_ITEM_MAX_VALUE) {
        SetError("Maximum decontour data reached");
        return -1;
    }

    if (pData) {
        memcpy(&m_xmlData.structDec[m_xmlData.decontour_num], pData, sizeof(MODE_DECONTOUR_DT));
        m_xmlData.decontour_num++;
    }

    return 0;
}

int CDecontourXml::RemoveMapItem(int index) {
    if (index < 0 || index >= m_xmlData.map_num) {
        SetError("Invalid map item index");
        return -1;
    }

    for (int i = index; i < m_xmlData.map_num - 1; i++) {
        memcpy(&m_xmlData.map_item[i], &m_xmlData.map_item[i + 1], sizeof(CDD_MAP_ITEM));
    }
    m_xmlData.map_num--;

    return 0;
}

int CDecontourXml::RemoveDecontourData(int index) {
    if (index < 0 || index >= m_xmlData.decontour_num) {
        SetError("Invalid decontour data index");
        return -1;
    }

    for (int i = index; i < m_xmlData.decontour_num - 1; i++) {
        memcpy(&m_xmlData.structDec[i], &m_xmlData.structDec[i + 1], sizeof(MODE_DECONTOUR_DT));
    }
    m_xmlData.decontour_num--;

    return 0;
}

int CDecontourXml::ModifyMapItem(int index, const char* name, unsigned int value) {
    if (index < 0 || index >= m_xmlData.map_num) {
        SetError("Invalid map item index");
        return -1;
    }

    strncpy(m_xmlData.map_item[index].name, name, sizeof(m_xmlData.map_item[index].name) - 1);
    m_xmlData.map_item[index].name[sizeof(m_xmlData.map_item[index].name) - 1] = '\0';
    m_xmlData.map_item[index].value = value;

    return 0;
}

int CDecontourXml::ModifyDecontourData(int index, LP_MODE_DECONTOUR_DT pData) {
    if (index < 0 || index >= m_xmlData.decontour_num) {
        SetError("Invalid decontour data index");
        return -1;
    }

    if (pData) {
        memcpy(&m_xmlData.structDec[index], pData, sizeof(MODE_DECONTOUR_DT));
    }

    return 0;
}