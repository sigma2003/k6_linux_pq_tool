// 3DLUT/C3DLutSubPageLoopHsvTuning.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageLoopHsvTuning.h"
#include "../Log/AppLogger.h"


#define DEBUG_WITHOUT_K6 FALSE

// 自定义消息
#define WM_APP_THREAD_PROGRESS  (WM_APP + 100)
#define WM_APP_THREAD_DONE      (WM_APP + 101)
#define WM_APP_THREAD_STOP      (WM_APP + 102)

extern CFrmConnect* g_CFrmConnect;

// C3DLutSubPageLoopHsvTuning 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageLoopHsvTuning, CDialogEx)

C3DLutSubPageLoopHsvTuning::C3DLutSubPageLoopHsvTuning(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_LOOP_HSV_TUNING, pParent)
{
}

C3DLutSubPageLoopHsvTuning::~C3DLutSubPageLoopHsvTuning()
{
}

void C3DLutSubPageLoopHsvTuning::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageLoopHsvTuning, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_RUN, &C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningHueRun)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_RESET, &C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningHueReset)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE, &C3DLutSubPageLoopHsvTuning::OnSelchangeCombo3dlutSubpageLoopHsvTuningHue)

	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_RUN, &C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningSatRun)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_RESET, &C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningSatReset)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT, &C3DLutSubPageLoopHsvTuning::OnSelchangeCombo3dlutSubpageLoopHsvTuningSat)

	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_RUN, &C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningLumaRun)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_RESET, &C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningLumaReset)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA, &C3DLutSubPageLoopHsvTuning::OnSelchangeCombo3dlutSubpageLoopHsvTuningLuma)

	ON_WM_HSCROLL()

	ON_MESSAGE(WM_APP_THREAD_PROGRESS, &C3DLutSubPageLoopHsvTuning::OnThreadProgress)
	ON_MESSAGE(WM_APP_THREAD_DONE, &C3DLutSubPageLoopHsvTuning::OnThreadDone)
	ON_MESSAGE(WM_APP_THREAD_STOP, &C3DLutSubPageLoopHsvTuning::OnThreadStop)

	ON_WM_DESTROY()
END_MESSAGE_MAP()


// C3DLutSubPageLoopHsvTuning 消息处理程序

BOOL C3DLutSubPageLoopHsvTuning::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	BOOL enableControl = g_CFrmConnect->m_bTvConnect;

	// DEBUG
	if (DEBUG_WITHOUT_K6) {
		enableControl = TRUE;
	}

	for (int i = 0; i < _countof(m_nControlIds); i++) {
		// 编辑框
		GetDlgItem(m_nControlIds[i].editStartId)->EnableWindow(enableControl);
		SetDlgItemInt(m_nControlIds[i].editStartId, m_nControlIds[i].minEditId);

		// 滑动条
		GetDlgItem(m_nControlIds[i].slider)->EnableWindow(enableControl);
		m_nControlIds[i].currentSliderPos = -1;
		CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(m_nControlIds[i].slider));
		pSlider->SetRange(m_nControlIds[i].minEditId - 1, m_nControlIds[i].maxEditId); // -1是一种状态
		pSlider->SetPageSize(1);
		pSlider->SetLineSize(1); // 方向键
		pSlider->SetPos(m_nControlIds[i].currentSliderPos);

		// 编辑框
		GetDlgItem(m_nControlIds[i].editEndId)->EnableWindow(enableControl);
		SetDlgItemInt(m_nControlIds[i].editEndId, m_nControlIds[i].maxEditId);

		// 下拉框
		GetDlgItem(m_nControlIds[i].combobox)->EnableWindow(enableControl);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(FALSE);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(FALSE);
		SetDlgItemText(m_nControlIds[i].staticCurIdxVal, _T("-1"));

		// 按钮
		GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(enableControl);
		SetDlgItemText(m_nControlIds[i].btnRun, _T("Run"));

		// 按钮
		GetDlgItem(m_nControlIds[i].btnReset)->EnableWindow(enableControl);

		// 线程相关
		m_threadWorkSpaces[i].workingState = static_cast<C3DLutSubPageLoopHsvTuningNS::WorkingState>(i);
		m_threadWorkSpaces[i].pWorkerThread = nullptr;
		m_threadWorkSpaces[i].hWnd = this->GetSafeHwnd();
		SetThreadLoopIndex(C3DLutSubPageLoopHsvTuningNS::WorkingState(i), false, -1);
	}

	if (g_CFrmConnect->m_bTvConnect)
	{
		LOG_INFO(_T("OpenBin Begin"));
		g_CFrmConnect->OpenBin(&m_loopLutData, E_LOOPN6PROHSVTUNING);
		LOG_INFO(_T("OpenBin End"));

		InitLutData();
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningHueRun()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!DEBUG_WITHOUT_K6) {
		if (!g_CFrmConnect->m_bTvConnect)
		{
			AfxMessageBox(_T("Please Connect Device!"), MB_ICONERROR);
			return;
		}
	}

	LOG_INFO(_T("Click Hue Run Button"));
	RunLoopCali(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE);
}

void C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningHueReset()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!DEBUG_WITHOUT_K6) {
		if (!g_CFrmConnect->m_bTvConnect)
		{
			AfxMessageBox(_T("Please Connect Device!"), MB_ICONERROR);
			return;
		}
	}

	LOG_INFO(_T("Click Hue Reset Button"));

	// 清理线程资源
	StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE);
	// 重置界面值
	ResetBypass(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE);
	// 重置按钮
	ResetWorkerState(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE);
}

void C3DLutSubPageLoopHsvTuning::OnSelchangeCombo3dlutSubpageLoopHsvTuningHue()
{
	// TODO: 在此添加控件通知处理程序代码

	LOG_INFO(_T("Click Hue ComboBox"));
	SetComboChange(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE);
}

