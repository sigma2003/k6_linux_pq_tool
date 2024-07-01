#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PanelSetLogoDlg.h"
#include "PanelSetDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CPanelSetDlg *g_pPanelSet;
CPanelSetLogoDlg *m_pPanelSetLogo;
/////////////////////////////////////////////////////////////////////////////
// CPanelSetLogoDlg dialog

CPanelSetLogoDlg::CPanelSetLogoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPanelSetLogoDlg::IDD, pParent)
{
        //{{AFX_DATA_INIT(CPanelSetLogoDlg)
        //}}AFX_DATA_INIT
        m_bMouseDown = FALSE;
}

void CPanelSetLogoDlg::DoDataExchange(CDataExchange* pDX)
{
        CDialog::DoDataExchange(pDX);
        //{{AFX_DATA_MAP(CPanelSetLogoDlg)
        //}}AFX_DATA_MAP
        m_pPanelSetLogo = (CPanelSetLogoDlg*) this;
}

BEGIN_MESSAGE_MAP(CPanelSetLogoDlg, CDialog)
        //{{AFX_MSG_MAP(CPanelSetLogoDlg)
        ON_BN_CLICKED(IDC_BTN_LOGO_BG_COLOR, OnLogoBgColor)
        ON_BN_CLICKED(IDC_BTN_LOGO_LOAD, OnLogoLoad)
        ON_BN_CLICKED(IDC_BTN_BMP2BIN, OnBmp2bin)
        ON_WM_HSCROLL()
        ON_WM_PAINT()
        ON_WM_VSCROLL()
        ON_BN_CLICKED(IDC_BTN_SAVE_BMP, OnSaveBmp)
        ON_BN_CLICKED(IDC_BTN_JPEG2BIN, OnJpeg2bin)
        ON_BN_CLICKED(IDC_BTN_LOAD_LOGO_SETTING, OnLoadPanelSet)
        ON_BN_CLICKED(IDC_BTN_GEN_LOGO_SETTING, OnGenPanelSet)
        //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPanelSetLogoDlg message handlers

BOOL CPanelSetLogoDlg::OnInitDialog()
{
        CDialog::OnInitDialog();

        ((CButton*)GetDlgItem(IDC_CHECK_DISPLAY_LOGO))->SetCheck(g_pPanelSet->m_bDisplayLogo);
        //((CButton*)GetDlgItem(IDC_CHECK_KEEP_RATIO))->SetCheck(g_pPanelSet->m_bKeepRatio);

        return TRUE;  // return TRUE unless you set the focus to a control
	  // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPanelSetLogoDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
        WORD wNotify = (WORD)HIWORD(wParam);
        int nCtrlID = (int)LOWORD(wParam);

        switch (wNotify)
        {
                case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
                        if (nCtrlID == 1)
                                return TRUE;
                        else if (nCtrlID == IDC_CHECK_DISPLAY_LOGO)
                        {
                                g_pPanelSet->m_bDisplayLogo = ((CButton*)GetDlgItem(IDC_CHECK_DISPLAY_LOGO))->GetCheck();
                                g_pPanelSet->UpdateItemUI();
                                DrawLogo();
                        }
                        break;
        }
        return CDialog::OnCommand(wParam, lParam);
}

BOOL CPanelSetLogoDlg::PreTranslateMessage(MSG* pMsg)
{
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE)
                return TRUE;
        else
                return CDialog::PreTranslateMessage(pMsg);
}

void CPanelSetLogoDlg::OnLogoBgColor()
{
        CColorDialog cdlg(CC_FULLOPEN);

        if(cdlg.DoModal() == IDOK)
        {
                g_pPanelSet->m_colorLogoBG = cdlg.GetColor();
                g_pPanelSet->SetPanelSetValue();
                DrawLogo();
        }
}

