// CLocalDimingK6Dlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "pugixml.hpp"
#include "CLocalDimingK6Dlg.h"

extern CFrmConnect* g_CFrmConnect;
// CLocalDimingK6Dlg 对话框
void CLocalDimingK6Dlg::ParseParameters(uint8_t* xml_data, local_diming_cfg_t* pt_para)
{
	uint8_t word8;

	//enable pq setting
	word8 = 0x1;
	xml_data[0] = word8;

	word8 = 0x10;
	xml_data[2] = word8;

	word8 = (uint8_t)(pt_para->temporal_filter_en & 0x1);
	word8 |= (uint8_t)(pt_para->inverse_mapping_function_en & 0x1) << 1;
	word8 |= (uint8_t)(pt_para->dark_zone_detect_en & 0x1) << 2;
	word8 |= (uint8_t)(pt_para->scene_change_detect_en & 0x1) << 3;
	word8 |= (uint8_t)(pt_para->dehalo_en & 0x1) << 4;
	word8 |= (uint8_t)(pt_para->post_process_en & 0x1) << 5;
	word8 |= (uint8_t)(pt_para->backlight_boost_en & 0x1) << 6;
	word8 |= (uint8_t)(pt_para->sync_bl_pxl_comp_en & 0x1) << 7;
	xml_data[6] = word8;

	word8 = (uint8_t)(pt_para->iir_strg_des & 0xff);
	xml_data[7] = word8;

	word8 = (uint8_t)(pt_para->iir_strg_asc & 0xff);
	xml_data[8] = word8;

	word8 = (uint8_t)((pt_para->iir_thr_des >> 8) & 0xff);
	xml_data[9] = word8;

	word8 = (uint8_t)((pt_para->iir_thr_des >> 0) & 0xff);
	xml_data[10] = word8;

	word8 = (uint8_t)((pt_para->iir_thr_asc >> 8) & 0xff);
	xml_data[11] = word8;

	word8 = (uint8_t)((pt_para->iir_thr_asc >> 0) & 0xff);
	xml_data[12] = word8;

	word8 = (uint8_t)((pt_para->iir_limit_des >> 8) & 0xff);
	xml_data[13] = word8;

	word8 = (uint8_t)((pt_para->iir_limit_des >> 0) & 0xff);
	xml_data[14] = word8;

	word8 = (uint8_t)((pt_para->iir_limit_asc >> 8) & 0xff);
	xml_data[15] = word8;

	word8 = (uint8_t)((pt_para->iir_limit_asc >> 0) & 0xff);
	xml_data[16] = word8;

	word8 = (uint8_t)(pt_para->zwv_weight & 0xff);
	xml_data[17] = word8;

	word8 = (uint8_t)(pt_para->mid_pixel_percent & 0xff);
	xml_data[18] = word8;

	word8 = (uint8_t)(pt_para->top_pixel_percent & 0xff);
	xml_data[19] = word8;

	word8 = (uint8_t)(pt_para->black_bar_top_range & 0xff);
	xml_data[20] = word8;

	word8 = (uint8_t)(pt_para->black_bar_bot_range & 0xff);
	xml_data[21] = word8;

	word8 = (uint8_t)(pt_para->pure_color_cnt_thr_ratio & 0xff);
	xml_data[22] = word8;

	word8 = (uint8_t)(pt_para->dark_bin_thrs & 0xf);
	word8 |= (uint8_t)(pt_para->dark_req_level_thrs & 0xf) << 4;
	xml_data[23] = word8;

	word8 = (uint8_t)(pt_para->imf_chip_ratio & 0xff);
	xml_data[24] = word8;

	word8 = (uint8_t)(pt_para->imf_dark_weight & 0xff);
	xml_data[25] = word8;

	word8 = (uint8_t)(pt_para->imf_down_sample_mode & 0x1);
	word8 |= (uint8_t)(pt_para->imf_dark_mapping_mode & 0x1) << 1;
	word8 |= (uint8_t)(pt_para->imf_iir_strength & 0x3f) << 2;
	xml_data[26] = word8;

	word8 = (uint8_t)(pt_para->global_gain_correction_en & 0x1);
	word8 |= (uint8_t)(pt_para->declination_mode & 0x1) << 1;
	word8 |= (uint8_t)(pt_para->sc_detect_bb_diff_shft & 0x3) << 2;
	word8 |= (uint8_t)(pt_para->sc_detect_sel & 0x3) << 4;
	word8 |= (uint8_t)(pt_para->global_gain_local_luma_en & 0x1) << 6;
	word8 |= (uint8_t)(pt_para->global_pixel_comp_bypass & 0x1) << 7;
	xml_data[27] = word8;

	word8 = (uint8_t)((pt_para->sc_detect_frame_bl_diff_sum_thr >> 16) & 0xff);
	xml_data[28] = word8;

	word8 = (uint8_t)((pt_para->sc_detect_frame_bl_diff_sum_thr >> 8) & 0xff);
	xml_data[29] = word8;

	word8 = (uint8_t)((pt_para->sc_detect_frame_bl_diff_sum_thr >> 0) & 0xff);
	xml_data[30] = word8;

	word8 = (uint8_t)((pt_para->sc_detect_bl_coring >> 8) & 0xff);
	xml_data[31] = word8;

	word8 = (uint8_t)((pt_para->sc_detect_bl_coring >> 0) & 0xff);
	xml_data[32] = word8;

	word8 = (uint8_t)(pt_para->sc_detect_hist_thr & 0xff);
	xml_data[33] = word8;

	word8 = (uint8_t)(pt_para->sc_detect_frame_hist_diff_sum_thr & 0xff);
	xml_data[34] = word8;

	word8 = (uint8_t)(pt_para->halo_port & 0xff);
	xml_data[35] = word8;

	word8 = (uint8_t)(pt_para->max_brightness_ratio & 0xff);
	xml_data[36] = word8;

	word8 = (uint8_t)((pt_para->max_brightness_coring >> 8) & 0xff);
	xml_data[37] = word8;

	word8 = (uint8_t)((pt_para->max_brightness_coring >> 0) & 0xff);
	xml_data[38] = word8;

	word8 = (uint8_t)(pt_para->declination_depth_hor & 0xff);
	xml_data[39] = word8;

	word8 = (uint8_t)(pt_para->declination_depth_ver & 0xff);
	xml_data[40] = word8;

	word8 = (uint8_t)(pt_para->global_gain_clip_correct & 0xff);
	xml_data[41] = word8;

	word8 = (uint8_t)(pt_para->backlight_boost_strength & 0xf);
	word8 |= (uint8_t)(pt_para->backlight_boost_dark_lvl & 0xf) << 4;
	xml_data[42] = word8;

	word8 = (uint8_t)(pt_para->pxl_comp_gain_ctrl & 0xff);
	xml_data[43] = word8;

	word8 = (uint8_t)(pt_para->contrast_weight & 0x3f);
	word8 |= (uint8_t)(pt_para->pxl_compen_bypass & 0x1) << 6;
	word8 |= (uint8_t)(pt_para->spi_intp_mode & 0x1) << 7;
	xml_data[44] = word8;

	word8 = (uint8_t)(pt_para->spi_gain_ctrl & 0xff);
	xml_data[45] = word8;

	xml_data[46] = 0x0;
	xml_data[47] = 0x0;
	xml_data[48] = 0x0;
	xml_data[49] = 0x0;
	xml_data[50] = 0x0;
	xml_data[51] = 0x0;
	xml_data[52] = 0x0;
	xml_data[53] = 0x0;
}
void write_local_dimming_xml(char* cfg_name, uint8_t* pt_msg_wk, uint8_t* pt_msg_md, uint8_t* pt_msg_st)
{
	FILE* fpt_xml;
	char name_str[200];
	int i;
	int val;

	fpt_xml = fopen(cfg_name, "w");
	if (fpt_xml == NULL)
	{
		printf("Cannot open config file\n");
		exit(-5);
	}

	fprintf(fpt_xml, "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n");
	fprintf(fpt_xml, "<root>\n");
	fprintf(fpt_xml, "	<enhance major_version=\"12\"/>\n");
	fprintf(fpt_xml, "	<enhance version=\"2409031457\"/>\n");
	fprintf(fpt_xml, "	<mode Name=\"local_dimming\">\n");
	for (i = 0; i < 48; i++)
	{
		fprintf(fpt_xml, "		<param Name=\"ldsw_algo_param_%02d_wk\" DecValue=\"%d\"/>\n", i, pt_msg_wk[i + 6]);
	}
	for (i = 0; i < 48; i++)
	{
		fprintf(fpt_xml, "		<param Name=\"ldsw_algo_param_%02d_md\" DecValue=\"%d\"/>\n", i, pt_msg_md[i + 6]);
	}
	for (i = 0; i < 48; i++)
	{
		fprintf(fpt_xml, "		<param Name=\"ldsw_algo_param_%02d_st\" DecValue=\"%d\"/>\n", i, pt_msg_st[i + 6]);
	}
	fprintf(fpt_xml, "	</mode>\n");
	fprintf(fpt_xml, "</root>\n");

	fclose(fpt_xml);
}
static bool parseParam(const char* paramName, const char* value, ConfigData* data) {
	if (!paramName || !value || !data) {
		return false;
	}

	// 1. 检查参数名是否以 "ldsw_algo_param_" 开头
	const char* prefix = "ldsw_algo_param_";
	size_t prefixLen = strlen(prefix);

	if (strncmp(paramName, prefix, prefixLen) != 0) {
		return false;
	}

	// 2. 获取后缀部分：例如 "00_wk"
	const char* suffix = paramName + prefixLen;
	size_t suffixLen = strlen(suffix);

	// 3. 查找下划线分隔符
	const char* underscorePos = strchr(suffix, '_');
	if (!underscorePos) {
		return false;
	}

	// 4. 提取索引部分（前两位数字）
	size_t indexLen = underscorePos - suffix;
	if (indexLen != 2) {
		return false;
	}

	char indexStr[3] = { 0 };
	strncpy(indexStr, suffix, indexLen);

	// 5. 提取组名部分（后两位字母）
	const char* group = underscorePos + 1;
	size_t groupLen = strlen(group);
	if (groupLen != 2) {
		return false;
	}

	// 6. 解析索引值
	int index = atoi(indexStr);
	if (index < 0 || index >= ARRAY_SIZE) {
		return false;
	}

	// 7. 解析数值
	int intValue = atoi(value);
	if (intValue < 0 || intValue > 255) {
		return false;
	}

	uint8_t byteValue = (uint8_t)intValue;

	// 8. 根据组名填充对应的数组
	if (strcmp(group, "wk") == 0) {
		data->wk[index] = byteValue;
	}
	else if (strcmp(group, "md") == 0) {
		data->md[index] = byteValue;
	}
	else if (strcmp(group, "st") == 0) {
		data->st[index] = byteValue;
	}
	else {
		return false;
	}

	return true;
}

