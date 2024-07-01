#include "stdafx.h"
#include "ToolFun.h"

// ==========Enum TeraTerm Window===========
typedef struct _PARAM_ENUM_WND
{
	HWND hwnd;
	TCHAR sz[256];
}PARAM_ENUM_WND;

BOOL CALLBACK enumTeraTermWnd(HWND hwnd, LPARAM lParam)
{ 
	if (NULL == hwnd) return FALSE;

	PARAM_ENUM_WND* pParam = (PARAM_ENUM_WND*)lParam;

	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd) &&
		((GetWindowLong(hwnd, GWL_EXSTYLE)&WS_EX_TOOLWINDOW)!=WS_EX_TOOLWINDOW) &&
		(GetWindowLong(hwnd, GWL_HWNDPARENT)==0))
	{
		TCHAR szCap[256] = {0};
		::GetWindowText(hwnd, szCap, 256);

		if (strstr(szCap, "Tera Term") != NULL && strstr(szCap, pParam->sz) != NULL)
		{
			pParam->hwnd = hwnd;
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CALLBACK enumTeraTermChildComboBox(HWND hwnd, LPARAM lParam)
{ 
	if (hwnd == NULL) return FALSE;

	PARAM_ENUM_WND* pParam = (PARAM_ENUM_WND*)lParam;

	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd))
	{
		TCHAR szCap[256] = {0};

		::GetClassName(hwnd, szCap, 256);		
		if (strcmp(szCap, "ComboBox") == 0)
		{
			int nSel = SendMessage(hwnd, CB_GETCURSEL, 0, 0);
			SendMessage(hwnd, CB_GETLBTEXT, (WPARAM)nSel, (LPARAM)(LPCSTR)szCap);

			if (strstr(szCap, pParam->sz) != NULL)
			{
				pParam->hwnd = hwnd;
				return FALSE;
			}
		}
	}
	return TRUE;
}

BOOL CALLBACK enumFlashToolChildflashLoad(HWND hwnd, LPARAM lParam)
{
	if (hwnd == NULL) return FALSE;

	PARAM_ENUM_WND* pParam = (PARAM_ENUM_WND*)lParam;

	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd))
	{
		TCHAR szCap[256] = {0};
		::GetWindowText(hwnd, szCap, 256);
		if (strstr(szCap, "flash Load") != NULL)
		{
			pParam->hwnd = hwnd;
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CALLBACK enumFlashToolWnd(HWND hwnd, LPARAM lParam)
{ 
	if (NULL == hwnd) return FALSE;
	
	PARAM_ENUM_WND* pParam = (PARAM_ENUM_WND*)lParam;
	
	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd) &&
		((GetWindowLong(hwnd, GWL_EXSTYLE)&WS_EX_TOOLWINDOW)!=WS_EX_TOOLWINDOW) &&
		(GetWindowLong(hwnd, GWL_HWNDPARENT)==0))
	{
		TCHAR szCap[256] = {0};
		::GetWindowText(hwnd, szCap, 256);
		
		if (strstr(szCap, "Flash_Tool") != NULL && strstr(szCap, "connect OK") != NULL && strstr(szCap, pParam->sz) != NULL)
		{
			PARAM_ENUM_WND param;
			memset(&param, 0, sizeof(PARAM_ENUM_WND));
			::EnumChildWindows(hwnd, (WNDENUMPROC)enumFlashToolChildflashLoad, (LPARAM)&param);
			if (NULL != param.hwnd) pParam->hwnd = param.hwnd;
			return FALSE;
		}
	}
	return TRUE;
}

