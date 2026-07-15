#include "stdafx.h"
#include "CDecontourXml.h"

CDecontourXml::CDecontourXml() {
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
    pugi::xml_node node = param_node.find_child([param_name](pugi::xml_node n) {
        return strcmp(n.name(), "param") == 0 && strcmp(n.attribute("name").value(), param_name) == 0;
        });
    if (node) {
        return node.attribute("DecValue").as_uint();
    }
    return 0;
}


void CDecontourXml::SetParamValue(pugi::xml_node parent_node, const char* param_name, uint32_t value) {
    // 1. 查找或创建 <param> 节点
    pugi::xml_node node = parent_node.find_child([param_name](pugi::xml_node n) {
        return strcmp(n.name(), "param") == 0 && strcmp(n.attribute("name").value(), param_name) == 0;
        });
    if (!node) {
        node = parent_node.append_child("param");
        node.append_attribute("name") = param_name;
    }

    // 2. 确保 DecValue 属性存在
    pugi::xml_attribute attr = node.attribute("DecValue");
    if (!attr) {
        attr = node.append_attribute("DecValue");
    }
    attr.set_value(value);
}

void CDecontourXml::ReadGeneralFromXml(pugi::xml_node general_node, LP_MODE_GENERAL general) {
    if (!general) return;
    general->reg_dpy_dctr_dbg = GetParamValue(general_node, "dbg");
    general->reg_dpy_dctr_en = GetParamValue(general_node, "en");
}

void CDecontourXml::WriteGeneralToXml(pugi::xml_node general_node, LP_MODE_GENERAL general) {
    if (!general) return;
    SetParamValue(general_node, "dbg", general->reg_dpy_dctr_dbg);
    SetParamValue(general_node, "en", general->reg_dpy_dctr_en);
}

