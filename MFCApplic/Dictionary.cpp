#include "pch.h"
#include "Dictionary.h"
#include "Logger.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <Windows.h>

// Вспомогательные функции конвертации UTF-8 <-> wide
static std::wstring Utf8ToWstring(const std::string& str)
{
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], static_cast<int>(str.size()), NULL, 0);
    std::wstring result(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], static_cast<int>(str.size()), &result[0], size_needed);
    return result;
}

static std::string WstringToUtf8(const std::wstring& wstr)
{
    if (wstr.empty()) return std::string();
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), NULL, 0, NULL, NULL);
    std::string result(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), &result[0], size_needed, NULL, NULL);
    return result;
}

// Проверка: символ – буква (латиница или кириллица)
static bool IsWordChar(wchar_t c)
{
    return (c >= L'a' && c <= L'z') ||
        (c >= L'A' && c <= L'Z') ||
        (c >= 0x0430 && c <= 0x044F) || // а-я
        (c >= 0x0410 && c <= 0x042F) || // А-Я
        c == 0x0451 || c == 0x0401;    // ё, Ё
}

// Публичная статическая функция извлечения слов
std::vector<std::string> Dictionary::ExtractWords(const std::string& textUtf8)
{
    std::vector<std::string> words;
    std::wstring wtext = Utf8ToWstring(textUtf8);
    std::wstring current;
    for (wchar_t c : wtext)
    {
        if (IsWordChar(c))
            current += c;
        else
        {
            if (!current.empty())
            {
                words.push_back(WstringToUtf8(current));
                current.clear();
            }
        }
    }
    if (!current.empty())
        words.push_back(WstringToUtf8(current));
    return words;
}

// Добавление одного слова
void Dictionary::AddWord(const std::string& word)
{
    if (word.empty()) return;
    std::string lower = word;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return std::tolower(c); });
    ++m_wordCount[lower];
}

// Загрузка слов из текстового файла
void Dictionary::AddWordsFromFile(const std::wstring& filePath)
{
    std::ifstream file(filePath, std::ios::binary);
    if (!file)
    {
        Logger::Warning("Cannot open file: " + WStringToUTF8(filePath));
        throw std::runtime_error("Cannot open file: " + WStringToUTF8(filePath));
    }

    std::string content((std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());
    file.close();

    // Определяем кодировку: если есть BOM UTF-8, убираем его; иначе пробуем UTF-8, при ошибке считаем ANSI
    std::string utf8content;
    if (content.size() >= 3 && (unsigned char)content[0] == 0xEF &&
        (unsigned char)content[1] == 0xBB && (unsigned char)content[2] == 0xBF)
    {
        utf8content = content.substr(3);
    }
    else
    {
        // Проверяем, валидный ли UTF-8
        if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
            content.c_str(), static_cast<int>(content.size()), NULL, 0) == 0)
        {
            // Преобразуем из текущей кодовой страницы (ANSI)
            int wsize = MultiByteToWideChar(CP_ACP, 0, content.c_str(),
                static_cast<int>(content.size()), NULL, 0);
            std::wstring wcontent(wsize, 0);
            MultiByteToWideChar(CP_ACP, 0, content.c_str(),
                static_cast<int>(content.size()), &wcontent[0], wsize);
            utf8content = WstringToUtf8(wcontent);
        }
        else
        {
            utf8content = content;
        }
    }

    std::vector<std::string> words = ExtractWords(utf8content);
    for (const auto& w : words)
        AddWord(w);

    Logger::Info("Added " + std::to_string(words.size()) + " words from file.");
}

// Сохранение словаря в файл
void Dictionary::SaveToFile(const std::wstring& filePath) const
{
    std::ofstream file(filePath, std::ios::out | std::ios::binary);
    if (!file)
    {
        Logger::Warning("Cannot open file for writing: " + WStringToUTF8(filePath));
        throw std::runtime_error("Cannot open file for writing.");
    }

    for (const auto& pair : m_wordCount)
        file << pair.first << " " << pair.second << "\n";
    file.close();
    Logger::Info("Dictionary saved to file (" + std::to_string(m_wordCount.size()) + " entries).");
}

// Загрузка словаря из файла
void Dictionary::LoadFromFileAdd(const std::wstring& filePath)
{
    std::ifstream file(filePath, std::ios::binary);
    if (!file)
    {
        Logger::Warning("Cannot open dictionary file: " + WStringToUTF8(filePath));
        throw std::runtime_error("Cannot open dictionary file.");
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string word;
        int count = 0;
        if (iss >> word >> count)
        {
            std::transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return std::tolower(c); });
            m_wordCount[word] = count;
        }
    }
    file.close();
    Logger::Info("Dictionary loaded from file (" + std::to_string(m_wordCount.size()) + " entries).");
}

void Dictionary::LoadFromFile(const std::wstring& filePath)
{
    std::ifstream file(filePath, std::ios::binary);
    if (!file)
    {
        Logger::Warning("Cannot open dictionary file: " + WStringToUTF8(filePath));
        throw std::runtime_error("Cannot open dictionary file.");
    }

    m_wordCount.clear();
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string word;
        int count = 0;
        if (iss >> word >> count)
        {
            std::transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return std::tolower(c); });
            m_wordCount[word] += count;
        }
    }
    file.close();
    Logger::Info("Dictionary loaded from file (" + std::to_string(m_wordCount.size()) + " entries).");
}

// Сортировка по алфавиту
std::vector<std::pair<std::string, int>> Dictionary::GetSortedByAlphabet() const
{
    std::vector<std::pair<std::string, int>> vec(m_wordCount.begin(), m_wordCount.end());
    std::sort(vec.begin(), vec.end(),
        [](const auto& a, const auto& b) { return a.first < b.first; });
    return vec;
}

// Сортировка по частоте (по убыванию)
std::vector<std::pair<std::string, int>> Dictionary::GetSortedByFrequency() const
{
    std::vector<std::pair<std::string, int>> vec(m_wordCount.begin(), m_wordCount.end());
    std::sort(vec.begin(), vec.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
    return vec;
}