/*
 * SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
#include "StdAfx.h"
#include "Utils.h"
#include <WINBASE.H>
#include <string>
#include <regex>

#if _MSC_VER >= 1300    // for VC 7.0 
// from ATL 7.0 sources 
#ifndef _delayimp_h
extern "C" IMAGE_DOS_HEADER __ImageBase; 
#endif 
#endif     

HMODULE GetCurrentModule() 
{ 
#if _MSC_VER < 1300    // earlier than .NET compiler (VC 6.0)           
    // Here's a trick that will get you the handle of the module     
    // you're running in without any a-priori knowledge:    
    MEMORY_BASIC_INFORMATION mbi;     
    static int dummy;     
    VirtualQuery( &dummy, &mbi, sizeof(mbi) );

    return reinterpret_cast<HMODULE>(mbi.AllocationBase); 
#else // VC 7.0     
    // from ATL 7.0 sources     
    return reinterpret_cast<HMODULE>(&__ImageBase); 
#endif 
} 

Utils::Utils(void)
{
}

Utils::~Utils(void)
{
}
int Utils::EnumKeys(LPCTSTR pSection,CStringArray* pKeys)
{
	ASSERT(pSection != NULL);
	ASSERT(pKeys != NULL);
	if(pSection == NULL || pKeys == NULL)
	{
		return 0;
	}

	int number = 0;
	for(;;)
	{
		CString strLine = pSection;
		int nLen = strLine.GetLength();
		if(0 == nLen)
		{
			// All keys are read
			break;
		}

		int nIndex = strLine.Find(_T('='));
		if(-1 == nIndex)
		{
			// Not a valid key
			continue;
		}
		CString strKey = strLine.Left(nIndex);
		strKey.TrimLeft();
		strKey.TrimRight();
		pKeys->Add(strKey);

		CString strData = strLine.Right(nLen - nIndex - 1);
		strData.TrimLeft();
		strData.TrimRight();
		pKeys->Add(strData);

		number++;

		pSection += nLen + 1;

	}

	return number;
}

long Utils::GetDigit(LPCTSTR lpszText)
{
	if(lpszText == NULL)
		return 0;

	CString strText = lpszText;

	long lRet = 0;
	if(!strText.Left(2).CompareNoCase(_T("0x")))
	{
		// Hex mode
		_stscanf(strText,_T("%x"),&lRet);
	}
	else
	{
		// Decimal mode
		_stscanf(strText,_T("%d"),&lRet);
	}

	return lRet;
}
CString Utils::GetModuleDir(BOOL bPostfix/* = TRUE*/)//{"D:\View\Debug"}
{   
    //Get the current running path
    _TCHAR Path[MAX_PATH];
    _TCHAR *pFoundChar,*pNextChar;

    GetModuleFileName( GetCurrentModule(), Path, MAX_PATH );

    pFoundChar = pNextChar = Path;
    while(pFoundChar)
    {
        //Search the first char '\'
        pFoundChar = _tcschr( pNextChar + 1,_T('\\'));
        //find the char '\'
        if(pFoundChar != NULL)
        {
            //move to the next char pointer to the current address 
            pNextChar = pFoundChar;
            continue;
        }
    }

    //escape the program name 
    *pNextChar = _T('\0');
    CString strModuleDir(Path);
    if (bPostfix)
    {
        strModuleDir+=_T('\\');
    }
	return strModuleDir;
}

LARGE_INTEGER Utils::GetFileSizeEx( LPCTSTR lpFileName)
{
	HANDLE				hResult =  NULL;    
	WIN32_FIND_DATA		FindFileData;  
	BOOL				bOK = FALSE;
	LARGE_INTEGER li;
	li.HighPart = 0;
	li.LowPart = 0;
	FindFileData.nFileSizeHigh = FindFileData.nFileSizeLow = 0;

	hResult  =  FindFirstFile(lpFileName, &FindFileData);   
	if(hResult  !=  INVALID_HANDLE_VALUE)   
	{   
		bOK = TRUE;
		li.HighPart = FindFileData.nFileSizeHigh;
		li.LowPart = FindFileData.nFileSizeLow;
		FindClose(hResult);
		hResult = NULL;
	}   

	return li;

} 
BOOL Utils::IsExistFile(LPCTSTR lpFile)
{
	CFileFind finder;

	if (finder.FindFile(lpFile))
	{
		finder.Close();
		return TRUE;
	}
	return FALSE;
}