/*
void SendTeraTermConnectCommand()
{
	INPUT kbinput[5];
	ZeroMemory( &kbinput, sizeof(INPUT)*5 );
	
	kbinput[0].type = INPUT_KEYBOARD;
	kbinput[0].ki.wVk = VK_LMENU;
	
	kbinput[1].type = INPUT_KEYBOARD;
	kbinput[1].ki.wVk = 'N';
	
	kbinput[2].type = INPUT_KEYBOARD;
	kbinput[2].ki.wVk = 'E';
	
	kbinput[3].type = INPUT_KEYBOARD;
	kbinput[3].ki.wVk = VK_LMENU;
	kbinput[3].ki.dwFlags = KEYEVENTF_KEYUP;
	
	kbinput[4].type = INPUT_KEYBOARD;
	kbinput[4].ki.wVk = VK_TAB;
	
	::SendInput(5, kbinput, sizeof(INPUT));
}

void SendTeraTermDisconnectCommand()
{
	INPUT kbinput0[3];
	INPUT kbinput1[1];
	ZeroMemory( &kbinput0, sizeof(INPUT)*3 );
	ZeroMemory( &kbinput1, sizeof(INPUT) );
	
	kbinput0[0].type = INPUT_KEYBOARD;
	kbinput0[0].ki.wVk = VK_LMENU;
	
	kbinput0[1].type = INPUT_KEYBOARD;
	kbinput0[1].ki.wVk = 'F';
	
	kbinput0[2].type = INPUT_KEYBOARD;
	kbinput0[2].ki.wVk = VK_LMENU;
	kbinput0[2].ki.dwFlags = KEYEVENTF_KEYUP;
	
	kbinput1[0].type = INPUT_KEYBOARD;
	kbinput1[0].ki.wVk = 'D';


	::SendInput(3, kbinput0, sizeof(INPUT));
	Sleep(10);
	::SendInput(1, kbinput1, sizeof(INPUT));
}

void DisonnectTeraTerm(HWND hwnd, time_t start_time, BOOL bIsIconic)
{
	TCHAR szTitle[256] = _T("");
	int nCount = 0;
	do
	{
		if ((nCount%50)==0) {SendTeraTermDisconnectCommand(); Sleep(10);}
		::GetWindowText(hwnd, szTitle, 256);
		if (strstr(szTitle, "disconnected") != NULL)
		{
			if (bIsIconic) ::ShowWindow(hwnd, SW_SHOWMINIMIZED);
			::SetForegroundWindow(AfxGetMainWnd()->GetSafeHwnd());
			break;
		}
		nCount++;
	}while ((time(NULL) - start_time) <= 1);
}

*/

void ConnectTeraTerm(HWND hwnd, int nPort, time_t start_time)
{
	HWND hwndTTNew = NULL;
	//int nCount = 0;
	PostMessage(hwnd, WM_COMMAND, 0x1C353, 0); // send TeraTerm new connect accelerator
	while (hwndTTNew == NULL)
	{
		if ((time(NULL) - start_time) > 2) break;
		//if ((nCount%50) == 0) {SendTeraTermConnectCommand(); Sleep(10);}
		hwndTTNew = ::FindWindow(NULL, "Tera Term: New connection"); // Find New connection
		//nCount++;
	}
	
	if (NULL == hwndTTNew) return;

	PARAM_ENUM_WND param;
	memset(&param, 0, sizeof(PARAM_ENUM_WND));
	sprintf(param.sz, "COM%d", nPort);
	
	do
	{
		if ((time(NULL) - start_time) > 2) break;
		::EnumChildWindows(hwndTTNew, (WNDENUMPROC)enumTeraTermChildComboBox,(LPARAM)&param); // Find ComboBox
	} while (NULL == param.hwnd);
		
	PostMessage(hwndTTNew, WM_COMMAND, (NULL == param.hwnd)?IDCANCEL:IDOK, 0);
}

void SetTeraTermFG(HWND hwnd, time_t start_time)
{
	while (::IsIconic(hwnd))
	{
		if ((time(NULL) - start_time) > 1) break;
		::ShowWindow(hwnd, SW_SHOWNORMAL);
		Sleep(10);
	}
	::SetForegroundWindow(hwnd);
	while (::GetForegroundWindow() != hwnd)
	{
		if ((time(NULL) - start_time) > 1) break;
		Sleep(10);
	}
}