// 生成参数名称的辅助函数
static void generateParamName(char* buffer, size_t bufferSize, const char* group, int index) {
	snprintf(buffer, bufferSize, "ldsw_algo_param_%02d_%s", index, group);
}
void CLocalDimingK6Dlg::configDataInit(ConfigData* data) {
	if (data) {
		memset(data->wk, 0, ARRAY_SIZE);
		memset(data->md, 0, ARRAY_SIZE);
		memset(data->st, 0, ARRAY_SIZE);
	}
}
// 读取XML文件
bool CLocalDimingK6Dlg::readXml(const char* filePath, ConfigData* outData) {
	if (!filePath || !outData) {
		return false;
	}

	// 初始化输出数据
	configDataInit(outData);

	// 使用pugixml的C++ API
	pugi::xml_document doc;
	pugi::xml_parse_result result = doc.load_file(filePath);

	if (!result) {
		fprintf(stderr, "Failed to parse XML file: %s\n", result.description());
		return false;
	}

	// 查找root节点
	pugi::xml_node root = doc.child("root");
	if (!root) {
		fprintf(stderr, "Root node 'root' not found\n");
		return false;
	}

	// 查找mode节点
	pugi::xml_node mode = root.child("mode");
	if (!mode) {
		fprintf(stderr, "Mode node 'mode' not found\n");
		return false;
	}

	// 遍历所有param节点
	bool allSuccess = true;
	for (pugi::xml_node param = mode.child("param"); param; param = param.next_sibling("param")) {
		const char* name = param.attribute("Name").as_string();
		const char* value = param.attribute("DecValue").as_string();

		if (!name || !value) {
			fprintf(stderr, "Missing attribute in param node\n");
			allSuccess = false;
			continue;
		}

		// 使用parseParam解析每个参数
		if (!parseParam(name, value, outData)) {
			fprintf(stderr, "Failed to parse param: %s = %s\n", name, value);
			allSuccess = false;
		}
	}

	return allSuccess;
}
IMPLEMENT_DYNAMIC(CLocalDimingK6Dlg, CDialog)