void C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningSatRun()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!DEBUG_WITHOUT_K6) {
		if (!g_CFrmConnect->m_bTvConnect)
		{
			AfxMessageBox(_T("Please Connect Device!"), MB_ICONERROR);
			return;
		}
	}

	LOG_INFO(_T("Click SatBin Run Button"));
	RunLoopCali(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT);
}

void C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningSatReset()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!DEBUG_WITHOUT_K6) {
		if (!g_CFrmConnect->m_bTvConnect)
		{
			AfxMessageBox(_T("Please Connect Device!"), MB_ICONERROR);
			return;
		}
	}

	LOG_INFO(_T("Click Hue Reset Button"));

	// 清理线程资源
	StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT);
	// 重置界面值
	ResetBypass(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT);
	// 重置按钮
	ResetWorkerState(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT);
}

void C3DLutSubPageLoopHsvTuning::OnSelchangeCombo3dlutSubpageLoopHsvTuningSat()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click SatBin ComboBox"));

	SetComboChange(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT);
}

void C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningLumaRun()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!DEBUG_WITHOUT_K6) {
		if (!g_CFrmConnect->m_bTvConnect)
		{
			AfxMessageBox(_T("Please Connect Device!"), MB_ICONERROR);
			return;
		}
	}

	LOG_INFO(_T("Click Luma Run Button"));

	RunLoopCali(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA);
}

void C3DLutSubPageLoopHsvTuning::OnClickedButton3dlutSubpageLoopHsvTuningLumaReset()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!DEBUG_WITHOUT_K6) {
		if (!g_CFrmConnect->m_bTvConnect)
		{
			AfxMessageBox(_T("Please Connect Device!"), MB_ICONERROR);
			return;
		}
	}

	LOG_INFO(_T("Click Luma Rest Button"));

	// 清理线程资源
	StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA);
	// 重置界面值
	ResetBypass(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA);
	// 重置按钮
	ResetWorkerState(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA);
}

void C3DLutSubPageLoopHsvTuning::OnSelchangeCombo3dlutSubpageLoopHsvTuningLuma()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Luma ComboBox"));

	SetComboChange(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA);
}

void C3DLutSubPageLoopHsvTuning::SetDataLutTable(Dpy3DLutData* pDpy3DLutData)
{
	m_pDpy3DLutData = pDpy3DLutData;
}

void C3DLutSubPageLoopHsvTuning::InitLutData()
{
	if (m_pDpy3DLutData == nullptr) 
	{
		LOG_ERROR(_T("InitLutData error. m_pDpy3DLutData is NULL!"));
		return;
	}

	Dpy3DLut* pDpy3DLutArr[] = { m_pDpy3DLutData->lut0 ,
			m_pDpy3DLutData->lut1,
			m_pDpy3DLutData->lut2 ,
			m_pDpy3DLutData->lut3 ,
			m_pDpy3DLutData->lut4 ,
			m_pDpy3DLutData->lut5 ,
			m_pDpy3DLutData->lut6 ,
			m_pDpy3DLutData->lut7
	};

	size_t nDpy3DLutArr[] = { _countof(m_pDpy3DLutData->lut0),
		_countof(m_pDpy3DLutData->lut1),
		_countof(m_pDpy3DLutData->lut2),
		_countof(m_pDpy3DLutData->lut3),
		_countof(m_pDpy3DLutData->lut4),
		_countof(m_pDpy3DLutData->lut5),
		_countof(m_pDpy3DLutData->lut6),
		_countof(m_pDpy3DLutData->lut7)
	};

	for (int k = 0; k < 8; k++)
	{
		for (int j = 0; j < 729; j++)
		{
			if (j >= nDpy3DLutArr[k])
			{
				// K6 Lut Table数组长度不同，最大是729
				m_loopLutData.LoopData[0].lut3ds[k].r[j] = 0;
				m_loopLutData.LoopData[0].lut3ds[k].g[j] = 0;
				m_loopLutData.LoopData[0].lut3ds[k].b[j] = 0;
				continue;
			}

			// 使用右侧lut table数据初始化
			m_loopLutData.LoopData[0].lut3ds[k].r[j] = pDpy3DLutArr[k][j].r;
			m_loopLutData.LoopData[0].lut3ds[k].g[j] = pDpy3DLutArr[k][j].g;
			m_loopLutData.LoopData[0].lut3ds[k].b[j] = pDpy3DLutArr[k][j].b;
		}
	}
}

void C3DLutSubPageLoopHsvTuning::RunLoopCali(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::LoopHsvTuningControlId controlIds = m_nControlIds[workingState];

	BOOL bSuccess = FALSE;
	int startId = (int)GetDlgItemInt(controlIds.editStartId, &bSuccess, TRUE);
	if (!bSuccess) {
		AfxMessageBox(_T("occur RunLoopCali Exception! Start Index should be number."), MB_ICONERROR);
		return;
	}

	bSuccess = FALSE;
	int endId = (int)GetDlgItemInt(controlIds.editEndId, &bSuccess, TRUE);
	if (!bSuccess) {
		AfxMessageBox(_T("occur RunLoopCali Exception! End Index should be number."), MB_ICONERROR);
		return;
	}

	if (startId < controlIds.minEditId || endId > controlIds.maxEditId)
	{
		CString msg;
		msg.Format(_T("occur RunLoopCali Exception! Loop in range [%d,%d]!."), controlIds.minEditId, controlIds.maxEditId);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}

	if (startId > endId)
	{
		AfxMessageBox(_T("occur RunLoopCali Exception! Start Index should less than End Index."), MB_ICONERROR);
		return;
	}

	for (int i = 0; i < _countof(m_nControlIds); i++)
	{
		GetDlgItem(m_nControlIds[i].editStartId)->EnableWindow(FALSE);
		GetDlgItem(m_nControlIds[i].slider)->EnableWindow(FALSE);
		GetDlgItem(m_nControlIds[i].editEndId)->EnableWindow(FALSE);
		GetDlgItem(m_nControlIds[i].combobox)->EnableWindow(FALSE);

		if (i != workingState)
		{
			GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(FALSE);
		}
		GetDlgItem(m_nControlIds[i].btnReset)->EnableWindow(FALSE);
	}

	OnMeasureLoopData(workingState);
}

