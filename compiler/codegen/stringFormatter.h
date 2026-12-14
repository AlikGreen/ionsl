#pragma once
#include <string>
#include <unordered_map>

namespace ionsl
{
class StringFormatter
{
public:
    StringFormatter() = default;
    void addSubstitution(const std::string &search, const std::string &sub);
    std::string format(const std::string &str);
private:
    std::unordered_map<std::string, std::string> m_subs{};
};
}