CLocalDimingK6Dlg::CLocalDimingK6Dlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_LOCAL_DIMING_K6, pParent)
{
    memset(&m_strDimingCfg, 0, sizeof(local_diming_cfg_t));
}

CLocalDimingK6Dlg::~CLocalDimingK6Dlg()
{
}

void CLocalDimingK6Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_LD_LEVEL, m_comboBox);
}


BEGIN_MESSAGE_MAP(CLocalDimingK6Dlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CLocalDimingK6Dlg::OnBnClickedBtnGetValue)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CLocalDimingK6Dlg::OnBnClickedBtnSetValue)
	ON_BN_CLICKED(IDC_BTN_LD_ExportValue, &CLocalDimingK6Dlg::OnBnClickedBtnLdExportvalue)
	ON_BN_CLICKED(IDC_BTN_LD_ImportValue, &CLocalDimingK6Dlg::OnBnClickedBtnLdImportvalue)
	ON_WM_HSCROLL()
    ON_CBN_SELCHANGE(IDC_COMBO_LD_LEVEL, &CLocalDimingK6Dlg::OnCbnSelchangeComboLdLevel)
END_MESSAGE_MAP()


// CLocalDimingK6Dlg 消息处理程序


void CLocalDimingK6Dlg::OnBnClickedBtnGetValue()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CLocalDimingK6Dlg::OnBnClickedBtnSetValue()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CLocalDimingK6Dlg::OnBnClickedBtnLdExportvalue()
{
	// TODO: 在此添加控件通知处理程序代码
}
bool CLocalDimingK6Dlg::ExportXml()
{
    // 1. 获取当前 UI 数据到内存结构体


    // 2. 选择保存路径
    CFileDialog dlg(FALSE, _T("xml"), _T("LocalDimming.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("NR Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
    if (IDOK != dlg.DoModal())
    {
        return false;
    }
    CString savePath = dlg.GetPathName();
    write_local_dimming_xml(savePath.GetBuffer(), m_configXmlData.md, m_configXmlData.st, m_configXmlData.wk);
}

void CLocalDimingK6Dlg::OnBnClickedBtnLdImportvalue()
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
        bRet = ImportXml(nSelection);
    }
    else
    {
        bRet = ImportXml(100);
    }
    if (bRet)
    {
        ParseParameters(m_configXmlData.wk, &m_strDimingCfg);
        m_comboBox.SetCurSel(0);
        UpdateValue();
    }
}
CString CLocalDimingK6Dlg::GetXmlPath() {
    CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("LocalDimming Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
    if (IDOK != dlg.DoModal())
    {
        return "";
    }
    return dlg.GetPathName();
}
bool CLocalDimingK6Dlg::ImportXml(int nSelection) {
    char xmlPath[MAX_PATH] = "";
    switch (nSelection)
    {
    case 100:
        strcpy(xmlPath, GetXmlPath());
        break;
    case 101:
        if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
        {
            //获取当前PC的配置
            char g_szXmldic[MAX_PATH];
            GetExeFilePath(g_szXmldic, "", MAX_PATH);
            _tcscat(g_szXmldic, _T("\\template"));
            CString g_strXmldic(g_szXmldic);
            /*system("adb root");
#ifdef K6
            system("adb pull /mnt/vendor/prodnv/enhance/LocalDimming.xml " + g_strXmldic);
#else
            system("adb pull /mnt/vendor/enhance/LocalDimming.xml " + g_strXmldic);
#endif // K6
*/

            //检测文件是否存在
            strcpy(xmlPath, g_szXmldic);
            _tcscat(xmlPath, _T("\\enhance\\LocalDimming.xml"));
            if (FILE* file = fopen(xmlPath, "r")) {
                fclose(file);
            }
            else {
                AfxMessageBox("Get TV NR XML Failed!");
                return false;
            }
        }
        break;
    }

    USES_CONVERSION;
    pugi::xml_document doc;
    if (!doc.load_file(xmlPath)) { //加载xml文件
        return false;
    }
    bool ret = readXml(xmlPath, &m_configXmlData);
    if (ret) {
        AfxMessageBox("Import LocalDimming xml success");
    }
    else {
        AfxMessageBox("Import LocalDimming xml failed");
    }
}
void CLocalDimingK6Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (pScrollBar == NULL)
    {
        CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
        return;
    }

    int iID = pScrollBar->GetDlgCtrlID();
    int iPos = pScrollBar->GetScrollPos();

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
        break;
    }

    // 获取滚动条的范围以限制值
    SCROLLINFO si = { sizeof(SCROLLINFO), SIF_RANGE };
    pScrollBar->GetScrollInfo(&si);
    if (iPos < si.nMin) iPos = si.nMin;
    if (iPos > si.nMax) iPos = si.nMax;

    // 设置滚动条的新位置
    pScrollBar->SetScrollPos(iPos);

    // 辅助宏：更新结构体成员并同步 Edit 控件
    #define UPDATE_STRUCT_AND_EDIT(scroll_id, struct_member, edit_id) \
        if (iID == scroll_id) { \
            m_strDimingCfg.struct_member = iPos; \
            SetDlgItemInt(edit_id, iPos); \
            return; /* 处理完毕直接返回，避免执行默认逻辑 */ \
        }

    // 1. Enable Flags
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_FILTER_EN, temporal_filter_en, IDC_EDIT_FILTER_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_INVERSE_MAPPING_FUNCTOIN_EN, inverse_mapping_function_en, IDC_EDIT_INVERSE_MAPPING_FUNCTOIN_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DARK_ZONE_DETECT_EN, dark_zone_detect_en, IDC_EDIT_DARK_ZONE_DETECT_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SCENE_CHANGE_DETECT_EN, scene_change_detect_en, IDC_EDIT_SCENE_CHANGE_DETECT_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DEHALO_EN, dehalo_en, IDC_EDIT_DEHALO_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_POST_PROCESS_EN, post_process_en, IDC_EDIT_POST_PROCESS_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_BACKLIGHT_BOOST_EN, backlight_boost_en, IDC_EDIT_BACKLIGHT_BOOST_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SYNC_BL_PXL_COMP_EN, sync_bl_pxl_comp_en, IDC_EDIT_SYNC_BL_PXL_COMP_EN);

    // 2. IIR Parameters
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IIR_STRG_DES, iir_strg_des, IDC_EDIT_IIR_STRG_DES);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IIR_STRG_ASC, iir_strg_asc, IDC_EDIT_IIR_STRG_ASC);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IIR_THR_DES, iir_thr_des, IDC_EDIT_IIR_THR_DES);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IIR_THR_ASC, iir_thr_asc, IDC_EDIT_IIR_THR_ASC);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IIR_LIMIT_DES, iir_limit_des, IDC_EDIT_IIR_LIMIT_DES);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IIR_LIMIT_ASC, iir_limit_asc, IDC_EDIT_IIR_LIMIT_ASC);

    // 3. Zone/Weight Parameters
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_ZWV_WEIGHT, zwv_weight, IDC_EDIT_ZWV_WEIGHT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_MID_PIXEL_PERCENT, mid_pixel_percent, IDC_EDIT_MID_PIXEL_PERCENT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_TOP_PIXEL_PERCENT, top_pixel_percent, IDC_EDIT_TOP_PIXEL_PERCENT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_BLACK_BAR_TOP_RANGE, black_bar_top_range, IDC_EDIT_BLACK_BAR_TOP_RANGE);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_BLACK_BAR_BOT_RANGE, black_bar_bot_range, IDC_EDIT_BLACK_BAR_BOT_RANGE);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_PURE_COLOR_CNT_THR_RATIO, pure_color_cnt_thr_ratio, IDC_EDIT_PURE_COLOR_CNT_THR_RATIO);

    // 4. Dark Zone Thresholds
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DARK_BIN_THRS, dark_bin_thrs, IDC_EDIT_DARK_BIN_THRS);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DARK_REQ_LEVEL_THRS, dark_req_level_thrs, IDC_EDIT_DARK_REQ_LEVEL_THRS);

    // 5. IMF Parameters
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IMF_CHIP_RATIO, imf_chip_ratio, IDC_EDIT_IMF_CHIP_RATIO);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IMF_DARK_WEIGHT, imf_dark_weight, IDC_EDIT_IMF_DARK_WEIGHT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IMF_DOWN_SAMPLE_MODE, imf_down_sample_mode, IDC_EDIT_IMF_DOWN_SAMPLE_MODE);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IMF_DARK_MAPPING_MODE, imf_dark_mapping_mode, IDC_EDIT_IMF_DARK_MAPPING_MODE);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_IMF_IIR_STRENGTH, imf_iir_strength, IDC_EDIT_IMF_IIR_STRENGTH);

    // 6. Global Gain & Declination
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_GLOBAL_GAIN_CORRECTION_EN, global_gain_correction_en, IDC_EDIT_GLOBAL_GAIN_CORRECTION_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DECLINATION_MODE, declination_mode, IDC_EDIT_DECLINATION_MODE);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_GLOBAL_GAIN_LOCAL_LUMA_EN, global_gain_local_luma_en, IDC_EDIT_GLOBAL_GAIN_LOCAL_LUMA_EN);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_GLOBAL_PIXEL_COMP_BYPASS, global_pixel_comp_bypass, IDC_EDIT_GLOBAL_PIXEL_COMP_BYPASS);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_GLOBAL_GAIN_CLIP_CORRECT, global_gain_clip_correct, IDC_EDIT_GLOBAL_GAIN_CLIP_CORRECT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DECLINATION_DEPTH_HOR, declination_depth_hor, IDC_EDIT_DECLINATION_DEPTH_HOR);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_DECLINATION_DEPTH_VER, declination_depth_ver, IDC_EDIT_DECLINATION_DEPTH_VER);

    // 7. Scene Change Detect
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SC_DETECT_BB_DIFF_SHFT, sc_detect_bb_diff_shft, IDC_EDIT_SC_DETECT_BB_DIFF_SHFT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SC_DETECT_SEL, sc_detect_sel, IDC_EDIT_SC_DETECT_SEL);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SC_DETECT_FRAME_BL_DIFF_SUM_THR, sc_detect_frame_bl_diff_sum_thr, IDC_EDIT_SC_DETECT_FRAME_BL_DIFF_SUM_THR);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SC_DETECT_BL_CORING, sc_detect_bl_coring, IDC_EDIT_SC_DETECT_BL_CORING);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SC_DETECT_HIST_THR, sc_detect_hist_thr, IDC_EDIT_SC_DETECT_HIST_THR);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SC_DETECT_FRAME_HIST, sc_detect_frame_hist_diff_sum_thr, IDC_EDIT_SC_DETECT_FRAME_HIST);

    // 8. Halo & Brightness
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_HALO_PORT, halo_port, IDC_EDIT_HALO_PORT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_MAX_BRIGHTNESS_RATIO, max_brightness_ratio, IDC_EDIT_MAX_BRIGHTNESS_RATIO);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_MAX_BRIGHTNESS_CORING, max_brightness_coring, IDC_EDIT_MAX_BRIGHTNESS_CORING);

    // 9. Backlight Boost
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_BACKLIGHT_BOOST_STRENGTH, backlight_boost_strength, IDC_EDIT_BACKLIGHT_BOOST_STRENGTH);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_BACKLIGHT_BOOST_DARK_LVL, backlight_boost_dark_lvl, IDC_EDIT_BACKLIGHT_BOOST_DARK_LVL);

    // 10. Pixel Compensation & SPI
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_PXL_COMP_GAIN_CTRL, pxl_comp_gain_ctrl, IDC_EDIT_PXL_COMP_GAIN_CTRL);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_CONTRAST_WEIGHT, contrast_weight, IDC_EDIT_CONTRAST_WEIGHT);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_PXL_COMPEN_BYPASS, pxl_compen_bypass, IDC_EDIT_PXL_COMPEN_BYPASS);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SPI_INTP_MODE, spi_intp_mode, IDC_EDIT_SPI_INTP_MODE);
    UPDATE_STRUCT_AND_EDIT(IDC_SCROLLBAR_SPI_GAIN_CTRL, spi_gain_ctrl, IDC_EDIT_SPI_GAIN_CTRL);

    #undef UPDATE_STRUCT_AND_EDIT

    // 如果 ID 不匹配任何已知控件，调用基类处理
    CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
