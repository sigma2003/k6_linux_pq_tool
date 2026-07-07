#pragma once
#include <vector>
#include "afxdialogex.h"
#include "DataStruct.h"
#include <atomic>

// C3DLutSubPageLoopHsvTuning 对话框

namespace C3DLutSubPageLoopHsvTuningNS {
	/// <summary>
	/// 三种LOOP工作方式
	/// </summary>
	enum WorkingState {
		LOOP_HUE = 0,
		LOOP_SAT,
		LOOP_LUMA
	};

	/// <summary>
	/// 界面控件ID
	/// </summary>
	typedef struct tagLoopHsvTuningControlId {
		const UINT editStartId;
		const UINT slider;
		const UINT editEndId;
		const UINT combobox;

		const UINT staticCurIdxName;
		const UINT staticCurIdxVal; // Equal to slider index
		const UINT btnRun;
		const UINT btnReset;

		// 最小值, 
		const int minEditId;
		// 最大值
		const int maxEditId;
		// 当前Slider对应的索引
		int currentSliderPos;

	}LoopHsvTuningControlId;

	/// <summary>
	/// 线程状态
	/// </summary>
	enum ThreadState
	{
		THREAD_IDEL = 0,
		THREAD_RUNNING,
		THREAD_PAUSED,
		THREAD_DONE
	};

	/// <summary>
	/// 线程工作空间
	/// </summary>
	typedef struct tagThreadWorkSpace
	{
		// 工作状态, 运行赋值
		WorkingState workingState;

		// 线程, 运行赋值
		CWinThread* pWorkerThread;

		CEvent runEvent;
		CEvent exitEvent;
		CEvent pauseEvent;

		// 线程状态
		ThreadState threadState;

		// 窗口句柄, 运行赋值
		HWND hWnd;

		int startIdx;
		int endIdx;

		// 线程通信数据, 主->子
		std::atomic<int> threadLoopIndex; // Equal to slider index

		// 是否使用threadLoopIndex
		std::atomic<bool> applyThreadLoopIndex;

		tagThreadWorkSpace()
			:runEvent(FALSE, TRUE) // 初始未触发, 手动复位
			, exitEvent(FALSE, TRUE)
			, pauseEvent(FALSE, TRUE)
			, threadState(THREAD_IDEL)
		{

		}
	}ThreadWorkSpace;
}

class C3DLutSubPageLoopHsvTuning : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageLoopHsvTuning)

public:
	C3DLutSubPageLoopHsvTuning(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageLoopHsvTuning();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_LOOP_HSV_TUNING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClickedButton3dlutSubpageLoopHsvTuningHueRun();
	afx_msg void OnClickedButton3dlutSubpageLoopHsvTuningHueReset();
	afx_msg void OnSelchangeCombo3dlutSubpageLoopHsvTuningHue();

	afx_msg void OnClickedButton3dlutSubpageLoopHsvTuningSatRun();
	afx_msg void OnClickedButton3dlutSubpageLoopHsvTuningSatReset();
	afx_msg void OnSelchangeCombo3dlutSubpageLoopHsvTuningSat();

	afx_msg void OnClickedButton3dlutSubpageLoopHsvTuningLumaRun();
	afx_msg void OnClickedButton3dlutSubpageLoopHsvTuningLumaReset();
	afx_msg void OnSelchangeCombo3dlutSubpageLoopHsvTuningLuma();

	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();

	afx_msg LRESULT OnThreadProgress(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThreadDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThreadStop(WPARAM wParam, LPARAM lParam);

	void SetDataLutTable(Dpy3DLutData* pDpy3DLutData);

private:
	// 当前界面数据, 0~44个元素
	LoopData3DLutDataN6Pro m_loopLutData = {};

	// 3DLUT主界面右侧表格
	Dpy3DLutData* m_pDpy3DLutData = nullptr;

	// 控件分组，对应WorkingState枚举
	C3DLutSubPageLoopHsvTuningNS::LoopHsvTuningControlId m_nControlIds[3] = {
		{
			IDC_EDIT_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_BEGIN_IDX, // 起始ID
			IDC_SLIDER_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE, // 滑动条
			IDC_EDIT_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_END_IDX, // 结束ID
			IDC_COMBO_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE, // 下拉框

			IDC_STATIC_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_NAME, // Current Index名称
			IDC_STATIC_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_VALUE, // Current Index值
			IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_RUN, // Run按钮
			IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_HUE_RESET, // Reset按钮
			0,
			31,
			-1
		},
		{
			IDC_EDIT_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_BEGIN_IDX,
			IDC_SLIDER_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT,
			IDC_EDIT_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_END_IDX,
			IDC_COMBO_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT,

			IDC_STATIC_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_NAME,
			IDC_STATIC_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_VALUE,
			IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_RUN,
			IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_SAT_RESET,
			0,
			7,
			-1
		},
		{
			IDC_EDIT_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_BEGIN_IDX,
			IDC_SLIDER_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA,
			IDC_EDIT_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_END_IDX,
			IDC_COMBO_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA,

			IDC_STATIC_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_NAME,
			IDC_STATIC_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_VALUE,
			IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_RUN,
			IDC_BUTTON_3DLUT_SUBPAGE_LOOP_HSV_TUNING_LUMA_RESET,
			0,
			3,
			-1
		}
	};

	// 缓存
	std::vector<LoopData3DLut8> m_vectorHueLutData;
	std::vector<LoopData3DLut8> m_vectorSatLutData;
	std::vector<LoopData3DLut8> m_vectorLumaLutData;

	// 线程工作空间分组，对应WorkingState枚举
	C3DLutSubPageLoopHsvTuningNS::ThreadWorkSpace m_threadWorkSpaces[3];

	void InitLutData();

	void RunLoopCali(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	void OnMeasureLoopData(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	void SetComboChange(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	BOOL WriteData(LoopData3DLut8 data);

	void SetStartIdx(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, int nCtrlID);
	void SetEndIdx(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, int nCtrlID);
	void ClearVector(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	void SetSlider(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, int sliderPos);

	void ResetBypass(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void ReserveData(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	/* 线程相关函数定义 Begin */

	static UINT WorkerThreadProc(LPVOID pParam);

	void StartWorkerThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void PauseWorkerThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void ResumeWorkerThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void ResetWorkerState(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void StopWorkerThreadAndWait(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void UpdateControlsForState(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	/* 线程相关函数定义 End */

	void SetControlsForStartThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void SetControlsForPauseThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void SetControlsForResumeThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
	void SetControlsForExitThread(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);

	void SetThreadLoopIndex(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState, bool apply, int loopIndex);
	CString GetLoopName(C3DLutSubPageLoopHsvTuningNS::WorkingState workingState);
};
