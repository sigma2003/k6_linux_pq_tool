/*
*SPDX-FileContributor:  Connect implementation, modify the read/write register function.
*/
#include "StdAfx.h"
#include "ColorAdjustTool.h"
#include "Connect.h"
#include "math.h"
#include <vector>
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

static HANDLE g_hK6LinuxUart = INVALID_HANDLE_VALUE;
static BOOL g_bK6LinuxInPQMode = FALSE;
static DWORD g_dwK6LinuxBaud = 921600;
static CString g_K6LinuxUartError;
static BOOL g_bK6RxEsc = FALSE;

static CRITICAL_SECTION g_csK6Uart;
static struct K6UartCsInit { K6UartCsInit() { InitializeCriticalSection(&g_csK6Uart); } } g_k6UartCsInit;

struct K6UartLock
{
	K6UartLock() { EnterCriticalSection(&g_csK6Uart); }
	~K6UartLock() { LeaveCriticalSection(&g_csK6Uart); }
};

static HANDLE g_hK6KeepAlive = NULL;
static volatile LONG g_bK6KeepAliveStop = 0;

static void K6LinuxLogBytes(const char* tag, const BYTE* p, DWORD n)
{
	char path[MAX_PATH];
	FILE* fp = NULL;
	DWORD i;
	char* slash;

	GetModuleFileNameA(NULL, path, MAX_PATH);
	slash = strrchr(path, '\\');
	if (slash)
		*(slash + 1) = '\0';
	strcat_s(path, MAX_PATH, "ColorAdjustTool.tlog\\pq_uart_rx.logg");

	if (fopen_s(&fp, path, "a") != 0 || !fp)
		return;

	fprintf(fp, "%s:", tag);
	for (i = 0; i < n; i++)
		fprintf(fp, " %02X", p[i]);
	fprintf(fp, "\n");
	fclose(fp);
}


static void K6LinuxSetWin32Error(LPCTSTR where)
{
    DWORD err = GetLastError();
    g_K6LinuxUartError.Format(_T("%s failed (Win32 error %lu)"), where, (unsigned long)err);
}

CString K6LinuxUartGetLastErrorText()
{
    return g_K6LinuxUartError;
}


static void K6LinuxUartClose()
{
    if (g_hK6LinuxUart != INVALID_HANDLE_VALUE)
    {
        CloseHandle(g_hK6LinuxUart);
        g_hK6LinuxUart = INVALID_HANDLE_VALUE;
    }
}

static BOOL K6LinuxUartOpen(DWORD port, DWORD baud)
{
    K6LinuxUartClose();
    g_K6LinuxUartError.Empty();
    char portName[32] = {0};
    sprintf_s(portName, sizeof(portName), "\\\\.\\COM%lu", (unsigned long)port);
    HANDLE h = CreateFileA(portName, GENERIC_READ | GENERIC_WRITE, 0,
                            NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE) { K6LinuxSetWin32Error(_T("CreateFile(COM)")); return FALSE; }

    DCB dcb = {0};
    dcb.DCBlength = sizeof(dcb);
    if (!GetCommState(h, &dcb)) { K6LinuxSetWin32Error(_T("GetCommState")); CloseHandle(h); return FALSE; }
    dcb.BaudRate = baud;
	g_dwK6LinuxBaud = baud;
    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    dcb.fBinary = TRUE;
    dcb.fOutxCtsFlow = FALSE;
    dcb.fOutxDsrFlow = FALSE;
    dcb.fOutX = FALSE;
    dcb.fInX = FALSE;
    dcb.fRtsControl = RTS_CONTROL_DISABLE;
    dcb.fDtrControl = DTR_CONTROL_DISABLE;
    if (!SetCommState(h, &dcb)) { K6LinuxSetWin32Error(_T("SetCommState")); CloseHandle(h); return FALSE; }

    COMMTIMEOUTS t = {0};
    t.ReadIntervalTimeout = 50;
    t.ReadTotalTimeoutConstant = 500;
    t.ReadTotalTimeoutMultiplier = 0;
    t.WriteTotalTimeoutConstant = 500;
    t.WriteTotalTimeoutMultiplier = 0;
    if (!SetCommTimeouts(h, &t)) { K6LinuxSetWin32Error(_T("SetCommTimeouts")); CloseHandle(h); return FALSE; }
    PurgeComm(h, PURGE_RXCLEAR | PURGE_TXCLEAR);
    g_hK6LinuxUart = h;
    return TRUE;
}

static DWORD K6LinuxUartRecv(BYTE* out, DWORD len)
{
	BYTE raw[4096];
	DWORD done = 0;

	while (done < len)
	{
		DWORD want = len - done;
		DWORD n = 0;
		DWORD i;

		if (want > sizeof(raw))
			want = sizeof(raw);

		if (!ReadFile(g_hK6LinuxUart, raw, want, &n, NULL) || n == 0)
			break;

		for (i = 0; i < n; i++)
		{
			if (g_bK6RxEsc)
			{
				out[done++] = (BYTE)~raw[i];
				g_bK6RxEsc = FALSE;
			}
			else if (raw[i] == 0x12)
				g_bK6RxEsc = TRUE;
			else
				out[done++] = raw[i];
		}
	}
	return done;
}

static BOOL K6LinuxUartWriteFile(const BYTE *buf, DWORD len)
{
    if (g_hK6LinuxUart == INVALID_HANDLE_VALUE || !buf) return FALSE;
    DWORD done = 0;
    while (done < len)
    {
        DWORD n = 0;
        if (!WriteFile(g_hK6LinuxUart, buf + done, len - done, &n, NULL) || n == 0)
            return FALSE;
        done += n;
    }
    return TRUE;
}

static BOOL K6LinuxUartWritePacket(const BYTE* pkt, DWORD len)
{
	std::vector<BYTE> enc;
	DWORD i;

	enc.reserve(len * 2);
	for (i = 0; i < len; i++)
	{
		BYTE b = pkt[i];

		if (b == 0x11 || b == 0x12 || b == 0x13)
		{
			enc.push_back(0x12);
			enc.push_back((BYTE)~b);
		}
		else
			enc.push_back(b);
	}

	g_bK6RxEsc = FALSE;
	return K6LinuxUartWriteFile(&enc[0], (DWORD)enc.size());
}