BOOL Utils::IsProcessRunAsAdmin()
{
	SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
	PSID AdministratorsGroup;

	BOOL bRet = AllocateAndInitializeSid(
		&NtAuthority,
		2,
		SECURITY_BUILTIN_DOMAIN_RID,
		DOMAIN_ALIAS_RID_ADMINS,
		0, 0, 0, 0, 0, 0,
		&AdministratorsGroup);

	if(bRet)
	{
		CheckTokenMembership(NULL, AdministratorsGroup, &bRet);
		FreeSid(AdministratorsGroup);
	}
	return bRet;
}

CString Utils::ByteToString(LARGE_INTEGER liSize)
{
	CString	str;
	float fSize;

	fSize = (float) liSize.QuadPart;
	if(liSize.QuadPart >= 0x40000000)
	{
		if((liSize.QuadPart%0x40000000) == 0)
			str.Format(_T("%dGB"), liSize.QuadPart>>30);
		else
			str.Format(_T("%.2fGB"), fSize/0x40000000);
	}
	else if(liSize.QuadPart >= 0x100000)
	{
		if((liSize.QuadPart%0x100000) == 0)
			str.Format(_T("%dMB"), liSize.QuadPart>>20);
		else
			str.Format(_T("%.2fMB"), fSize/0x100000);
	}
	else if(liSize.QuadPart >= 0x400)
	{
		if((liSize.QuadPart%0x400) == 0)
			str.Format(_T("%dkB"), liSize.QuadPart>>10);
		else
			str.Format(_T("%.2fkB"), fSize/0x400);
	}
	else
	{
		str.Format(_T("%dB"), liSize.QuadPart);
	}

	return str;
}

BOOL Utils::DeleteFile(LPCTSTR lpFile)
{
	BOOL bRet = TRUE;
	if (IsExistFile(lpFile))
	{
		DWORD dwAtt = 0;						
		dwAtt	= ::GetFileAttributes(lpFile);
		dwAtt &= ~FILE_ATTRIBUTE_READONLY;
		::SetFileAttributes(lpFile,dwAtt);
		bRet = ::DeleteFile(lpFile);
	}
	return bRet;
}


void Utils::RemoveSpecifiedFile(LPCTSTR lpszDirName, LPCTSTR lpszPostfix/*=_T("bat")*/)
{
	CFileFind FileFind;
	BOOL  bFound = FALSE;
	TCHAR szFileFind[MAX_PATH] = {0};

	int nLen = _tcslen(lpszPostfix);

	_stprintf(szFileFind,_T("%s\\*.%s"),lpszDirName,lpszPostfix);
	bFound=FileFind.FindFile(szFileFind);

	while (bFound)
	{
		bFound=FileFind.FindNextFile();
		if(
			!FileFind.IsDots() &&  !FileFind.IsDirectory() &&
			FileFind.GetFileName().Right(nLen).CompareNoCase(lpszPostfix)==0
			)			
		{

			CString strFile;
			strFile.Format(_T("%s\\%s"),lpszDirName,FileFind.GetFileName().operator LPCTSTR());
			DeleteFile(strFile.operator LPCTSTR());
		}
	}

	FileFind.Close();
}


