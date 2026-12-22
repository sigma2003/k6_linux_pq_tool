// CDebugInfoDlg.cpp: 实现文件
//

#include "Stdafx.h"
#include "ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CDebugInfoDlg.h"


// CDebugInfoDlg 对话框
char* pOnStr[] = { "Disable","Enable","UNKNOWN" };
char* pYNStr[] = { "NO","YES","UNKNOWN" };
char* pInputFormatStr[] = { "MPEG","DTV","HDMI" ,"DVI" };
char* pHDRTypeStr[] = { "OFF","Dolby","HDR10" ,"HDR10+","","HDR PQ10","HDR HLG" };
char* pYuvMatrixStr[] = { "601","709","UNKNOWN" };
char* pMMCEncodeStr[] = { "10-8-8bit","10-10-10bit","UNKNOWN" };
char* pMMCFormatStr[] = { "420","422","444" };
char* pAiPqMode[] = { "bluesky","sunrise","snow","night","firework","greenplant","flower","food","building","animal","text","cartoon","people" };
IMPLEMENT_DYNAMIC(CDebugInfoDlg, CDialog)
extern CFrmConnect* g_CFrmConnect;
CDebugInfoDlg::CDebugInfoDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DEBUG_INFO, pParent)
{
	m_pDebugInfo = (Debug_Info*)malloc(sizeof(Debug_Info));
	memset(m_pDebugInfo, 0, sizeof(Debug_Info));
	memset(&bufinfo, 0, sizeof(DUT_INFO));

}

CDebugInfoDlg::~CDebugInfoDlg()
{
	free(m_pDebugInfo);
}

void CDebugInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDebugInfoDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_GET_DEBUG_INFO, &CDebugInfoDlg::OnBnClickedButtonGetDebugInfo)
END_MESSAGE_MAP()
CString CDebugInfoDlg::GetSwitchString(int on)
{
	switch (on)
	{
	case 0:
		return "RGB";
	case 3:
		return "YUV422";
	case 4:
		return "YUV444";
	case 16:
		return "YUV420";
	default:
		break;
	}
}
template <size_t N>
static const char* LookupStr(char* const (&table)[N], unsigned int index)
{
	return index < N ? table[index] : "Unknown";
}

