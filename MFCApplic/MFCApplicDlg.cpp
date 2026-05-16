#include "pch.h"
#include "MFCApplic.h"
#include "MFCApplicDlg.h"
#include "afxdialogex.h"
#include <fstream>
#include <sstream>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// Конструктор
CMFCApplicDlg::CMFCApplicDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_MFCAPPLIC_DIALOG, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCApplicDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_WORDS, m_listWords);
    DDX_Control(pDX, IDC_EDIT_LOG, m_editLog);
}

BEGIN_MESSAGE_MAP(CMFCApplicDlg, CDialogEx)
    ON_BN_CLICKED(IDC_BTN_LOAD_TEXT, &CMFCApplicDlg::OnBnClickedBtnLoadText)
    ON_BN_CLICKED(IDC_BTN_SAVE, &CMFCApplicDlg::OnBnClickedBtnSave)
    ON_BN_CLICKED(IDC_BTN_LOAD, &CMFCApplicDlg::OnBnClickedBtnLoad)
    ON_BN_CLICKED(IDC_BTN_SHOW_ALPH, &CMFCApplicDlg::OnBnClickedBtnShowAlph)
    ON_BN_CLICKED(IDC_BTN_SHOW_FREQ, &CMFCApplicDlg::OnBnClickedBtnShowFreq)
    ON_BN_CLICKED(IDC_BTN_CLEAR, &CMFCApplicDlg::OnBnClickedBtnClear)
    ON_BN_CLICKED(IDC_BTN_ADD_WORD, &CMFCApplicDlg::OnBnClickedBtnAddWord)
END_MESSAGE_MAP()

BOOL CMFCApplicDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // Настройка списка
    m_listWords.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    m_listWords.InsertColumn(0, L"Слово", LVCFMT_LEFT, 150);
    m_listWords.InsertColumn(1, L"Количество", LVCFMT_RIGHT, 80);

    // Инициализация логгера
    Logger::Init(L"dictionary.log", &m_editLog);
    Logger::Info("Приложение запущено.");

    return TRUE;
}

void CMFCApplicDlg::RefreshList(const std::vector<std::pair<std::string, int>>& words)
{
    m_listWords.DeleteAllItems();
    for (size_t i = 0; i < words.size(); ++i)
    {
        std::wstring wword = UTF8ToWString(words[i].first);  // из Logger.h
        int nIndex = m_listWords.InsertItem(static_cast<int>(i), wword.c_str());
        CString strCount;
        strCount.Format(L"%d", words[i].second);
        m_listWords.SetItemText(nIndex, 1, strCount);
    }
}

void CMFCApplicDlg::ShowAllWordsSortedAlphabet()
{
    auto sorted = m_dict.GetSortedByAlphabet();
    RefreshList(sorted);
    Logger::Info("Displayed words sorted by alphabet (" + std::to_string(sorted.size()) + " items).");
}

void CMFCApplicDlg::ShowAllWordsSortedFrequency()
{
    auto sorted = m_dict.GetSortedByFrequency();
    RefreshList(sorted);
    Logger::Info("Displayed words sorted by frequency (" + std::to_string(sorted.size()) + " items).");
}

// --- Обработчики кнопок ---

void CMFCApplicDlg::OnBnClickedBtnLoadText()
{
    CFileDialog dlg(TRUE, L"txt", nullptr, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
        L"Text files (*.txt)|*.txt|All files (*.*)|*.*||");
    if (dlg.DoModal() == IDOK)
    {
        try
        {
            CString path = dlg.GetPathName();
            m_dict.AddWordsFromFile(std::wstring(path));
            ShowAllWordsSortedAlphabet();
            Logger::Info("Loaded file: " + WStringToUTF8(std::wstring(path)));
        }
        catch (const std::exception& e)
        {
            Logger::Error(e.what());
            AfxMessageBox(CString(e.what()), MB_ICONERROR);
        }
    }
}

void CMFCApplicDlg::OnBnClickedBtnSave()
{
    if (m_dict.Size() == 0)
    {
        AfxMessageBox(L"Dictionary is empty, nothing to save.", MB_ICONINFORMATION);
        return;
    }
    CFileDialog dlg(FALSE, L"dict", L"dictionary.dict",
        OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
        L"Files of dictionary (*.dict)|*.dict|All files (*.*)|*.*||");
    if (dlg.DoModal() == IDOK)
    {
        try
        {
            CString path = dlg.GetPathName();
            m_dict.SaveToFile(std::wstring(path));
        }
        catch (const std::exception& e)
        {
            Logger::Error(e.what());
            AfxMessageBox(CString(e.what()), MB_ICONERROR);
        }
    }
}

void CMFCApplicDlg::OnBnClickedBtnLoad()
{
    CFileDialog dlg(TRUE, L"dict", nullptr, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
        L"Files if .dict (*.dict)|*.dict|All files (*.*)|*.*||");
    if (dlg.DoModal() == IDOK)
    {
        try
        {
            CString path = dlg.GetPathName();
            m_dict.LoadFromFile(std::wstring(path));
            ShowAllWordsSortedAlphabet();
        }
        catch (const std::exception& e)
        {
            Logger::Error(e.what());
            AfxMessageBox(CString(e.what()), MB_ICONERROR);
        }
    }
}

void CMFCApplicDlg::OnBnClickedBtnShowAlph()
{
    ShowAllWordsSortedAlphabet();
}

void CMFCApplicDlg::OnBnClickedBtnShowFreq()
{
    ShowAllWordsSortedFrequency();
}

void CMFCApplicDlg::OnBnClickedBtnClear()
{
    if (m_dict.Size() > 0)
    {
        if (AfxMessageBox(L"Вы уверены, что хотите очистить словарь?",
            MB_YESNO | MB_ICONQUESTION) == IDYES)
        {
            m_dict.Clear();
            m_listWords.DeleteAllItems();
            Logger::Info("The dictionary has been cleared.");
        }
    }
}

void CMFCApplicDlg::OnBnClickedBtnAddWord()
{
    CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_WORD);
    if (!pEdit) return;

    CString str;
    pEdit->GetWindowText(str);
    str.Trim();
    if (str.IsEmpty())
    {
        AfxMessageBox(L"Введите слово или текст.", MB_ICONEXCLAMATION);
        return;
    }

    std::string utf8text = WStringToUTF8(std::wstring(str));
    std::vector<std::string> words = Dictionary::ExtractWords(utf8text);
    if (words.empty())
    {
        AfxMessageBox(L"No words found to add.", MB_ICONINFORMATION);
        return;
    }

    for (const auto& w : words)
        m_dict.AddWord(w);

    ShowAllWordsSortedAlphabet();
    pEdit->SetWindowText(L"");
    Logger::Info("Added " + std::to_string(words.size()) + " word(s) manually.");
}
void CMFCApplicDlg::OnBnClickedButton2()
{
    // TODO: добавьте свой код обработчика уведомлений
}