void C3DLutSubPageLoopHsvTuning::ClearVector(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	switch (workingState)
	{
	case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
		m_vectorHueLutData.clear();
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
		m_vectorSatLutData.clear();
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
		m_vectorLumaLutData.clear();
		break;
	default:
		break;
	}
}

void C3DLutSubPageLoopHsvTuning::OnMeasureLoopData(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	switch (pThreadWorkSpace->threadState)
	{
	case C3DLutSubPageLoopHsvTuningNS::THREAD_IDEL:
	case C3DLutSubPageLoopHsvTuningNS::THREAD_DONE:
		SetControlsForStartThread(workingState);
		StartWorkerThread(workingState);
		break;
	case C3DLutSubPageLoopHsvTuningNS::THREAD_RUNNING:
		// SetControlsForPauseThread(workingState);
		PauseWorkerThread(workingState);
		break;
	case C3DLutSubPageLoopHsvTuningNS::THREAD_PAUSED:
		SetControlsForResumeThread(workingState);
		ResumeWorkerThread(workingState);
		break;
	default:
		break;
	}
}

void C3DLutSubPageLoopHsvTuning::SetComboChange(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	CComboBox* pCombo = ((CComboBox*)GetDlgItem(m_nControlIds[workingState].combobox));
	int comboIndex = pCombo->GetCurSel(); // 索引对应m_vectorXXX下标

	CString comboItemText;
	pCombo->GetLBText(comboIndex, comboItemText);
	int comboItemInt = _ttoi(comboItemText); // 给用户看的

	CString logMsg;
	logMsg.Format(_T("SetComboChange, workingState:%d, comboItemInt:%d"), workingState, comboItemInt);
	LOG_INFO(logMsg);

	BOOL nRet = 0;
	if (workingState == C3DLutSubPageLoopHsvTuningNS::LOOP_HUE)
	{
		if (comboIndex >= m_vectorHueLutData.size())
		{
			CString logMsg;
			logMsg.Format(_T("Vector Hue out of boundary, index:%d, size:%d"), comboIndex, m_vectorHueLutData.size());
			LOG_ERROR(logMsg);
		}
		else
		{
			nRet = WriteData(m_vectorHueLutData[comboIndex]);
		}
	}
	else if (workingState == C3DLutSubPageLoopHsvTuningNS::LOOP_SAT)
	{
		if (comboIndex >= m_vectorSatLutData.size())
		{
			CString logMsg;
			logMsg.Format(_T("Vector SatBin out of boundary, index:%d, size:%d"), comboIndex, m_vectorSatLutData.size());
			LOG_ERROR(logMsg);
		}
		else
		{
			nRet = WriteData(m_vectorSatLutData[comboIndex]);
		}
	}
	else if (workingState == C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA)
	{
		if (comboIndex >= m_vectorLumaLutData.size())
		{
			CString logMsg;
			logMsg.Format(_T("Vector Luma out of boundary, index:%d, size:%d"), comboIndex, m_vectorLumaLutData.size());
			LOG_ERROR(logMsg);
		}
		else
		{
			nRet = WriteData(m_vectorLumaLutData[comboIndex]);
		}
	}
	else
	{
		// 不存在该场景
		LOG_ERROR(_T("workingState not Found!"));
		return;
	}

	if (nRet == 1)
	{
		LOG_INFO(_T("WriteData Succeeded!"));
	}
	else
	{
		LOG_INFO(_T("WriteData Failed!"));
	}

	// 滑动条
	m_nControlIds[workingState].currentSliderPos = comboItemInt;
	CSliderCtrl* pSlider = (CSliderCtrl*)GetDlgItem(m_nControlIds[workingState].slider);
	pSlider->SetPos(comboItemInt);

	// 标签
	GetDlgItem(m_nControlIds[workingState].staticCurIdxName)->ShowWindow(SW_SHOW);

	// 标签
	GetDlgItem(m_nControlIds[workingState].staticCurIdxVal)->ShowWindow(SW_SHOW);
	SetDlgItemText(m_nControlIds[workingState].staticCurIdxVal, comboItemText);
}

BOOL C3DLutSubPageLoopHsvTuning::WriteData(LoopData3DLut8 data)
{
	//if (DEBUG_WITHOUT_K6) {
	//	Sleep(500);
	//	return TRUE;
	//}

	Dpy3DLutData param;

	Dpy3DLut* pDpy3DLutArr[] = { param.lut0 ,
			param.lut1,
			param.lut2 ,
			param.lut3 ,
			param.lut4 ,
			param.lut5 ,
			param.lut6 ,
			param.lut7
	};

	size_t nDpy3DLutArr[] = { _countof(param.lut0),
		_countof(param.lut1),
		_countof(param.lut2),
		_countof(param.lut3),
		_countof(param.lut4),
		_countof(param.lut5),
		_countof(param.lut6),
		_countof(param.lut7)
	};

	for (int k = 0; k < 8; k++)
	{
		for (int j = 0; j < 729; j++)
		{
			if (j >= nDpy3DLutArr[k])
			{
				break;
			}

			pDpy3DLutArr[k][j].r = data.lut3ds[k].r[j];
			pDpy3DLutArr[k][j].g = data.lut3ds[k].g[j];
			pDpy3DLutArr[k][j].b = data.lut3ds[k].b[j];
		}
	}

	CString logMsg = _T("WriteData(");
	for (int k = 0; k < 1; k++)
	{
		for (int j = 0; j < 10; j++)
		{
			if (j >= nDpy3DLutArr[k])
			{
				break;
			}

			CString logItem;
			logItem.Format(_T("[%d][%d]=(%d,%d,%d),"), k, j, pDpy3DLutArr[k][j].r, pDpy3DLutArr[k][j].g, pDpy3DLutArr[k][j].b);

			logMsg += logItem;
		}
	}
	logMsg += _T("...)");
	LOG_INFO(logMsg);

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DPY_3D_LUT,
		BSL_CMD_WRITE_TUNING_MODULE,
		&param,
		sizeof(Dpy3DLutData));

	return bRet;
}

