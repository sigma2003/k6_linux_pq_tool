#include "stdafx.h"
#include "ConvertCore.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

using namespace std;

// ---------- Parse ----------
bool CConvertCore::ParseTextToArrays(LPCTSTR lpszTextFile, vector<ArrayData>& arrays) {
    FILE* fp = NULL;
    fp = _tfopen(lpszTextFile, _T("rb"));
    if (!fp) return false;

    fseek(fp, 0, SEEK_END);
    long len = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (len <= 0 || len > 1024 * 1024 * 10) { fclose(fp); return false; }

    char* buf = new char[len + 1];
    fread(buf, 1, len, fp);
    buf[len] = '\0';
    fclose(fp);

    arrays.clear();
    const char* p = buf;

    while ((p = strstr(p, "DWORD")) != NULL) {
        p += 5;
        // Skip to '{', handling optional [...] in between
        // e.g. "DWORD name[10] = {" or "DWORD name[] = {" or "DWORD name = {"
        int bracketDepth = 0;
        while (*p) {
            if (*p == '[') bracketDepth++;
            else if (*p == ']') { if (bracketDepth > 0) bracketDepth--; }
            else if (*p == '{' && bracketDepth == 0) break;
            else if (*p == '}' || *p == ';') break; // safety: stop at unexpected } or ;
            p++;
        }
        if (*p != '{') { p++; continue; } // skip this match, look for next DWORD
        p++;

        const char* start = p;
        const char* end = strstr(p, "}");
        if (!end) break;

        ArrayData arr;
        const char* q = start;
        while (q < end) {
            const char* hex = strstr(q, "0x");
            if (!hex || hex >= end) {
                hex = strstr(q, "0X");
                if (!hex || hex >= end) break;
            }
            char* endptr = NULL;
            unsigned long val = strtoul(hex, &endptr, 16);
            if (endptr == hex) break;
            arr.data.push_back((uint32_t)val);
            q = endptr;
        }

        arrays.push_back(arr);
        p = end + 1;
    }

    delete[] buf;
    return true;
}

// ---------- Write Binary ----------
bool CConvertCore::WriteBinary(LPCTSTR lpszBinFile, const vector<ArrayData>& arrays) {
    FILE* fp = NULL;
    fp = _tfopen(lpszBinFile, _T("wb"));
    if (!fp) return false;

    struct Index { uint32_t offset; uint32_t count; };
    vector<Index> indices;
    uint32_t curOffset = 0;
    for (size_t i = 0; i < arrays.size(); i++) {
        Index idx;
        if (i == 0) {
            idx.offset = 0x60;
            curOffset = 0x60;
        }
        else {
            idx.offset = curOffset;
        }
        idx.count = (uint32_t)arrays[i].data.size();
        indices.push_back(idx);
        curOffset += idx.count *4;
    }
    fwrite(indices.data(), sizeof(Index), indices.size(), fp);

    for (size_t i = 0; i < arrays.size(); i++) {
        const vector<uint32_t>& data = arrays[i].data;
        if (!data.empty())
            fwrite(data.data(), sizeof(uint32_t), data.size(), fp);
    }
    fclose(fp);
    return true;
}

// ---------- Read Binary ----------
bool CConvertCore::ReadBinary(LPCTSTR lpszBinFile, vector<ArrayData>& arrays, uint32_t nCount) {
    FILE* fp = NULL;
    fp = _tfopen(lpszBinFile, _T("rb"));
    if (!fp) return false;

    if (nCount == 0) { fclose(fp); return false; }

    struct Index { uint32_t offset; uint32_t count; };
    vector<Index> indices(nCount);
    if (fread(indices.data(), sizeof(Index), nCount, fp) != nCount) {
        fclose(fp); return false;
    }

    arrays.clear();
    arrays.resize(nCount);
    for (size_t i = 0; i < nCount; i++) {
        size_t cnt = indices[i].count;
        if (cnt > 0) {
            arrays[i].data.resize(cnt);
            if (fread(arrays[i].data.data(), sizeof(uint32_t), cnt, fp) != cnt) {
                fclose(fp);
                arrays.clear();
                return false;
            }
        }
    }
    fclose(fp);
    return true;
}

// ---------- Write Text ----------
bool CConvertCore::WriteText(LPCTSTR lpszTxtFile, const vector<ArrayData>& arrays) {
    FILE* fp = NULL;
    fp = _tfopen(lpszTxtFile, _T("w"));
    if (!fp) return false;

    static const char* s_pqNames[] = {
        "pq_av_ntscm",     // CVD2_AV_PQ_NTSCM
        "pq_av_n443",      // CVD2_AV_PQ_NTSC443
        "pq_av_pal",       // CVD2_AV_PQ_PALIBGDK
        "pq_av_palm",      // CVD2_AV_PQ_PALM
        "pq_av_paln",      // CVD2_AV_PQ_PALN
        "pq_av_pal60",     // CVD2_AV_PQ_PAL60
        "pq_av_secam",     // CVD2_AV_PQ_SECAM
        "pq_atv_ntscm",    // CVD2_TV_PQ_NTSCM
        "pq_atv_pal",      // CVD2_TV_PQ_PALIBGDK
        "pq_atv_palm",     // CVD2_TV_PQ_PALM
        "pq_atv_paln",     // CVD2_TV_PQ_PALN
        "pq_atv_secam",    // CVD2_TV_PQ_SECAM
    };
    int nameCount = sizeof(s_pqNames) / sizeof(s_pqNames[0]);

    for (size_t i = 0; i < arrays.size(); i++) {
        if (i < (size_t)nameCount)
            fprintf(fp, "DWORD %s[] = {\n", s_pqNames[i]);
        else
            fprintf(fp, "DWORD array%zu[] = {\n", i);

        const vector<uint32_t>& data = arrays[i].data;
        for (size_t j = 0; j < data.size(); j++) {
            fprintf(fp, "    0x%08x", data[j]);
            if (j < data.size() - 1) fprintf(fp, ",\n");
            /*if ((j + 1) % 8 == 0) fprintf(fp, "\n");
            else */if (j < data.size() - 1) fprintf(fp, " ");
        }
        if (data.size() % 8 != 0) fprintf(fp, "\n");
        fprintf(fp, "};\n\n");
    }
    fclose(fp);
    return true;
}
