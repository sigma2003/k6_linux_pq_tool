#include "stdafx.h"
#include "GlobalDataOf3DLut.h"

GlobalDataOf3DLut& GlobalDataOf3DLut::GetInstance()
{
	static GlobalDataOf3DLut instance;
	return instance;
}

GlobalDataOf3DLut::GlobalDataOf3DLut()
	:m_stepHueOffset(0.5)
	, m_topLumaLock(FALSE)
	, m_topHueLock(FALSE)
{
}

GlobalDataOf3DLut::~GlobalDataOf3DLut() {
}

void GlobalDataOf3DLut::SetStepHueOffset(float step)
{
	m_stepHueOffset = step;
}

float GlobalDataOf3DLut::GetStepHueOffset()
{
	return m_stepHueOffset;
}

void GlobalDataOf3DLut::RegisterGraphXIndicatorChangeCallBack(DataChangedCallbackOfInt callback)
{
	if (callback)
	{
		m_pGraphXIndicatorChanges.push_back(callback);
	}
}

void GlobalDataOf3DLut::NotifyGraphXIndicatorChange(int nLumaBinIdx, int index)
{
	std::vector<DataChangedCallbackOfInt> callbacks = m_pGraphXIndicatorChanges;

	if (nLumaBinIdx < 0 || nLumaBinIdx >= callbacks.size()) {
		return;
	}

	DataChangedCallbackOfInt callback = callbacks[nLumaBinIdx];

	if (callback)
	{
		callback(index);
	}
}

void GlobalDataOf3DLut::ClearGraphXIndicatorCallBack()
{
	m_pGraphXIndicatorChanges.clear();
}

void GlobalDataOf3DLut::SetTopLumaLock(BOOL enable)
{
	m_topLumaLock = enable;
}

BOOL GlobalDataOf3DLut::GetTopLumaLock()
{
	return m_topLumaLock;
}

void GlobalDataOf3DLut::SetTopHueLock(BOOL enable)
{
	m_topHueLock = enable;
}

BOOL GlobalDataOf3DLut::GetTopHueLock()
{
	return m_topHueLock;
}

void GlobalDataOf3DLut::SetTabHueLockOfHueOffset(BOOL enable)
{
	m_tabHueLockOfHueOffset = enable;
}

BOOL GlobalDataOf3DLut::GetTabHueLockOfHueOffset()
{
	return m_tabHueLockOfHueOffset;
}

void GlobalDataOf3DLut::RegisterGraphSatbinChangeCallBack(DataChangedCallbackOfInt2 callback)
{
	if (callback) {
		m_pGraphSatbinChanges.push_back(callback);
	}
}

void GlobalDataOf3DLut::NotifyGraphSatbinChange(int nLumaBinIdx, int nSatBinIdx, int nDataIdx, int diff)
{
	// 4(LumaBin) * 8(SatBin) 个回调扁平存储，需要计算对应索引
	std::vector<DataChangedCallbackOfInt2> callbacks = m_pGraphSatbinChanges;
	if (callbacks.size() != 32 || nLumaBinIdx < 0 || nLumaBinIdx > 3 || nSatBinIdx < 0 || nSatBinIdx > 7)
	{
		return;
	}

	// 每次通知其他3个callback，加上自身是4个元素
	int idxWaittingCallBacks[4] = { 0 };

	for (int i = 0; i < 4; i++) {
		idxWaittingCallBacks[i] = i * 8 + nSatBinIdx;
	}

	int idxSelf = nLumaBinIdx * 8 + nSatBinIdx;
	for (int i = 0; i < 4; i++)
	{
		int idxCallBack = idxWaittingCallBacks[i];
		if (idxCallBack == idxSelf)
		{
			continue;
		}

		DataChangedCallbackOfInt2 callback = callbacks[idxCallBack];
		if (callback)
		{
			callback(nDataIdx, diff);
		}
	}
}

void GlobalDataOf3DLut::ClearGraphSatbinCallBack()
{
	m_pGraphSatbinChanges.clear();
}