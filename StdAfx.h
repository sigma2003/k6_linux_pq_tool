// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__4514E4BC_3CBB_41BC_A7C9_6A2A5FC4E353__INCLUDED_)
#define AFX_STDAFX_H__4514E4BC_3CBB_41BC_A7C9_6A2A5FC4E353__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define _WIN32_IE	0x500

// VS2022 upgrade: MFC requires WINVER >= 0x0501, upgraded from 0x0500 (Win2000) to 0x0600 (WinVista)
#ifndef WINVER
#define WINVER 0x0600
#endif

// VS2022 upgrade: MFC requires _WIN32_WINNT >= 0x0501, upgraded from 0x0500 (Win2000) to 0x0600 (WinVista)
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#include <afxcview.h>
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#include <afxmt.h>			// For CMutex class
#include <afxtempl.h>
#endif // _AFX_NO_AFXCMN_SUPPORT


//#define CUSTOMER
//#define CUSTOMER_UNLOCK_PAGE

#ifdef CUSTOMER
//#define CHINA
#endif

// #ifndef ULONG_PTR
// #define ULONG_PTR unsigned long*
// #endif

//#define for if (0); else for
#define UWM_ADD_CHAR			WM_USER + 1
#define UWM_VSCROLL				WM_USER + 2
#define UWM_HSCROLL				WM_USER + 3
#define UWM_SPIN_MOUSE_EVENT	WM_USER + 4


#define ROUND(X)	(int)((X) +0.5)
// VS2022 upgrade: removed #define round(n, d) — conflicts with std::round() in C++17 <cmath>
// #define round(n, d) ((n>0)?((2*(n)+(d))/(2*(d))):((-1)*((-2*(n)+(d))/(2*(d)))))
#define ROUNDM(X)	(int)((X) -0.5)
#include "Global.h"

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__4514E4BC_3CBB_41BC_A7C9_6A2A5FC4E353__INCLUDED_)

