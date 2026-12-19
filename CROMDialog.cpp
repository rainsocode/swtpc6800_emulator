// CDiskDialog.cpp : 実装ファイル
//

#include "pch.h"
#include "swtpc6800_emulator.h"
#include "afxdialogex.h"
#include "CROMDialog.h"

#define REC_HOWMANY 3

// CROMDialog ダイアログ

IMPLEMENT_DYNAMIC(CROMDialog, CDialogEx)

CROMDialog::CROMDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG5, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CROMDialog::~CROMDialog()
{
}

void CROMDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO0, m_combo);
	DDX_Control(pDX, IDC_COMBO00, m_edit0);
}


BEGIN_MESSAGE_MAP(CROMDialog, CDialogEx)
	ON_BN_CLICKED(IDOK, &CROMDialog::OnOK)
	ON_BN_CLICKED(IDC_BUTTON00, &CROMDialog::OnBnClicked0)
	ON_BN_CLICKED(IDC_EJECT00, &CROMDialog::OnBnEject0)
END_MESSAGE_MAP()


BOOL CROMDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	m_combo.AddString(_T("MP-C"));
	m_combo.AddString(_T("MP-S"));
	m_combo.SetCurSel(m_UseMPS);

	while (p_ROMFiles->GetSize() < REC_HOWMANY)
	{
		p_ROMFiles->Add(_T(""));
	}
	for (int i = 0; i < p_ROMFiles->GetSize(); i++)
	{
		if (p_ROMFiles->ElementAt(i) != _T(""))
			m_edit0.AddString(p_ROMFiles->ElementAt(i));
	}
	m_edit0.SetCurSel(m_ROMFileSelect);

	return TRUE;
}

// CDiskDialog メッセージ ハンドラー
void CROMDialog::OnOK()
{
	// TODO: 在此加入控制項告知處理常式程式碼

	m_UseMPS = m_combo.GetCurSel();
	m_ROMFileSelect = m_edit0.GetCurSel();

	CDialogEx::OnOK();
}

#define ID_PUSHBUTTON 3

afx_msg void CROMDialog::OnBnClicked0()
{
	CFileDialog FDlg(TRUE, NULL, p_ROMFiles->ElementAt(m_ROMFileSelect), 
		OFN_READONLY | OFN_EXPLORER | OFN_ENABLEHOOK,
		_T("ROM Files ( *.HEX, *.S, *.S19 )|*.HEX;*.S;*.S19|All Files ( *.* )|*.*||"));

	if (FDlg.DoModal() == IDOK)
	{

		addAtTop(FDlg.GetPathName());
	}
}

afx_msg void CROMDialog::OnBnEject0()
{
	{
		addAtTop(_T("-"));
	}
}

// CDiskDialog アクセサー
void CROMDialog::setUseMPS(int useMPS)	 // 0:FDOS, 1:FLEX
{
	m_UseMPS = useMPS;
}

int CROMDialog::getUseMPS()	 // 0:FDOS, 1:FLEX
{
	return m_UseMPS;
}

void CROMDialog::setROMFiles(CStringArray* pathNames)
{
	p_ROMFiles = pathNames;
}

void CROMDialog::setROMFileSelect(int select)
{
	m_ROMFileSelect = select;
}

int CROMDialog::getROMFileSelect()

{
	return m_ROMFileSelect;
}

void CROMDialog::addAtTop(CString pathName)
{
	int size = p_ROMFiles->GetSize();
	BOOL found = FALSE;
	for (int i = 0; i < size; i++)
	{
		if (p_ROMFiles->ElementAt(i) == pathName)
		{
			found = TRUE;
			for (int j = i; j > 0; j--)
			{
				p_ROMFiles->ElementAt(j) = p_ROMFiles->ElementAt(j - 1);
			}
		}
	}
	if (!found)
	{
		for (int j = size -1; j > 0; j--)
		{
			p_ROMFiles->ElementAt(j) = p_ROMFiles->ElementAt(j - 1);
		}
	}
	p_ROMFiles->ElementAt(0) = pathName;

	m_edit0.ResetContent();
	for (int i = 0; i < size; i++)
	{
		if (p_ROMFiles->ElementAt(i) != _T(""))
		    m_edit0.AddString(p_ROMFiles->ElementAt(i));
	}
	m_edit0.SetCurSel(0);
}