static BOOL K6LinuxUartReadFile(BYTE* buf, DWORD len)
{
	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE || !buf)
		return FALSE;
	return K6LinuxUartRecv(buf, len) == len;
}

static BOOL K6LinuxUartReadReg(DWORD addr, DWORD *value)
{
	K6UartLock lock;
    if (!value || g_hK6LinuxUart == INVALID_HANDLE_VALUE) return FALSE;
    BYTE cmd[9] = {0xFA, 0x00, 0x09, 0x12,
                   (BYTE)(addr >> 24), (BYTE)(addr >> 16),
                   (BYTE)(addr >> 8), (BYTE)addr, 0};
    for (int i = 0; i < 8; ++i) cmd[8] = (BYTE)(cmd[8] + cmd[i]);
    PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
    if (!K6LinuxUartWritePacket(cmd, sizeof(cmd))) return FALSE;
    BYTE reply[4] = {0};
    if (!K6LinuxUartReadFile(reply, sizeof(reply))) return FALSE;
    // Interpret the four response bytes in little-endian order.
    *value = (DWORD)reply[0] | ((DWORD)reply[1] << 8) |
             ((DWORD)reply[2] << 16) | ((DWORD)reply[3] << 24);
    return TRUE;
}

static BOOL K6LinuxUartWriteReg(DWORD addr, DWORD value)
{
	K6UartLock lock;
    if (g_hK6LinuxUart == INVALID_HANDLE_VALUE) return FALSE;
    BYTE cmd[13] = {0xFA, 0x00, 0x0D, 0x13,
                    (BYTE)(addr >> 24), (BYTE)(addr >> 16),
                    (BYTE)(addr >> 8), (BYTE)addr,
                    (BYTE)(value >> 24), (BYTE)(value >> 16),
                    (BYTE)(value >> 8), (BYTE)value, 0};
    for (int i = 0; i < 12; ++i) cmd[12] = (BYTE)(cmd[12] + cmd[i]);
    PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
    if (!K6LinuxUartWritePacket(cmd, sizeof(cmd))) return FALSE;
    BYTE ack[2] = {0};
	if (!K6LinuxUartReadFile(ack, sizeof(ack))) return FALSE;
	if (ack[0] != 0xFF) return FALSE;
	if (ack[1] != 0x01)
		K6LinuxLogBytes("writereg nack", ack, sizeof(ack));
	return TRUE;
}

static void K6LinuxUartDrain(DWORD quietMs)
{
	BYTE buf[512];
	DWORD n;
	DWORD start = GetTickCount();
	DWORD last = start;

	while ((GetTickCount() - last) < quietMs && (GetTickCount() - start) < 2000)
	{
		n = 0;
		if (ReadFile(g_hK6LinuxUart, buf, sizeof(buf), &n, NULL) && n > 0)
			last = GetTickCount();
	}
	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
}

static int K6LinuxUartWaitAck(DWORD timeoutMs)
{
	BYTE b;
	DWORD n;
	BOOL gotFF = FALSE;
	DWORD start = GetTickCount();

	while ((GetTickCount() - start) < timeoutMs)
	{
		n = K6LinuxUartRecv(&b, 1);
		if (n == 0)
			continue;
		if (gotFF)
			return b;
		gotFF = (b == 0xFF);
	}
	return -1;
}

static BOOL K6LinuxUartGetDutInfo(DUT_INFO* pInfo)
{
	K6UartLock lock;
	BYTE cmd[5] = { 0xFA, 0x00, 0x05, K6_CMD_GET_DUTINFO, 0 };
	BYTE lenBuf[4];
	BYTE sum = 0;
	BYTE rxSum = 0;
	DWORD len;
	int ack;
	DWORD i;

	if (!pInfo || g_hK6LinuxUart == INVALID_HANDLE_VALUE)
		return FALSE;

	for (i = 0; i < 4; i++)
		cmd[4] = (BYTE)(cmd[4] + cmd[i]);

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
	if (!K6LinuxUartWritePacket(cmd, sizeof(cmd)))
		return FALSE;

	ack = K6LinuxUartWaitAck(1000);
	if (ack != 0x01)
	{
		K6LinuxLogBytes("dutinfo nack", (const BYTE*)&ack, 1);
		return FALSE;
	}

	if (!K6LinuxUartReadFile(lenBuf, sizeof(lenBuf)))
		return FALSE;
	len = ((DWORD)lenBuf[0] << 24) | ((DWORD)lenBuf[1] << 16) |
		((DWORD)lenBuf[2] << 8) | (DWORD)lenBuf[3];
	if (len != sizeof(DUT_INFO))
	{
		K6LinuxLogBytes("dutinfo bad len", lenBuf, sizeof(lenBuf));
		K6LinuxUartDrain(100);
		return FALSE;
	}

	if (!K6LinuxUartReadFile((BYTE*)pInfo, len))
		return FALSE;
	if (!K6LinuxUartReadFile(&rxSum, 1))
		return FALSE;

	for (i = 0; i < len; i++)
		sum = (BYTE)(sum + ((BYTE*)pInfo)[i]);
	if (sum != rxSum)
	{
		K6LinuxLogBytes("dutinfo bad sum", &rxSum, 1);
		return FALSE;
	}
	return TRUE;
}

static BOOL K6LinuxUartHandshake()
{
	static const BYTE probe[6] =
	{
		0xFA, 0x00, 0x06,
		0x01, 0x00, 0x01
	};

	BYTE response[2];
	int retry;

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE)
		return FALSE;

	for (retry = 0; retry < 5; retry++)
	{
		response[0] = 0;
		response[1] = 0;

		PurgeComm(g_hK6LinuxUart,
			PURGE_RXCLEAR | PURGE_RXABORT);

		if (!K6LinuxUartWritePacket(probe, sizeof(probe)))
			return FALSE;

		if (K6LinuxUartWaitAck(600) == 0x01)
			return TRUE;

		Sleep(150);
	}

	return FALSE;
}

