// VideoDecoderHistogram.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderHistogram.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// VideoDecoderHistogram dialog
extern CFrmConnect* g_CFrmConnect;

VideoDecoderHistogram::VideoDecoderHistogram(CWnd* pParent /*=NULL*/)
	: CDialog(VideoDecoderHistogram::IDD, pParent)
{
	int i, j;
	for (i = 0; i < 16; i++)
	{
		m_nBinIndex[i] = (i+1)*16-1;
		for (j = 0; j < Histogram_Num; j++)
		{
			m_dHistogram[j][i] = 0;
			m_dHistogramPer[j][i] = 0;
		}
	}

	for (i = 0; i < 4; i++)
	{
		m_ulHistogramTotal[i] = 0;
	}

	m_Stage_Selection = 0;
}


void VideoDecoderHistogram::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(VideoDecoderHistogram)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(VideoDecoderHistogram, CDialog)
	//{{AFX_MSG_MAP(VideoDecoderHistogram)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BUTTON_HISTOGRAM_GET_VALUE, OnButtonHistogramGetValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// VideoDecoderHistogram message handlers

BOOL VideoDecoderHistogram::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case BN_CLICKED:
			if (nCtrlID == IDC_CHECK_HISTOGRAM_STAGE_SELECTION)
			{
				m_Stage_Selection = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect)
				{
					g_CFrmConnect->WriteByteByAddr(HISTOGRA_STAGE_SELECTION_ADDR, (g_CFrmConnect->ReadByteByAddr(HISTOGRA_STAGE_SELECTION_ADDR)&0xef) + (m_Stage_Selection<<4));
				}
			}
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

int VideoDecoderHistogram::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	
	return 0;
}

void VideoDecoderHistogram::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnLButtonDown(nFlags, point);
}

void VideoDecoderHistogram::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnLButtonUp(nFlags, point);
}

void VideoDecoderHistogram::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	UpdateUI();
}

void VideoDecoderHistogram::UpdateUI()
{
	CMemDCEx MemDC_Histgram_Luma(GetDlgItem(IDC_VD_HISTOGRAM_LUMA));
	CMemDCEx MemDC_Histgram_Sat(GetDlgItem(IDC_VD_HISTOGRAM_SATURATION));
	CMemDCEx MemDC_Histgram_Cb(GetDlgItem(IDC_VD_HISTOGRAM_CB));
	CMemDCEx MemDC_Histgram_Cr(GetDlgItem(IDC_VD_HISTOGRAM_CR));
	draw(MemDC_Histgram_Luma, Histogram_Luma);
	draw(MemDC_Histgram_Sat, Histogram_Saturation);
	draw(MemDC_Histgram_Cb, Histogram_Cb);
	draw(MemDC_Histgram_Cr, Histogram_Cr);

	((CButton*)GetDlgItem(IDC_CHECK_HISTOGRAM_STAGE_SELECTION))->SetCheck(m_Stage_Selection);

}

