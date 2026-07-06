#include "stdafx.h"
#include "AppLogger.h"

CCriticalSection CAppLogger::s_lock;
LogLevel CAppLogger::s_logLevel = LOG_LEVEL_INFO;  // 默认只输出 INFO 及以上级别

CString CAppLogger::GetLogFilePath()
{
	TCHAR modulePath[MAX_PATH] = {};
	::GetModuleFileName(nullptr, modulePath, MAX_PATH);

	CString logPath(modulePath);
	const int slash = logPath.ReverseFind(_T('\\'));
	if (slash >= 0)
	{
		logPath = logPath.Left(slash + 1);
	}

	const CString dateText = CTime::GetCurrentTime().Format(_T("%Y-%m-%d"));
	logPath += _T("ColorAdjustToolApp_");
	logPath += dateText;
	logPath += _T(".log");
	return logPath;
}

void CAppLogger::WriteLine(LPCTSTR message)
{
	WriteLineEx(message, LOG_LEVEL_INFO, _T(""), _T(""), 0);
}

void CAppLogger::WriteLineEx(LPCTSTR message, LogLevel level, LPCTSTR file, LPCTSTR function, int line)
{
	if (message == nullptr || message[0] == _T('\0'))
	{
		return;
	}

	// 检查日志级别
	if (level < s_logLevel)
	{
		return;  // 低于当前日志级别，不输出
	}

	CSingleLock lock(&s_lock, TRUE);

	const CString logPath = GetLogFilePath();
	CStdioFile logFile;
	if (!logFile.Open(logPath, CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate | CFile::typeText))
	{
		return;
	}

	logFile.SeekToEnd();

	const CTime now = CTime::GetCurrentTime();
	const CString timeText = now.Format(_T("%Y-%m-%d %H:%M:%S"));

	CString msgTrim = message;
	msgTrim.Trim();

	// 获取日志级别字符串
	LPCTSTR levelStr = GetLevelString(level);

	// 提取文件名
	CString strFile = file;
	int nPos = strFile.ReverseFind(_T('\\'));
	if (nPos != -1)
	{
		strFile = strFile.Mid(nPos + 1);
	}

	CString lineText;
	if (!strFile.IsEmpty() && function != nullptr && function[0] != _T('\0') && line > 0)
	{
		// 包含调用者信息和日志级别
		lineText.Format(_T("[%s] [%s] [%s:%s(%d)] %s\n"),
			static_cast<LPCTSTR>(timeText),
			levelStr,
			static_cast<LPCTSTR>(strFile),
			function,
			line,
			static_cast<LPCTSTR>(msgTrim));
	}
	else
	{
		// 不包含调用者信息
		lineText.Format(_T("[%s] [%s] %s\n"),
			static_cast<LPCTSTR>(timeText),
			levelStr,
			static_cast<LPCTSTR>(msgTrim));
	}

	logFile.WriteString(lineText);
}

LPCTSTR CAppLogger::GetLevelString(LogLevel level)
{
	switch (level)
	{
	case LOG_LEVEL_DEBUG: return _T("DEBUG");
	case LOG_LEVEL_INFO:  return _T("INFO");
	case LOG_LEVEL_WARN:  return _T("WARN");
	case LOG_LEVEL_ERROR: return _T("ERROR");
	default:              return _T("UNKNOWN");
	}
}

void CAppLogger::SetLogLevel(LogLevel level)
{
	CSingleLock lock(&s_lock, TRUE);
	s_logLevel = level;
}

LogLevel CAppLogger::GetLogLevel()
{
	CSingleLock lock(&s_lock, TRUE);
	return s_logLevel;
}