static void K6LinuxUartPing()
{
	static const BYTE probe[6] = { 0xFA, 0x00, 0x06, 0x01, 0x00, 0x01 };

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
	if (K6LinuxUartWritePacket(probe, sizeof(probe)))
		K6LinuxUartWaitAck(500);
}

static DWORD WINAPI K6LinuxKeepAliveProc(LPVOID)
{
	int i;

	while (!g_bK6KeepAliveStop)
	{
		for (i = 0; i < 20 && !g_bK6KeepAliveStop; i++)
			Sleep(100);

		if (g_bK6KeepAliveStop)
			break;

		K6UartLock lock;
		if (g_bK6LinuxInPQMode && g_hK6LinuxUart != INVALID_HANDLE_VALUE)
			K6LinuxUartPing();
	}
	return 0;
}

static void K6LinuxStartKeepAlive()
{
	if (g_hK6KeepAlive)
		return;
	g_bK6KeepAliveStop = 0;
	g_hK6KeepAlive = CreateThread(NULL, 0, K6LinuxKeepAliveProc, NULL, 0, NULL);
}

static void K6LinuxStopKeepAlive()
{
	if (!g_hK6KeepAlive)
		return;
	g_bK6KeepAliveStop = 1;
	WaitForSingleObject(g_hK6KeepAlive, 3000);
	CloseHandle(g_hK6KeepAlive);
	g_hK6KeepAlive = NULL;
}

static DWORD g_dwK6LinuxPort = 0;

static BOOL K6LinuxEnterPQMode()
{
	static const char cmd[] = "\rkill -49 $(pidof umf)\r";

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE)
		return FALSE;

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR | PURGE_TXCLEAR);

	if (!K6LinuxUartWriteFile((const BYTE*)cmd, (DWORD)strlen(cmd)))
		return FALSE;

	Sleep(800);

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);

	return TRUE;
}

static BOOL K6LinuxUartLeavePQMode()
{
	static const BYTE leaveCmd[6] = { 0xFA, 0x00, 0x06, 0x00, 0x00, 0x00 };
	int retry;

	{
		DWORD tick = GetTickCount();
		K6LinuxLogBytes("leave sent, tick", (const BYTE*)&tick, sizeof(tick));
	}

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE)
		return FALSE;

	for (retry = 0; retry < 3; retry++)
	{
		K6LinuxUartDrain(100);

		if (!K6LinuxUartWritePacket(leaveCmd, sizeof(leaveCmd)))
			return FALSE;

		if (K6LinuxUartWaitAck(800) == 0x01)
		{
			g_bK6LinuxInPQMode = FALSE;
			Sleep(300);
			PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
			return TRUE;
		}

		Sleep(200);
	}

	return FALSE;
}

static void K6LinuxUartSanitizeShell()
{
	static const char cmd[] = "\x11\x15" "stty sane -ixon\r";

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE)
		return;

	K6LinuxUartWriteFile((const BYTE*)cmd, (DWORD)strlen(cmd));
	Sleep(200);
	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);
}

BOOL K6LinuxUartConnect(DWORD port, DWORD baud)
{
	K6UartLock lock;
	int retry;

	g_dwK6LinuxPort = port;

	TeraTermControl(FALSE, (int)port);

	for (retry = 0; retry < 20; retry++)
	{
		Sleep(50);

		if (K6LinuxUartOpen(port, baud))
			break;
	}

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE)
	{
		TeraTermControl(TRUE, (int)port);
		return FALSE;
	}

	if (!K6LinuxEnterPQMode())
	{
		K6LinuxUartClose();

		Sleep(100);
		TeraTermControl(TRUE, (int)port);

		return FALSE;
	}

	if (!K6LinuxUartHandshake())
	{
		K6LinuxUartLeavePQMode();
		K6LinuxUartClose();
		Sleep(200);
		TeraTermControl(TRUE, (int)port);
		return FALSE;
	}

	g_bK6LinuxInPQMode = TRUE;
	g_K6LinuxUartError.Empty();
	K6LinuxStartKeepAlive();
	return TRUE;
}

void K6LinuxUartDisconnect()
{
	K6LinuxStopKeepAlive();

	K6UartLock lock;

	if (g_hK6LinuxUart != INVALID_HANDLE_VALUE && g_bK6LinuxInPQMode)
	{
		BYTE left = (BYTE)K6LinuxUartLeavePQMode();
		K6LinuxLogBytes("leave ok", &left, 1);
		K6LinuxUartSanitizeShell();
	}

	g_bK6LinuxInPQMode = FALSE;

	K6LinuxUartClose();

	Sleep(300);

	if (g_dwK6LinuxPort != 0)
	{
		TeraTermControl(TRUE, (int)g_dwK6LinuxPort);
		g_dwK6LinuxPort = 0;
	}
}

static BOOL K6LinuxUartReadLine(char* buf, int max)
{
	int len = 0;
	BYTE b;
	DWORD n;
	DWORD start = GetTickCount();

	while (len < max - 1 && (GetTickCount() - start) < 3000)
	{
		n = K6LinuxUartRecv(&b, 1);
		if (n == 0)
			continue;
		if (b == '\n')
		{
			buf[len] = '\0';
			return TRUE;
		}
		buf[len++] = (char)b;
	}
	buf[len] = '\0';
	return FALSE;
}



class K6Progress
{
public:
	K6Progress() : m_hWnd(NULL), m_hLabel(NULL), m_hBar(NULL), m_hParent(NULL),
		m_total(0), m_bytesPerSec(92160), m_start(0), m_lastTick(0) {}
	~K6Progress() { Close(); }