void CLocalDimingK6Dlg::UpdateValue()
{
    // 辅助宏：同时设置 ScrollBar 位置和 Edit 控件文本
    // 假设 ScrollBar ID 为 IDC_SCROLLBAR_ + 后缀，Edit ID 为 IDC_EDIT_ + 后缀
    // 如果 ScrollBar ID 命名不同，请单独处理
#define SET_CTRL_VAL(edit_id, scroll_id, value) \
        do { \
            CScrollBar* pScroll = (CScrollBar*)GetDlgItem(scroll_id); \
            if (pScroll) pScroll->SetScrollPos(value); \
            SetDlgItemInt(edit_id, value); \
        } while (0)

    // 1. Enable Flags (0-1) - 通常用 CheckBox，但如果用 Edit/Scroll 显示：
    // 注意：如果界面上是 CheckBox，应使用 ((CButton*)GetDlgItem(IDC_CHECK_...))->SetCheck(val);
    // 这里按照题目要求设置为 Edit/Scroll
    SET_CTRL_VAL(IDC_EDIT_FILTER_EN, IDC_SCROLLBAR_FILTER_EN, m_strDimingCfg.temporal_filter_en);
    SET_CTRL_VAL(IDC_EDIT_INVERSE_MAPPING_FUNCTOIN_EN, IDC_SCROLLBAR_INVERSE_MAPPING_FUNCTOIN_EN, m_strDimingCfg.inverse_mapping_function_en);
    SET_CTRL_VAL(IDC_EDIT_DARK_ZONE_DETECT_EN, IDC_SCROLLBAR_DARK_ZONE_DETECT_EN, m_strDimingCfg.dark_zone_detect_en);
    SET_CTRL_VAL(IDC_EDIT_SCENE_CHANGE_DETECT_EN, IDC_SCROLLBAR_SCENE_CHANGE_DETECT_EN, m_strDimingCfg.scene_change_detect_en);
    SET_CTRL_VAL(IDC_EDIT_DEHALO_EN, IDC_SCROLLBAR_DEHALO_EN, m_strDimingCfg.dehalo_en);
    SET_CTRL_VAL(IDC_EDIT_POST_PROCESS_EN, IDC_SCROLLBAR_POST_PROCESS_EN, m_strDimingCfg.post_process_en);
    SET_CTRL_VAL(IDC_EDIT_BACKLIGHT_BOOST_EN, IDC_SCROLLBAR_BACKLIGHT_BOOST_EN, m_strDimingCfg.backlight_boost_en);
    SET_CTRL_VAL(IDC_EDIT_SYNC_BL_PXL_COMP_EN, IDC_SCROLLBAR_SYNC_BL_PXL_COMP_EN, m_strDimingCfg.sync_bl_pxl_comp_en);

    // 2. IIR Parameters
    SET_CTRL_VAL(IDC_EDIT_IIR_STRG_DES, IDC_SCROLLBAR_IIR_STRG_DES, m_strDimingCfg.iir_strg_des);       // 0-255
    SET_CTRL_VAL(IDC_EDIT_IIR_STRG_ASC, IDC_SCROLLBAR_IIR_STRG_ASC, m_strDimingCfg.iir_strg_asc);       // 0-255
    SET_CTRL_VAL(IDC_EDIT_IIR_THR_DES, IDC_SCROLLBAR_IIR_THR_DES, m_strDimingCfg.iir_thr_des);          // 0-65535
    SET_CTRL_VAL(IDC_EDIT_IIR_THR_ASC, IDC_SCROLLBAR_IIR_THR_ASC, m_strDimingCfg.iir_thr_asc);          // 0-65535
    SET_CTRL_VAL(IDC_EDIT_IIR_LIMIT_DES, IDC_SCROLLBAR_IIR_LIMIT_DES, m_strDimingCfg.iir_limit_des);    // 0-65535
    SET_CTRL_VAL(IDC_EDIT_IIR_LIMIT_ASC, IDC_SCROLLBAR_IIR_LIMIT_ASC, m_strDimingCfg.iir_limit_asc);    // 0-65535

    // 3. Zone/Weight Parameters
    SET_CTRL_VAL(IDC_EDIT_ZWV_WEIGHT, IDC_SCROLLBAR_ZWV_WEIGHT, m_strDimingCfg.zwv_weight);             // 0-255
    SET_CTRL_VAL(IDC_EDIT_MID_PIXEL_PERCENT, IDC_SCROLLBAR_MID_PIXEL_PERCENT, m_strDimingCfg.mid_pixel_percent); // 0-255
    SET_CTRL_VAL(IDC_EDIT_TOP_PIXEL_PERCENT, IDC_SCROLLBAR_TOP_PIXEL_PERCENT, m_strDimingCfg.top_pixel_percent); // 0-255
    SET_CTRL_VAL(IDC_EDIT_BLACK_BAR_TOP_RANGE, IDC_SCROLLBAR_BLACK_BAR_TOP_RANGE, m_strDimingCfg.black_bar_top_range); // 0-255
    SET_CTRL_VAL(IDC_EDIT_BLACK_BAR_BOT_RANGE, IDC_SCROLLBAR_BLACK_BAR_BOT_RANGE, m_strDimingCfg.black_bar_bot_range); // 0-255
    SET_CTRL_VAL(IDC_EDIT_PURE_COLOR_CNT_THR_RATIO, IDC_SCROLLBAR_PURE_COLOR_CNT_THR_RATIO, m_strDimingCfg.pure_color_cnt_thr_ratio); // 0-255

    // 4. Dark Zone Thresholds
    SET_CTRL_VAL(IDC_EDIT_DARK_BIN_THRS, IDC_SCROLLBAR_DARK_BIN_THRS, m_strDimingCfg.dark_bin_thrs);           // 0-15
    SET_CTRL_VAL(IDC_EDIT_DARK_REQ_LEVEL_THRS, IDC_SCROLLBAR_DARK_REQ_LEVEL_THRS, m_strDimingCfg.dark_req_level_thrs); // 0-15

    // 5. IMF (Inverse Mapping Function) Parameters
    SET_CTRL_VAL(IDC_EDIT_IMF_CHIP_RATIO, IDC_SCROLLBAR_IMF_CHIP_RATIO, m_strDimingCfg.imf_chip_ratio);         // 0-255
    SET_CTRL_VAL(IDC_EDIT_IMF_DARK_WEIGHT, IDC_SCROLLBAR_IMF_DARK_WEIGHT, m_strDimingCfg.imf_dark_weight);     // 0-255
    SET_CTRL_VAL(IDC_EDIT_IMF_DOWN_SAMPLE_MODE, IDC_SCROLLBAR_IMF_DOWN_SAMPLE_MODE, m_strDimingCfg.imf_down_sample_mode); // 0-1
    SET_CTRL_VAL(IDC_EDIT_IMF_DARK_MAPPING_MODE, IDC_SCROLLBAR_IMF_DARK_MAPPING_MODE, m_strDimingCfg.imf_dark_mapping_mode); // 0-1
    SET_CTRL_VAL(IDC_EDIT_IMF_IIR_STRENGTH, IDC_SCROLLBAR_IMF_IIR_STRENGTH, m_strDimingCfg.imf_iir_strength);   // 0-7

    // 6. Global Gain & Declination
    SET_CTRL_VAL(IDC_EDIT_GLOBAL_GAIN_CORRECTION_EN, IDC_SCROLLBAR_GLOBAL_GAIN_CORRECTION_EN, m_strDimingCfg.global_gain_correction_en); // 0-1
    SET_CTRL_VAL(IDC_EDIT_DECLINATION_MODE, IDC_SCROLLBAR_DECLINATION_MODE, m_strDimingCfg.declination_mode);   // 0-1
    SET_CTRL_VAL(IDC_EDIT_GLOBAL_GAIN_LOCAL_LUMA_EN, IDC_SCROLLBAR_GLOBAL_GAIN_LOCAL_LUMA_EN, m_strDimingCfg.global_gain_local_luma_en); // 0-1
    SET_CTRL_VAL(IDC_EDIT_GLOBAL_PIXEL_COMP_BYPASS, IDC_SCROLLBAR_GLOBAL_PIXEL_COMP_BYPASS, m_strDimingCfg.global_pixel_comp_bypass); // 0-1
    SET_CTRL_VAL(IDC_EDIT_GLOBAL_GAIN_CLIP_CORRECT, IDC_SCROLLBAR_GLOBAL_GAIN_CLIP_CORRECT, m_strDimingCfg.global_gain_clip_correct); // 0-31
    SET_CTRL_VAL(IDC_EDIT_DECLINATION_DEPTH_HOR, IDC_SCROLLBAR_DECLINATION_DEPTH_HOR, m_strDimingCfg.declination_depth_hor); // 0-255
    SET_CTRL_VAL(IDC_EDIT_DECLINATION_DEPTH_VER, IDC_SCROLLBAR_DECLINATION_DEPTH_VER, m_strDimingCfg.declination_depth_ver); // 0-255

    // 7. Scene Change Detect
    SET_CTRL_VAL(IDC_EDIT_SC_DETECT_BB_DIFF_SHFT, IDC_SCROLLBAR_SC_DETECT_BB_DIFF_SHFT, m_strDimingCfg.sc_detect_bb_diff_shft); // 0-3
    SET_CTRL_VAL(IDC_EDIT_SC_DETECT_SEL, IDC_SCROLLBAR_SC_DETECT_SEL, m_strDimingCfg.sc_detect_sel);           // 0-3
    SET_CTRL_VAL(IDC_EDIT_SC_DETECT_FRAME_BL_DIFF_SUM_THR, IDC_SCROLLBAR_SC_DETECT_FRAME_BL_DIFF_SUM_THR, m_strDimingCfg.sc_detect_frame_bl_diff_sum_thr); // 0-1677215
    SET_CTRL_VAL(IDC_EDIT_SC_DETECT_BL_CORING, IDC_SCROLLBAR_SC_DETECT_BL_CORING, m_strDimingCfg.sc_detect_bl_coring); // 0-65535
    SET_CTRL_VAL(IDC_EDIT_SC_DETECT_HIST_THR, IDC_SCROLLBAR_SC_DETECT_HIST_THR, m_strDimingCfg.sc_detect_hist_thr); // 0-255
    // 注意：结构体中是 sc_detect_frame_hist_diff_sum_thr，Edit ID 是 IDC_EDIT_SC_DETECT_FRAME_HIST
    SET_CTRL_VAL(IDC_EDIT_SC_DETECT_FRAME_HIST, IDC_SCROLLBAR_SC_DETECT_FRAME_HIST, m_strDimingCfg.sc_detect_frame_hist_diff_sum_thr); // 0-255

    // 8. Halo & Brightness
    SET_CTRL_VAL(IDC_EDIT_HALO_PORT, IDC_SCROLLBAR_HALO_PORT, m_strDimingCfg.halo_port);                     // 0-255
    SET_CTRL_VAL(IDC_EDIT_MAX_BRIGHTNESS_RATIO, IDC_SCROLLBAR_MAX_BRIGHTNESS_RATIO, m_strDimingCfg.max_brightness_ratio); // 0-65535
    SET_CTRL_VAL(IDC_EDIT_MAX_BRIGHTNESS_CORING, IDC_SCROLLBAR_MAX_BRIGHTNESS_CORING, m_strDimingCfg.max_brightness_coring); // uint16_t

    // 9. Backlight Boost
    SET_CTRL_VAL(IDC_EDIT_BACKLIGHT_BOOST_STRENGTH, IDC_SCROLLBAR_BACKLIGHT_BOOST_STRENGTH, m_strDimingCfg.backlight_boost_strength); // 0-15
    SET_CTRL_VAL(IDC_EDIT_BACKLIGHT_BOOST_DARK_LVL, IDC_SCROLLBAR_BACKLIGHT_BOOST_DARK_LVL, m_strDimingCfg.backlight_boost_dark_lvl); // 0-15

    // 10. Pixel Compensation & SPI
    SET_CTRL_VAL(IDC_EDIT_PXL_COMP_GAIN_CTRL, IDC_SCROLLBAR_PXL_COMP_GAIN_CTRL, m_strDimingCfg.pxl_comp_gain_ctrl); // 0-255
    SET_CTRL_VAL(IDC_EDIT_CONTRAST_WEIGHT, IDC_SCROLLBAR_CONTRAST_WEIGHT, m_strDimingCfg.contrast_weight);     // 0-255
    SET_CTRL_VAL(IDC_EDIT_PXL_COMPEN_BYPASS, IDC_SCROLLBAR_PXL_COMPEN_BYPASS, m_strDimingCfg.pxl_compen_bypass); // 0-63
    SET_CTRL_VAL(IDC_EDIT_SPI_INTP_MODE, IDC_SCROLLBAR_SPI_INTP_MODE, m_strDimingCfg.spi_intp_mode);           // 0-1
    SET_CTRL_VAL(IDC_EDIT_SPI_GAIN_CTRL, IDC_SCROLLBAR_SPI_GAIN_CTRL, m_strDimingCfg.spi_gain_ctrl);           // 0-255

#undef SET_CTRL_VAL
}
BOOL CLocalDimingK6Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetScrollRange();
    UpdateValue();;
    m_comboBox.AddString("weak");
    m_comboBox.AddString("medium");
    m_comboBox.AddString("strong");
    m_comboBox.SetCurSel(0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}
