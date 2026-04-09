// Checker for comparing multiple lines with yes/no
// case insensitive

#include "checklib.h"
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

void convert_to_upper(std::string& s)
{
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) {
            return std::toupper(c);
        });
}

int main(int argc, char* argv[])
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    init_checker(argc, argv);

    std::vector<std::string> lines_ans = get_lines(ansf);
    std::vector<std::string> lines_out = get_lines(outf);
    
    if (lines_ans.size() != lines_out.size())
    {
        quit(WA, "Output doesn't match with the answers.");
    }

    for (size_t i = 0; i < lines_ans.size(); ++i)
    {
        if (lines_ans[i].size() > 3) quit(ERROR, "Invalid answer on line {}", i + 1);

        if (lines_out[i].size() > 3) quit(WA, "Output doesn't match with the answer on nonempty line {}", i + 1);

        convert_to_upper(lines_ans[i]);
        convert_to_upper(lines_out[i]);

        if (lines_ans[i] != "YES" && lines_ans[i] != "NO")
        {
            quit(ERROR, "Invalid answer on line {}", i + 1);
        }

        if (lines_out[i] != lines_ans[i])
        {
            quit(WA, "Expected {}, but found {} on nonempty line {}", lines_ans[i], lines_out[i], i + 1);
        }
    }

    quit(AC, "OK");
}