	void Open(DWORD baud)
	{
		static BOOL registered = FALSE;
		const int width = 380, height = 120;
		HINSTANCE hInst = AfxGetInstanceHandle();
		HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
		RECT rc = { 0 };

		if (!registered)
		{
			WNDCLASS wc = { 0 };

			InitCommonControls();
			wc.lpfnWndProc = DefWindowProc;
			wc.hInstance = hInst;
			wc.hCursor = LoadCursor(NULL, IDC_WAIT);
			wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
			wc.lpszClassName = _T("K6ProgressWnd");
			RegisterClass(&wc);
			registered = TRUE;
		}

		m_bytesPerSec = (baud >= 9600) ? baud / 10 : 960;

		m_hParent = AfxGetMainWnd() ? AfxGetMainWnd()->GetSafeHwnd() : NULL;
		if (m_hParent)
			GetWindowRect(m_hParent, &rc);
		else
		{
			rc.right = GetSystemMetrics(SM_CXSCREEN);
			rc.bottom = GetSystemMetrics(SM_CYSCREEN);
		}

		m_hWnd = CreateWindowEx(WS_EX_DLGMODALFRAME | WS_EX_TOPMOST, _T("K6ProgressWnd"), _T("Please wait"),
			WS_POPUP | WS_CAPTION,
			rc.left + ((rc.right - rc.left) - width) / 2, rc.top + ((rc.bottom - rc.top) - height) / 2,
			width, height, m_hParent, NULL, hInst, NULL);
		if (!m_hWnd)
			return;

		m_hLabel = CreateWindowEx(0, _T("STATIC"), _T(""), WS_CHILD | WS_VISIBLE,
			16, 10, 340, 34, m_hWnd, NULL, hInst, NULL);
		m_hBar = CreateWindowEx(0, PROGRESS_CLASS, NULL, WS_CHILD | WS_VISIBLE | PBS_SMOOTH,
			16, 52, 340, 18, m_hWnd, NULL, hInst, NULL);
		SendMessage(m_hLabel, WM_SETFONT, (WPARAM)hFont, TRUE);
		SendMessage(m_hBar, PBM_SETRANGE, 0, MAKELPARAM(0, 100));

		ShowWindow(m_hWnd, SW_SHOW);
		if (m_hParent)
			EnableWindow(m_hParent, FALSE);

		SetStatus(_T("Requesting XML from TV..."));
	}

	void SetStatus(LPCTSTR text)
	{
		if (!m_hWnd)
			return;
		SetWindowText(m_hLabel, text);
		Pump();
	}

	void SetTotal(DWORD total)
	{
		m_total = total;
		m_start = GetTickCount();
		m_lastTick = 0;
		Update(0);
	}

	void Update(DWORD done)
	{
		DWORD now = GetTickCount();
		DWORD elapsed = now - m_start;
		DWORD remainSec;
		CString text;

		if (!m_hWnd || m_total == 0)
			return;
		if (done < m_total && m_lastTick != 0 && (now - m_lastTick) < 200)
			return;
		m_lastTick = now ? now : 1;

		if (done >= 16384 && elapsed > 500)
			remainSec = (DWORD)(((ULONGLONG)(m_total - done) * elapsed) / ((ULONGLONG)done * 1000));
		else
			remainSec = (m_total - done) / m_bytesPerSec;
		if (done < m_total && remainSec == 0)
			remainSec = 1;

		text.Format(_T("Receiving XML from TV...\n%lu / %lu KB    about %lu s left"),
			(unsigned long)(done / 1024), (unsigned long)(m_total / 1024), (unsigned long)remainSec);
		SetWindowText(m_hLabel, text);
		SendMessage(m_hBar, PBM_SETPOS, (WPARAM)((ULONGLONG)done * 100 / m_total), 0);
		Pump();
	}

	void Close()
	{
		if (m_hParent)
		{
			EnableWindow(m_hParent, TRUE);
			m_hParent = NULL;
		}
		if (m_hWnd)
		{
			DestroyWindow(m_hWnd);
			m_hWnd = NULL;
		}
	}

private:
	void Pump()
	{
		MSG msg;
		int i;

		for (i = 0; i < 50 && PeekMessage(&msg, m_hWnd, 0, 0, PM_REMOVE); i++)
			DispatchMessage(&msg);
		for (i = 0; i < 50 && PeekMessage(&msg, NULL, WM_PAINT, WM_PAINT, PM_REMOVE); i++)
			DispatchMessage(&msg);
	}

	HWND m_hWnd, m_hLabel, m_hBar, m_hParent;
	DWORD m_total, m_bytesPerSec, m_start, m_lastTick;
};

static BOOL K6LinuxUartFetchFile(const char* remotePath, std::string& out, K6Progress* progress)
{
	K6UartLock lock;
	static const BYTE CMD_GET_FILE = 0x42;
	std::vector<BYTE> pkt;
	BYTE sum = 0;
	size_t pathLen = strlen(remotePath) + 1;
	size_t i;
	DWORD size;
	char line[64];
	char* p;
	unsigned int hdrSize = 0;
	unsigned int tailSum = 0;

	if (pathLen > 250)
	{
		g_K6LinuxUartError = _T("GetFile: path too long");
		return FALSE;
	}

	pkt.resize(4 + pathLen + 1);
	pkt[0] = 0xFA;
	pkt[1] = (BYTE)(pkt.size() >> 8);
	pkt[2] = (BYTE)(pkt.size() & 0xFF);
	pkt[3] = CMD_GET_FILE;
	memcpy(&pkt[4], remotePath, pathLen);
	for (i = 0; i + 1 < pkt.size(); i++)
		pkt[pkt.size() - 1] = (BYTE)(pkt[pkt.size() - 1] + pkt[i]);

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR | PURGE_TXCLEAR);

	if (!K6LinuxUartWritePacket(&pkt[0], (DWORD)pkt.size()))
	{
		g_K6LinuxUartError = _T("GetFile: send request failed");
		return FALSE;
	}

	int ackCode = K6LinuxUartWaitAck(1500);

	if (ackCode < 0)
	{
		g_K6LinuxUartError = _T("GetFile: no ack");
		return FALSE;
	}

	if (ackCode != 0x01)
	{
		g_K6LinuxUartError.Format(_T("GetFile: board error FF %02X"), ackCode);
		return FALSE;
	}

	if (!K6LinuxUartReadLine(line, sizeof(line)) ||
		(p = strstr(line, "PQF:")) == NULL ||
		sscanf_s(p + 4, "%8x", &hdrSize) != 1)
	{
		K6LinuxLogBytes("bad header", (const BYTE*)line, (DWORD)strlen(line));
		g_K6LinuxUartError = _T("GetFile: bad header (see pq_uart_rx.log)");
		return FALSE;
	}

	size = hdrSize;
	if (size > 16 * 1024 * 1024)
	{
		g_K6LinuxUartError.Format(_T("GetFile: bad size %lu"), (unsigned long)size);
		return FALSE;
	}

	if (progress)
		progress->SetTotal(size);

	out.assign(size, '\0');

	DWORD done = 0;

	while (done < size)
	{
		DWORD want = size - done;
		DWORD n = 0;

		if (want > 4096)
			want = 4096;

		n = K6LinuxUartRecv((BYTE*)&out[done], want);
		if (n == 0)
		{
			g_K6LinuxUartError.Format(_T("GetFile: data read failed, got=%lu/%lu"),
				(unsigned long)done, (unsigned long)size);
			return FALSE;
		}

		done += n;
		if (progress)
			progress->Update(done);
	}

	if (!K6LinuxUartReadLine(line, sizeof(line)) ||
		(p = strstr(line, "SUM:")) == NULL ||
		sscanf_s(p + 4, "%2x", &tailSum) != 1)
	{
		g_K6LinuxUartError = _T("GetFile: checksum read failed");
		return FALSE;
	}

	for (i = 0; i < out.size(); i++)
		sum = (BYTE)(sum + (BYTE)out[i]);

	if (sum != (BYTE)tailSum)
	{
		g_K6LinuxUartError = _T("GetFile: data checksum mismatch");
		return FALSE;
	}

	return TRUE;
}