void CDebugInfoDlg::SetDlgItemInfo()
{
	CString strAdiInfo;
	strAdiInfo.Format("ModeName : %s\nChipName:%s\nProjectID:%s", bufinfo.szModelName, bufinfo.szChipName, bufinfo.szProjectId);
	SetDlgItemText(IDC_STATIC_TV_DUT_INFO, strAdiInfo);

	strAdiInfo.Format("Input Source=%s \nColor Format=%s\nInput Size=H %d * V %d\nCapture Size=H %d V %d\nInterlace = %s\nInput Frame Rate = %d\nOverscan =H%d V%d\n",
		LookupStr(pInputFormatStr, m_pDebugInfo->source_type), GetSwitchString(m_pDebugInfo->intput_format),
		m_pDebugInfo->input_h_size, m_pDebugInfo->input_v_size,
		m_pDebugInfo->capture_h_size, m_pDebugInfo->capture_v_size,
		LookupStr(pYNStr, m_pDebugInfo->interlace_mode), m_pDebugInfo->frame_rate, m_pDebugInfo->overscan_h_left, m_pDebugInfo->overscan_h_right);
	SetDlgItemText(IDC_STATIC_ADI_DEBUG_INFO, strAdiInfo);

	strAdiInfo.Format("HDR TYPE =%s \nTone Mapping =%s\n",
		LookupStr(pHDRTypeStr, m_pDebugInfo->hdr_type), LookupStr(pYNStr, m_pDebugInfo->hdr_tm_en));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_HDR, strAdiInfo);

	strAdiInfo.Format("pre-scaling : H= %d(Down)\npost-scaling : 4wayH= %d(No) + V= %d(Down)\n422 = %s\n444->422 internal = %s\n422->444 internal = %s",
		m_pDebugInfo->slr_pre_h_factor, m_pDebugInfo->slr_post_h_factor, m_pDebugInfo->slr_post_v_factor,
		LookupStr(pOnStr, m_pDebugInfo->slr_422_en), LookupStr(pOnStr, m_pDebugInfo->slr_444_422_int), LookupStr(pOnStr, m_pDebugInfo->slr_422_444_int));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_SLR, strAdiInfo);

	strAdiInfo.Format("Histogram EQ Window Size : %d x %d\nHistogram EQ: %s\nDynamic Contrast: %s\nHistogram EQ Chroma: %s\n",
		m_pDebugInfo->hist_win_v_size, m_pDebugInfo->hist_win_h_size,
		LookupStr(pOnStr, m_pDebugInfo->hist_en), LookupStr(pOnStr, m_pDebugInfo->dynamic_contrast), LookupStr(pOnStr, m_pDebugInfo->hist_chroma_en));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_DCR, strAdiInfo);

	strAdiInfo.Format("ai_ratio=%d\npost_bicu_h_ratio= %d\npost_bicu_v_ratio= %d\n",
		m_pDebugInfo->ai_ratio, m_pDebugInfo->post_bicu_h_ratio, m_pDebugInfo->post_bicu_v_ratio);
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_AISR, strAdiInfo);

	CString matrixStr;
	CString line[3];
	for (int i = 0; i < 3; i++)
	{
		line[i].Format("%d,%d,%d,%d", m_pDebugInfo->csc_value[0 + i * 4], m_pDebugInfo->csc_value[1 + i * 4], m_pDebugInfo->csc_value[2 + i * 4], m_pDebugInfo->csc_value[3 + i * 4]);
	}
	matrixStr.Format("{\n%s\n%s\n%s\n}", (LPCTSTR)line[0], (LPCTSTR)line[1], (LPCTSTR)line[2]);
	strAdiInfo.Format("Bypass= %s\nYPP Register= %s\nYUV->RGB Matrix= %s\nMatrix = %s\n",
		LookupStr(pOnStr, m_pDebugInfo->matrix_bypass), LookupStr(pYNStr, m_pDebugInfo->dpy_ypp_en),
		LookupStr(pYuvMatrixStr, m_pDebugInfo->yuv2rgb_matrix), (LPCTSTR)matrixStr);
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_MATRIX, strAdiInfo);

	strAdiInfo.Format("Encode= %s\nColor Format= %s \nWindow Size= H %d x V %d\n",
		LookupStr(pMMCEncodeStr, m_pDebugInfo->mmc_encode), LookupStr(pMMCFormatStr, m_pDebugInfo->mmc_format),
		m_pDebugInfo->mmc_pre_h, m_pDebugInfo->mmc_pre_v);
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_MMC, strAdiInfo);

	strAdiInfo.Format("Slr Fetch Size= H %d x V %d\nDisplay Size= H %d x V %d\nPanel Size= H %d x V %d\nOutput Frame Rate= %d\nFrame Lock: %s(Lock NG)\nFrame Lock Rate: %d (8 lines)\nUV Coring: %s\n",
		m_pDebugInfo->dpy_slr_fetch_h_size, m_pDebugInfo->dpy_slr_fetch_v_size, m_pDebugInfo->dpy_h_size, m_pDebugInfo->dpy_v_size,
		m_pDebugInfo->dpy_panel_h_size, m_pDebugInfo->dpy_panel_v_size, m_pDebugInfo->dpy_output_freq, LookupStr(pOnStr, m_pDebugInfo->dpy_frame_lock),
		m_pDebugInfo->dpy_frame_lock_rate, LookupStr(pOnStr, m_pDebugInfo->uv_coring_en));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_DPY, strAdiInfo);

	strAdiInfo.Format("(Gain Bit : %d, Bias Bit : 8)\nContrast= %d\nBrightness= %d\nColor= %d\nTint= %d\nRGB Gain: R=%d G=%d B=%d\nRGB Offset: R=%d G=%d B=%d\n",
		m_pDebugInfo->gain_bit, m_pDebugInfo->contrast, m_pDebugInfo->brightness, m_pDebugInfo->color, m_pDebugInfo->tint,
		m_pDebugInfo->r_gain, m_pDebugInfo->g_gain, m_pDebugInfo->b_gain,
		m_pDebugInfo->r_bias, m_pDebugInfo->g_bias, m_pDebugInfo->b_bias);
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_RANGE, strAdiInfo);

	strAdiInfo.Format("422 Blending(121)= %s\nDither= %s, temporal = %s\nRGB2YCbCr= %s\n",
		LookupStr(pOnStr, m_pDebugInfo->gfx_422_en), LookupStr(pOnStr, m_pDebugInfo->gfx_dither),
		LookupStr(pOnStr, m_pDebugInfo->gfx_dither_temp), LookupStr(pYNStr, m_pDebugInfo->gfx_rgb2yuv));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_GFX, strAdiInfo);

	strAdiInfo.Format("Temporal NR: Luma= %s, Chroma= %s\nSpatial NR: Horizontal= %s\nVertical= %s\nSigmaNR: %s\nBlock NR: %s\nMosquito NR: %s\n",
		LookupStr(pOnStr, m_pDebugInfo->tnr_luma_en), LookupStr(pOnStr, m_pDebugInfo->tnr_chroma_en), LookupStr(pOnStr, m_pDebugInfo->snr_h_en),
		LookupStr(pOnStr, m_pDebugInfo->snr_v_en), LookupStr(pOnStr, m_pDebugInfo->sigmanr_en),
		LookupStr(pOnStr, m_pDebugInfo->dbk_en), LookupStr(pOnStr, m_pDebugInfo->mnr_en));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_NR, strAdiInfo);

	strAdiInfo.Format("AIPQ = %s\nmode = %s\n",
		LookupStr(pYNStr, m_pDebugInfo->aipq_scene), LookupStr(pAiPqMode, m_pDebugInfo->aipq_mode));
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_AIPQ, strAdiInfo);

	strAdiInfo.Format("%d Bit Gamma Table: %s\n 12Bit->12Bit 2D Dithering=%d\n",
		m_pDebugInfo->gain_bit, LookupStr(pOnStr, m_pDebugInfo->gamma_en), m_pDebugInfo->diter_bits);
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_GAMMA, strAdiInfo);

	strAdiInfo.Format("MEMC =%s\n",
		pYNStr[m_pDebugInfo->memc_level > 0 ? 1 : 0]);
	SetDlgItemText(IDC_STATIC_DEBUG_INFO_MEMC, strAdiInfo);
}
// CDebugInfoDlg 消息处理程序


BOOL CDebugInfoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetDlgItemInfo();
	// TODO:  在此添加额外的初始化
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void CDebugInfoDlg::OnBnClickedButtonGetDebugInfo()
{
	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Please connect TV!");
		return;
	}

	INT nRet = g_CFrmConnect->ReadTuningModule(E_HDR_DEBUG_INFO, BSL_CMD_READ_TUNING_MODULE, m_pDebugInfo, sizeof(Debug_Info));

	CString debugStr;
	//debugStr.Format("Read Debug info data:%d ,Debug_Info:%d", nRet, sizeof(Debug_Info));
	//AfxMessageBox(debugStr);
	if (nRet != sizeof(Debug_Info))
	{
		AfxMessageBox("Read Debug info Failed!");
		return;
	}

	nRet = g_FrmConnect.GetDutInfo(&bufinfo);
	if (!nRet )
	{
		AfxMessageBox("Read Dut info Failed!");
		return;
	}
	AfxMessageBox("Read Debug info sucess!");
	SetDlgItemInfo();

}
