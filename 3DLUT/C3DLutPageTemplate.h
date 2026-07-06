#pragma once
#include "afxdialogex.h"
#include "C3DLutSubPageLumaBin.h"
#include "C3DLutSubPageHueOffset.h"
#include "C3DLutSubPageRGBCalibrationCfg.h"
#include "C3DLutSubPageColorProtect.h"
#include "C3DLutSubPageLoopHsvTuning.h"
#include "C3DLutSubPageReadColorValue.h"
#include "DataStruct.h"

// C3DLutPageTemplate 对话框

// 17 * 17 * 17
#define RGB_LUT_DATA_LENGTH 4913

class C3DLutPageTemplate : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutPageTemplate)

public:
	C3DLutPageTemplate(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutPageTemplate();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_PAGE_TEMPLATE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
private:
	CTabCtrl m_tabCtrlSubPage;

	C3DLutSubPageLumaBin m_tabSubPageLumaBin0;
	C3DLutSubPageLumaBin m_tabSubPageLumaBin1;
	C3DLutSubPageLumaBin m_tabSubPageLumaBin2;
	C3DLutSubPageLumaBin m_tabSubPageLumaBin3;
	C3DLutSubPageHueOffset m_tabSubPageHueOffset;
	C3DLutSubPageRGBCalibrationCfg m_tabSubPageRGBCali;
	C3DLutSubPageColorProtect m_tabSubPageColorProtect;
	C3DLutSubPageLoopHsvTuning m_tabSubPageLoopHsvTuning;
	C3DLutSubPageReadColorValue m_tabSubPageReadColorValue;

	std::vector<CDialogEx*> m_tabSubPageList;

	// 右侧表格控件
	C3DLutControlEditTable m_lutTable;

	// 内存数据
	Lut3DMain m_lut3DMainData = {};

	// 右侧lut table数量
	int m_nLutTableCnt = 8;


	// RGB Measure内存数据
	MeasureRecvItem m_measureResultList[MEASURE_RESV_ITEM_LEN] = {};

	// RGB Measure内存数据有效长度
	int m_nMeasureResultListCount = 0;

	// RGB Measure接收数据的索引
	int m_nMeasureResultListIndex = 0;


	// Calibration当前状态
	CALI_TYPE m_calibrationCurrentRunType = E_CALI_LAST;

	// Cache缓存参数
	std::vector<HsvCalibrationThreadParam> m_vectorOfHsvCalibrationThreadIn;
	std::vector< Data3DLutN6pro> m_vectorOfHsvCalibrationThreadOut;

	void InitTabItem(int tabIdx, CString tabName, UINT nIDTemplate, CDialogEx& tabContent);
	void InitComboItem();
	void InitCheckBoxItem();

	void UpdateLutTable();

	void getRGBFromI(ULONG inColor, ULONG& r, ULONG& g, ULONG& b);
	ULONG getIFromRGB(ULONG red, ULONG green, ULONG blue);

	BOOL CreateMeasureData(ULONG*& pMeasureData, int& measureDataCount);
	void OnCompleteMeasureData();

	/* 单例对象 */
	static C3DLutPageTemplate* p_pageTemplateSingleton;
	static void TransferData(LPBYTE buf, UINT len, UINT nCookie, UINT eUIDataID);
	static void UpdateProgress(UINT nProgress, UINT nCookie, UINT eUIProcessID);
	static void OutputText(LPCTSTR lpszStr, UINT nCookie, UINT eUITextID);

	// 线程函数
	static UINT HSVCalibrationThread(LPVOID pParam);

	void Apart3DLut(Data3DLutN6pro* pData3DLutN6pro, int length);
	void Apart3DLutItem(int rLeft, int gLeft, int bLeft, Dpy3DLut* pLutTable, int lutTableLength, Data3DLutN6pro* pDataSource, int sourceLength);

	void UpdateUiCaliResults();
	BOOL SetCaliResult(int index);

public:
	afx_msg void OnSelchangeTab3dlutPageTemplateTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeCombo3dlutPageTemplateTableIndex();
	afx_msg void OnClickedButton3dlutPageTemplateExporttuning();
	afx_msg void OnClickedButton3dlutPageTemplateImporttuning();

	afx_msg void OnClickedButton3dlutPageTemplateImportrgb();
	afx_msg void OnClickedButton3dlutPageTemplateExportrgb();
	afx_msg void OnClickedButton3dlutPageTemplateCali();

	afx_msg void OnSelchangeCombo3dlutPageTemplateCaliResults();
	afx_msg void OnClickedButton3dlutPageTemplateUncali();
	afx_msg void OnClickedButton3dlutPageTemplateRecali();

	/* 自定义消息处理函数 */
	afx_msg LRESULT OnThreadProgressHsvCalibration(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThreadCompleteHsvCalibration(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThreadExceptionHsvCalibration(WPARAM wParam, LPARAM lParam);

	void SetMemory(Lut3DMain* pLut3DMainData);
	void UpdateUi();
	void Bit32ToInfo();
	void SetCalibrationInfo();

	void GetMemory(Lut3DMain* pLut3DMainData);
	void InfoToBit32();
	void GetCalibrationInfo();	
};
