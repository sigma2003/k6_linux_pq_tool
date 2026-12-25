#pragma once
#include <vector>
#include <cstdint>

struct ArrayData {
    std::vector<uint32_t> data;
};

class CConvertCore {
public:
    static bool ParseTextToArrays(LPCTSTR lpszTextFile, std::vector<ArrayData>& arrays);
    static bool WriteBinary(LPCTSTR lpszBinFile, const std::vector<ArrayData>& arrays);
    static bool ReadBinary(LPCTSTR lpszBinFile, std::vector<ArrayData>& arrays, uint32_t nCount);
    static bool WriteText(LPCTSTR lpszTxtFile, const std::vector<ArrayData>& arrays);
};