BOOL VideoDecoderHistogram::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_VD_HISTOGRAM_LUMA)->GetWindowRect(&m_rectHistLuma);
	this->ScreenToClient(&m_rectHistLuma);

	GetDlgItem(IDC_VD_HISTOGRAM_SATURATION)->GetWindowRect(&m_rectHistSat);
	this->ScreenToClient(&m_rectHistSat);

	GetDlgItem(IDC_VD_HISTOGRAM_CB)->GetWindowRect(&m_rectHistCb);
	this->ScreenToClient(&m_rectHistCb);

	GetDlgItem(IDC_VD_HISTOGRAM_CR)->GetWindowRect(&m_rectHistCr);
	this->ScreenToClient(&m_rectHistCr);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void VideoDecoderHistogram::draw(CMemDCEx &MemDC, BYTE bFrameType)
{
	int i, nTemp, addr;
	char szText[32], szAddrText[32];
	CPoint ptStart, ptEnd;
	CRect rect, rectText, rectAddrText;
	TCHAR szStrFrameTitle[4][12] = {"Luma", "Cb", "Cr", "Saturation"};

	MemDC.SetCoord(-16, -32, 272, 272);
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));	

	if(bFrameType == Histogram_Luma)
	{
		addr = 1536;
	}
	else if(bFrameType == Histogram_Saturation)
	{
		addr = 1584;
	}
	else if(bFrameType == Histogram_Cb)
	{
		addr = 1552;
	}
	else if(bFrameType == Histogram_Cr)
	{
		addr = 1568;
	}

	CPen penGrayVirtual(PS_SOLID, 0.5, RGB(56, 56, 48));
	CPen* ppenOld = MemDC.SelectObject(&penGrayVirtual);
	for (i = -1; i < 256; i+=16)
	{
		nTemp = i<0?0:i;
		sprintf(szAddrText, "%x", addr);
		ptStart = MemDC.ValueToPoint(nTemp, 255);
		ptEnd = MemDC.ValueToPoint(nTemp, 0);
		MemDC.DrawLine(ptStart, ptEnd);
		if(i < 255)
		{
			rectAddrText.SetRect(ptEnd.x+2, ptEnd.y, ptEnd.x+22, ptEnd.y+20);
			MemDC.DrawText(szAddrText,rectAddrText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
			addr++;
		}

		
		sprintf(szText, "%d", nTemp);
		ptStart = MemDC.ValueToPoint(255, nTemp);
		ptEnd = MemDC.ValueToPoint(0, nTemp);
		MemDC.DrawLine(ptStart, ptEnd);
		rectText.SetRect(ptEnd.x-25, ptEnd.y-20, ptEnd.x-2, ptEnd.y+20);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}
	MemDC.SelectObject(ppenOld);

	CPoint ptTopLeft, ptBottomRight;
	CBrush brushGray(RGB(128, 128, 128));
	CBrush brushLightMagenta(RGB(192, 128, 192));
		
	for (i = 0 ; i < 16 ; i++)
	{
		ptTopLeft = MemDC.ValueToPoint((i > 0)?(m_nBinIndex[i-1]+1):1, m_dHistogram[bFrameType][i]);
		ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
		MemDC.FillRect(CRect(ptTopLeft, ptBottomRight), &brushGray);
		
		ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
		rectText.SetRect(ptTopLeft.x-5, ptTopLeft.y+20, ptBottomRight.x+5, ptTopLeft.y);

		rectText.top-=40;
		sprintf(szText, "%.1lf%%", m_dHistogramPer[bFrameType][i]);
		MemDC.DrawColorText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W);
	}

	ptStart = MemDC.ValueToPoint(120, 255);
	ptEnd = MemDC.ValueToPoint(160, 270);
	rectText.SetRect(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
	sprintf(szText, "%s", szStrFrameTitle[bFrameType]);
	MemDC->DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_R);

}


void VideoDecoderHistogram::GetHistogram(void)
{
	int i;
	int nIndex = 0;
	unsigned long ulAddress = 0xbe170600;

	if (!g_CFrmConnect->m_bTvConnect) return;


	memset(m_dHistogram, 0, sizeof(double)*Histogram_Num*16);
	memset(m_ulHistogramTotal, 0, sizeof(unsigned long)*Histogram_Num);
	
	for(i=0; i < Histogram_Num; i++)
	{	
		for(nIndex = 0; nIndex < 16; )
		{
			m_dHistogram[i][nIndex] = g_CFrmConnect->ReadByteByAddr(ulAddress+ (i*16) + nIndex);
			m_ulHistogramTotal[i] += m_dHistogram[i][nIndex];
			nIndex++;
		}
	}

	for(i=0; i < Histogram_Num; i++)
	{	
		for(nIndex = 0; nIndex < 16; nIndex++)
		{
			m_dHistogramPer[i][nIndex] = (double)m_dHistogram[i][nIndex]*100/m_ulHistogramTotal[i];
		}
	}
}

void VideoDecoderHistogram::OnButtonHistogramGetValue() 
{
	GetHistogram();
	CMemDCEx MemDC_Histgram_Luma(GetDlgItem(IDC_VD_HISTOGRAM_LUMA));
	CMemDCEx MemDC_Histgram_Sat(GetDlgItem(IDC_VD_HISTOGRAM_SATURATION));
	CMemDCEx MemDC_Histgram_Cb(GetDlgItem(IDC_VD_HISTOGRAM_CB));
	CMemDCEx MemDC_Histgram_Cr(GetDlgItem(IDC_VD_HISTOGRAM_CR));
	draw(MemDC_Histgram_Luma, Histogram_Luma);
	draw(MemDC_Histgram_Sat, Histogram_Saturation);
	draw(MemDC_Histgram_Cb, Histogram_Cb);
	draw(MemDC_Histgram_Cr, Histogram_Cr);
	
}
