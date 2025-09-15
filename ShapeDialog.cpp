// ShapeDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Test_DialogPng.h"
#include "ShapeDialog.h"
#include "afxdialogex.h"


// CShapeDialog dialog

IMPLEMENT_DYNAMIC(CShapeDialog, CDialogEx)

CShapeDialog::CShapeDialog(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SHAPEDIALOG, pParent)
{

}

CShapeDialog::~CShapeDialog()
{
}

void CShapeDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CShapeDialog, CDialogEx)
END_MESSAGE_MAP()


// CShapeDialog message handlers