BOOL K6LinuxUartGetFile(const char* remotePath, const char* localPath)
{
	K6UartLock lock;
	std::string xml;
	HANDLE hFile;
	DWORD written = 0;
	BOOL bFetched = FALSE;
	int retry;
	K6Progress progress;

	g_K6LinuxUartError.Empty();

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE || !g_bK6LinuxInPQMode)
	{
		g_K6LinuxUartError = _T("GetFile: not in PQ mode");
		return FALSE;
	}

	K6LinuxUartDrain(100);
	if (!K6LinuxUartHandshake())
	{
		g_bK6LinuxInPQMode = FALSE;
		g_K6LinuxUartError = _T("GetFile: TV left PQ mode, please reconnect");
		return FALSE;
	}

	CString firstErr;

	progress.Open(g_dwK6LinuxBaud);
	for (retry = 0; retry < 3 && !bFetched; retry++)
	{
		if (retry > 0)
		{
			progress.SetStatus(_T("Retrying..."));
			if (retry == 1)
				firstErr = g_K6LinuxUartError;

			K6LinuxUartDrain(300);

			if (!K6LinuxUartHandshake())
			{
				g_K6LinuxUartError.Format(_T("%s (resync failed)"), (LPCTSTR)firstErr);
				return FALSE;
			}
		}
		bFetched = K6LinuxUartFetchFile(remotePath, xml, &progress);
	}

	if (!bFetched)
		return FALSE;

	if (xml.find("<?xml") == std::string::npos || xml.find("<root") == std::string::npos)
	{
		g_K6LinuxUartError.Format(_T("GetFile: received data is not valid XML, size=%u"), (unsigned int)xml.size());
		return FALSE;
	}

	progress.SetStatus(_T("Saving XML..."));
	hFile = CreateFileA(localPath, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
	{
		g_K6LinuxUartError.Format(_T("GetFile: CreateFile failed, error=%lu"), (unsigned long)GetLastError());
		return FALSE;
	}

	if (!WriteFile(hFile, xml.data(), (DWORD)xml.size(), &written, NULL) || written != (DWORD)xml.size())
	{
		g_K6LinuxUartError.Format(_T("GetFile: WriteFile failed, written=%lu/%u"),
			(unsigned long)written, (unsigned int)xml.size());
		CloseHandle(hFile);
		return FALSE;
	}

	CloseHandle(hFile);
	return TRUE;
}

static BYTE K6LinuxChecksum(const BYTE* p, size_t n)
{
	BYTE sum = 0;
	size_t i;

	for (i = 0; i < n; i++)
		sum = (BYTE)(sum + p[i]);
	return sum;
}

static void K6LinuxBuildTuningHeader(BYTE* pkt, BYTE cmd, INT nModule, DWORD totalLen)
{
	pkt[0] = 0xFA;
	pkt[1] = (BYTE)(totalLen >> 8);
	pkt[2] = (BYTE)totalLen;
	pkt[3] = cmd;
	pkt[4] = (BYTE)(nModule >> 8);
	pkt[5] = (BYTE)nModule;
}

static BOOL K6LinuxTuningAck(LPCTSTR what, INT nModule, DWORD timeoutMs)
{
	int ack = K6LinuxUartWaitAck(timeoutMs);

	if (ack == 0x01)
		return TRUE;

	if (ack < 0)
		g_K6LinuxUartError.Format(_T("%s module %d: no ack"), what, nModule);
	else
		g_K6LinuxUartError.Format(_T("%s module %d: board error FF %02X"), what, nModule, ack);
	return FALSE;
}

INT K6LinuxUartReadTuning(INT nModule, LPVOID pBuf, INT nSize)
{
	K6UartLock lock;
	BYTE pkt[K6_TUNING_OVERHEAD];
	BYTE head[4] = { 0 };
	BYTE tail = 0;
	std::vector<BYTE> data;
	DWORD len;

	g_K6LinuxUartError.Empty();

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE || !pBuf || nSize <= 0)
	{
		g_K6LinuxUartError = _T("ReadTuning: invalid argument or not connected");
		return 0;
	}

	K6LinuxBuildTuningHeader(pkt, K6_CMD_TUNING_READ, nModule, sizeof(pkt));
	pkt[sizeof(pkt) - 1] = K6LinuxChecksum(pkt, sizeof(pkt) - 1);

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);

	if (!K6LinuxUartWritePacket(pkt, sizeof(pkt)))
	{
		g_K6LinuxUartError = _T("ReadTuning: send failed");
		return 0;
	}

	if (!K6LinuxTuningAck(_T("ReadTuning"), nModule, K6_TUNING_READ_ACK_MS))
		return 0;

	if (!K6LinuxUartReadFile(head, sizeof(head)))
	{
		g_K6LinuxUartError = _T("ReadTuning: length read failed");
		return 0;
	}

	len = ((DWORD)head[0] << 24) | ((DWORD)head[1] << 16) | ((DWORD)head[2] << 8) | head[3];
	if (len == 0 || len > K6_TUNING_READ_MAX)
	{
		g_K6LinuxUartError.Format(_T("ReadTuning: bad length %lu"), (unsigned long)len);
		return 0;
	}

	data.resize(len);
	if (!K6LinuxUartReadFile(&data[0], len) || !K6LinuxUartReadFile(&tail, 1))
	{
		g_K6LinuxUartError = _T("ReadTuning: data read failed");
		return 0;
	}

	if (K6LinuxChecksum(&data[0], len) != tail)
	{
		g_K6LinuxUartError = _T("ReadTuning: checksum mismatch");
		return 0;
	}

	memcpy(pBuf, &data[0], min(len, (DWORD)nSize));
	return (INT)len;
}

