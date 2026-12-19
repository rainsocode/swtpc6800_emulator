// resetDialog.cpp : 実装ファイル
//

#include "pch.h"
#include "swtpc6800_emulator.h"
#include "afxdialogex.h"
#include "confirmDialog.h"


// confirmDialog ダイアログ

IMPLEMENT_DYNAMIC(ConfirmDialog, CDialogEx)

ConfirmDialog::ConfirmDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CONFIRM, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_WindowTitle = _T("");
	m_Message = _T("");
}

ConfirmDialog::~ConfirmDialog()
{
}

void ConfirmDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(ConfirmDialog, CDialogEx)
END_MESSAGE_MAP()


// lpDialog メッセージ ハンドラー

BOOL ConfirmDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	SetWindowText(m_WindowTitle);
	SetDlgItemText(IDC_LABEL, m_Message);

	return TRUE;
}
