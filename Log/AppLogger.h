#pragma once

enum LogLevel
{
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO = 1,
    LOG_LEVEL_WARN = 2,
    LOG_LEVEL_ERROR = 3,
    LOG_LEVEL_NONE = 4   // 关闭日志
};

class CAppLogger
{
public:
	static void WriteLine(LPCTSTR message);
    static void WriteLineEx(LPCTSTR message, LogLevel level, LPCTSTR file, LPCTSTR function, int line);
    static void SetLogLevel(LogLevel level);
    static LogLevel GetLogLevel();

private:
	static CString GetLogFilePath();
	static CCriticalSection s_lock;
    static LogLevel s_logLevel;  // 当前日志级别
    static LPCTSTR GetLevelString(LogLevel level);
};

#define LOG_DEBUG(msg) CAppLogger::WriteLineEx(msg, LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__)
#define LOG_INFO(msg)  CAppLogger::WriteLineEx(msg, LOG_LEVEL_INFO,  __FILE__, __FUNCTION__, __LINE__)
#define LOG_WARN(msg)  CAppLogger::WriteLineEx(msg, LOG_LEVEL_WARN,  __FILE__, __FUNCTION__, __LINE__)
#define LOG_ERROR(msg) CAppLogger::WriteLineEx(msg, LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__)