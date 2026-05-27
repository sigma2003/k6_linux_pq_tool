#pragma once

#include "..\ParamDefine.h"

class LCUtil
{
public:
	static void InitCompareBase(LocalContrastPara lcPara);
	static CString DumpDiffFromLastChange(LocalContrastPara lcPara);

private:
	static LocalContrastPara m_lcParamCompare;

	static CString DiffInteger(CString memberName, UINT32 valueOld, UINT32 valueNew);
};
