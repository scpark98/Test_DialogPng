
// Test_DialogPngDlg.h : header file
//

#pragma once

//#include "../../Common/CDialog/ShapeDialog/ShapeDialog.h"

// CTest_DialogPngDlg dialog
class CTest_DialogPngDlg : public CDialogEx
{
// Construction
public:
	CTest_DialogPngDlg(CWnd* pParent = NULL);	// standard constructor

	Image*		m_pImage;
	Image*		load_image(LPCTSTR lpszFile);
	void		render();

	void		on_paint(CDC *pDC);

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TEST_DIALOGPNG_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
