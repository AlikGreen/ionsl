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
            char c = str[idx];
            if (c != '$')
            {
                out << c;
                continue;
            }

            size_t start = idx;

            while (!std::isspace(c))
            {
                idx++;
                c = str[idx];
            }

            const size_t len = idx-start-1;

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
