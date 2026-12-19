// CDiskDialog.cpp : 実装ファイル
//

#include "pch.h"
#include "swtpc6800_emulator.h"
#include "afxdialogex.h"
#include "CDiskDialog.h"
#include "notifyDialog.h"

#define REC_HOWMANY 3

// CDiskDialog ダイアログ

IMPLEMENT_DYNAMIC(CDiskDialog, CDialogEx)

CDiskDialog::CDiskDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG4, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	p_Disk0Files = NULL;
	p_Disk1Files = NULL;;
	p_Disk2Files = NULL;;

	m_Disk0FileSelect = 0;
	m_Disk1FileSelect = 0;
	m_Disk2FileSelect = 0;
}

CDiskDialog::~CDiskDialog()
{
}

void CDiskDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO0, m_combo);
	DDX_Control(pDX, IDC_COMBO00, m_edit0);
	DDX_Control(pDX, IDC_COMBO01, m_edit1);
	DDX_Control(pDX, IDC_COMBO02, m_edit2);
}


BEGIN_MESSAGE_MAP(CDiskDialog, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDiskDialog::OnOK)

	ON_BN_CLICKED(IDC_BUTTON00, &CDiskDialog::OnBnClicked0)
	ON_BN_CLICKED(IDC_BUTTON01, &CDiskDialog::OnBnClicked1)
	ON_BN_CLICKED(IDC_BUTTON02, &CDiskDialog::OnBnClicked2)

	ON_BN_CLICKED(IDC_EJECT00, &CDiskDialog::OnBnEject0)
	ON_BN_CLICKED(IDC_EJECT01, &CDiskDialog::OnBnEject1)
	ON_BN_CLICKED(IDC_EJECT02, &CDiskDialog::OnBnEject2)
END_MESSAGE_MAP()


BOOL CDiskDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	m_combo.AddString(_T("FDOS"));
	m_combo.AddString(_T("FLEX"));
	m_combo.SetCurSel(m_DOSType);

	while (p_Disk0Files->GetSize() < REC_HOWMANY)
	{
		p_Disk0Files->Add(_T(""));
	}
	m_edit0.ResetContent();
	for (int i = 0; i < p_Disk0Files->GetSize(); i++)
	{
		if (p_Disk0Files->ElementAt(i) != _T("") && p_Disk0Files->ElementAt(i) != _T("\t"))
			m_edit0.AddString(p_Disk0Files->ElementAt(i));
	}
	m_edit0.SetCurSel(m_Disk0FileSelect);

	while (p_Disk1Files->GetSize() < REC_HOWMANY)
	{
		p_Disk1Files->Add(_T(""));
	}
	m_edit1.ResetContent();
	for (int i = 0; i < p_Disk1Files->GetSize(); i++)
	{
		if (p_Disk1Files->ElementAt(i) != _T("") && p_Disk1Files->ElementAt(i) != _T("\t"))
			m_edit1.AddString(p_Disk1Files->ElementAt(i));
	}
	m_edit1.SetCurSel(m_Disk1FileSelect);

	while (p_Disk2Files->GetSize() < REC_HOWMANY)
	{
		p_Disk2Files->Add(_T(""));
	}
	m_edit2.ResetContent();
	for (int i = 0; i < p_Disk2Files->GetSize(); i++)
	{
		if (p_Disk2Files->ElementAt(i) != _T("") && p_Disk2Files->ElementAt(i) != _T("\t"))
			m_edit2.AddString(p_Disk2Files->ElementAt(i));
	}
	m_edit2.SetCurSel(m_Disk2FileSelect);

	return TRUE;
}

