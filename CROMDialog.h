#pragma once


// CROMDialog ダイアログ

class CROMDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CROMDialog)

public:
	CROMDialog(CWnd* pParent = nullptr);   // 標準コンストラクター
	virtual ~CROMDialog();

	BOOL OnInitDialog();
	afx_msg void OnOK();

// ダイアログ データ
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG5 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()

	HICON m_hIcon;

public:
	CComboBox m_combo;
	CComboBox m_edit0;

	afx_msg void OnBnClicked0();

	afx_msg void OnBnEject0();

	void setUseMPS(int useMPS);
	int getUseMPS();

	void setROMFiles(CStringArray* pathNames);

	void setROMFileSelect(int select);
	int getROMFileSelect();
	void addAtTop(CString pathName);

	int m_UseMPS = 0;

	CStringArray* p_ROMFiles;
	int m_ROMFileSelect;
};
