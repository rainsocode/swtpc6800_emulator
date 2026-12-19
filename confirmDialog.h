#pragma once
#include "afxdialogex.h"


// lpDialog ダイアログ

class ConfirmDialog : public CDialogEx
{
	DECLARE_DYNAMIC(ConfirmDialog)

public:
	ConfirmDialog(CWnd* pParent = nullptr);   // 標準コンストラクター
	virtual ~ConfirmDialog();

	BOOL OnInitDialog();

// ダイアログ データ
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIRM };
#endif

protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()

public:
	CString m_WindowTitle;
	CString m_Message;
};