void TeraTermControl(BOOL bWantConnectTT, int nPort)
{	
	PARAM_ENUM_WND param;
	memset(&param, 0, sizeof(PARAM_ENUM_WND));

	if (bWantConnectTT)
	{
		sprintf(param.sz, "disconnected");
		::EnumWindows((WNDENUMPROC)enumTeraTermWnd,(LPARAM)&param);
		if (NULL == param.hwnd) return;
		time_t start_time = time(NULL);
		ConnectTeraTerm(param.hwnd, nPort, start_time);
		SetTeraTermFG(param.hwnd, start_time);
	}
	else
	{
		sprintf(param.sz, "COM%d", nPort);

		::EnumWindows((WNDENUMPROC)enumTeraTermWnd,(LPARAM)&param);
		if (NULL != param.hwnd)
		{
			PostMessage(param.hwnd, 0x404, 0, 0x20); // Send disconnect message
			//BOOL bIconic = ::IsIconic(param.hwnd);
			//time_t start_time = time(NULL);
			//SetTeraTermFG(param.hwnd, start_time);
			//DisonnectTeraTerm(param.hwnd, start_time, bIconic);
		}
		else
		{
			memset(&param, 0, sizeof(PARAM_ENUM_WND));
			::EnumWindows((WNDENUMPROC)enumFlashToolWnd,(LPARAM)&param);
			if (NULL != param.hwnd)
			{
				PostMessage(param.hwnd, WM_COMMAND, 0x48A, 0x40672);
			}
		}
	}
}
// ==========================================


BOOL ExtractResource(IN int nSourceID, IN LPCTSTR lpResourceType, IN LPCTSTR lpFileName)
{
	HRSRC hRsrc = FindResource(NULL, MAKEINTRESOURCE(nSourceID), TEXT(lpResourceType));
	if (NULL == hRsrc) return FALSE;
	DWORD dwSize = SizeofResource(NULL, hRsrc); 
	if (0 == dwSize) return FALSE;
	HGLOBAL hGlobal = LoadResource(NULL, hRsrc); 
	if (NULL == hGlobal) return FALSE;
	LPVOID pBuffer = LockResource(hGlobal); 
	if (NULL == pBuffer) return FALSE;
	
	BOOL bRt = FALSE;
	FILE* fp = _tfopen(lpFileName, _T("wb"));
	if (fp != NULL)
	{
		if (dwSize == fwrite(pBuffer, sizeof(char), dwSize, fp))
			bRt = TRUE;
	}
	fclose(fp);
	
	return bRt;
}

void HSI2RGB(double Hue, double Saturation, double Intensity, double &r, double &g, double &b)
{
	//20140114 rsm  ag m by hw
	double nY,nU,nV;

	//HW formula..
//	TRACE("Hue=%f,Saturation=%f,Intensity=%f\n",Hue,Saturation,Intensity);
//	if(y==1)
//	TRACE("Hue=%f,cos(Hue)=%f\n",Hue,cos(Hue*PI/180));;
	
	nU=Saturation*cos(Hue*PI/180)+512;
	nV=Saturation*sin(Hue*PI/180)+512;
	nY=Intensity;

	if (nY<=0) nY=0; if(nY>=1023) nY=1023;
	if (nU<=0) nU=0; if(nU>=1023) nU=1023;
	if (nV<=0) nV=0; if(nV>=1023) nV=1023;
	
//	if(y==1)
//	TRACE("(%d,%d):YUV=(%f,%f,%f)\n",x,y,nY,nU,nV);

//	TRACE("nY=%f,nU=%f,nV=%f\n",nY,nU,nV);
	
	r = (nY + 1.371*(nV-512));
	g = (nY - 0.698*(nV-512)-0.336*(nU-512));
	b = (nY + 1.732*(nU-512));

	if (r<=0) r=0; if(r>=1023) r=1023;
	if (g<=0) g=0; if(g>=1023) g=1023;
	if (b<=0) b=0; if(b>=1023) b=1023;
	r=r/4;
	g=g/4;
	b=b/4;
//	TRACE("r=%f,g=%f,b=%f\n",r,g,b);

}
void RGB2HSI(unsigned int r, unsigned int g, unsigned int b, double &Hue, double &Saturation, double &Intensity)
{
	if(r>255 || g>255 || b>255)
	{
		Hue=Saturation=Intensity=0;
		return;
	}
	
	unsigned int nImax, nImin,nSum, nDifference;
	
	nImax = max(r,b);
	nImax = max(nImax,g);
	nImin = min(r,b);
	nImin = min(nImin,g);
	nSum = nImin+nImax;
	nDifference =nImax-nImin;
	
	Intensity = (float)nSum/2;
	
	if (nDifference == 0 || Intensity == 0)
	{
		Saturation = 0;
	}
	else if(Intensity<128)
	{
		Saturation=(255*((float)nDifference/nSum));
	}
	else
	{
		Saturation=(float)(255*((float)nDifference/(510-nSum)));
	}
	
	if(Saturation!=0)
	{
		if(nImax == r && g >= b)
		{
			Hue=(60*((float)g-(float)b)/nDifference);
		}
		else if(nImax == r && g < b)
		{
			Hue=(60*((float)g-(float)b)/nDifference+360);
		}
		else if(nImax == g)
		{
			Hue=(60*((float)b-(float)r)/nDifference+120);
		}
		else if(nImax == b)
		{
			Hue=(60*((float)r-(float)g)/nDifference+240);
		}
	}
	else
	{
		Hue=0;
	}
}