BOOL	Utils::EnumFilesInDir(LPCTSTR lpSrcPath,CStringArray& agFiles)   
{   
	WIN32_FIND_DATA   FindFileData;   
	TCHAR	szSrcFileName[MAX_PATH];   
	HANDLE  hFindFile = NULL;
	BOOL    bResult = FALSE; 
	CString strDir(lpSrcPath);
	strDir.TrimRight(_T("\\"));
	strDir.TrimRight(_T("/"));
	_tcscpy(szSrcFileName,strDir.operator LPCTSTR());  
	_tcscat(szSrcFileName,_T("\\*"));   

	hFindFile  = FindFirstFile(szSrcFileName,&FindFileData);   
	if(hFindFile  ==  INVALID_HANDLE_VALUE)   
	{   
		return  FALSE;   
	}   

	if(_tcscmp(FindFileData.cFileName,_T(".")) && _tcscmp(FindFileData.cFileName ,_T("..")))   
	{   
		_tcscpy(szSrcFileName,strDir.operator LPCTSTR());   
		_tcscat(szSrcFileName,_T("\\"));   
		_tcscat(szSrcFileName,FindFileData.cFileName);   
		if(FindFileData.dwFileAttributes  == FILE_ATTRIBUTE_DIRECTORY)   		
		{    
			EnumFilesInDir(szSrcFileName,agFiles);  
		}   
		else   
		{   
			agFiles.Add(szSrcFileName);
		}   
	}   
	while(1)   
	{   
		bResult   =   FindNextFile(hFindFile,&FindFileData);   
		if(!bResult)   
			break;   

		if(_tcscmp(FindFileData.cFileName,_T(".")) && _tcscmp(FindFileData.cFileName ,_T("..")))   
		{   
			_tcscpy(szSrcFileName,strDir.operator LPCTSTR());   
			_tcscat(szSrcFileName,_T("\\"));   
			_tcscat(szSrcFileName,FindFileData.cFileName);   
			if(FindFileData.dwFileAttributes  == FILE_ATTRIBUTE_DIRECTORY)   		
			{    
				EnumFilesInDir(szSrcFileName,agFiles);  
			}   
			else   
			{   
				agFiles.Add(szSrcFileName);
			}   
		}   
	}   

	FindClose(hFindFile);
	hFindFile = NULL;

	return   TRUE;   
} 


DWORD Utils::GetFileSize( LPCTSTR lpFileName)
{
	HANDLE				hResult =  NULL;    
	WIN32_FIND_DATA		FindFileData;  
	FindFileData.nFileSizeHigh = FindFileData.nFileSizeLow = 0;
	DWORD dwSize = 0;

	hResult  =  FindFirstFile(lpFileName, &FindFileData);   
	if(hResult  !=  INVALID_HANDLE_VALUE)   
	{   
		dwSize = FindFileData.nFileSizeLow;
		FindClose(hResult);
		hResult = NULL;
	}   

	return dwSize;

}

CString Utils::GetStrFilePath( LPCTSTR lpFile,BOOL bPostfix /*= TRUE*/,BOOL bMakeUpper/*=FALSE*/)
{
	CString str(lpFile);
	if (str.Find(_T('\\')) != -1)
		str = bPostfix ? str.Left(str.ReverseFind(_T('\\'))+1) :  str.Left(str.ReverseFind(_T('\\')));
	else if (str.Find(_T('/')) != -1)
		str = bPostfix ? str.Left(str.ReverseFind(_T('/'))+1) :  str.Left(str.ReverseFind(_T('/')));

    if (bMakeUpper)
    {
        str.MakeUpper();
    }
	return str;
}

