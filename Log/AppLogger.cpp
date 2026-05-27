#include "stdafx.h"
#include "AppLogger.h"

CCriticalSection CAppLogger::s_lock;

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
	if (message == nullptr || message[0] == _T('\0'))
	{
		return;
	}

	CSingleLock lock(&s_lock, TRUE);

	const CString logPath = GetLogFilePath();
	CStdioFile file;
	if (!file.Open(logPath, CFile::modeWrite | CFile::modeCreate | CFile::modeNoTruncate | CFile::typeText))
	{
		return;
	}

	file.SeekToEnd();

	const CTime now = CTime::GetCurrentTime();
	const CString timeText = now.Format(_T("%Y-%m-%d %H:%M:%S"));
	CString line;
	line.Format(_T("[%s] %s\n"), static_cast<LPCTSTR>(timeText), message);
	file.WriteString(line);
}