void YCC2RGB(COLORYUV* yuvIn, COLORRGB* rgbOut, double* pdMatrix, BOOL bLimit)
{
	rgbOut->dR = *(pdMatrix+0) * (yuvIn->dY-(bLimit?0:16))+ *(pdMatrix+1) * (yuvIn->dU-128.0)+ *(pdMatrix+2) * (yuvIn->dV-128.0);
	rgbOut->dG = *(pdMatrix+3) * (yuvIn->dY-(bLimit?0:16))+ *(pdMatrix+4) * (yuvIn->dU-128.0)+ *(pdMatrix+5) * (yuvIn->dV-128.0);
	rgbOut->dB = *(pdMatrix+6) * (yuvIn->dY-(bLimit?0:16))+ *(pdMatrix+7) * (yuvIn->dU-128.0)+ *(pdMatrix+8) * (yuvIn->dV-128.0);
	
	if (rgbOut->dR < 0) rgbOut->dR = 0;
	if (rgbOut->dG < 0) rgbOut->dG = 0;
	if (rgbOut->dB < 0) rgbOut->dB = 0;
	if (rgbOut->dR > 255) rgbOut->dR = 255;
	if (rgbOut->dG > 255) rgbOut->dG = 255;
	if (rgbOut->dB > 255) rgbOut->dB = 255;
	
}

