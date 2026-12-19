// notifyDialog.cpp : 実装ファイル
//

#include "pch.h"
#include "swtpc6800_emulator.h"
#include "afxdialogex.h"
#include "notifyDialog.h"


// resetDialog ダイアログ

IMPLEMENT_DYNAMIC(NotifyDialog, CDialogEx)

NotifyDialog::NotifyDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_NOTIFY, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_WindowTitle = _T("");
	m_Message = _T("");
}

NotifyDialog::~NotifyDialog()
{
}

void NotifyDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(NotifyDialog, CDialogEx)
END_MESSAGE_MAP()


// lpDialog メッセージ ハンドラー

BOOL NotifyDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	SetWindowText(m_WindowTitle);
	SetDlgItemText(IDC_STATIC, m_Message);

	return TRUE;
}