BOOL K6LinuxUartWriteTuning(INT nModule, LPCVOID pBuf, INT nSize)
{
	K6UartLock lock;
	std::vector<BYTE> pkt;
	DWORD total;

	g_K6LinuxUartError.Empty();

	if (g_hK6LinuxUart == INVALID_HANDLE_VALUE || !pBuf || nSize <= 0)
	{
		g_K6LinuxUartError = _T("WriteTuning: invalid argument or not connected");
		return FALSE;
	}

	total = (DWORD)nSize + K6_TUNING_OVERHEAD;
	if (total > K6_MAX_PACKET)
	{
		g_K6LinuxUartError.Format(_T("WriteTuning: %d bytes too large"), nSize);
		return FALSE;
	}

	pkt.resize(total);
	K6LinuxBuildTuningHeader(&pkt[0], K6_CMD_TUNING_WRITE, nModule, total);
	memcpy(&pkt[K6_TUNING_DATA_POS], pBuf, nSize);
	pkt[total - 1] = K6LinuxChecksum(&pkt[0], total - 1);

	PurgeComm(g_hK6LinuxUart, PURGE_RXCLEAR);

	if (!K6LinuxUartWritePacket(&pkt[0], total))
	{
		g_K6LinuxUartError = _T("WriteTuning: send failed");
		return FALSE;
	}

	return K6LinuxTuningAck(_T("WriteTuning"), nModule, K6_TUNING_WRITE_ACK_MS);
}
//extern CMainFrame *g_pMainFrame;

CFrmConnect *g_CFrmConnect = NULL;

CFrmConnect::CFrmConnect(void)
{
	g_CFrmConnect = (CFrmConnect *)this;
	memset(&m_nConnectionCfg, 0, sizeof(CONNECTION_CONFIG));
	m_bTvConnect = FALSE;
}

CFrmConnect::~CFrmConnect(void)
{

}

