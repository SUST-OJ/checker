// Default checker to match lines with answer
// Leading and trailing spaces or number of spaces are ignored
// Empty lines are skipped

#include "checklib.h"
#include <vector>
#include <string>
#include <sstream>

int main(int argc, char* argv[])
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    init_checker(argc, argv);

    std::vector<std::string> lines_ans = get_lines(ansf);
    std::vector<std::string> lines_out = get_lines(outf);

    if (lines_ans.size() != lines_out.size())
        quit(WA, "Output doesn't match with the answers.");

    for (size_t i = 0; i < lines_ans.size(); ++i)
    {
        std::stringstream ssans(lines_ans[i]);
        std::stringstream ssout(lines_out[i]);

        std::string ans, out;

        while (ssans >> ans)
        {
            if (!(ssout >> out))
            {
                quit(WA, "Output doesn't match on line {}.", i + 1);
            }

            if (ans != out)
            {
                quit(WA, "Expected {}, but found {} on nonempty line {}", ans, out, i + 1);
            }
        }

        if (ssout >> out)
        {
            quit(WA, "Output doesn't match on line {}.", i + 1);
        }
    }

    quit(AC, "OK");
}