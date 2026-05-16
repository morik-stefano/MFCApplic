#pragma once
#include "Dictionary.h"
#include "Logger.h"

// Класс диалога CMFCApplicDlg
class CMFCApplicDlg : public CDialogEx
{
public:
    CMFCApplicDlg(CWnd* pParent = nullptr);

    // Идентификатор диалога должен совпадать с IDD_MFCAPPLIC_DIALOG в Resource.h
    enum { IDD = IDD_MFCAPPLIC_DIALOG };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    DECLARE_MESSAGE_MAP()

private:
    Dictionary m_dict;
    CListCtrl m_listWords;
    CEdit m_editLog;
    HICON m_hIcon;

    void RefreshList(const std::vector<std::pair<std::string, int>>& words);
    void ShowAllWordsSortedAlphabet();
    void ShowAllWordsSortedFrequency();

public:
    afx_msg void OnBnClickedBtnLoadText();
    afx_msg void OnBnClickedBtnSave();
    afx_msg void OnBnClickedBtnLoad();
    afx_msg void OnBnClickedBtnShowAlph();
    afx_msg void OnBnClickedBtnShowFreq();
    afx_msg void OnBnClickedBtnClear();
    afx_msg void OnBnClickedBtnAddWord();
    afx_msg void OnBnClickedButton2();
};