/*
BOOL CALLBACK enumProc(HWND hwnd, LPARAM lParam)
{ 
	if (hwnd == NULL)
	{
		return FALSE;
	}

	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd) && ((GetWindowLong(hwnd, GWL_EXSTYLE)&WS_EX_TOOLWINDOW)!=WS_EX_TOOLWINDOW) &&
	(GetWindowLong(hwnd, GWL_HWNDPARENT)==0))
	{
		TCHAR szCap[256] = {0};

		::GetWindowText(hwnd, szCap, 256);

		if (strstr(szCap, "Tera Term") != NULL && strstr(szCap, ((CMainFrame*)lParam)->m_szWndTitle) != NULL && ((CMainFrame*)lParam)->m_bFoundTT == FALSE)
		{
			((CMainFrame*)lParam)->m_hwndTT = hwnd;
			((CMainFrame*)lParam)->m_bFoundTT = TRUE;
		}
		else if (((CMainFrame*)lParam)->m_bFoundTT == FALSE)
		{
			((CMainFrame*)lParam)->m_hwndTT = NULL;
		}

//		AfxMessageBox(szCap);

//		if (strlen(szCap) == 0)
//		{
//			return TRUE;
//		}

//		if (lstrcmp(_T("Program Manager"),szCap) == 0) 
//		{
//			return TRUE;
//		}
//
//		TRACE( " name = %s\n", szCap );

	}
	return TRUE;
}

BOOL CALLBACK enumProcChild(HWND hwnd, LPARAM lParam)
{ 
	if (hwnd == NULL)
	{
		return FALSE;
	}

	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd))
	{
		TCHAR szCap[256] = {0};

		::GetWindowText(hwnd, szCap, 256);

		if (strcmp(szCap, "") == 0)
		{
			int nSel = SendMessage(hwnd, CB_GETCURSEL, 0, 0);
			SendMessage(hwnd, CB_GETLBTEXT, (WPARAM)nSel, (LPARAM)(LPCSTR)szCap);
		}

		if (strstr(szCap, ((CMainFrame*)lParam)->m_szWndTitle) != NULL)
		{
			((CMainFrame*)lParam)->m_bFoundTTCOM = TRUE;
			return FALSE;
		}

	}
	return TRUE;
}

BOOL CALLBACK enumProcOK(HWND hwnd, LPARAM lParam)
{ 
	if (hwnd == NULL)
	{
		return FALSE;
	}

	if (::IsWindow(hwnd) && ::IsWindowVisible(hwnd))
	{
		TCHAR szCap[256] = {0};

		::GetWindowText(hwnd, szCap, 256);

		if (strcmp(szCap, "OK") == 0)
		{
			SendMessage(hwnd, BM_CLICK, 0, 0);
			return FALSE;
		}
	}
	return TRUE;
}
*/

// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::InitialQueue(CWnd* pwndUndoCtrl, 
// 										 CWnd* pwndRedoCtrl, 
// 										 CWnd* pwndMsg, 
// 										 DATA_TYPE *data)
// {
// 	m_pwndUndoCtrl = pwndUndoCtrl;
// 	m_pwndRedoCtrl = pwndRedoCtrl;
// 	m_pwndMsg = pwndMsg;
// 	m_data = data;
// 
// 	RemoveAllQueue();
// 	AddTailQueue(FALSE);
// 	m_nCurQueSel = 0;
// 	m_nCurQueID = 0;
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::AddQueue(IN DATA_TYPE *dataCur/*=NULL*/, BOOL bRedraw/*=TRUE*/)
// {
// 	DATA_TYPE *data;
// 
// 	if (NULL != dataCur)
// 		data = dataCur;
// 	else if (NULL != m_data)
// 		data = m_data;
// 	else return;
// 
// 	int nCount = m_dataList.GetCount();
// 	for (int i = m_nCurQueSel+1; i < nCount; i++)
// 	{
// 		RemoveTailQueue();
// 	}
// 	AddTailQueue(data, bRedraw);
// 
// 	m_nCurQueSel = m_dataList.GetCount()-1;
// 	if (bRedraw) SetQueBtn();
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::AddTailQueue(IN DATA_TYPE *dataCur, BOOL bRedraw/*=TRUE*/)
// {
// 	CDataBase *dataBase = new CDataBase;
// 
// 	BackupData(dataCur, &dataBase->m_data);
// 	dataBase->m_nID = m_nCurQueID = m_nDoCount;
// 	m_dataList.AddTail(dataBase);
// 	m_nDoCount++;
// 	if (m_dataList.GetCount() > m_nMaxHistory) RemoveHeadQueue();
// 
// 	CString strMsg;
// 	strMsg.Format("%d", m_nCurQueID);
// 	if (bRedraw && m_pwndMsg) m_pwndMsg->SetWindowText(strMsg);
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::RemoveTailQueue()
// {
// 	CDataBase *dataBase;
// 	
// 	dataBase = (CDataBase*) m_dataList.GetTail();
// 	m_dataList.RemoveTail();
// 	free(dataBase);
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::RemoveHeadQueue()
// {
// 	CDataBase *dataBase;
// 
// 	dataBase = (CDataBase*) m_dataList.GetHead();
// 	m_dataList.RemoveHead();
// 	free(dataBase);
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::RemoveAllQueue()
// {
// 	int i, nCount;
// 	CDataBase *dataBase;
// 	
// 	nCount = m_dataList.GetCount();
// 	for (i = 0; i < nCount; i++)
// 	{
// 		dataBase = (CDataBase*)m_dataList.GetTail();
// 		free(dataBase);
// 	}
// 	m_dataList.RemoveAll();
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::BackupData(IN DATA_TYPE *dataCur, OUT DATA_TYPE *data)
// {
// 	memcpy(data, dataCur, sizeof(DATA_TYPE));
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::RestoreData(IN DATA_TYPE *data, OUT DATA_TYPE *dataCur)
// {
// 	memcpy(dataCur, data, sizeof(DATA_TYPE));
// }
// 
// template<class DATA_TYPE>
// BOOL CUndoQueue<DATA_TYPE>::GetUndo(DATA_TYPE **data)
// {
// 	if (m_nCurQueSel > 0)
// 	{
// 		m_nCurQueSel -= 1;
// 		
// 		CDataBase *dataBase = (CDataBase*)m_dataList.GetAt(m_dataList.FindIndex(m_nCurQueSel));
// 		*data = &dataBase->m_data;
// 		if (NULL != m_data) RestoreData(&dataBase->m_data, m_data);
// 		m_nCurQueID = dataBase->m_nID;
// 
// 		if (m_pwndMsg)
// 		{
// 			CString strMsg;
// 			strMsg.Format("%d", m_nCurQueID);
// 			m_pwndMsg->SetWindowText(strMsg);
// 		}
// 		SetQueBtn();
// 		return TRUE;
// 	}
// 	return FALSE;
// }
// 
// template<class DATA_TYPE>
// BOOL CUndoQueue<DATA_TYPE>::GetRedo(DATA_TYPE **data) 
// {
// 	if (m_nCurQueSel < m_dataList.GetCount()-1)
// 	{
// 		m_nCurQueSel += 1;
// 		
// 		CDataBase *dataBase = (CDataBase*)m_dataList.GetAt(m_dataList.FindIndex(m_nCurQueSel));
// 		*data = &dataBase->m_data;
// 		if (NULL != m_data) RestoreData(&dataBase->m_data, m_data);
// 		m_nCurQueID = dataBase->m_nID;
// 
// 		if (m_pwndMsg)
// 		{
// 			CString strMsg;
// 			strMsg.Format("%d", m_nCurQueID);
// 			m_pwndMsg->SetWindowText(strMsg);
// 		}
// 		SetQueBtn();
// 		return TRUE;
// 	}
// 	return FALSE;
// }
// 
// template<class DATA_TYPE>
// void CUndoQueue<DATA_TYPE>::SetQueBtn()
// {
// 	// History Control
// 	if (m_pwndUndoCtrl)
// 	{
// 		if (m_nCurQueSel == 0) m_pwndUndoCtrl->EnableWindow(FALSE);
// 		else m_pwndUndoCtrl->EnableWindow(TRUE);
// 	}
// 	if (m_pwndRedoCtrl)
// 	{
// 		if (m_nCurQueSel == m_dataList.GetCount()-1 || m_dataList.IsEmpty()) m_pwndRedoCtrl->EnableWindow(FALSE);
// 		else m_pwndRedoCtrl->EnableWindow(TRUE);
// 	}
// 	if (m_nCurQueSel == m_dataList.GetCount()-1 || m_dataList.IsEmpty()) m_pwndRedoCtrl->EnableWindow(FALSE);
// 	else m_pwndRedoCtrl->EnableWindow(TRUE);
// }

void TransRGB2YUV(OUT int &nY, OUT int &nU, OUT int &nV, IN int nR, IN int nG, IN int nB)
{
	nY = 263 * nR + 516 * nG + 100 * nB + 65536;
	nU = -152 * nR - 298 * nG + 450 * nB + 524288;
	nV = 450 * nR - 377 * nG - 73 * nB + 524288;
	
	nY >>= 10;
	nU >>= 10;
	nV >>= 10;
}