void CDecontourXml::ReadDctrFromXml(pugi::xml_node dctr_node, LP_MODE_DCTR dctr) {
    if (!dctr) return;

    dctr->reg_dpy_dctr_intp_diff_gain = GetParamValue(dctr_node, "intp_diff_gain");
    dctr->reg_dpy_dctr_grid_diff_gain = GetParamValue(dctr_node, "grid_diff_gain");
    dctr->reg_dpy_dctr_pixl_diff_gain = GetParamValue(dctr_node, "pixl_diff_gain");
    dctr->reg_dpy_dctr_ctr_diff_gain = GetParamValue(dctr_node, "ctr_diff_gain");
    dctr->reg_dpy_dctr_dta_diff_gain = GetParamValue(dctr_node, "dta_diff_gain");
    dctr->reg_dpy_dctr_ctr_pxl_thr = GetParamValue(dctr_node, "ctr_pxl_thr");
    dctr->reg_dpy_dctr_ctr_var_thr = GetParamValue(dctr_node, "ctr_var_thr");
    dctr->reg_dpy_dctr_med_iter = GetParamValue(dctr_node, "med_iter");
    dctr->reg_dpy_dctr_mix_th1 = GetParamValue(dctr_node, "mix_th1");
    dctr->reg_dpy_dctr_mix_gain1 = GetParamValue(dctr_node, "mix_gain1");
    dctr->reg_dpy_dctr_mix_gain2 = GetParamValue(dctr_node, "mix_gain2");
    dctr->reg_dpy_dctr_mix_slope = GetParamValue(dctr_node, "mix_slope");
    dctr->reg_dpy_dctr_luma_th1 = GetParamValue(dctr_node, "luma_th1");
    dctr->reg_dpy_dctr_luma_gain1 = GetParamValue(dctr_node, "luma_gain1");
    dctr->reg_dpy_dctr_luma_gain2 = GetParamValue(dctr_node, "luma_gain2");
    dctr->reg_dpy_dctr_luma_slope = GetParamValue(dctr_node, "luma_slope");
    dctr->reg_dpy_dctr_global_th1 = GetParamValue(dctr_node, "global_th1");
    dctr->reg_dpy_dctr_global_gain1 = GetParamValue(dctr_node, "global_gain1");
    dctr->reg_dpy_dctr_global_gain2 = GetParamValue(dctr_node, "global_gain2");
    dctr->reg_dpy_dctr_global_slope = GetParamValue(dctr_node, "global_slope");
    dctr->reg_dpy_dctr_iter_slope = GetParamValue(dctr_node, "iter_slope");
    dctr->reg_dpy_dctr_iter_th1 = GetParamValue(dctr_node, "iter_th1");
    dctr->reg_dpy_dctr_iter_gain1 = GetParamValue(dctr_node, "iter_gain1");
    dctr->reg_dpy_dctr_iter_gain2 = GetParamValue(dctr_node, "iter_gain2");

    dctr->reg_dpy_dctr_idiff_acc_gain = GetParamValue(dctr_node, "idiff_acc_gain");
    dctr->reg_dpy_dctr_gflat_cnt_gain = GetParamValue(dctr_node, "gflat_cnt_gain");
    dctr->reg_dpy_dctr_glow_cnt_th = GetParamValue(dctr_node, "glow_cnt_th");
    dctr->reg_dpy_dctr_med_flat_th = GetParamValue(dctr_node, "med_flat_th");
    dctr->reg_dpy_dctr_med_glow_th = GetParamValue(dctr_node, "med_glow_th");
    dctr->reg_dpy_dctr_med_ghigh_th = GetParamValue(dctr_node, "med_ghigh_th");
    dctr->reg_dpy_dctr_coring_th1 = GetParamValue(dctr_node, "coring_th1");
    dctr->reg_dpy_dctr_coring_gain1 = GetParamValue(dctr_node, "coring_gain1");
    dctr->reg_dpy_dctr_coring_gain2 = GetParamValue(dctr_node, "coring_gain2");
    dctr->reg_dpy_dctr_coring_slope = GetParamValue(dctr_node, "coring_slope");
    dctr->reg_dpy_dctr_grid_coring_th1 = GetParamValue(dctr_node, "grid_coring_th1");
    dctr->reg_dpy_dctr_grid_coring_gain1 = GetParamValue(dctr_node, "grid_coring_gain1");
    dctr->reg_dpy_dctr_grid_coring_gain2 = GetParamValue(dctr_node, "grid_coring_gain2");
    dctr->reg_dpy_dctr_grid_coring_slope = GetParamValue(dctr_node, "grid_coring_slope");
    dctr->reg_dpy_dctr_coring_gain_mmdiff = GetParamValue(dctr_node, "coring_gain_mmdiff");
    dctr->reg_dpy_dctr_coring_gain_luma = GetParamValue(dctr_node, "coring_gain_luma");
    dctr->reg_dpy_dctr_intp_cor_th = GetParamValue(dctr_node, "intp_cor_th");
    dctr->reg_dpy_dctr_mmdiff_cor_th = GetParamValue(dctr_node, "mmdiff_cor_th");
    dctr->reg_dpy_dctr_grid_th1 = GetParamValue(dctr_node, "grid_th1");
    dctr->reg_dpy_dctr_grid_gain1 = GetParamValue(dctr_node, "grid_gain1");
    dctr->reg_dpy_dctr_grid_gain2 = GetParamValue(dctr_node, "grid_gain2");
    dctr->reg_dpy_dctr_grid_slope = GetParamValue(dctr_node, "grid_slope");
    dctr->reg_dpy_dctr_med_mix_th1 = GetParamValue(dctr_node, "med_mix_th1");
    dctr->reg_dpy_dctr_med_mix_th2 = GetParamValue(dctr_node, "med_mix_th2");
    dctr->reg_dpy_dctr_scn_stb_th = GetParamValue(dctr_node, "scn_stb_th");
    dctr->reg_dpy_dctr_scn_cnt_mode = GetParamValue(dctr_node, "scn_cnt_mode");
    dctr->reg_dpy_dctr_sobel_th1 = GetParamValue(dctr_node, "sobel_th1");
    dctr->reg_dpy_dctr_sobel_th2 = GetParamValue(dctr_node, "sobel_th2");
    dctr->reg_dpy_dctr_edge_cnt_th1 = GetParamValue(dctr_node, "edge_cnt_th1");
    dctr->reg_dpy_dctr_edge_cnt_th2 = GetParamValue(dctr_node, "edge_cnt_th2");
    dctr->reg_dpy_dctr_cnt_flat_th = GetParamValue(dctr_node, "cnt_flat_th");
    dctr->reg_dpy_dctr_map_flat_th = GetParamValue(dctr_node, "map_flat_th");
    dctr->reg_dpy_dctr_avg_bi_diff_th = GetParamValue(dctr_node, "avg_bi_diff_th");
    dctr->reg_dpy_dctr_bi_diff_ubnd = GetParamValue(dctr_node, "bi_diff_ubnd");
    dctr->reg_dpy_dctr_bi_diff_adap_th1 = GetParamValue(dctr_node, "bi_diff_adap_th1");
    dctr->reg_dpy_dctr_bi_diff_adap_gain1 = GetParamValue(dctr_node, "bi_diff_adap_gain1");
    dctr->reg_dpy_dctr_bi_diff_adap_gain2 = GetParamValue(dctr_node, "bi_diff_adap_gain2");
    dctr->reg_dpy_dctr_bi_diff_adap_slope = GetParamValue(dctr_node, "bi_diff_adap_slope");
    dctr->reg_dpy_dctr_bi_diff_mot_th1 = GetParamValue(dctr_node, "bi_diff_mot_th1");
    dctr->reg_dpy_dctr_bi_diff_mot_gain1 = GetParamValue(dctr_node, "bi_diff_mot_gain1");
    dctr->reg_dpy_dctr_bi_diff_mot_gain2 = GetParamValue(dctr_node, "bi_diff_mot_gain2");
    dctr->reg_dpy_dctr_bi_diff_mot_slope = GetParamValue(dctr_node, "bi_diff_mot_slope");
    dctr->reg_dpy_dctr_bi_diff_map_gain1 = GetParamValue(dctr_node, "bi_diff_map_gain1");
    dctr->reg_dpy_dctr_bi_diff_map_gain2 = GetParamValue(dctr_node, "bi_diff_map_gain2");
    dctr->reg_dpy_dctr_coring_var_pen = GetParamValue(dctr_node, "coring_var_pen");
}