BOOL Utils::DeleteDirectory(LPCTSTR lpszDirName,BOOL bRmFolder/* = TRUE*/)// DeleteDirectory(_T("c:\\aaa"))
{
	if(lpszDirName== NULL)
		return TRUE;

	CFileFind tempFind;
	BOOL IsFinded = TRUE;
	IsFinded = (BOOL)tempFind.FindFile(lpszDirName);
	if(!IsFinded)
	{
		tempFind.Close();
		return TRUE;
	}
	tempFind.Close();

	DWORD dwAtt=0;
	_TCHAR tempFileFind[MAX_PATH] = {0};
	_stprintf(tempFileFind,_T("%s\\*.*"),lpszDirName);
	IsFinded=(BOOL)tempFind.FindFile(tempFileFind);
	while(IsFinded)
	{
		IsFinded=(BOOL)tempFind.FindNextFile();
		if(!tempFind.IsDots())
		{
			_TCHAR foundFileName[MAX_PATH] = {0};
			_tcscpy(foundFileName,tempFind.GetFileName().GetBuffer(MAX_PATH));
			if(tempFind.IsDirectory())
			{
				_TCHAR tempDir[MAX_PATH] = {0};
				_stprintf(tempDir,_T("%s\\%s"),lpszDirName,foundFileName);
				DeleteDirectory(tempDir);
			}
			else
			{
				_TCHAR tempFileName[MAX_PATH] = {0};
				_stprintf(tempFileName,_T("%s\\%s"),lpszDirName,foundFileName);
				dwAtt = 0;						
				dwAtt	= ::GetFileAttributes(tempFileName);
				dwAtt &= ~FILE_ATTRIBUTE_READONLY;
				::SetFileAttributes(tempFileName,dwAtt);		
				DeleteFile(tempFileName);
			}
		}
	}
	tempFind.Close();
	dwAtt = 0;						
	dwAtt	= ::GetFileAttributes(lpszDirName);
	dwAtt &= ~FILE_ATTRIBUTE_READONLY;
	::SetFileAttributes(lpszDirName,dwAtt);	
	if(bRmFolder)
	{
		RemoveDirectory(lpszDirName);
	}
	return TRUE;
}

CString Utils::GetStrFileTitle( LPCTSTR lpFile,BOOL bPostfix/* = FALSE*/,BOOL bMakeUpper/*=FALSE*/)
{
	CString str(lpFile);
	if (str.Find(_T('\\')) != -1)
		str = str.Right(str.GetLength()-str.ReverseFind(_T('\\'))-1);
	else if (str.Find(_T('/')) != -1)
		str = str.Right(str.GetLength()-str.ReverseFind(_T('/'))-1);

	if (!bPostfix)
	{
		if (str.Find(_T('.')) != -1)
			str = str.Left(str.Find(_T('.')));
	}


	if (bMakeUpper)
		str.MakeUpper();

	return str;
}

BOOL Utils::LoadFileFromLocal(LPCTSTR pszFileName, LPBYTE &pBuf,DWORD &dwSize)
{	
	FILE *pFile = _tfopen(pszFileName,_T("rb"));
	if(pFile == NULL)
		return FALSE;
	fseek(pFile,0,SEEK_END);
	dwSize = ftell(pFile);
	fseek(pFile,0,SEEK_SET);

	pBuf = new BYTE[dwSize];
	if(pBuf == NULL)
		return FALSE;

	DWORD dwRead = fread(pBuf,1,dwSize,pFile);
	fclose(pFile);

	if(dwRead != dwSize)
	{
		SAFE_DELETE_ARRAY(pBuf);
		return FALSE;
	}

	return TRUE;
}

int Utils::SplitStr(LPCTSTR lpszStr,CStringArray &agStrs,TCHAR chSeparate /*= _T(',')*/)
{
	agStrs.RemoveAll();
    CString strSrc(lpszStr);

	int nLen = _tcslen(lpszStr);

	if(nLen == 0)
		return 0;

	LPTSTR  lpBuf  = (LPTSTR)strSrc.operator LPCTSTR();
	LPTSTR  lpFind = _tcschr(lpBuf, chSeparate);
	CString strTmp;
	while(lpFind != NULL)
	{
		*lpFind = _T('\0');
		strTmp = lpBuf;
		strTmp.TrimLeft();
		strTmp.TrimRight();
		if(!strTmp.IsEmpty())
			agStrs.Add(strTmp);
		lpBuf = lpFind + 1;
		lpFind = _tcschr(lpBuf, chSeparate);
	}

	strTmp = lpBuf;
	strTmp.TrimLeft();
	strTmp.TrimRight();
	if(!strTmp.IsEmpty())
		agStrs.Add(strTmp);

	return agStrs.GetSize();
}

