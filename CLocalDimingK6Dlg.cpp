// CLocalDimingK6Dlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "pugixml.hpp"
#include "CLocalDimingK6Dlg.h"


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

}

CLocalDimingK6Dlg::~CLocalDimingK6Dlg()
{
}

void CLocalDimingK6Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CLocalDimingK6Dlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CLocalDimingK6Dlg::OnBnClickedBtnGetValue)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CLocalDimingK6Dlg::OnBnClickedBtnSetValue)
	ON_BN_CLICKED(IDC_BTN_LD_ExportValue, &CLocalDimingK6Dlg::OnBnClickedBtnLdExportvalue)
	ON_BN_CLICKED(IDC_BTN_LD_ImportValue, &CLocalDimingK6Dlg::OnBnClickedBtnLdImportvalue)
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


void CLocalDimingK6Dlg::OnBnClickedBtnLdImportvalue()
{
	// TODO: 在此添加控件通知处理程序代码
}