void C3DLutSubPageLoopHsvTuning::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (pScrollBar == nullptr) {
		CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
		return;
	}

	UINT nID = pScrollBar->GetDlgCtrlID();
	if (nID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_HUE].slider)
	{
		CSliderCtrl* pSlider = (CSliderCtrl*)GetDlgItem(nID);
		int nPos = pSlider->GetPos();

		if (m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_HUE].currentSliderPos != nPos)
		{
			LOG_INFO(_T("Click Hue Slider"));
			SetSlider(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE, nPos);
		}
	}
	else if (nID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_SAT].slider)
	{
		CSliderCtrl* pSlider = (CSliderCtrl*)GetDlgItem(nID);
		int nPos = pSlider->GetPos();

		if (m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_SAT].currentSliderPos != nPos)
		{
			LOG_INFO(_T("Click SatBin Slider"));
			SetSlider(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT, nPos);
		}
	}
	else if (nID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA].slider)
	{
		CSliderCtrl* pSlider = (CSliderCtrl*)GetDlgItem(nID);
		int nPos = pSlider->GetPos();

		if (m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA].currentSliderPos != nPos)
		{
			LOG_INFO(_T("Click Luma Slider"));
			SetSlider(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA, nPos);
		}
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL C3DLutSubPageLoopHsvTuning::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case EN_CHANGE: // 编辑框
		if (nCtrlID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_HUE].editStartId) {
			// HUE起始ID
			SetStartIdx(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE, nCtrlID);
		}
		else if (nCtrlID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_HUE].editEndId) {
			// HUE结束ID
			SetEndIdx(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE, nCtrlID);
		}
		else if (nCtrlID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_SAT].editStartId)
		{
			// SAT起始ID
			SetStartIdx(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT, nCtrlID);
		}
		else if (nCtrlID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_SAT].editEndId)
		{
			// SAT结束ID
			SetEndIdx(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT, nCtrlID);
		}
		else if (nCtrlID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA].editStartId)
		{
			// LUMA起始ID
			SetStartIdx(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA, nCtrlID);
		}
		else if (nCtrlID == m_nControlIds[C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA].editEndId)
		{
			// LUMA结束ID
			SetEndIdx(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA, nCtrlID);
		}

		break;
	}

	return CDialogEx::OnCommand(wParam, lParam);
}

void C3DLutSubPageLoopHsvTuning::SetStartIdx(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, int nCtrlID)
{
	BOOL bSuccess = FALSE;
	int val = GetDlgItemInt(nCtrlID, &bSuccess, TRUE);
	if (!bSuccess) {
		SetDlgItemInt(nCtrlID, val, TRUE);
	}

	if (val < m_nControlIds[workingState].minEditId)
	{
		val = m_nControlIds[workingState].minEditId;
		SetDlgItemInt(nCtrlID, val, TRUE);
	}

	if (val > m_nControlIds[workingState].maxEditId)
	{
		val = m_nControlIds[workingState].maxEditId;
		SetDlgItemInt(nCtrlID, val, TRUE);
	}

	// Slider随StartId联动
	m_nControlIds[workingState].currentSliderPos = val;
	CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(m_nControlIds[workingState].slider));
	pSlider->SetPos(val);

	// Static随StartId联动
	GetDlgItem(m_nControlIds[workingState].staticCurIdxName)->ShowWindow(SW_SHOW);
	GetDlgItem(m_nControlIds[workingState].staticCurIdxVal)->ShowWindow(SW_SHOW);

	CString valStr;
	valStr.Format(_T("%d"), val);
	SetDlgItemText(m_nControlIds[workingState].staticCurIdxVal, valStr);
}

void C3DLutSubPageLoopHsvTuning::SetEndIdx(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, int nCtrlID)
{
	BOOL bSuccess = FALSE;
	int val = GetDlgItemInt(nCtrlID, &bSuccess, TRUE);
	if (!bSuccess) {
		SetDlgItemInt(nCtrlID, val, TRUE);
	}

	if (val > m_nControlIds[workingState].maxEditId)
	{
		val = m_nControlIds[workingState].maxEditId;
		SetDlgItemInt(nCtrlID, val, TRUE);
	}

	if (val < m_nControlIds[workingState].minEditId)
	{
		val = m_nControlIds[workingState].minEditId;
		SetDlgItemInt(nCtrlID, val, TRUE);
	}
}