void CDecontourXml::WriteDctrToXml(pugi::xml_node dctr_node, LP_MODE_DCTR dctr) {
    if (!dctr) return;

    // 与读取顺序严格一致
    SetParamValue(dctr_node, "intp_diff_gain", dctr->reg_dpy_dctr_intp_diff_gain);
    SetParamValue(dctr_node, "grid_diff_gain", dctr->reg_dpy_dctr_grid_diff_gain);
    SetParamValue(dctr_node, "pixl_diff_gain", dctr->reg_dpy_dctr_pixl_diff_gain);
    SetParamValue(dctr_node, "ctr_diff_gain", dctr->reg_dpy_dctr_ctr_diff_gain);
    SetParamValue(dctr_node, "dta_diff_gain", dctr->reg_dpy_dctr_dta_diff_gain);
    SetParamValue(dctr_node, "ctr_pxl_thr", dctr->reg_dpy_dctr_ctr_pxl_thr);
    SetParamValue(dctr_node, "ctr_var_thr", dctr->reg_dpy_dctr_ctr_var_thr);
    SetParamValue(dctr_node, "mix_th1", dctr->reg_dpy_dctr_mix_th1);
    SetParamValue(dctr_node, "mix_gain1", dctr->reg_dpy_dctr_mix_gain1);
    SetParamValue(dctr_node, "mix_gain2", dctr->reg_dpy_dctr_mix_gain2);
    SetParamValue(dctr_node, "luma_slope", dctr->reg_dpy_dctr_luma_slope);
    SetParamValue(dctr_node, "mix_slope", dctr->reg_dpy_dctr_mix_slope);
    SetParamValue(dctr_node, "luma_th1", dctr->reg_dpy_dctr_luma_th1);
    SetParamValue(dctr_node, "luma_gain1", dctr->reg_dpy_dctr_luma_gain1);
    SetParamValue(dctr_node, "luma_gain2", dctr->reg_dpy_dctr_luma_gain2);
    SetParamValue(dctr_node, "global_th1", dctr->reg_dpy_dctr_global_th1);
    SetParamValue(dctr_node, "global_gain1", dctr->reg_dpy_dctr_global_gain1);
    SetParamValue(dctr_node, "global_gain2", dctr->reg_dpy_dctr_global_gain2);
    SetParamValue(dctr_node, "global_slope", dctr->reg_dpy_dctr_global_slope);
    SetParamValue(dctr_node, "iter_slope", dctr->reg_dpy_dctr_iter_slope);
    SetParamValue(dctr_node, "iter_th1", dctr->reg_dpy_dctr_iter_th1);
    SetParamValue(dctr_node, "iter_gain1", dctr->reg_dpy_dctr_iter_gain1);
    SetParamValue(dctr_node, "iter_gain2", dctr->reg_dpy_dctr_iter_gain2);
    SetParamValue(dctr_node, "med_mix_th1", dctr->reg_dpy_dctr_med_mix_th1);
    SetParamValue(dctr_node, "med_mix_th2", dctr->reg_dpy_dctr_med_mix_th2);
    SetParamValue(dctr_node, "idiff_acc_gain", dctr->reg_dpy_dctr_idiff_acc_gain);
    SetParamValue(dctr_node, "gflat_cnt_gain", dctr->reg_dpy_dctr_gflat_cnt_gain);
    SetParamValue(dctr_node, "med_iter", dctr->reg_dpy_dctr_med_iter);
    SetParamValue(dctr_node, "coring_th1", dctr->reg_dpy_dctr_coring_th1);
    SetParamValue(dctr_node, "coring_gain1", dctr->reg_dpy_dctr_coring_gain1);
    SetParamValue(dctr_node, "coring_gain2", dctr->reg_dpy_dctr_coring_gain2);
    SetParamValue(dctr_node, "med_flat_th", dctr->reg_dpy_dctr_med_flat_th);
    SetParamValue(dctr_node, "med_glow_th", dctr->reg_dpy_dctr_med_glow_th);
    SetParamValue(dctr_node, "med_ghigh_th", dctr->reg_dpy_dctr_med_ghigh_th);
    SetParamValue(dctr_node, "intp_cor_th", dctr->reg_dpy_dctr_intp_cor_th);
    SetParamValue(dctr_node, "mmdiff_cor_th", dctr->reg_dpy_dctr_mmdiff_cor_th);
    SetParamValue(dctr_node, "coring_gain_mmdiff", dctr->reg_dpy_dctr_coring_gain_mmdiff);
    SetParamValue(dctr_node, "coring_gain_luma", dctr->reg_dpy_dctr_coring_gain_luma);
    SetParamValue(dctr_node, "coring_slope", dctr->reg_dpy_dctr_coring_slope);
    SetParamValue(dctr_node, "grid_slope", dctr->reg_dpy_dctr_grid_slope);
    SetParamValue(dctr_node, "grid_th1", dctr->reg_dpy_dctr_grid_th1);
    SetParamValue(dctr_node, "grid_gain1", dctr->reg_dpy_dctr_grid_gain1);
    SetParamValue(dctr_node, "grid_gain2", dctr->reg_dpy_dctr_grid_gain2);
    SetParamValue(dctr_node, "sobel_th1", dctr->reg_dpy_dctr_sobel_th1);
    SetParamValue(dctr_node, "sobel_th2", dctr->reg_dpy_dctr_sobel_th2);
    SetParamValue(dctr_node, "scn_stb_th", dctr->reg_dpy_dctr_scn_stb_th);
    SetParamValue(dctr_node, "scn_cnt_mode", dctr->reg_dpy_dctr_scn_cnt_mode);
    SetParamValue(dctr_node, "edge_cnt_th1", dctr->reg_dpy_dctr_edge_cnt_th1);
    SetParamValue(dctr_node, "edge_cnt_th2", dctr->reg_dpy_dctr_edge_cnt_th2);
    SetParamValue(dctr_node, "glow_cnt_th", dctr->reg_dpy_dctr_glow_cnt_th);
    SetParamValue(dctr_node, "grid_coring_slope", dctr->reg_dpy_dctr_grid_coring_slope);
    SetParamValue(dctr_node, "grid_coring_th1", dctr->reg_dpy_dctr_grid_coring_th1);
    SetParamValue(dctr_node, "grid_coring_gain1", dctr->reg_dpy_dctr_grid_coring_gain1);
    SetParamValue(dctr_node, "grid_coring_gain2", dctr->reg_dpy_dctr_grid_coring_gain2);
    SetParamValue(dctr_node, "cnt_flat_th", dctr->reg_dpy_dctr_cnt_flat_th);
    SetParamValue(dctr_node, "map_flat_th", dctr->reg_dpy_dctr_map_flat_th);
    SetParamValue(dctr_node, "avg_bi_diff_th", dctr->reg_dpy_dctr_avg_bi_diff_th);
    SetParamValue(dctr_node, "bi_diff_ubnd", dctr->reg_dpy_dctr_bi_diff_ubnd);
    SetParamValue(dctr_node, "bi_diff_adap_th1", dctr->reg_dpy_dctr_bi_diff_adap_th1);
    SetParamValue(dctr_node, "bi_diff_adap_gain1", dctr->reg_dpy_dctr_bi_diff_adap_gain1);
    SetParamValue(dctr_node, "bi_diff_adap_gain2", dctr->reg_dpy_dctr_bi_diff_adap_gain2);
    SetParamValue(dctr_node, "bi_diff_adap_slope", dctr->reg_dpy_dctr_bi_diff_adap_slope);
    SetParamValue(dctr_node, "bi_diff_map_gain1", dctr->reg_dpy_dctr_bi_diff_map_gain1);
    SetParamValue(dctr_node, "bi_diff_map_gain2", dctr->reg_dpy_dctr_bi_diff_map_gain2);
    SetParamValue(dctr_node, "bi_diff_mot_th1", dctr->reg_dpy_dctr_bi_diff_mot_th1);
    SetParamValue(dctr_node, "bi_diff_mot_gain1", dctr->reg_dpy_dctr_bi_diff_mot_gain1);
    SetParamValue(dctr_node, "bi_diff_mot_gain2", dctr->reg_dpy_dctr_bi_diff_mot_gain2);
    SetParamValue(dctr_node, "bi_diff_mot_slope", dctr->reg_dpy_dctr_bi_diff_mot_slope);
    SetParamValue(dctr_node, "coring_var_pen", dctr->reg_dpy_dctr_coring_var_pen);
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

// 重写 ReadAllTables 以匹配 XML 结构
int CDecontourXml::ReadAllTables(pugi::xml_node root) {
    m_xmlData.decontour_num = 0;

    for (pugi::xml_node table_node : root.children("table")) {
        if (m_xmlData.decontour_num >= XML_ITEM_MAX_VALUE) break;

        // ---------- 读取 general ----------
        pugi::xml_node general_node = table_node.child("mode");
        while (general_node && strcmp(general_node.attribute("Name").value(), "general") != 0) {
            general_node = general_node.next_sibling("mode");
        }
        if (!general_node) {
            SetError("General node not found in table");
            return -1;
        }

        // 先读取 general 到临时变量，稍后复制到三个强度
        MODE_GENERAL tmpGeneral;
        ReadGeneralFromXml(general_node, &tmpGeneral);

        // ---------- 读取 dctr ----------
        pugi::xml_node dctr_node = table_node.child("mode");
        while (dctr_node && strcmp(dctr_node.attribute("Name").value(), "dctr") != 0) {
            dctr_node = dctr_node.next_sibling("mode");
        }
        if (!dctr_node) {
            SetError("Dctr node not found in table");
            return -1;
        }

        // 遍历所有 config 子节点
        int configCount = 0;
        for (pugi::xml_node config_node : dctr_node.children("config")) {
            const char* modeAttr = config_node.attribute("mode").value();
            int idx = -1;
            if (strcmp(modeAttr, "weak") == 0) idx = 0;
            else if (strcmp(modeAttr, "medium") == 0) idx = 1;
            else if (strcmp(modeAttr, "strong") == 0) idx = 2;
            else {
                SetError("Unknown config mode");
                return -1;
            }

            // 读取 DCTR 数据
            ReadDctrFromXml(config_node, &m_xmlData.structDec[idx][m_xmlData.decontour_num].structDctr);
            // 复制 general（所有强度共享同一个 general）
            memcpy(&m_xmlData.structDec[idx][m_xmlData.decontour_num].structGeneral, &tmpGeneral, sizeof(MODE_GENERAL));
            configCount++;
        }

        if (configCount != 3) {
            SetError("Dctr should have exactly 3 configs (weak/medium/strong)");
            return -1;
        }

        m_xmlData.decontour_num++;
    }

    return 0;
}

// 重写 WriteAllTables 以生成正确的 XML 结构
void CDecontourXml::WriteAllTables(pugi::xml_node root) {
    for (int i = 0; i < m_xmlData.decontour_num; i++) {
        char table_name[32];
        snprintf(table_name, sizeof(table_name), "tab_idx_%d", i);

        pugi::xml_node table_node = root.append_child("table");
        table_node.append_attribute("Name") = table_name;

        // ---------- 写入 general （共用一份） ----------
        pugi::xml_node general_node = table_node.append_child("mode");
        general_node.append_attribute("Name") = "general";
        // 使用强度0的 general（所有强度应该相同，但取第一个即可）
        WriteGeneralToXml(general_node, &m_xmlData.structDec[0][i].structGeneral);

        // ---------- 写入 dctr ----------
        pugi::xml_node dctr_node = table_node.append_child("mode");
        dctr_node.append_attribute("Name") = "dctr";

        // 为三个强度分别创建 config
        const char* modes[3] = { "weak", "medium", "strong" };
        for (int idx = 0; idx < 3; idx++) {
            pugi::xml_node config_node = dctr_node.append_child("config");
            config_node.append_attribute("mode") = modes[idx];

            // 写入该强度的 DCTR 参数
            WriteDctrToXml(config_node, &m_xmlData.structDec[idx][i].structDctr);
        }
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

    ClearData();

    if (ReadMappingTable(root) != 0) {
        return -1;
    }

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

    pugi::xml_node root = doc.append_child("root");

    pugi::xml_node enhance1 = root.append_child("enhance");
    enhance1.append_attribute("major_version") = "17";
    CTime time = CTime::GetCurrentTime();
    CString strTime = time.Format("%Y%m%d%H%M%S");
    pugi::xml_node enhance2 = root.append_child("enhance");
    enhance2.append_attribute("version") = strTime;
    pugi::xml_node enhance3 = root.append_child("enhance");
    enhance3.append_attribute("chip_version") = "UIS6761";

    WriteMappingTable(root);
    WriteAllTables(root);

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

LP_MODE_DECONTOUR_DT CDecontourXml::GetDecontourData(int lv, int index) {
    if (lv >= 0 && lv < 3 && index >= 0 && index < m_xmlData.decontour_num) {
        return &m_xmlData.structDec[lv][index];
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
        // 添加时只复制到第一个强度，其他两个留空或复制？此处保持原逻辑不变
        memcpy(&m_xmlData.structDec[0][m_xmlData.decontour_num], pData, sizeof(MODE_DECONTOUR_DT));
        // 为保持一致性，也可将 general 复制到其他强度，但根据设计，调用者应自行填充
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
        // 需要移动所有三个强度
        for (int lv = 0; lv < 3; lv++) {
            memcpy(&m_xmlData.structDec[lv][i], &m_xmlData.structDec[lv][i + 1], sizeof(MODE_DECONTOUR_DT));
        }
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

int CDecontourXml::ModifyDecontourData(int weight, int index, LP_MODE_DECONTOUR_DT pData) {
    if (weight < 0 || weight >= 3 || index < 0 || index >= m_xmlData.decontour_num) {
        SetError("Invalid decontour data index or weight");
        return -1;
    }

    if (pData) {
        memcpy(&m_xmlData.structDec[weight][index], pData, sizeof(MODE_DECONTOUR_DT));
    }

    return 0;
}