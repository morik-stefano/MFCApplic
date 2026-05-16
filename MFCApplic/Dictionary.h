#pragma once
#include <map>
#include <string>
#include <vector>
#include <utility>

class Dictionary
{
public:
    void AddWord(const std::string& word);
    void AddWordsFromFile(const std::wstring& filePath);
    void SaveToFile(const std::wstring& filePath) const;
    void LoadFromFile(const std::wstring& filePath);
    void Clear() { m_wordCount.clear(); }
    void LoadFromFileAdd(const std::wstring& filePath);
    size_t Size() const { return m_wordCount.size(); }

    std::vector<std::pair<std::string, int>> GetSortedByAlphabet() const;
    std::vector<std::pair<std::string, int>> GetSortedByFrequency() const;

    // Делаем публичной статической, чтобы можно было использовать из диалога
    static std::vector<std::string> ExtractWords(const std::string& textUtf8);

private:
    std::map<std::string, int> m_wordCount;
};