void C3DLutSubPageLoopHsvTuning::SetSlider(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, int sliderPos)
{
	for (int i = 0; i < _countof(m_nControlIds); i++)
	{
		if (i == workingState) {
			CString loopName = GetLoopName(workingState);

			// 当前拖动Silder
			if (sliderPos < 0) {
				m_nControlIds[i].currentSliderPos = -1;

				InitLutData();

				CString logMsg;
				logMsg.Format(_T("WriteData workingState:%d, sliderPos:%d, loopDataIdx:%d"), workingState, sliderPos, 0);
				LOG_INFO(logMsg);

				BOOL nRet = WriteData(m_loopLutData.LoopData[0]);
				if (nRet == 1)
				{
					CString msg;
					msg.Format(_T("%s-%d Calibration Succeeded\r\n"), loopName, 0);
					DebugLogPrint(msg);
					LOG_INFO(msg);
				}
				else
				{
					CString msg;
					msg.Format(_T("%s-%d Calibration Failed\r\n"), loopName, 0);
					DebugLogPrint(msg);
					LOG_INFO(msg);
				}

				GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(SW_HIDE);
				GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(SW_HIDE);
			}
			else
			{
				// 记录Slider位置
				m_nControlIds[i].currentSliderPos = sliderPos;
				// 设置Slider对应文本
				CString nPosStr;
				nPosStr.Format(_T("%d"), sliderPos);
				SetDlgItemText(m_nControlIds[i].staticCurIdxVal, nPosStr);

				int value = sliderPos;
				switch (workingState)
				{
				case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
					value = value + 1; // 1~32
					break;
				case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
					value = value + 1 + 32; // 33~40
					break;
				case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
					value = value + 1 + 40; // 41~45
					break;
				default:
					// 不存在
					break;
				}

				CString logMsg;
				logMsg.Format(_T("WriteData workingState:%d, sliderPos:%d, loopDataIdx:%d"), workingState, sliderPos, value);
				LOG_INFO(logMsg);

				BOOL nRet = WriteData(m_loopLutData.LoopData[value]);
				if (nRet == 1)
				{
					CString msg;
					msg.Format(_T("%s-%d Calibration Succeeded\r\n"), loopName, sliderPos);
					DebugLogPrint(msg);
					LOG_INFO(msg);
				}
				else
				{
					CString msg;
					msg.Format(_T("%s-%d Calibration Failed\r\n"), loopName, sliderPos);
					DebugLogPrint(msg);
					LOG_INFO(msg);
				}

				GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(SW_SHOW);
				GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(SW_SHOW);
			}

			continue;
		}

		// 编辑框
		SetDlgItemInt(m_nControlIds[i].editStartId, m_nControlIds[i].minEditId);

		// 滑动条
		m_nControlIds[i].currentSliderPos = -1;
		CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(m_nControlIds[i].slider));
		pSlider->SetPos(m_nControlIds[i].currentSliderPos);

		// 编辑框
		SetDlgItemInt(m_nControlIds[i].editEndId, m_nControlIds[i].maxEditId);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(SW_HIDE);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(SW_HIDE);
		SetDlgItemText(m_nControlIds[i].staticCurIdxVal, _T("-1"));
	}
}

void C3DLutSubPageLoopHsvTuning::ResetBypass(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::LoopHsvTuningControlId* pControl = &m_nControlIds[workingState];

	SetDlgItemInt(pControl->editStartId, pControl->minEditId);

	pControl->currentSliderPos = -1;
	CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(pControl->slider));
	pSlider->SetPos(pControl->currentSliderPos);

	SetDlgItemInt(pControl->editEndId, pControl->maxEditId);

	/* 下拉框状态不变 */

	GetDlgItem(pControl->staticCurIdxName)->ShowWindow(SW_HIDE);

	GetDlgItem(pControl->staticCurIdxVal)->ShowWindow(SW_HIDE);
	SetDlgItemText(pControl->staticCurIdxVal, _T("-1"));
}

LRESULT C3DLutSubPageLoopHsvTuning::OnThreadProgress(WPARAM wParam, LPARAM lParam)
{
	C3DLutSubPageLoopHsvTuningNS::WorkingState workingState = static_cast<C3DLutSubPageLoopHsvTuningNS::WorkingState>(wParam);

	CString loopName;
	switch (workingState)
	{
	case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
		loopName = _T("HueOffset");
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
		loopName = _T("SatBin");
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
		loopName = _T("Luma");
		break;
	default:
		break;
	}

	int idx = int(lParam);

	int maxIdx = m_nControlIds[workingState].maxEditId;
	if (idx >= maxIdx)
	{
		// 最后一个执行后完毕，Stop没有意义，禁用
		GetDlgItem(m_nControlIds[workingState].btnRun)->EnableWindow(FALSE);
	}

	CString msg;
	msg.Format(_T("%s-%d Calibration Start\r\n"), loopName, idx);
	DebugLogPrint(msg);
	LOG_INFO(msg);

	BOOL nRet = WriteData(m_loopLutData.LoopData[idx + 1]);
	if (nRet == 1)
	{
		CString msg;
		msg.Format(_T("%s-%d Calibration Succeeded\r\n"), loopName, idx);
		DebugLogPrint(msg);
		LOG_INFO(msg);
	}
	else
	{
		CString msg;
		msg.Format(_T("%s-%d Calibration Failed\r\n"), loopName, idx);
		DebugLogPrint(msg);
		LOG_INFO(msg);
	}

	// 滑动条
	m_nControlIds[workingState].currentSliderPos = idx;
	CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(m_nControlIds[workingState].slider));
	pSlider->SetPos(m_nControlIds[workingState].currentSliderPos);

	// 标签
	GetDlgItem(m_nControlIds[workingState].staticCurIdxName)->ShowWindow(SW_SHOW);

	// 标签
	GetDlgItem(m_nControlIds[workingState].staticCurIdxVal)->ShowWindow(SW_SHOW);
	CString valMsg;
	valMsg.Format(_T("%d"), m_nControlIds[workingState].currentSliderPos);
	SetDlgItemText(m_nControlIds[workingState].staticCurIdxVal, valMsg);

	return 0;
}

LRESULT C3DLutSubPageLoopHsvTuning::OnThreadDone(WPARAM wParam, LPARAM lParam)
{
	C3DLutSubPageLoopHsvTuningNS::WorkingState workingState = static_cast<C3DLutSubPageLoopHsvTuningNS::WorkingState>(wParam);
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	if (pThreadWorkSpace->pWorkerThread == nullptr)
	{
		// 场景不存在
		CString logMsg = _T("Loop Calibration Complete. But pWorkThread is NULL.\r\n");
		DebugLogPrint(logMsg);
		LOG_INFO(logMsg);
		return 0;
	}

	CString logMsg = _T("Loop Calibration Complete.\r\n");
	DebugLogPrint(logMsg);
	LOG_INFO(logMsg);

	// 等待线程退出
	::WaitForSingleObject(pThreadWorkSpace->pWorkerThread->m_hThread, INFINITE);
	delete pThreadWorkSpace->pWorkerThread;
	pThreadWorkSpace->pWorkerThread = nullptr;

	pThreadWorkSpace->runEvent.ResetEvent();
	pThreadWorkSpace->exitEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.ResetEvent();

	// 写入Bypass
	BOOL nRet = WriteData(m_loopLutData.LoopData[0]);
	if (nRet)
	{
		CString logMsg = _T("Reset Bypass params Succeeded!\r\n");
		DebugLogPrint(logMsg);
		LOG_INFO(logMsg);
	}
	else
	{
		CString logMsg = _T("Reset Bypass params Failed!\r\n");
		DebugLogPrint(logMsg);
		LOG_INFO(logMsg);
	}

	// 界面最后解锁
	pThreadWorkSpace->threadState = C3DLutSubPageLoopHsvTuningNS::THREAD_DONE;
	SetControlsForExitThread(workingState);
	UpdateControlsForState(workingState);

	return 0;
}

