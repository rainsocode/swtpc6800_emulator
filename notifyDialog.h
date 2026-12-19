#pragma once
#include "afxdialogex.h"


// lpDialog ダイアログ

class NotifyDialog : public CDialogEx
{
	DECLARE_DYNAMIC(NotifyDialog)

public:
	NotifyDialog(CWnd* pParent = nullptr);   // 標準コンストラクター
	virtual ~NotifyDialog();

	BOOL OnInitDialog();

// ダイアログ データ
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_NOTIFY };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()

public:
	CString m_WindowTitle;
	CString m_Message;
};
