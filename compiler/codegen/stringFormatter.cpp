#include "stringFormatter.h"

#include <sstream>

namespace ionsl
{
    void StringFormatter::addSubstitution(const std::string &search, const std::string &sub)
    {
        m_subs[search] = sub;
    }

    std::string StringFormatter::format(const std::string &str)
    {
        std::stringstream out{};
        for (size_t idx = 0; idx < str.length(); idx++)
        {
            if (str[idx] != '$')
            {
                out << str[idx];
                continue;
            }

            size_t start = ++idx;
            if (!std::isalpha(str[idx]))
                continue;

            while (std::isalnum(str[idx]))
            {
                idx++;
            }

            const size_t len = idx-start;

            std::string word = str.substr(start, len);
            if (auto it = m_subs.find(word); it != m_subs.end())
            {
                out << it->second;
            }

            // TODO else error

            out << str[idx];
        }

        return out.str();
    }
}
