#pragma once

class CAppLogger
{
public:
	static void WriteLine(LPCTSTR message);

private:
	static CString GetLogFilePath();
	static CCriticalSection s_lock;
};
