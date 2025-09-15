#pragma once


// CShapeDialog dialog

class CShapeDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CShapeDialog)

public:
	CShapeDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CShapeDialog();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SHAPEDIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