// CDiskDialog メッセージ ハンドラー
void CDiskDialog::OnOK()
{
	// TODO: 在此加入控制項告知處理常式程式碼

	m_DOSType = m_combo.GetCurSel();

	m_Disk0FileSelect = m_edit0.GetCurSel();
	m_Disk1FileSelect = m_edit1.GetCurSel();
	m_Disk2FileSelect = m_edit2.GetCurSel();

	if (fileNameIsDuplicated())
	{
		NotifyDialog dlg;
		dlg.m_WindowTitle = _T("Disk");
		dlg.m_Message = _T("Attempt to install one disk into multiple drives.");
		dlg.DoModal();

		return;  // abort ok function
	}

	CDialogEx::OnOK();
}

#define ID_PUSHBUTTON 3

afx_msg void CDiskDialog::OnBnClicked0()
{
	CFileDialog FDlg(TRUE, NULL, p_Disk0Files->ElementAt(m_Disk0FileSelect),
		OFN_READONLY | OFN_EXPLORER | OFN_ENABLEHOOK,
		_T("DSK Files ( *.DSK )|*.DSK|All Files ( *.* )|*.*||"));

	if (FDlg.DoModal() == IDOK)
	{
		addAtDisk0Top(FDlg.GetPathName());
	}
}

afx_msg void CDiskDialog::OnBnClicked1()
{
	CFileDialog FDlg(TRUE, NULL, p_Disk1Files->ElementAt(m_Disk1FileSelect),
		OFN_READONLY | OFN_EXPLORER | OFN_ENABLEHOOK,
		_T("DSK Files ( *.DSK )|*.DSK|All Files ( *.* )|*.*||"));

	if (FDlg.DoModal() == IDOK)
	{
		addAtDisk1Top(FDlg.GetPathName());
	}
}

afx_msg void CDiskDialog::OnBnClicked2()
{
	CFileDialog FDlg(TRUE, NULL, p_Disk2Files->ElementAt(m_Disk2FileSelect),
		OFN_READONLY | OFN_EXPLORER | OFN_ENABLEHOOK,
		_T("DSK Files ( *.DSK )|*.DSK|All Files ( *.* )|*.*||"));

	if (FDlg.DoModal() == IDOK)
	{
        addAtDisk2Top(FDlg.GetPathName());
	}
}

afx_msg void CDiskDialog::OnBnEject0()
{
	addAtDisk0Top(_T("-"));

}

afx_msg void CDiskDialog::OnBnEject1()
{
	addAtDisk1Top(_T("-"));
}

afx_msg void CDiskDialog::OnBnEject2()
{
	addAtDisk2Top(_T("-"));
}

// CDiskDialog アクセサー
void CDiskDialog::setDOSType(int DOSType)	 // 0:FDOS, 1:FLEX
{
	m_DOSType = DOSType;
}

int CDiskDialog::getDOSType()	 // 0:FDOS, 1:FLEX
{
	return m_DOSType;
}

void CDiskDialog::setDisk0Files(CStringArray* pathNames)
{
	p_Disk0Files = pathNames;
}

void CDiskDialog::setDisk1Files(CStringArray* pathNames)
{
	p_Disk1Files = pathNames;
}

void CDiskDialog::setDisk2Files(CStringArray* pathNames)
{
	p_Disk2Files = pathNames;
}

void CDiskDialog::setDisk0FileSelect(int select)
{
	m_Disk0FileSelect = select;
}

void CDiskDialog::setDisk1FileSelect(int select)
{
	m_Disk1FileSelect = select;
}

void CDiskDialog::setDisk2FileSelect(int select)
{
	m_Disk2FileSelect = select;
}

int CDiskDialog::getDisk0FileSelect()

{
	return m_Disk0FileSelect;
}

int CDiskDialog::getDisk1FileSelect()

{
	return m_Disk1FileSelect;
}

int CDiskDialog::getDisk2FileSelect()

{
	return m_Disk2FileSelect;
}