LRESULT C3DLutSubPageLoopHsvTuning::OnThreadStop(WPARAM wParam, LPARAM lParam)
{
	C3DLutSubPageLoopHsvTuningNS::WorkingState workingState = static_cast<C3DLutSubPageLoopHsvTuningNS::WorkingState>(wParam);

	// Stop消息优先级高于Progress，例如此时Stop=2，实际执行进度是1执行完毕，即将执行2。界面滑动条是1
	int idx = static_cast<int>(lParam);
	idx = idx - 1;

	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	if (pThreadWorkSpace->threadState == C3DLutSubPageLoopHsvTuningNS::THREAD_PAUSED) {

		// 保存
		ReserveData(workingState);

		CString loopName;
		switch (workingState)
		{
		case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
			loopName = _T("HueOffset");
			break;
		case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
			loopName = _T("SatBin");
			break;
		case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
			loopName = _T("Luma");
			break;
		default:
			break;
		}

		CString msg;
		msg.Format(_T("%s-%d Calibration Stop\r\n"), loopName, idx);
		DebugLogPrint(msg);
		LOG_INFO(msg);
	}

	// 最后更新界面状态
	SetControlsForPauseThread(workingState);
	UpdateControlsForState(workingState);

	return 0;
}

UINT C3DLutSubPageLoopHsvTuning::WorkerThreadProc(LPVOID pParam)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = static_cast<C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace*>(pParam);

	HWND hWnd = pThreadWorkSpace->hWnd;
	bool completed = false;
	HANDLE handles[] = {
		pThreadWorkSpace->exitEvent.m_hObject,
		pThreadWorkSpace->pauseEvent.m_hObject,
		pThreadWorkSpace->runEvent.m_hObject
	};

	int startIdx = pThreadWorkSpace->startIdx;
	int endIdx = pThreadWorkSpace->endIdx;

	int i = startIdx;
	while (i <= endIdx)
	{
		// Pause
		DWORD waitResult = ::WaitForMultipleObjects(3, handles, FALSE, INFINITE);
		if (waitResult == WAIT_OBJECT_0)
		{
			// Exit
			break;
		}
		else if (waitResult == WAIT_OBJECT_0 + 1)
		{
			// Pause
			if (hWnd != nullptr) {
				::PostMessage(hWnd, WM_APP_THREAD_STOP, static_cast<WPARAM>(pThreadWorkSpace->workingState), static_cast<LPARAM>(i));
			}
			pThreadWorkSpace->pauseEvent.ResetEvent();

			continue;
		}
		else if (waitResult == WAIT_OBJECT_0 + 2)
		{
			// Running
			if (pThreadWorkSpace->applyThreadLoopIndex.load(std::memory_order_acquire)) {
				pThreadWorkSpace->applyThreadLoopIndex.store(false, std::memory_order_release);

				i = pThreadWorkSpace->threadLoopIndex.load(std::memory_order_acquire);
			}
		}
		else
		{
			break;
		}

		if (hWnd != nullptr)
		{
			::PostMessage(hWnd, WM_APP_THREAD_PROGRESS, static_cast<WPARAM>(pThreadWorkSpace->workingState), static_cast<LPARAM>(i));
		}

		// Do Something.....
		Sleep(2000);

		i++;
	}

	if (i > endIdx) {
		completed = true;
	}

	const bool exitRequested = ::WaitForSingleObject(pThreadWorkSpace->exitEvent.m_hObject, 0) == WAIT_OBJECT_0;
	if (completed && hWnd != nullptr && !exitRequested)
	{
		// Done
		::PostMessage(hWnd, WM_APP_THREAD_DONE, static_cast<WPARAM>(pThreadWorkSpace->workingState), 0);
	}

	return 0;
}

void C3DLutSubPageLoopHsvTuning::StartWorkerThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	StopWorkerThreadAndWait(workingState);

	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	pThreadWorkSpace->exitEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.ResetEvent();
	pThreadWorkSpace->runEvent.SetEvent();

	int val = m_nControlIds[workingState].currentSliderPos;
	if (val < 0) {
		SetThreadLoopIndex(workingState, false, -1);
	}
	else {
		// 先拖动Silder，然后Run
		SetThreadLoopIndex(workingState, true, val);
	}

	BOOL bSuccess = FALSE;
	pThreadWorkSpace->startIdx = (int)GetDlgItemInt(m_nControlIds[workingState].editStartId, &bSuccess, TRUE);
	pThreadWorkSpace->endIdx = (int)GetDlgItemInt(m_nControlIds[workingState].editEndId, &bSuccess, TRUE);

	// 初始化线程
	pThreadWorkSpace->pWorkerThread = AfxBeginThread(
		WorkerThreadProc,
		pThreadWorkSpace,
		THREAD_PRIORITY_NORMAL,
		0,
		CREATE_SUSPENDED
	);

	if (pThreadWorkSpace->pWorkerThread == nullptr)
	{
		pThreadWorkSpace->runEvent.ResetEvent();
		pThreadWorkSpace->threadState = C3DLutSubPageLoopHsvTuningNS::THREAD_IDEL;

		UpdateControlsForState(workingState);

		CString logMsg = _T("occur StartWorkerThread exception!\r\n");
		DebugLogPrint(logMsg);
		LOG_ERROR(logMsg);

		return;
	}

	// 禁止自动删除线程对象
	pThreadWorkSpace->pWorkerThread->m_bAutoDelete = FALSE;

	pThreadWorkSpace->threadState = C3DLutSubPageLoopHsvTuningNS::THREAD_RUNNING;
	UpdateControlsForState(workingState);

	// 运行
	pThreadWorkSpace->pWorkerThread->ResumeThread();
}

