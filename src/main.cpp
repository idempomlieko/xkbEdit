#include <iostream>
#include <fstream>
#include <regex>

int main()
{
    system("xkbcomp $DISPLAY full_currentkb.xkb");
    std::ios::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);

    std::ifstream file("full_currentkb.xkb");
    if (!file)
    {
        std::cerr << "Failed to open full_currentkb.xkb\n";
        return 1;
    }

    std::string line;
    std::regex keysBlock(R"(keys\s*\{([^}]*)\})");
    std::regex key(R"(<([^>]+)>)");

    while (std::getline(file, line))
    {
        std::smatch match;
        if (std::regex_search(line, match, keysBlock))
        {
            std::string content = match[1];
            for (std::sregex_iterator it(content.begin(), content.end(), key), end;
                 it != end; ++it)
            {
                std::cout << (*it)[1] << " ";
            }
            std::cout << "\n";
        }
    }

    return 0;
}