BOOL CDiskDialog::fileNameIsDuplicated()	// check if there is file name collision
{
	CString disk0Name = p_Disk0Files->ElementAt(m_Disk0FileSelect);
	CString disk1Name = p_Disk1Files->ElementAt(m_Disk1FileSelect);
	CString disk2Name = p_Disk2Files->ElementAt(m_Disk2FileSelect);

	BOOL dup = FALSE;


	if (disk0Name != _T("-"))
	{
		if (disk0Name == disk1Name)  dup = TRUE;
		if (disk0Name == disk2Name)  dup = TRUE;
	}

	if (disk1Name != _T("-"))
	{
		if (disk1Name == disk0Name)  dup = TRUE;
		if (disk1Name == disk2Name)  dup = TRUE;
	}

	if (disk2Name != _T("-"))
	{
		if (disk2Name == disk0Name)  dup = TRUE;
		if (disk2Name == disk1Name)  dup = TRUE;
	}
	
	return dup;
}

void CDiskDialog::addAtDisk0Top(CString pathName)
{
	int size = p_Disk0Files->GetSize();
	BOOL found = FALSE;
	for (int i = 0; i < size; i++)
	{
		if (p_Disk0Files->ElementAt(i) == pathName)
		{
			found = TRUE;
			for (int j = i; j > 0; j--)
			{
				p_Disk0Files->ElementAt(j) = p_Disk0Files->ElementAt(j - 1);
			}
		}
	}
	if (!found)
	{
		for (int j = size - 1; j > 0; j--)
		{
			p_Disk0Files->ElementAt(j) = p_Disk0Files->ElementAt(j - 1);
		}
	}
	p_Disk0Files->ElementAt(0) = pathName;

	m_edit0.ResetContent();
	for (int i = 0; i < size; i++)
	{
		if (p_Disk0Files->ElementAt(i) != _T("") && p_Disk0Files->ElementAt(i) != _T("\t"))
			m_edit0.AddString(p_Disk0Files->ElementAt(i));
	}
	m_edit0.SetCurSel(0);
}

void CDiskDialog::addAtDisk1Top(CString pathName)
{
	int size = p_Disk1Files->GetSize();
	BOOL found = FALSE;
	for (int i = 0; i < size; i++)
	{
		if (p_Disk1Files->ElementAt(i) == pathName)
		{
			found = TRUE;
			for (int j = i; j > 0; j--)
			{
				p_Disk1Files->ElementAt(j) = p_Disk1Files->ElementAt(j - 1);
			}
		}
	}
	if (!found)
	{
		for (int j = size - 1; j > 0; j--)
		{
			p_Disk1Files->ElementAt(j) = p_Disk1Files->ElementAt(j - 1);
		}
	}
	p_Disk1Files->ElementAt(0) = pathName;

	m_edit1.ResetContent();
	for (int i = 0; i < size; i++)
	{
		if (p_Disk1Files->ElementAt(i) != _T("") && p_Disk1Files->ElementAt(i) != _T("\t"))
			m_edit1.AddString(p_Disk1Files->ElementAt(i));
	}
	m_edit1.SetCurSel(0);
}

void CDiskDialog::addAtDisk2Top(CString pathName)
{
	int size = p_Disk2Files->GetSize();
	BOOL found = FALSE;
	for (int i = 0; i < size; i++)
	{
		if (p_Disk2Files->ElementAt(i) == pathName)
		{
			found = TRUE;
			for (int j = i; j > 0; j--)
			{
				p_Disk2Files->ElementAt(j) = p_Disk2Files->ElementAt(j - 1);
			}
		}
	}
	if (!found)
	{
		for (int j = size - 1; j > 0; j--)
		{
			p_Disk2Files->ElementAt(j) = p_Disk2Files->ElementAt(j - 1);
		}
	}
	p_Disk2Files->ElementAt(0) = pathName;

	m_edit2.ResetContent();
	for (int i = 0; i < size; i++)
	{
		if (p_Disk2Files->ElementAt(i) != _T("") && p_Disk2Files->ElementAt(i) != _T("\t"))
			m_edit2.AddString(p_Disk2Files->ElementAt(i));
	}
	m_edit2.SetCurSel(0);
}