void C3DLutSubPageLoopHsvTuning::PauseWorkerThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	if (pThreadWorkSpace->threadState != C3DLutSubPageLoopHsvTuningNS::THREAD_RUNNING)
	{
		return;
	}

	pThreadWorkSpace->runEvent.ResetEvent();
	pThreadWorkSpace->exitEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.SetEvent();
	pThreadWorkSpace->threadState = C3DLutSubPageLoopHsvTuningNS::THREAD_PAUSED;

	// UpdateControlsForState(workingState);
}

void C3DLutSubPageLoopHsvTuning::ResumeWorkerThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	if (pThreadWorkSpace->threadState != C3DLutSubPageLoopHsvTuningNS::THREAD_PAUSED)
	{
		return;
	}

	pThreadWorkSpace->exitEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.ResetEvent();
	pThreadWorkSpace->runEvent.SetEvent();

	// 设置线程数据
	int val = m_nControlIds[workingState].currentSliderPos;
	SetThreadLoopIndex(workingState, true, val);

	pThreadWorkSpace->threadState = C3DLutSubPageLoopHsvTuningNS::THREAD_RUNNING;
	UpdateControlsForState(workingState);
}

void C3DLutSubPageLoopHsvTuning::ResetWorkerState(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	pThreadWorkSpace->runEvent.ResetEvent();
	pThreadWorkSpace->exitEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.ResetEvent();

	pThreadWorkSpace->threadState = C3DLutSubPageLoopHsvTuningNS::THREAD_IDEL;
	UpdateControlsForState(workingState);
}

/// <summary>
/// 清理线程资源
/// </summary>
/// <param name="workingState"></param>
void C3DLutSubPageLoopHsvTuning::StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];
	if (pThreadWorkSpace->pWorkerThread == nullptr) {
		return;
	}

	// 设置退出事件
	pThreadWorkSpace->runEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.ResetEvent();
	pThreadWorkSpace->exitEvent.SetEvent();

	// 等待退出并清理
	::WaitForSingleObject(pThreadWorkSpace->pWorkerThread->m_hThread, INFINITE);
	delete pThreadWorkSpace->pWorkerThread;
	pThreadWorkSpace->pWorkerThread = nullptr;

	pThreadWorkSpace->runEvent.ResetEvent();
	pThreadWorkSpace->exitEvent.ResetEvent();
	pThreadWorkSpace->pauseEvent.ResetEvent();
}

/// <summary>
/// 根据线程工作状态更新btnRun的显示
/// </summary>
/// <param name="workingState"></param>
void C3DLutSubPageLoopHsvTuning::UpdateControlsForState(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace* pThreadWorkSpace = &m_threadWorkSpaces[workingState];

	C3DLutSubPageLoopHsvTuningNS::LoopHsvTuningControlId* pControlIds = &m_nControlIds[workingState];

	// 下一个状态
	switch (pThreadWorkSpace->threadState)
	{
	case C3DLutSubPageLoopHsvTuningNS::THREAD_IDEL:
		((CButton*)GetDlgItem(pControlIds->btnRun))->SetWindowText(_T("Run"));
		break;
	case C3DLutSubPageLoopHsvTuningNS::THREAD_RUNNING:
		((CButton*)GetDlgItem(pControlIds->btnRun))->SetWindowText(_T("Stop"));
		break;
	case C3DLutSubPageLoopHsvTuningNS::THREAD_PAUSED:
		((CButton*)GetDlgItem(pControlIds->btnRun))->SetWindowText(_T("Continue"));
		break;
	case C3DLutSubPageLoopHsvTuningNS::THREAD_DONE:
		((CButton*)GetDlgItem(pControlIds->btnRun))->SetWindowText(_T("Run"));
		break;
	default:
		break;
	}
}

void C3DLutSubPageLoopHsvTuning::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
	StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::LOOP_HUE);
	StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::LOOP_SAT);
	StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA);
}

BOOL C3DLutSubPageLoopHsvTuning::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
		return TRUE;
	else
		return CDialogEx::PreTranslateMessage(pMsg);
}

void C3DLutSubPageLoopHsvTuning::SetControlsForStartThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	C3DLutSubPageLoopHsvTuningNS::LoopHsvTuningControlId currentControlIds = m_nControlIds[workingState];

	CString btnState;
	((CButton*)GetDlgItem(currentControlIds.btnRun))->GetWindowTextA(btnState);

	CString loopName;
	switch (workingState)
	{
	case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
		loopName = _T("HueOffset");
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
		loopName = _T("SatBin");
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
		loopName = _T("Luma");
		break;
	default:
		break;
	}

	CString msg;
	msg.Format(_T("Loop %s Calibration Start"), loopName);
	DebugLogPrint(_T("%s\r\n"), msg);
	LOG_INFO(msg);

	// 清空当前ComboBox
	((CComboBox*)GetDlgItem(currentControlIds.combobox))->ResetContent();
	// 清空当前Vector
	ClearVector(workingState);

	for (int i = 0; i < _countof(m_nControlIds); i++)
	{
		if (i == workingState) {

			continue;
		}

		// 编辑框
		GetDlgItem(m_nControlIds[i].editStartId)->EnableWindow(FALSE);
		SetDlgItemInt(m_nControlIds[i].editStartId, m_nControlIds[i].minEditId);

		// 滑动条
		GetDlgItem(m_nControlIds[i].slider)->EnableWindow(FALSE);
		m_nControlIds[i].currentSliderPos = -1;
		CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(m_nControlIds[i].slider));
		pSlider->SetPos(m_nControlIds[i].currentSliderPos);

		// 编辑框
		GetDlgItem(m_nControlIds[i].editEndId)->EnableWindow(FALSE);
		SetDlgItemInt(m_nControlIds[i].editEndId, m_nControlIds[i].maxEditId);

		// 下拉框
		GetDlgItem(m_nControlIds[i].combobox)->EnableWindow(FALSE);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(SW_HIDE);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(SW_HIDE);
		SetDlgItemText(m_nControlIds[i].staticCurIdxVal, _T("-1"));

		// 按钮
		GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(FALSE);

		// 按钮
		GetDlgItem(m_nControlIds[i].btnReset)->EnableWindow(FALSE);
	}
}