CString Utils::GetModulePath()
{
    CString strExePath;  
    CString strPath;  
    GetModuleFileName(NULL, strPath.GetBufferSetLength(MAX_PATH), MAX_PATH);  
    int nPos = strPath.ReverseFind(_T('\\'));  
    strExePath = strPath.Left(nPos + 1);
    return strExePath;
}

CString Utils::GetAbsolutePath(LPCTSTR lpszFilePath )
{
    CString strAbsoluteFilePath;
    TCHAR szDir[_MAX_DIR];
    TCHAR szDirve[_MAX_DRIVE];	

    _tsplitpath( lpszFilePath,szDirve,NULL,NULL,NULL);	
    if( szDirve[0] == _T('\0') )
    {
        CString strModuleDir = GetModuleDir();
        _tsplitpath( strModuleDir.operator LPCTSTR() , szDirve , szDir , NULL , NULL );	
        strAbsoluteFilePath = szDirve;
        strAbsoluteFilePath += szDir;
        if( lpszFilePath[0] == _T('\\') || lpszFilePath[0] == _T('/') )
            lpszFilePath++;

        strAbsoluteFilePath += lpszFilePath;		
    }
    else
    {
        strAbsoluteFilePath = lpszFilePath;
    }
    return strAbsoluteFilePath;
}

BOOL Utils::GetFilePathInfo(LPCTSTR lpszFile, CStringArray &agInfo)
{
    agInfo.RemoveAll();
    if(lpszFile == NULL)
    {
        return FALSE;
    }

    CString strFilePath = lpszFile;
    int nIndx = strFilePath.ReverseFind('\\');
    CString strFileName = strFilePath;
    CString strExt = _T("");
    if(nIndx != -1)
    {
        strFileName = strFilePath.Right(strFilePath.GetLength()-nIndx -1);
        strFilePath = strFilePath.Left(nIndx);
    }
    else
    {
        strFilePath.Empty();
    }

    nIndx = strFileName.ReverseFind('.');
    if(nIndx != -1)
    {
        strExt = strFileName.Right(strFileName.GetLength()-nIndx);
        strFileName = strFileName.Left(nIndx);
    }

    agInfo.Add(strFilePath);
    agInfo.Add(strFileName);
    agInfo.Add(strExt);

    return TRUE;
}
BOOL Utils::CreateDeepDirectory(LPCTSTR lpszDir)
{
    if(lpszDir == NULL)
        return FALSE;

    CString			strDir = lpszDir;
    HANDLE			hFile;  
    WIN32_FIND_DATA fileinfo;  
    CStringArray    agDir;  
    BOOL			bOK;  
    int				nCount = 0;  
    CString			strTemp= _T("");  


    hFile   =   FindFirstFile(strDir,&fileinfo);  

    // if the file exists and it is a directory  
    if(fileinfo.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY)  
    {  
        //     Directory   Exists   close   file   and   return  
        FindClose(hFile);  
        return   TRUE;  
    }  
    agDir.RemoveAll();  
    for( nCount = 0; nCount < strDir.GetLength(); nCount++ )  
    {  
        if( strDir.GetAt(nCount) != _T('\\') )  
            strTemp += strDir.GetAt(nCount);  
        else  
        {  
            agDir.Add(strTemp);  
            strTemp += _T("\\");  
        }  
        if(nCount ==   strDir.GetLength()-1) 
        {
            agDir.Add(strTemp);  
        }
    }  


    //   Close   the   file  
    FindClose(hFile);  


    // Now lets cycle through the String Array and create each directory in turn  
    for(nCount = 1; nCount < agDir.GetSize(); nCount++)  
    {  
        strTemp = agDir.GetAt(nCount);  
        bOK = CreateDirectory(strTemp,NULL);  

        // If the Directory exists it will return a false  
        if(bOK)
        {
            // If we were successful we set the attributes to normal  
            SetFileAttributes(strTemp,FILE_ATTRIBUTE_NORMAL);  
        }
        else
        {
            if( GetLastError() != ERROR_ALREADY_EXISTS )
            { 	
                agDir.RemoveAll(); 
                return FALSE;
            }  
        }

    }  
    // Now lets see if the directory was successfully created  
    hFile   =   FindFirstFile(strDir,&fileinfo);  

    agDir.RemoveAll();  
    if(fileinfo.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY)  
    {  
        // Directory Exists close file and return  
        FindClose(hFile);  
        return   TRUE;  
    }  
    else  
    {  
        // For Some reason the Function Failed Return FALSE  
        FindClose(hFile);  
        return   FALSE;  
    }  

}