// LocalDimingK6.cpp 或相应的对话框类实现文件中

void CLocalDimingK6Dlg::SetScrollRange()
{
    // 设置滚动条范围 (最小值和最大值)
    // 使用 CScrollBar 而不是 CSliderCtrl

    // 使能控制类 (0-1)
    CScrollBar* pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FILTER_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0); // 默认值
    }

    // 黑边范围 - 底部 (0-100)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_BAR_BOT_RANGE);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 100);
        pScrollBar->SetScrollPos(0);
    }

    // 反向映射函数使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_INVERSE_MAPPING_FUNCTOIN_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // 纯色计数阈值比率 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PURE_COLOR_CNT_THR_RATIO);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 暗区检测使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DARK_ZONE_DETECT_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // 暗区直方图阈值 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DARK_BIN_THRS);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(64);
    }

    // 场景变化检测使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCENE_CHANGE_DETECT_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // 暗区请求等级阈值 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DARK_REQ_LEVEL_THRS);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 去光晕使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEHALO_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // IMF芯片比率 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IMF_CHIP_RATIO);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 后处理使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_PROCESS_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // IMF暗区权重 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IMF_DARK_WEIGHT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 背光增强使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BACKLIGHT_BOOST_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // IMF下采样模式 (0-3)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IMF_DOWN_SAMPLE_MODE);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 3);
        pScrollBar->SetScrollPos(0);
    }

    // 同步背光像素补偿使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SYNC_BL_PXL_COMP_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // IMF暗区映射模式 (0-3)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IMF_DARK_MAPPING_MODE);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 3);
        pScrollBar->SetScrollPos(0);
    }

    // IIR强度下降 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IIR_STRG_DES);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // IMF IIR强度 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IMF_IIR_STRENGTH);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // IIR强度上升 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IIR_STRG_ASC);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 全局增益校正使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GLOBAL_GAIN_CORRECTION_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // IIR阈值下降 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IIR_THR_DES);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 倾斜模式 (0-3)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DECLINATION_MODE);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 3);
        pScrollBar->SetScrollPos(0);
    }

    // IIR阈值上升 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IIR_THR_ASC);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 场景检测黑边差位移位 (0-15)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SC_DETECT_BB_DIFF_SHFT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 15);
        pScrollBar->SetScrollPos(0);
    }

    // IIR限制下降 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IIR_LIMIT_DES);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 场景检测选择 (0-3)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SC_DETECT_SEL);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 3);
        pScrollBar->SetScrollPos(0);
    }

    // IIR限制上升 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IIR_LIMIT_ASC);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 全局增益局部亮度使能 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GLOBAL_GAIN_LOCAL_LUMA_EN);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // ZWV权重 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ZWV_WEIGHT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 中间像素百分比 (0-100)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_PIXEL_PERCENT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 100);
        pScrollBar->SetScrollPos(50);
    }

    // 全局像素补偿旁路 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GLOBAL_PIXEL_COMP_BYPASS);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // 顶部像素百分比 (0-100)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TOP_PIXEL_PERCENT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 100);
        pScrollBar->SetScrollPos(50);
    }

    // 场景检测帧背光差异和阈值 (0-65535)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SC_DETECT_FRAME_BL_DIFF_SUM_THR);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 65535);
        pScrollBar->SetScrollPos(0);
    }

    // 黑边范围 - 顶部 (0-100)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_BAR_TOP_RANGE);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 100);
        pScrollBar->SetScrollPos(0);
    }

    // 场景检测背光去相关 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SC_DETECT_BL_CORING);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 场景检测直方图阈值 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SC_DETECT_HIST_THR);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 场景检测帧直方图差异和阈值 (0-65535)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SC_DETECT_FRAME_HIST);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 65535);
        pScrollBar->SetScrollPos(0);
    }

    // 光晕端口 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HALO_PORT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 最大亮度去相关 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MAX_BRIGHTNESS_CORING);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 水平倾斜深度 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DECLINATION_DEPTH_HOR);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 最大亮度比率 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MAX_BRIGHTNESS_RATIO);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(255);
    }

    // 垂直倾斜深度 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DECLINATION_DEPTH_VER);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 全局增益剪辑校正 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GLOBAL_GAIN_CLIP_CORRECT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 背光增强强度 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BACKLIGHT_BOOST_STRENGTH);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 背光增强暗区等级 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BACKLIGHT_BOOST_DARK_LVL);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(64);
    }

    // 像素补偿增益控制 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PXL_COMP_GAIN_CTRL);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 对比度权重 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST_WEIGHT);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }

    // 像素补偿旁路 (0-1)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PXL_COMPEN_BYPASS);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 1);
        pScrollBar->SetScrollPos(0);
    }

    // SPI插值模式 (0-3)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPI_INTP_MODE);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 3);
        pScrollBar->SetScrollPos(0);
    }

    // SPI增益控制 (0-255)
    pScrollBar = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPI_GAIN_CTRL);
    if (pScrollBar) {
        pScrollBar->SetScrollRange(0, 255);
        pScrollBar->SetScrollPos(128);
    }
}
void CLocalDimingK6Dlg::GetUIData()
{
    // 辅助宏：从 ScrollBar 获取值并赋值给结构体成员
    // 假设 ScrollBar ID 为 IDC_SCROLLBAR_ + 后缀
    #define GET_SCROLL_VAL(scroll_id, struct_member) \
        do { \
            CScrollBar* pScroll = (CScrollBar*)GetDlgItem(scroll_id); \
            if (pScroll) { \
                struct_member = pScroll->GetScrollPos(); \
            } \
        } while (0)

    // 1. Enable Flags (0-1)
    GET_SCROLL_VAL(IDC_SCROLLBAR_FILTER_EN, m_strDimingCfg.temporal_filter_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_INVERSE_MAPPING_FUNCTOIN_EN, m_strDimingCfg.inverse_mapping_function_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_DARK_ZONE_DETECT_EN, m_strDimingCfg.dark_zone_detect_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SCENE_CHANGE_DETECT_EN, m_strDimingCfg.scene_change_detect_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_DEHALO_EN, m_strDimingCfg.dehalo_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_POST_PROCESS_EN, m_strDimingCfg.post_process_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_BACKLIGHT_BOOST_EN, m_strDimingCfg.backlight_boost_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SYNC_BL_PXL_COMP_EN, m_strDimingCfg.sync_bl_pxl_comp_en);

    // 2. IIR Parameters
    GET_SCROLL_VAL(IDC_SCROLLBAR_IIR_STRG_DES, m_strDimingCfg.iir_strg_des);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IIR_STRG_ASC, m_strDimingCfg.iir_strg_asc);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IIR_THR_DES, m_strDimingCfg.iir_thr_des);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IIR_THR_ASC, m_strDimingCfg.iir_thr_asc);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IIR_LIMIT_DES, m_strDimingCfg.iir_limit_des);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IIR_LIMIT_ASC, m_strDimingCfg.iir_limit_asc);

    // 3. Zone/Weight Parameters
    GET_SCROLL_VAL(IDC_SCROLLBAR_ZWV_WEIGHT, m_strDimingCfg.zwv_weight);
    GET_SCROLL_VAL(IDC_SCROLLBAR_MID_PIXEL_PERCENT, m_strDimingCfg.mid_pixel_percent);
    GET_SCROLL_VAL(IDC_SCROLLBAR_TOP_PIXEL_PERCENT, m_strDimingCfg.top_pixel_percent);
    GET_SCROLL_VAL(IDC_SCROLLBAR_BLACK_BAR_TOP_RANGE, m_strDimingCfg.black_bar_top_range);
    GET_SCROLL_VAL(IDC_SCROLLBAR_BLACK_BAR_BOT_RANGE, m_strDimingCfg.black_bar_bot_range);
    GET_SCROLL_VAL(IDC_SCROLLBAR_PURE_COLOR_CNT_THR_RATIO, m_strDimingCfg.pure_color_cnt_thr_ratio);

    // 4. Dark Zone Thresholds
    GET_SCROLL_VAL(IDC_SCROLLBAR_DARK_BIN_THRS, m_strDimingCfg.dark_bin_thrs);
    GET_SCROLL_VAL(IDC_SCROLLBAR_DARK_REQ_LEVEL_THRS, m_strDimingCfg.dark_req_level_thrs);

    // 5. IMF Parameters
    GET_SCROLL_VAL(IDC_SCROLLBAR_IMF_CHIP_RATIO, m_strDimingCfg.imf_chip_ratio);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IMF_DARK_WEIGHT, m_strDimingCfg.imf_dark_weight);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IMF_DOWN_SAMPLE_MODE, m_strDimingCfg.imf_down_sample_mode);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IMF_DARK_MAPPING_MODE, m_strDimingCfg.imf_dark_mapping_mode);
    GET_SCROLL_VAL(IDC_SCROLLBAR_IMF_IIR_STRENGTH, m_strDimingCfg.imf_iir_strength);

    // 6. Global Gain & Declination
    GET_SCROLL_VAL(IDC_SCROLLBAR_GLOBAL_GAIN_CORRECTION_EN, m_strDimingCfg.global_gain_correction_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_DECLINATION_MODE, m_strDimingCfg.declination_mode);
    GET_SCROLL_VAL(IDC_SCROLLBAR_GLOBAL_GAIN_LOCAL_LUMA_EN, m_strDimingCfg.global_gain_local_luma_en);
    GET_SCROLL_VAL(IDC_SCROLLBAR_GLOBAL_PIXEL_COMP_BYPASS, m_strDimingCfg.global_pixel_comp_bypass);
    GET_SCROLL_VAL(IDC_SCROLLBAR_GLOBAL_GAIN_CLIP_CORRECT, m_strDimingCfg.global_gain_clip_correct);
    GET_SCROLL_VAL(IDC_SCROLLBAR_DECLINATION_DEPTH_HOR, m_strDimingCfg.declination_depth_hor);
    GET_SCROLL_VAL(IDC_SCROLLBAR_DECLINATION_DEPTH_VER, m_strDimingCfg.declination_depth_ver);

    // 7. Scene Change Detect
    GET_SCROLL_VAL(IDC_SCROLLBAR_SC_DETECT_BB_DIFF_SHFT, m_strDimingCfg.sc_detect_bb_diff_shft);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SC_DETECT_SEL, m_strDimingCfg.sc_detect_sel);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SC_DETECT_FRAME_BL_DIFF_SUM_THR, m_strDimingCfg.sc_detect_frame_bl_diff_sum_thr);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SC_DETECT_BL_CORING, m_strDimingCfg.sc_detect_bl_coring);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SC_DETECT_HIST_THR, m_strDimingCfg.sc_detect_hist_thr);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SC_DETECT_FRAME_HIST, m_strDimingCfg.sc_detect_frame_hist_diff_sum_thr);

    // 8. Halo & Brightness
    GET_SCROLL_VAL(IDC_SCROLLBAR_HALO_PORT, m_strDimingCfg.halo_port);
    GET_SCROLL_VAL(IDC_SCROLLBAR_MAX_BRIGHTNESS_RATIO, m_strDimingCfg.max_brightness_ratio);
    GET_SCROLL_VAL(IDC_SCROLLBAR_MAX_BRIGHTNESS_CORING, m_strDimingCfg.max_brightness_coring);

    // 9. Backlight Boost
    GET_SCROLL_VAL(IDC_SCROLLBAR_BACKLIGHT_BOOST_STRENGTH, m_strDimingCfg.backlight_boost_strength);
    GET_SCROLL_VAL(IDC_SCROLLBAR_BACKLIGHT_BOOST_DARK_LVL, m_strDimingCfg.backlight_boost_dark_lvl);

    // 10. Pixel Compensation & SPI
    GET_SCROLL_VAL(IDC_SCROLLBAR_PXL_COMP_GAIN_CTRL, m_strDimingCfg.pxl_comp_gain_ctrl);
    GET_SCROLL_VAL(IDC_SCROLLBAR_CONTRAST_WEIGHT, m_strDimingCfg.contrast_weight);
    GET_SCROLL_VAL(IDC_SCROLLBAR_PXL_COMPEN_BYPASS, m_strDimingCfg.pxl_compen_bypass);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SPI_INTP_MODE, m_strDimingCfg.spi_intp_mode);
    GET_SCROLL_VAL(IDC_SCROLLBAR_SPI_GAIN_CTRL, m_strDimingCfg.spi_gain_ctrl);

    #undef GET_SCROLL_VAL
}

void CLocalDimingK6Dlg::OnCbnSelchangeComboLdLevel()
{
    // TODO: 在此添加控件通知处理程序代码
    switch (m_comboBox.GetCurSel())
    {
    case 0:
        ParseParameters(m_configXmlData.wk, &m_strDimingCfg);
        break;
    case 1:
        ParseParameters(m_configXmlData.md, &m_strDimingCfg);
        break;
    case 2:
        ParseParameters(m_configXmlData.st, &m_strDimingCfg);
        break;
    default:
        ParseParameters(m_configXmlData.wk, &m_strDimingCfg);
        break;
    }
    UpdateValue();
}