void C3DLutSubPageLoopHsvTuning::SetControlsForPauseThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	for (int i = 0; i < _countof(m_nControlIds); i++) {
		// 编辑框
		// GetDlgItem(m_nControlIds[i].editStartId)->EnableWindow(TRUE);

		// 滑动条
		GetDlgItem(m_nControlIds[i].slider)->EnableWindow(TRUE);

		// 编辑框
		// GetDlgItem(m_nControlIds[i].editEndId)->EnableWindow(TRUE);

		// 下拉框
		GetDlgItem(m_nControlIds[i].combobox)->EnableWindow(TRUE);

		// 按钮
		GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(TRUE);

		// 按钮
		GetDlgItem(m_nControlIds[i].btnReset)->EnableWindow(TRUE);
	}
}

void C3DLutSubPageLoopHsvTuning::SetControlsForResumeThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	for (int i = 0; i < _countof(m_nControlIds); i++) {
		// 编辑框
		GetDlgItem(m_nControlIds[i].editStartId)->EnableWindow(FALSE);

		// 滑动条
		GetDlgItem(m_nControlIds[i].slider)->EnableWindow(FALSE);

		// 编辑框
		GetDlgItem(m_nControlIds[i].editEndId)->EnableWindow(FALSE);

		// 下拉框
		GetDlgItem(m_nControlIds[i].combobox)->EnableWindow(FALSE);

		if (i == workingState) {
			// 当前按钮
			GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(TRUE);
		}
		else {
			GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(FALSE);

			// 标签
			GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(SW_HIDE);

			// 标签
			GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(SW_HIDE);
			SetDlgItemText(m_nControlIds[i].staticCurIdxVal, _T("-1"));
		}

		// 按钮
		GetDlgItem(m_nControlIds[i].btnReset)->EnableWindow(FALSE);
	}
}

void C3DLutSubPageLoopHsvTuning::SetControlsForExitThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	for (int i = 0; i < _countof(m_nControlIds); i++)
	{
		// 编辑框
		GetDlgItem(m_nControlIds[i].editStartId)->EnableWindow(TRUE);
		SetDlgItemInt(m_nControlIds[i].editStartId, m_nControlIds[i].minEditId);

		// 滑动条
		GetDlgItem(m_nControlIds[i].slider)->EnableWindow(TRUE);
		m_nControlIds[i].currentSliderPos = -1;
		CSliderCtrl* pSlider = ((CSliderCtrl*)GetDlgItem(m_nControlIds[i].slider));
		pSlider->SetPos(m_nControlIds[i].currentSliderPos);

		// 编辑框
		GetDlgItem(m_nControlIds[i].editEndId)->EnableWindow(TRUE);
		SetDlgItemInt(m_nControlIds[i].editEndId, m_nControlIds[i].maxEditId);

		// 下拉框
		((CComboBox*)GetDlgItem(m_nControlIds[i].combobox))->ResetContent();
		GetDlgItem(m_nControlIds[i].combobox)->EnableWindow(FALSE);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxName)->ShowWindow(SW_HIDE);

		// 标签
		GetDlgItem(m_nControlIds[i].staticCurIdxVal)->ShowWindow(SW_HIDE);
		SetDlgItemText(m_nControlIds[i].staticCurIdxVal, _T("-1"));

		// 按钮
		GetDlgItem(m_nControlIds[i].btnRun)->EnableWindow(TRUE);

		// 按钮
		GetDlgItem(m_nControlIds[i].btnReset)->EnableWindow(TRUE);
	}
}

void C3DLutSubPageLoopHsvTuning::ReserveData(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	int currentIdx = m_nControlIds[workingState].currentSliderPos;
	if (currentIdx < 0)
	{
		return;
	}

	switch (workingState)
	{
	case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
		m_vectorHueLutData.push_back(m_loopLutData.LoopData[currentIdx + 1]);
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
		m_vectorSatLutData.push_back(m_loopLutData.LoopData[currentIdx + 1 + 32]);
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
		m_vectorLumaLutData.push_back(m_loopLutData.LoopData[currentIdx + 1 + 40]);
		break;
	default:
		break;
	}

	CComboBox* pCombo = ((CComboBox*)GetDlgItem(m_nControlIds[workingState].combobox));
	CString comboItem;
	comboItem.Format(_T("%d"), currentIdx);
	pCombo->AddString(comboItem);
	pCombo->SetCurSel(pCombo->GetCount() - 1);
}

void C3DLutSubPageLoopHsvTuning::SetThreadLoopIndex(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, bool apply, int loopIndex)
{
	m_threadWorkSpaces[workingState].applyThreadLoopIndex.store(apply, std::memory_order_release);
	m_threadWorkSpaces[workingState].threadLoopIndex.store(loopIndex, std::memory_order_release);
}

CString C3DLutSubPageLoopHsvTuning::GetLoopName(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState)
{
	CString loopName;
	switch (workingState)
	{
	case C3DLutSubPageLoopHsvTuningNS::LOOP_HUE:
		loopName = _T("HueOffset");
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_SAT:
		loopName = _T("SatBin");
		break;
	case C3DLutSubPageLoopHsvTuningNS::LOOP_LUMA:
		loopName = _T("Luma");
		break;
	default:
		// 不存在
		break;
	}

	return loopName;
}