void Utils::GetVersionEnabled(int nModuleInfo, int& nVersion, int& nEnabled)
{
    nVersion = nModuleInfo >> 1;
    nEnabled = nModuleInfo & 0x01;
}


int Utils::GetTuningModuleInfo(int nVersion, int nEnabled)
{
    return (nVersion << 1) | nEnabled;
}


BOOL Utils::CheckStringIsIntNumber(LPCTSTR strCheck)
{
    std::tr1::basic_regex<TCHAR> clRegex(_T("^-?\\d+$"));
    std::wstring strTemp = strCheck;
    return regex_match(strTemp, clRegex);
}


BOOL Utils::CheckValue(int value, int min, int max)
{
    return (value >= min && value <= max);
}


double Utils::Round(double r)
{
    return (r > 0.0) ? floor(r + 0.5) : ceil(r - 0.5);
}

void Utils::CharToTchar(const char * _char, TCHAR * tchar)
{  
    int iLength = MultiByteToWideChar (CP_ACP, 0, _char, strlen (_char) + 1, NULL, 0) ;  
    MultiByteToWideChar (CP_ACP, 0, _char, strlen (_char) + 1, tchar, iLength) ;  
} 

void Utils::TCharTochar(const TCHAR * tchar, char * _char)
{  
    int iLength = WideCharToMultiByte(CP_ACP, 0, tchar, -1, NULL, 0, NULL, NULL);       
    WideCharToMultiByte(CP_ACP, 0, tchar, -1, _char, iLength, NULL, NULL);   
} 

CString Utils::SelectFolder()
{
    CFileFind finder;
    CString path;
    //BOOL fileExist;

    LPITEMIDLIST rootLoation;
    SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &rootLoation);
    if (rootLoation == NULL) {
        return path;
    }

    BROWSEINFO bi;
    ZeroMemory(&bi, sizeof(bi));
    bi.pidlRoot = rootLoation; 
    LPITEMIDLIST targetLocation = SHBrowseForFolder(&bi);

    if (targetLocation != NULL)
    {
        TCHAR targetPath[MAX_PATH];
        ZeroMemory(&targetPath, sizeof(targetPath));
        SHGetPathFromIDList(targetLocation, targetPath);
        path = targetPath;
    }
    return path;
}

int Utils::GetCurrentDateTime()
{
    int nDateTime = 0;

    CTime clTime;
    clTime = CTime::GetCurrentTime();
    
    nDateTime = (clTime.GetYear() - 2000)*100000000
              + clTime.GetMonth()*1000000
              + clTime.GetDay()*10000
              + clTime.GetHour()*100
              + clTime.GetMinute();

    return nDateTime;
}

void Utils::GetConfigFile(TCHAR szPath[MAX_PATH])
{
    GetModuleFileName(NULL,szPath,_MAX_PATH);

    TCHAR *pChar = _tcsrchr(szPath,'\\');

    if(pChar != NULL)
    {
        *pChar = '\0';
    }
    _tcscat_s(szPath,_MAX_PATH,_T("\\PQKernel.ini"));
}

float Utils::GetFloatConfigValue(CString strSection, CString strKey, float fDefVal, TCHAR szPath[_MAX_PATH])
{
    TCHAR szBuf[_MAX_PATH] = {0};
    GetPrivateProfileString(strSection.GetBuffer(0), strKey.GetBuffer(0), _T(""), szBuf, _MAX_PATH, szPath);
    if (CString(szBuf).IsEmpty())
        return fDefVal;
    return (float)_wtof(szBuf);
}
