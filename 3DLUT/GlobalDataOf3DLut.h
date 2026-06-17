#pragma once
#include <functional>
#include <vector>

class GlobalDataOf3DLut
{
public:
	using DataChangedCallbackOfInt = std::function<void(int x)>;

	using DataChangedCallbackOfInt2 = std::function<void(int x1, int x2)>;

	// 单例
	static GlobalDataOf3DLut& GetInstance();

	// 禁止拷贝
	GlobalDataOf3DLut(const GlobalDataOf3DLut&) = delete;
	GlobalDataOf3DLut& operator=(const GlobalDataOf3DLut&) = delete;

	// 设置&获取Hue Offset step
	void SetStepHueOffset(float step);
	float GetStepHueOffset();

	// 设置&触发Hue Slider变化
	void RegisterGraphXIndicatorChangeCallBack(DataChangedCallbackOfInt callback);
	void NotifyGraphXIndicatorChange(int nLumaBinIdx, int index);
	void ClearGraphXIndicatorCallBack();

	// 设置&获取Luma Lock
	void SetTopLumaLock(BOOL enable);
	BOOL GetTopLumaLock();

	// 设置&获取Hue Lock
	void SetTopHueLock(BOOL enable);
	BOOL GetTopHueLock();

	// 设置&获取HueOffset页签Hue Lock
	void SetTabHueLockOfHueOffset(BOOL enable);
	BOOL GetTabHueLockOfHueOffset();

	// 设置&触发SatBin图形数据变化，图形数据点是float，但是缩放为整数
	void RegisterGraphSatbinChangeCallBack(DataChangedCallbackOfInt2 callback);
	void NotifyGraphSatbinChange(int nLumaBinIdx, int nSatBinIdx, int nDataIdx, int diff);
	void ClearGraphSatbinCallBack();

private:
	GlobalDataOf3DLut();
	~GlobalDataOf3DLut();

	float m_stepHueOffset;

	std::vector<DataChangedCallbackOfInt> m_pGraphXIndicatorChanges;

	BOOL m_topLumaLock;

	BOOL m_topHueLock;

	BOOL m_tabHueLockOfHueOffset;

	std::vector<DataChangedCallbackOfInt2> m_pGraphSatbinChanges;
};