BOOL CFrmConnect::LoadPQKernelLib()
{
	char szPath[MAX_PATH] = {0};
	#ifdef _DEBUG
		GetExeFilePath(szPath, "PQKernelD.dll", MAX_PATH);
	#else
		GetExeFilePath(szPath, "PQKernel.dll", MAX_PATH);
	#endif
	pKernel = LoadLibrary(szPath);
	if(NULL == pKernel)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Channel DLL (%s),ErrorCode=0x%X."), szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfInitialize = (pfInitialize)GetProcAddress(pKernel,"Initialize");
	if (!m_pfInitialize)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Initialize function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfUnInitialize = (pfUnInitialize)GetProcAddress(pKernel,"UnInitialize");
	if (!m_pfUnInitialize)
	{
		CString strErr;
		strErr.Format(_T("Cannot load UnInitialize function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfConnectDut = (pfConnectDut)GetProcAddress(pKernel,"ConnectDut");
	if (!m_pfConnectDut)
	{
		CString strErr;
	
		strErr.Format(_T("Cannot load ConnectDut function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfConnectCa = (pfConnectCa)GetProcAddress(pKernel,"ConnectCa");
	if (!m_pfConnectCa)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ConnectCa function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfDisConnectDut = (pfDisConnectDut)GetProcAddress(pKernel,"DisConnectDut");
	if (!m_pfDisConnectDut)
	{
		CString strErr;
		strErr.Format(_T("Cannot load DisConnectDut function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfDisConnectCa = (pfDisConnectCa)GetProcAddress(pKernel,"DisConnectCa");
	if (!m_pfDisConnectCa)
	{
		CString strErr;
		strErr.Format(_T("Cannot load DisConnectCa function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfGetDutInfo = (pfGetDutInfo)GetProcAddress(pKernel,"GetDutInfo");
	if (!m_pfGetDutInfo)
	{
		CString strErr;
		strErr.Format(_T("Cannot load GetDutInfo function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfReadTuningModule = (pfReadTuningModule)GetProcAddress(pKernel,"ReadTuningModule");
	if (!m_pfReadTuningModule)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ReadTuningModule function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfWriteTuningModule = (pfWriteTuningModule)GetProcAddress(pKernel,"WriteTuningModule");
	if (!m_pfWriteTuningModule)
	{
		CString strErr;
		strErr.Format(_T("Cannot load WriteTuningModule function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfReadTuningModule = (pfReadTuningModule)GetProcAddress(pKernel,"ReadTuningModule");
	if (!m_pfReadTuningModule)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ReadTuningModule function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfReadRegByAddr = (pfReadRegByAddr)GetProcAddress(pKernel,"ReadRegByAddr");
	if (!m_pfReadRegByAddr)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ReadRegByAddr function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfWriteRegByAddr = (pfWriteRegByAddr)GetProcAddress(pKernel,"WriteRegByAddr");
	if (!m_pfWriteRegByAddr)
	{
		CString strErr;
		strErr.Format(_T("Cannot load WriteRegByAddr function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfWriteTuningXML = (pfWriteTuningXML)GetProcAddress(pKernel,"WriteTuningXML");
	if (!m_pfWriteTuningXML)
	{
		CString strErr;
		strErr.Format(_T("Cannot load WriteTuningXML function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfCali = (pfCali)GetProcAddress(pKernel, "Cali");
	if (!m_pfCali)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Cali function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}
	// 	m_pfkeystoeSwTop = (pfkeystoeSwTop)GetProcAddress(pKernel,"keystoeSwTop");
	// 	if (!m_pfkeystoeSwTop)
	// 	{
	// 		CString strErr;
	// 		strErr.Format(_T("Cannot load keystoeSwTop function (%s),ErrorCode=0x%X."),szPath,GetLastError());
	// 		AfxMessageBox(strErr);
	// 		return FALSE;
	// 	}

	m_pfRegisterUIInterface = (pfRegisterUIInterface)GetProcAddress(pKernel, "RegisterUIInterface");
	if (!m_pfRegisterUIInterface)
	{
		CString strErr;
		strErr.Format(_T("Cannot load RegisterUIInterface function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfSetPonit = (pfSetPonit)GetProcAddress(pKernel, "SetPonit");
	if (!m_pfSetPonit)
	{
		CString strErr;
		strErr.Format(_T("Cannot load SetPonit function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfStartCali = (pfStartCali)GetProcAddress(pKernel, "StartCali");
	if (!m_pfSetPonit)
	{
		CString strErr;
		strErr.Format(_T("Cannot load StartCali function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfStopCali = (pfStopCali)GetProcAddress(pKernel, "StopCali");
	if (!m_pfSetPonit)
	{
		CString strErr;
		strErr.Format(_T("Cannot load StopCali function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfCalibrateHsvRgbLutN6pro = (pfCalibrateHsvRgbLutN6pro)GetProcAddress(pKernel, "CalibrateHsvRgbLutN6pro");
	if (!m_pfCalibrateHsvRgbLutN6pro)
	{
		CString strErr;
		strErr.Format(_T("Cannot load CalibrateHsvRgbLutN6pro function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfCalibrateHsvRgb = (pfCalibrateHsvRgb)GetProcAddress(pKernel, "CalibrateHsvRgb");
	if (!m_pfCalibrateHsvRgb)
	{
		CString strErr;
		strErr.Format(_T("Cannot load CalibrateHsvRgb function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfOpenBin = (pfOpenBin)GetProcAddress(pKernel, "Openbin");
	if (!m_pfOpenBin)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Openbin function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}
	return TRUE;
}

void CFrmConnect::InitPQKernel()
{
	m_pfInitialize();
}

void CFrmConnect::UnInitPQKernel()
{
	m_pfUnInitialize();	
}

void CFrmConnect::FreePQKernelLib()
{
	if(!pKernel)
	{
		FreeLibrary(pKernel);
	}
	return;
}

BOOL CFrmConnect::ConnectTV(DWORD ConnectionType, DWORD Port, DWORD Baudrate, DWORD SocketIP, DWORD SocketPort)
{
	m_nConnectionCfg.m_nConnectionType = ConnectionType;
	m_nConnectionCfg.dwPort = Port;
	m_nConnectionCfg.dwBaudrate = Baudrate;
	m_nConnectionCfg.dwSocketIP = SocketIP;
	m_nConnectionCfg.dwSocketPort = SocketPort;
	m_bLinkBroken = FALSE;

	if (ConnectionType == UART_TYPE)
		return K6LinuxUartConnect(Port, Baudrate);
	BOOL bRet = m_pfConnectDut(&m_nConnectionCfg);
    return bRet;
}

void CFrmConnect::OnLinkBroken(LPCTSTR info)
{
	if (m_bLinkBroken)
		return;

	m_bLinkBroken = TRUE;

	if (AfxGetMainWnd())
		AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_TV_DISCONNECT);

	CString msg;
	msg.Format(_T("%s\nConnection lost, disconnecting."), info);
	AfxMessageBox(msg, MB_ICONERROR);
}

BOOL CFrmConnect::GetDutInfo(DUT_INFO* pRcv)
{
	if (m_nConnectionCfg.m_nConnectionType == UART_TYPE)
		return K6LinuxUartGetDutInfo(pRcv);
	return m_pfGetDutInfo(pRcv);
}

VOID CFrmConnect::WriteRegByAddr(DWORD dwRegAddr, DWORD dwRegData)
{
	BOOL bRet;
	CString stInfo;

	DebugLogPrint("WriteRegByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);

	if (m_nConnectionCfg.m_nConnectionType == UART_TYPE)
	{
		if (m_bLinkBroken)
			return;
		bRet = K6LinuxUartWriteReg(dwRegAddr, dwRegData);
	}
	else
		bRet = m_pfWriteRegByAddr(dwRegAddr, dwRegData);

	if (!bRet)
	{
		stInfo.Format(_T("WriteRegByAddr( RegData:%u, RegAddr:0x%08X)"), dwRegData, dwRegAddr);
		if (m_nConnectionCfg.m_nConnectionType == UART_TYPE)
			OnLinkBroken(stInfo);
		else
			AfxMessageBox(stInfo, MB_ICONERROR);
	}
}

DWORD CFrmConnect::ReadRegByAddr(DWORD dwRegAddr)
{
	BOOL bRet;
	CString stInfo;
	DWORD dwRegData = 0;

	if (m_nConnectionCfg.m_nConnectionType == UART_TYPE)
	{
		if (m_bLinkBroken)
			return 0;
		bRet = K6LinuxUartReadReg(dwRegAddr, &dwRegData);
	}
	else
		bRet = m_pfReadRegByAddr(dwRegAddr, &dwRegData);

	DebugLogPrint("ReadRegByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);

	if (!bRet)
	{
		stInfo.Format(_T("ReadRegByAddr( RegAddr:0x%08X)"), dwRegAddr);
		if (m_nConnectionCfg.m_nConnectionType == UART_TYPE)
			OnLinkBroken(stInfo);
		else
			AfxMessageBox(stInfo, MB_ICONERROR);
	}
	return dwRegData;
}

DWORD CFrmConnect::ReadByteByAddr(DWORD dwRegAddr)
{
	unsigned char remainder = dwRegAddr%4;
	unsigned long tempAdr = dwRegAddr-remainder;
	DWORD dwMask = 0xffffffff;
	BYTE startBit = remainder*8, endBit = startBit+7;

	dwMask = (dwMask >> startBit) << startBit;
	dwMask = (dwMask << (31-endBit)) >> (31-endBit);

	DWORD dwRegData = 0;
	dwRegData = ReadRegByAddr(tempAdr);
	DebugLogPrint("ReadByteByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);
	return (dwRegData & dwMask) >> startBit;
}

DWORD CFrmConnect::ReadMaskByAddr(DWORD dwRegAddr, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadMaskByAddr(0x%08x, %d %d)\r\n", dwRegAddr, nStartBit, nEndBit);
	DWORD dwMask = 0xffffffff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = (dwMask << (31-nEndBit)) >> (31-nEndBit); 
	return ReadRegByAddr(dwRegAddr)&dwMask;
}

void CFrmConnect::WriteByteByAddr(DWORD dwRegAddr, DWORD dwRegData)
{
	DebugLogPrint("WriteRegByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);
	unsigned long tempAdr, tempData;
	unsigned char remainder = dwRegAddr%4;
	DWORD dwMask = 0xffffffff;
	BYTE startBit = remainder*8, endBit = startBit+7;

	dwMask = (dwMask >> startBit) << startBit;
	dwMask = (dwMask << (31-endBit)) >> (31-endBit);

	tempAdr = dwRegAddr-remainder;
	tempData = ReadRegByAddr(tempAdr);
	WriteRegByAddr(tempAdr,(tempData & (~dwMask))+(dwRegData<<startBit));
}

DWORD CFrmConnect::ReadMaskByAddrInverse(DWORD ulAddress, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadMaskByAddrInverse(0x%08x, %d %d)\r\n", ulAddress, nStartBit, nEndBit);
	DWORD dwMask = 0xffffffff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = (dwMask << (31-nEndBit)) >> (31-nEndBit); 
	return ReadRegByAddr(ulAddress)&(~dwMask);
}

DWORD CFrmConnect::ReadByteMaskByAddr(DWORD ulAddress, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadByteMaskByAddr(0x%08x, %d %d)\r\n", ulAddress, nStartBit, nEndBit);
	DWORD dwMask = 0xff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = (dwMask << (7-nEndBit)) >> (7-nEndBit);
	return ReadByteByAddr(ulAddress)&dwMask;
}

DWORD CFrmConnect::ReadByteMaskByAddrInverse(DWORD ulAddress, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadByteMaskByAddrInverse(0x%08x, %d %d)\r\n", ulAddress, nStartBit, nEndBit);
	DWORD dwMask = 0xff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = ((dwMask << (7-nEndBit))& 0x000000ff) >> (7-nEndBit);
	return ReadByteByAddr(ulAddress)&(~dwMask);
}

INT CFrmConnect::ReadTuningModule(INT nModule, INT nCmd, LPVOID pBuf, INT nSize)
{
	INT nRet;

	if (m_nConnectionCfg.m_nConnectionType != UART_TYPE)
		return m_pfReadTuningModule(nModule, nCmd, pBuf, nSize);

	if (m_bLinkBroken || nCmd != BSL_CMD_READ_TUNING_MODULE)
		return 0;

	nRet = K6LinuxUartReadTuning(nModule, pBuf, nSize);
	if (nRet == 0)
		DebugLogPrint("ReadTuningModule(%d): %s\r\n", nModule, (LPCTSTR)K6LinuxUartGetLastErrorText());
	return nRet;
}

BOOL CFrmConnect::WriteTuningModule(INT nModule, INT nCmd, LPVOID pBuf, INT nSize)
{
	BOOL bRet;

	if (m_nConnectionCfg.m_nConnectionType != UART_TYPE)
		return m_pfWriteTuningModule(nModule, nCmd, pBuf, nSize);

	if (m_bLinkBroken || nCmd != BSL_CMD_WRITE_TUNING_MODULE)
		return FALSE;

	bRet = K6LinuxUartWriteTuning(nModule, pBuf, nSize);
	if (!bRet)
		DebugLogPrint("WriteTuningModule(%d): %s\r\n", nModule, (LPCTSTR)K6LinuxUartGetLastErrorText());
	return bRet;
}

BOOL CFrmConnect::RegisterUIInterface(PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData)
{
	DebugLogPrint("RegisterUIInterface(0x%08x, 0x%08x, 0x%08x)\r\n", pPyOutputText, pPyUpdateProgress, pPyTransferData);
	BOOL bRet = m_pfRegisterUIInterface(pPyOutputText, pPyUpdateProgress, pPyTransferData);
	return bRet;
}

VOID CFrmConnect::SetPoint(int nType, LPVOID lpPoints, int nCount)
{
	DebugLogPrint("SetPoint(%d, 0x%08x, %d)\r\n", nType, lpPoints, nCount);
	m_pfSetPonit(nType, lpPoints, nCount);
}

BOOL CFrmConnect::StartCali(int nType, LPVOID lpPara)
{
	DebugLogPrint("StartCali(%d, 0x%08x)\r\n", nType, lpPara);
	BOOL bRet = m_pfStartCali(nType, lpPara);
	return bRet;
}

VOID CFrmConnect::StopCali(int nType)
{
	DebugLogPrint("StopCali(%d)\r\n", nType);
	m_pfStopCali(nType);
}

VOID CFrmConnect::CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut)
{
	DebugLogPrint("CalibrateHsvRgb(0x%08x, %d, 0x%08x, 0x%08x, 0x%08x)\r\n", pMeasureBuf, nMeasureCount, pTargetBuf, pCheckBuf, pDataOut);
	m_pfCalibrateHsvRgb(pMeasureBuf, nMeasureCount, pTargetBuf, pCheckBuf, pDataOut);
}

VOID CFrmConnect::CalibrateHsvRgbLutN6pro(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut)
{
	DebugLogPrint("CalibrateHsvRgbLutN6pro(0x%08x, 0x%08x, 0x%08x, 0x%08x, 0x%08x)\r\n", pFlag, pHSV, pCali, pSCP, pLut);
	m_pfCalibrateHsvRgbLutN6pro(pFlag, pHSV, pCali, pSCP, pLut);
}

VOID CFrmConnect::OpenBin(LPVOID pBuf, int bintype)
{
	DebugLogPrint("OpenBin(0x%08x, %d)\r\n", pBuf, bintype);
	m_pfOpenBin(pBuf, bintype);
}