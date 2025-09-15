
// Test_DialogPngDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Test_DialogPng.h"
#include "Test_DialogPngDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTest_DialogPngDlg dialog



CTest_DialogPngDlg::CTest_DialogPngDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_TEST_DIALOGPNG_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTest_DialogPngDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTest_DialogPngDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CTest_DialogPngDlg message handlers

BOOL CTest_DialogPngDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	m_pImage = load_image(_T("29.png"));
	render();
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CTest_DialogPngDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CTest_DialogPngDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);
		CRect rc;
		GetClientRect(rc);
		rc.DeflateRect(20, 20);
		dc.FillSolidRect(rc, RGB(255,0,0));
		//CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CTest_DialogPngDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CTest_DialogPngDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	DefWindowProc(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
	return;//CTest_DialogPngDlg::OnLButtonDown(nFlags, point);
}

// Load the PNG file
Image* CTest_DialogPngDlg::load_image(LPCTSTR lpszFile)
{
	HANDLE hFile = ::CreateFile( lpszFile
		, GENERIC_READ | GENERIC_WRITE
		, FILE_SHARE_DELETE | FILE_SHARE_READ | FILE_SHARE_WRITE
		, NULL
		, OPEN_EXISTING
		, NULL
		, NULL
	);
	VERIFY(hFile);

	DWORD dwSize = ::GetFileSize( hFile, NULL);

	HGLOBAL hMem = ::GlobalAlloc(GMEM_FIXED, dwSize);
	LPBYTE pMem = (LPBYTE)::GlobalLock(hMem);
	DWORD dwRead = 0;
	::ReadFile( hFile, pMem, dwSize, &dwRead, NULL);
	::CloseHandle(hFile);
	VERIFY( dwSize != 0 );
	VERIFY( dwRead == dwSize );

	IStream * pStream = NULL;
	::CreateStreamOnHGlobal( hMem, FALSE, &pStream);

	Image * pImage = Image::FromStream(pStream);

	SetWindowPos(&wndNoTopMost, 0, 0, pImage->GetWidth(), pImage->GetHeight(), SWP_NOMOVE | SWP_NOZORDER);
	::GlobalUnlock(hMem);
	pStream->Release();

	return pImage;
}

void CTest_DialogPngDlg::render(void)
{
	if( !IsWindow(m_hWnd) || m_pImage == NULL)
		return;

	int width = m_pImage->GetWidth();
	int height = m_pImage->GetHeight();
	RECT rc;
	::GetWindowRect( m_hWnd, &rc);
	POINT ptSrc = { 0, 0};
	POINT ptWinPos = { rc.left, rc.top};
	SIZE szWin = { width, height };
	BLENDFUNCTION stBlend = { AC_SRC_OVER, 0, 128, AC_SRC_ALPHA };


	HDC hDC = ::GetDC(m_hWnd);
	HDC hdcMemory = ::CreateCompatibleDC(hDC);

	BITMAPINFOHEADER bmih = { 0 };   
	int nBytesPerLine = ((width * 32 + 31) & (~31)) >> 3;
	bmih.biSize = sizeof(BITMAPINFOHEADER);   
	bmih.biWidth = width;   
	bmih.biHeight = height;   
	bmih.biPlanes = 1;   
	bmih.biBitCount = 32;   
	bmih.biCompression = BI_RGB;   
	bmih.biClrUsed = 0;   
	bmih.biSizeImage = nBytesPerLine * height;   

	PVOID pvBits = NULL;   
	HBITMAP hbmpMem = ::CreateDIBSection(NULL, (PBITMAPINFO)&bmih, DIB_RGB_COLORS, &pvBits, NULL, 0);
	ASSERT(hbmpMem != NULL);
	memset( pvBits, 0, width * 4 * height);
	if(hbmpMem)   
	{   
		HGDIOBJ hbmpOld = ::SelectObject( hdcMemory, hbmpMem); 
		Graphics graph(hdcMemory);

		graph.SetPageScale(1.0);
		graph.SetPageUnit(UnitPixel);
		graph.SetSmoothingMode(SmoothingModeNone);

		// Draw the dial
		graph.DrawImage( m_pImage, 0, 0, width, height);
		//graph.DrawRectangle(&Pen(Color(255,0,0)), Rect(40, 40, width-80, height-80));
		//CDC* pDC = CDC::FromHandle(hdcMemory);
		//pDC->FillSolidRect(40, 40, width-80, height-80, RGB(255,0,0));

		::UpdateLayeredWindow( m_hWnd
			, hDC
			, &ptWinPos
			, &szWin
			, hdcMemory
			, &ptSrc
			, 0
			, &stBlend
			, ULW_ALPHA
		);


		graph.ReleaseHDC(hdcMemory);
		::SelectObject( hdcMemory, hbmpOld);   
		::DeleteObject(hbmpMem); 
	}

	::DeleteDC(hdcMemory);
	::DeleteDC(hDC);
}

void CTest_DialogPngDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	Invalidate();

	CDialogEx::OnRButtonDown(nFlags, point);
}


void CTest_DialogPngDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default

	CDialogEx::OnTimer(nIDEvent);
}

void CTest_DialogPngDlg::on_paint(CDC *pDC)
{
	CRect rc;
	GetClientRect(rc);
	rc.DeflateRect(40, 40);
	pDC->FillSolidRect(rc, RGB(255, 0, 0));
}
