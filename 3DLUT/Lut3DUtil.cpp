#include "stdafx.h"
#include "Lut3DUtil.h"

CString Lut3DUtil::FormatFloat(float num, int decimalPlace)
{
	CString str;
	CString format;

	format.Format(_T("%%.%df"), decimalPlace);
	str.Format(format, num);

	return str;
}