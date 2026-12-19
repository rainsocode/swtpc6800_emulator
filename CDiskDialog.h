#pragma once


// CDiskDialog ダイアログ

class CDiskDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CDiskDialog)

public:
	CDiskDialog(CWnd* pParent = nullptr);   // 標準コンストラクター
	virtual ~CDiskDialog();

	BOOL OnInitDialog();
	afx_msg void OnOK();

// ダイアログ データ
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG4 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()

	HICON m_hIcon;

public:
	CComboBox m_combo;
	CComboBox m_edit0;
	CComboBox m_edit1;
	CComboBox m_edit2;

	afx_msg void OnBnClicked0();
	afx_msg void OnBnClicked1();
	afx_msg void OnBnClicked2();

	afx_msg void OnBnEject0();
	afx_msg void OnBnEject1();
	afx_msg void OnBnEject2();

	void setDOSType(int DOSType);
	int getDOSType();

	void setDisk0Files(CStringArray* m_disk0Files);
	void setDisk1Files(CStringArray* m_disk1Files);
	void setDisk2Files(CStringArray* m_disk2Files);

	void setDisk0FileSelect(int select);
	int getDisk0FileSelect();
	void setDisk1FileSelect(int select);
	int getDisk1FileSelect();
	void setDisk2FileSelect(int select);
	int getDisk2FileSelect();

	void addAtDisk0Top(CString pathName);
	void addAtDisk1Top(CString pathName);
	void addAtDisk2Top(CString pathName);


	int m_DOSType = 0;

	CStringArray* p_Disk0Files;
	CStringArray* p_Disk1Files;
	CStringArray* p_Disk2Files;

	int m_Disk0FileSelect;
	int m_Disk1FileSelect;
	int m_Disk2FileSelect;

	BOOL fileNameIsDuplicated();
};
