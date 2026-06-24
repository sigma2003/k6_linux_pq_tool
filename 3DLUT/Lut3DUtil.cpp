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

float Lut3DUtil::RoundFloat(float input, int decimalPlace)
{
	double factor = pow(10.0, decimalPlace);
	double inputDouble = round(input * factor + 1e-9);

	// 仍然存在浮点数误差
	float output = inputDouble / factor;
	return output;
}