void CPanelSetLogoDlg::OnLogoLoad()
{
        COLORREF cValue = 0, cValueOld = 0, cValueOldOld = 0;
        int nValueR, nValueG, nValueB;
        int nIndex = 0;
        bool bFind = FALSE;
        int nFindWidth = 0;
        int nLogoH = 0, nLogoV = 0;

        CFileDialog dlg(TRUE, "", "logo", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
                "Logo Files (*.gz, *.bin)|*.gz;*.bin|\
                BMP Files (*.bmp)|*.bmp|\
                JPEG Files (*.jpg,*.jpeg,*.jpe,*.jfif)|*.jpg;*.jpeg;*.jpe;*.jfif|\
                GIF Files (*.gif)|*.gif|\
                TIFF Files (*.tif,*.tiff)|*.tif;*.tiff|\
                PNG Files (*.png)|*.png|\
                All Supported Files|*.gz;*.bin;*.bmp;*.jpg;*.jpeg;*.jpe;*.jfif;*.gif;*.tif;*.tiff;*.png|\
                All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
        dlg.m_ofn.nFilterIndex = 7;

        if(dlg.DoModal() == IDOK)
        {
                FILE *fpLogo;
                WORD wHeader;
                BOOL bIsGZ = FALSE, bIsBMP = FALSE;
                char szFile[MAX_PATH], szFileBin[MAX_PATH], szFilePath[MAX_PATH] = "", szParm[MAX_PATH];
                char szFileBinGz[MAX_PATH], szFileGz[MAX_PATH];

                fpLogo = fopen(dlg.GetPathName(), "rb");
                sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
                int nPos = strrchr(szFile, '\\') - szFile + 1;
                strncat(szFilePath, szFile, nPos);
                sprintf(szFileBin, "%stmp.bin", szFilePath);


                if (fread(&wHeader, sizeof(WORD), 1, fpLogo) != 1)
                {
                        fclose(fpLogo);
                        AfxMessageBox("Read file fail!!");
                        return;
                }

                if (wHeader == 0x8B1F)
                {
                        bIsGZ = TRUE;
                        sprintf(szFileBinGz, "%stmp.bin.gz", szFilePath);
                        CopyFile(dlg.GetPathName(), szFileBinGz, FALSE);
                        sprintf(szParm, "-q -d \"%s\"", szFileBinGz);
                        sprintf(szFileBin, "%stmp.bin", szFilePath);
                        GetExeFilePath(szFileGz, "gzip.exe", MAX_PATH);
                        if (!ExtractResource(IDR_GZIP, "GZIP", szFileGz)) { fclose(fpLogo); return; }
                        ShellExecute(this->m_hWnd,"open",szFileGz,szParm,"", SW_HIDE );

                        time_t elapsed_time;
                        time_t start_time = time(NULL);
                        time_t end_time;

                        while(!DeleteFile(szFileGz))
                        {
                                Sleep(10);
                                time(&end_time); // get current time
                                elapsed_time = end_time - start_time; //elapsed time

                                if (elapsed_time > 2) // 2 sec
                                {
                                        break;
                                }
                        }
                        freopen(szFileBin, "rb", fpLogo);
                }
                rewind(fpLogo);

                if (!bIsGZ)
                {
                        if (g_pPanelSet->Image2Bin(szFile, szFileBin, &nLogoH)) // BMP file
                        {
                                bIsBMP = TRUE;
                                freopen(szFileBin, "rb", fpLogo);
                        }
                }

                if (!bIsGZ && !bIsBMP)
                {
                        UINT nFileLength = filelength(fileno(fpLogo));
                        if (nFileLength%256)
                        {
                                fclose(fpLogo);
                                AfxMessageBox("File is not supported!!");
                                return;
                        }
                }

                if (!bIsBMP)
                {
                        while (!feof(fpLogo) && !bFind)
                        {
                                nValueR = getc(fpLogo);
                                nValueB = getc(fpLogo);
                                nValueG = getc(fpLogo);

                                cValue = (nValueG << 16) + (nValueB << 8) + nValueR;

                                // 			if (nIndex == 257)
                                // 				TRACE("Debug\n");

                                if ((nValueR+nValueG+nValueB) == 0xff)
                                {
                                        int width = nIndex;
                                        int line_length_pad = 0;

                                        if((width*3)%4)
                                                line_length_pad=(4-((width*3)%4));
                                        else
                                                line_length_pad=0;

                                        if (line_length_pad == 0 && cValue == 0x000000ff && !bFind)
                                        {
                                                nLogoH = width;
                                                if (width > 1 && cValueOld == 0x00000000 && cValueOldOld != 0x00000000) nLogoH = nLogoH - 1;
                                                bFind = TRUE;
                                        }
                                        else if (line_length_pad == 1 && cValue == 0x0000ff00 && !bFind)
                                        {
                                                nLogoH = width;
                                                bFind = TRUE;
                                        }
                                        else if (line_length_pad == 2 && cValue == 0x00ff0000 && !bFind)
                                        {
                                                nLogoH = width;
                                                bFind = TRUE;
                                        }
                                        //				else if (line_length_pad == 3 && cValue == 0x00000000 && !bFind)
                                        //				{
                                        //					nLogoH = width;
                                        //					bFind = TRUE;
                                        //				}
                                }
                                cValueOldOld = cValueOld;
                                cValueOld = cValue;

                                nIndex++;
                        }

                        if (bFind && (nLogoH > 2000 || nLogoH <2)) bFind = FALSE;

                        if (!bFind)
                        {
                                rewind(fpLogo);
                                nIndex = 0;
                                int nfl = filelength(fileno(fpLogo));
                                long lfpos;

                                while (!feof(fpLogo) && !bFind)
                                {
                                        nValueR = getc(fpLogo);
                                        nValueB = getc(fpLogo);
                                        nValueG = getc(fpLogo);

                                        cValue = (nValueG << 16) + (nValueB << 8) + nValueR;

                                        lfpos = ftell(fpLogo);
                                        if ((nValueR+nValueG+nValueB) == 0x0)
                                        {
                                                int width = nIndex;
                                                int line_length_pad = 0;

                                                if((width*3)%4)
                                                        line_length_pad=(4-((width*3)%4));
                                                else
                                                        line_length_pad=0;

                                                if (line_length_pad == 3)
                                                {
                                                        nLogoH = width;
                                                        int nW = ((nLogoH*3)+255)/256*256;
                                                        if (nfl%nW == 0)
                                                        {
                                                                bFind = TRUE;
                                                                int nH = nfl/nW;
                                                                for (int i = 0; i < nH; i++)
                                                                {
                                                                        fseek(fpLogo, nW*i+width*3, SEEK_SET);
                                                                        nValueR = getc(fpLogo);
                                                                        nValueG = getc(fpLogo);
                                                                        nValueB = getc(fpLogo);

                                                                        if (nValueG+nValueB+nValueR != 0) bFind = FALSE;
                                                                }
                                                                if (bFind) break;
                                                        }
                                                }
                                        }
                                        if (feof(fpLogo)) break;
                                        fseek(fpLogo, lfpos, SEEK_SET);
                                        cValueOld = cValue;

                                        nIndex++;
                                }

                                if (!bFind)
                                {
                                        fseek(fpLogo, 255*3, SEEK_SET);
                                        nValueR = getc(fpLogo);
                                        nValueB = getc(fpLogo);
                                        nValueG = getc(fpLogo);

                                        cValue = (nValueG << 16) + (nValueB << 8) + nValueR;
                                        if (cValue == 0x00000000) nLogoH = 255;
                                        else
                                        {
                                                nLogoH = 256;
                                                for (int j = 0; j <= MAX_LOGO_SIZE_H/256; j++)
                                                {
                                                        nLogoH = 256*(j+1);
                                                        int nW = nLogoH*3;

                                                        if (nfl%nW == 0)
                                                        {
                                                                int nH = nfl/nW;
                                                                int nValueRNext, nValueGNext, nValueBNext, nCount;
                                                                nCount = 0;
                                                                for (int i = 0; i < nW; i++)
                                                                {
                                                                        fseek(fpLogo, nW*(nH/2)+i*3, SEEK_SET);
                                                                        nValueR = getc(fpLogo);
                                                                        nValueB = getc(fpLogo);
                                                                        nValueG = getc(fpLogo);
                                                                        fseek(fpLogo, nW*(nH/2+1)+i*3, SEEK_SET);
                                                                        nValueRNext = getc(fpLogo);
                                                                        nValueBNext = getc(fpLogo);
                                                                        nValueGNext = getc(fpLogo);

                                                                        if (abs(nValueR-nValueRNext) > 32 || abs(nValueG-nValueGNext) > 32 || abs(nValueB-nValueBNext) > 32)
                                                                                nCount++;
                                                                }
                                                                if (nCount < nW/4) bFind = TRUE;
                                                        }
                                                        if (bFind) break;
                                                }
                                        }
                                        bFind = TRUE;
                                }
                        }
                }
                else
                bFind = TRUE;

                rewind(fpLogo);

                if (bFind)
                {
                        if (g_pPanelSet->m_cLogo != NULL)
                        {
                                delete [] g_pPanelSet->m_cLogo;
                                g_pPanelSet->m_cLogo = NULL;
                        }

                        int nMaxWidth = (((nLogoH*3)+255)/256)*256;
                        int nMaxHeight = filelength(fileno(fpLogo))/nMaxWidth;

                        TRACE("nLogoH = %d, nMaxWidth = %d, nMaxHeight = %d, filelength = %d\n", nLogoH, nMaxWidth, nMaxHeight, filelength(fileno(fpLogo)));

                        // 			TRACE("nMaxWidth = %d, nMaxHeight = %d\n", nMaxWidth, nMaxHeight);
                        // Fix logo size
                        nLogoV = nMaxHeight;
                        g_pPanelSet->m_cLogo = new COLORREF[nMaxWidth/3*nMaxHeight+1];
                        g_pPanelSet->m_LogoSize = nMaxWidth/3*nMaxHeight;
                        //m_pPanelSet->m_cLogo = new COLORREF[nMaxWidth*nMaxHeight];

                        nIndex = 0;
                        int nIndexSub = 0;
                        while (!feof(fpLogo))
                        {
                                if (ftell(fpLogo)%nMaxWidth < nMaxWidth/3*3)
                                //if (ftell(fpLogo)%nMaxWidth < nLogoH*3)
                                {
                                        nValueR = getc(fpLogo);
                                        nValueB = getc(fpLogo);
                                        nValueG = getc(fpLogo);

                                        cValue = (nValueB << 16) + (nValueG << 8) + nValueR;
                                        // TRACE("Logo Color Index %d\n", nIndex);
                                        g_pPanelSet->m_cLogo[nIndex] = cValue;
                                        nIndex++;
                                }
                                else getc(fpLogo);
                        }
                        if (nLogoH && nLogoV)
                        {
                                TRACE("nLogoH = %d, nLogoV = %d\n", nLogoH, nLogoV);
                                if (g_pPanelSet->m_nLogoH != nLogoH || g_pPanelSet->m_nLogoV != nLogoV)
                                {
                                        //if (IDYES==AfxMessageBox("Detect logo size do not match this Panel Set, do you want to reset logo setting?", MB_YESNO|MB_ICONWARNING))
                                        {
                                                g_pPanelSet->m_nLogoSlrH = g_pPanelSet->m_nLogoH = nLogoH;
                                                g_pPanelSet->m_nLogoSlrV = g_pPanelSet->m_nLogoV = nLogoV;
                                                g_pPanelSet->CalcLogoSize();
                                        }
                                }
                                g_pPanelSet->m_bLogoBinLoad = TRUE;

                                DrawLogoBin();
                                g_pPanelSet->CalcAndUpdateLogoItem();
                                g_pPanelSet->UpdateItemUI();
                        }
                }

                fclose(fpLogo);
                if (bIsGZ || bIsBMP) DeleteFile(szFileBin);

                /*
                if (!bFind)
                {
                if (m_cLogo[nLogoV-1][255] == 0x00000000) nLogoH = 255;
                else nLogoH = 256;
                }

                char szText[32];
                sprintf(szText, "%d", nLogoH);
                SetDlgItemText(IDC_EDIT_LOGO_SIZE_H, szText);
                sprintf(szText, "%d", nLogoV);
                SetDlgItemText(IDC_EDIT_LOGO_SIZE_V, szText);

                m_bLogoBinLoad = TRUE;

                DrawLogoBin();
                DrawLogo();
                */
        }
}

void CPanelSetLogoDlg::OnBmp2bin()
{
        CFileDialog dlg(TRUE, "bmp", "logo", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
                "BMP Files (*.bmp)|*.bmp|\
                JPEG Files (*.jpg,*.jpeg,*.jpe,*.jfif)|*.jpg;*.jpeg;*.jpe;*.jfif|\
                GIF Files (*.gif)|*.gif|\
                TIFF Files (*.tif,*.tiff)|*.tif;*.tiff|\
                PNG Files (*.png)|*.png|\
                All Supported Files|*.bmp;*.jpg;*.jpeg;*.jpe;*.jfif;*.gif;*.tif;*.tiff;*.png|\
                All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
        dlg.m_ofn.nFilterIndex = 6;

        if(dlg.DoModal() == IDOK)
        {
                char szFile[MAX_PATH], szFileBin[MAX_PATH], szFilePath[MAX_PATH] = "", szParm[MAX_PATH];
                char szFileBinGz[MAX_PATH], szFileGz[MAX_PATH];
                sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
                int nPos = strrchr(szFile, '\\') - szFile + 1;
                strncat(szFilePath, szFile, nPos);
                sprintf(szFileBin, "%s%s.bin", szFilePath, (LPCTSTR)dlg.GetFileTitle());

                if (g_pPanelSet->Image2Bin(szFile, szFileBin))
                {
                        sprintf(szParm, "-q -f -9 \"%s\"", szFileBin);
                        sprintf(szFileBinGz, "%s.gz", szFileBin);
                        GetExeFilePath(szFileGz, "gzip.exe", MAX_PATH);
                        if (!ExtractResource(IDR_GZIP, "GZIP", szFileGz)) return;
                        ShellExecute(this->m_hWnd,"open",szFileGz,szParm,"", SW_HIDE );

                        time_t elapsed_time;
                        time_t start_time = time(NULL);
                        time_t end_time;

                        while(!DeleteFile(szFileGz))
                        {
                                Sleep(10);
                                time(&end_time); // get current time
                                elapsed_time = end_time - start_time; //elapsed time

                                if (elapsed_time > 2) // 2 sec
                                {
                                        break;
                                }
                        }
                        AfxMessageBox("OK!!");
                }
        }
}

void CPanelSetLogoDlg::DrawLogo()
{
        if (!IsWindowVisible()) return;

        CPoint pt, ptTopLeft, ptBottomRight;
        DPOINT dptValue, dptMax, dptMin;
        CRect rect, rectLogo;
        CDC* pDC=GetDlgItem(IDC_LOGO)->GetDC();
        GetDlgItem(IDC_LOGO)->GetClientRect(&rect);
        CDC MemDC;
        CBitmap MemBitmap, *pOldBit;
        MemDC.CreateCompatibleDC(pDC);
        MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
        pOldBit = MemDC.SelectObject(&MemBitmap);

        CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
        CPen penLogoBG(PS_SOLID, 1, g_pPanelSet->m_colorLogoBG);
        CBrush brushLogoBG(g_pPanelSet->m_colorLogoBG);
        CPen penLogoBGI(PS_SOLID, 1, (0x00ffffff-g_pPanelSet->m_colorLogoBG));
        CBrush brushLogoBGI((0x00ffffff-g_pPanelSet->m_colorLogoBG));

        CPen* ppenOld;
        CBrush* pbrushOld;

        //	ppenOld = LMemDC.SelectObject(&penLogoBG);
        ppenOld = MemDC.SelectObject(&penSys);
        pbrushOld = MemDC.SelectObject(&brushLogoBG);

        MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

        MemDC.SelectObject(pbrushOld);
        MemDC.SelectObject(ppenOld);

        // Set max and min value of region
        int nFrmRate = 2; //nFrmRate = m_pPanelSet->m_nFrmRate;
        dptMin.x = g_pPanelSet->m_nPHDstart[nFrmRate];
        dptMax.x = g_pPanelSet->m_nPHDend[nFrmRate];
        dptMin.y = g_pPanelSet->m_nPVDend[nFrmRate];
        dptMax.y = g_pPanelSet->m_nPVDstart[nFrmRate];

        dptValue.x = g_pPanelSet->m_nLogoDpyH;
        dptValue.y = g_pPanelSet->m_nLogoDpyV;
        TransferValuePoint(&dptValue, dptMin, dptMax, &ptTopLeft, rect, VALUE_TO_POINT);
        dptValue.x = g_pPanelSet->m_nLogoDpyH + ((g_pPanelSet->m_nLogoSlrConfig?g_pPanelSet->m_nLogoSlrH:g_pPanelSet->m_nLogoH)/2);
        dptValue.y = g_pPanelSet->m_nLogoDpyV + (g_pPanelSet->m_nLogoSlrConfig?g_pPanelSet->m_nLogoSlrV:g_pPanelSet->m_nLogoV); // Fix logo size // Fix logo
        TransferValuePoint(&dptValue, dptMin, dptMax, &ptBottomRight, rect, VALUE_TO_POINT);

        if (g_pPanelSet->m_bDisplayLogo)
        {
                if (g_pPanelSet->m_bLogoBinLoad && !m_bMouseDown)
                {
                        MemDC.BitBlt(ptTopLeft.x,ptTopLeft.y, g_pPanelSet->m_nWidth, g_pPanelSet->m_nHeight, &m_MemDC, 0, 0, SRCCOPY);

                        //		LMemDC.SetStretchBltMode(COLORONCOLOR);
                        //		LMemDC.StretchBlt(ptTopLeft.x,ptTopLeft.y,m_nWidth,m_nHeight,&MemDCLogo,0,0,m_nLogoSlrH,m_nLogoSlrV,SRCCOPY);
                        //		LMemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &MemDCLogo, 0, 0, SRCCOPY);
                }
                else
                {
                        rectLogo.SetRect(ptTopLeft, ptBottomRight);
                        MemDC.FillRect(&rectLogo, &brushLogoBGI);
                }
        }

        GetDlgItem(IDC_LOGO)->GetClientRect(&rect);
        pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

        MemDC.SelectObject(pOldBit);
        MemBitmap.DeleteObject();

        GetDlgItem(IDC_LOGO)->ReleaseDC(pDC);
}

void CPanelSetLogoDlg::DrawLogoBin()
{
        if (!IsWindowVisible()) return;

        int i, j; //k;
        CPoint pt, ptTopLeft, ptBottomRight;
        DPOINT dptValue, dptMax, dptMin;
        CRect rect, rectLogo;
        CDC* pDC=GetDlgItem(IDC_LOGO)->GetDC();
        GetDlgItem(IDC_LOGO)->GetClientRect(&rect);
        m_MemDC.DeleteDC();
        m_MemDC.CreateCompatibleDC(pDC);
        m_MemBitmap.DeleteObject();
        m_MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
        m_pOldBit = m_MemDC.SelectObject(&m_MemBitmap);

        CDC MemDC;
        CBitmap MemBitmap, *pOldBit;
        MemDC.CreateCompatibleDC(pDC);
        MemBitmap.DeleteObject();
        MemBitmap.CreateCompatibleBitmap(pDC, g_pPanelSet->m_nLogoH, g_pPanelSet->m_nLogoV); // Fix logo szie
        pOldBit = MemDC.SelectObject(&MemBitmap);

        CPen penLogoBG(PS_SOLID, 1, g_pPanelSet->m_colorLogoBG);
        CBrush brushLogoBG(g_pPanelSet->m_colorLogoBG);
        CPen penLogoBGI(PS_SOLID, 1, (0x00ffffff-g_pPanelSet->m_colorLogoBG));
        CBrush brushLogoBGI((0x00ffffff-g_pPanelSet->m_colorLogoBG));

        CPen* ppenOld;
        CBrush* pbrushOld;

        ppenOld = m_MemDC.SelectObject(&penLogoBG);
        pbrushOld = m_MemDC.SelectObject(&brushLogoBG);

        m_MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

        m_MemDC.SelectObject(pbrushOld);
        m_MemDC.SelectObject(ppenOld);

        // Set max and min value of region
        int nFrmRate = 2; //nFrmRate = m_pPanelSet->m_nFrmRate;
        dptMin.x = 0;
        dptMax.x = g_pPanelSet->m_nPHDend[nFrmRate]-g_pPanelSet->m_nPHDstart[nFrmRate];
        dptMin.y = 0;
        dptMax.y = g_pPanelSet->m_nPVDstart[nFrmRate]-g_pPanelSet->m_nPVDend[nFrmRate];

        dptValue.x = 0;
        dptValue.y = 0;
        TransferValuePoint(&dptValue, dptMin, dptMax, &ptTopLeft, rect, VALUE_TO_POINT);
        dptValue.x = ((g_pPanelSet->m_nLogoSlrConfig?g_pPanelSet->m_nLogoSlrH:g_pPanelSet->m_nLogoH)/2);
        dptValue.y = (g_pPanelSet->m_nLogoSlrConfig?g_pPanelSet->m_nLogoSlrV:g_pPanelSet->m_nLogoV); // Fix logo size // Fix logo
        TransferValuePoint(&dptValue, dptMin, dptMax, &ptBottomRight, rect, VALUE_TO_POINT);

        if (g_pPanelSet->m_bLogoBinLoad)
        {
                g_pPanelSet->m_nWidth = (ptBottomRight.x - ptTopLeft.x), g_pPanelSet->m_nHeight = (ptBottomRight.y - ptTopLeft.y);

                for (i = 0; i < g_pPanelSet->m_nLogoV; i++) // Fix logo size
                {
                        for (j = 0; j < g_pPanelSet->m_nLogoH; j++)
                        {
                                int nValue = i*((g_pPanelSet->m_nLogoH*3+255)/256*256/3)+j;
                                //MemDCBin.SetPixel(j, i, m_pPanelSet->m_cLogo[i*m_pPanelSet->m_nLogoH+j]);
                                if (g_pPanelSet->m_LogoSize >= nValue)
                                        MemDC.SetPixel(j, i, g_pPanelSet->m_cLogo[nValue]);
                        }
                }

                m_MemDC.SetStretchBltMode(STRETCH_HALFTONE);
                m_MemDC.StretchBlt(0, 0, g_pPanelSet->m_nWidth, g_pPanelSet->m_nHeight,&MemDC, 0, 0, g_pPanelSet->m_nLogoH, g_pPanelSet->m_nLogoV,SRCCOPY); // Fix logo size
        }

        MemDC.SelectObject(pOldBit);
        MemBitmap.DeleteObject();

        GetDlgItem(IDC_LOGO)->ReleaseDC(pDC);
}

void CPanelSetLogoDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
        int iPos = pScrollBar->GetScrollPos();

        m_bMouseDown = TRUE;

        switch(nSBCode)
        {
                case SB_LINERIGHT:
                case SB_PAGERIGHT:
                        iPos+=1;
                        break;
                case SB_LINELEFT:
                case SB_PAGELEFT:
                        iPos-=1;
                        break;
                case SB_THUMBTRACK:
                        iPos=nPos;
                        break;
                case SB_ENDSCROLL:
                        m_bMouseDown = FALSE;
                        break;
                default:
                        ;
        }
        pScrollBar->SetScrollPos(iPos);

        switch(pScrollBar->GetDlgCtrlID())
        {
                case IDC_SCROLLBAR_LOGO_DPY_H:
                        g_pPanelSet->m_nLogoDpyH = pScrollBar->GetScrollPos();
                        g_pPanelSet->CalcAndUpdateLogoItem();
                        break;
        }
        // 	g_pPanelSet->Calc();
        if (!m_bMouseDown)
        {
                if (g_pPanelSet->m_bLogoBinLoad) m_pPanelSetLogo->DrawLogoBin();
                g_pPanelSet->UpdateItemUI();
        }

        CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CPanelSetLogoDlg::OnPaint()
{
        CPaintDC dc(this); // device context for painting

        DrawLogo();
        // Do not call CDialog::OnPaint() for painting messages
}

void CPanelSetLogoDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
        int iPos = pScrollBar->GetScrollPos();

        m_bMouseDown = TRUE;

        switch(nSBCode)
        {
                case SB_LINEDOWN:
                        iPos+=1;
                        break;
                case SB_LINEUP:
                        iPos-=1;
                        break;
                case SB_THUMBTRACK:
                        iPos=nPos;
                        break;
                case SB_ENDSCROLL:
                        m_bMouseDown = FALSE;
                        break;
                default:
                        ;
        }
        pScrollBar->SetScrollPos(iPos);

        switch(pScrollBar->GetDlgCtrlID())
        {
                case IDC_SCROLLBAR_LOGO_DPY_V:
                        g_pPanelSet->m_nLogoDpyV = pScrollBar->GetScrollPos();
                        g_pPanelSet->CalcAndUpdateLogoItem();
                        break;
        }
        // 	g_pPanelSet->Calc();
        if (!m_bMouseDown)
        {
                if (g_pPanelSet->m_bLogoBinLoad) m_pPanelSetLogo->DrawLogoBin();
                g_pPanelSet->UpdateItemUI();
        }
        CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CPanelSetLogoDlg::OnSaveBmp()
{
        if (!g_pPanelSet->m_bLogoBinLoad) {AfxMessageBox("No logo loaded!!"); return;}

        CFileDialog dlg(FALSE, "bmp", "Logo", OFN_OVERWRITEPROMPT, "BMP Files (*.bmp)|*.bmp|All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

        if(dlg.DoModal() == IDOK)
        {
                int i, j;
                BYTE *byLogo = new BYTE[g_pPanelSet->m_nLogoH*g_pPanelSet->m_nLogoV*3];

                for (i = 0; i < g_pPanelSet->m_nLogoV; i++) // Fix logo size
                {
                        for (j = 0; j < g_pPanelSet->m_nLogoH; j++)
                        {
                                int nValue = i*((g_pPanelSet->m_nLogoH*3+255)/256*256/3)+j;
                                //MemDCBin.SetPixel(j, i, m_pPanelSet->m_cLogo[i*m_pPanelSet->m_nLogoH+j]);
                                if (g_pPanelSet->m_LogoSize >= nValue)
                                {
                                        int nIndex = (i*g_pPanelSet->m_nLogoH+j)*3;
                                        COLORREF cValue = g_pPanelSet->m_cLogo[nValue];
                                        byLogo[nIndex] = GetBValue(cValue);
                                        byLogo[nIndex+1] = GetGValue(cValue);
                                        byLogo[nIndex+2] = GetRValue(cValue);
                                }
                        }
                }

                FILE *fp;
                fp = fopen(dlg.GetPathName(), "wb");
                if (fp != NULL)
                {
                        WORD wBitCount;
                        DWORD dwPaletteSize=0, dwBmBitsSize=0, dwDIBSize=0;
                        BITMAPINFOHEADER bi;
                        BITMAPFILEHEADER bmfHdr;

                        wBitCount = 24;
                        dwBmBitsSize = ((g_pPanelSet->m_nLogoH * wBitCount + 31) / 32) * 4 * g_pPanelSet->m_nLogoV;

                        bi.biSize = sizeof(BITMAPINFOHEADER);
                        bi.biWidth = g_pPanelSet->m_nLogoH;
                        bi.biHeight = g_pPanelSet->m_nLogoV;
                        bi.biPlanes = 1;
                        bi.biBitCount = wBitCount;
                        bi.biCompression = BI_RGB;
                        bi.biSizeImage = 0;
                        bi.biXPelsPerMeter = 0;
                        bi.biYPelsPerMeter = 0;
                        bi.biClrImportant = 0;
                        bi.biClrUsed = 0;

                        bmfHdr.bfType = 0x4D42;
                        dwDIBSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + dwPaletteSize + dwBmBitsSize;
                        bmfHdr.bfSize = dwDIBSize;
                        bmfHdr.bfReserved1 = 0;
                        bmfHdr.bfReserved2 = 0;
                        bmfHdr.bfOffBits = (DWORD)sizeof(BITMAPFILEHEADER) + (DWORD)sizeof(BITMAPINFOHEADER) + dwPaletteSize;
                        fwrite(&bmfHdr, sizeof(char), sizeof(BITMAPFILEHEADER), fp);
                        fwrite(&bi, sizeof(char), sizeof(BITMAPINFOHEADER), fp);

                        int nWriteLen = (g_pPanelSet->m_nLogoH*3+3)/4*4;
                        for (i = g_pPanelSet->m_nLogoV-1; i >=0; i--)
                        {
                                fwrite(byLogo+i*g_pPanelSet->m_nLogoH*3, sizeof(char), nWriteLen, fp);
                        }

                        fclose(fp);
                }

                delete [] byLogo;
        }
}

void CPanelSetLogoDlg::OnJpeg2bin()
{
        CFileDialog dlg(TRUE, "jpg", "logo", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
                "JPEG Files (*.jpg,*.jpeg)|*.jpg;*.jpeg;|\
                All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir;

        if(dlg.DoModal() == IDOK)
        {
                FILE *fp;

                fp = fopen((LPCTSTR)dlg.GetPathName(), "rb");
                if (fp != NULL)
                {
                        char szFile[MAX_PATH], szFileBin[MAX_PATH], szFilePath[MAX_PATH] = "";
                        sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
                        int nPos = strrchr(szFile, '\\') - szFile + 1;
                        strncat(szFilePath, szFile, nPos);
                        sprintf(szFileBin, "%s%s.bin", szFilePath, (LPCTSTR)dlg.GetFileTitle());

                        FILE *fpout;
                        int i;
                        int nFileLen = filelength(fileno(fp));
                        fpout = fopen(szFileBin, "wb");
                        if (NULL != fpout)
                        {
                                fwrite(&nFileLen, 4, 1, fpout);
                                for(i = 0; i < nFileLen; i++)
                                {
                                        fputc(fgetc(fp), fpout);
                                }
                                AfxMessageBox("OK", MB_ICONINFORMATION);
                                fclose(fpout);
                        }
                        else
                                AfxMessageBox("Create bin file fail!!", MB_ICONERROR);
                        fclose(fp);
                }
                else
                        AfxMessageBox("Create jpeg file fail!!", MB_ICONERROR);
        }
}

void CPanelSetLogoDlg::OnLoadPanelSet()
{
        CFileDialog dlg(TRUE, "h", "logo_setting.h", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Panel Set Files|*.h|All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

        if(dlg.DoModal() == IDOK)
        {
                char szFile[MAX_PATH] = "", szFilePath[MAX_PATH] = "", szFileINI[MAX_PATH] = "";
                sprintf(szFile, "%s", (PCTSTR)dlg.GetPathName());

                if (strstr(szFile, ".bin") != NULL)
                {
                        int nPos = strrchr(szFile, '\\') - szFile + 1;
                        strncat(szFilePath, szFile, nPos);
                        sprintf(szFileINI, "%stmp.ini", szFilePath);
                        PanelSetBin2INI(szFile, szFileINI);
                        g_pPanelSet->LoadPanelSetFile(szFileINI);
                }
                else
                        g_pPanelSet->LoadPanelSetFile(szFile);

                if (strstr(szFile, ".bin") != NULL)
                        DeleteFile(szFileINI);
        }
}

void CPanelSetLogoDlg::OnGenPanelSet()
{
        CFileDialog dlg(FALSE, "h", "logo_setting.h", OFN_OVERWRITEPROMPT, "Panel Set Files |*.h|All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

        if(dlg.DoModal() == IDOK)
        {
                g_pPanelSet->m_szFileName=LOGO_SETTING_FILE;
                g_pPanelSet->SavePanelSet((LPCTSTR)dlg.GetPathName());
        }
}