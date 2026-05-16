#include "pch.h"
#include "Logger.h"

std::ofstream Logger::m_file;      // теперь ofstream
std::mutex Logger::m_mutex;
CWnd* Logger::m_pLogWnd = nullptr;

void Logger::Init(const std::wstring& filePath, CWnd* pLogWindow)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file.is_open())
        m_file.close();
    m_file.open(filePath, std::ios::out | std::ios::app | std::ios::binary); // бинарный режим для UTF-8
    if (!m_file)
    {
        AfxMessageBox(L"Не удалось открыть лог-файл!", MB_ICONERROR);
        return;
    }
    // Записываем BOM (по желанию, чтобы файл корректно открывался как UTF-8)
    // unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    // m_file.write(reinterpret_cast<const char*>(bom), sizeof(bom));
    m_pLogWnd = pLogWindow;
}

std::wstring Logger::LevelToString(Level level)
{
    switch (level)
    {
    case Level::Info:    return L"INFO";
    case Level::Warning: return L"WARNING";
    case Level::Error:   return L"ERROR";
    }
    return L"UNKNOWN";
}

void Logger::Log(Level level, const std::string& message)
{
    std::wstring wmsg = UTF8ToWString(message);  // для UI и формирования строки

    auto now = std::chrono::system_clock::now();
    auto now_time_t = std::chrono::system_clock::to_time_t(now);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now_time_t);

    std::wostringstream oss;
    oss << L"[" << std::put_time(&timeinfo, L"%Y-%m-%d %H:%M:%S") << L"] "
        << L"[" << LevelToString(level) << L"] "
        << wmsg;

    std::string utf8line = WStringToUTF8(oss.str());  // переводим всё в UTF-8

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file.is_open())
    {
        m_file << utf8line << "\n";   // пишем обычную строку UTF-8
        m_file.flush();
    }

    // Дублирование в UI (Edit Control)
    if (m_pLogWnd && m_pLogWnd->GetSafeHwnd())
    {
        CEdit* pEdit = dynamic_cast<CEdit*>(m_pLogWnd);
        if (pEdit)
        {
            int nLen = pEdit->GetWindowTextLengthW();
            pEdit->SetSel(nLen, nLen);
            pEdit->ReplaceSel((oss.str() + L"\r\n").c_str());
        }
    }
}