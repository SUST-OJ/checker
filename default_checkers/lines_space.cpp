// Default checker to match lines with answer
// Spaces other than the leading and trailing ones matter
// Accept a 4th argument to determine if trailing and leading spaces are ignored or not
// 0 means ignore, 1 means doesn't
// Empty lines are skipped

#include "checklib.h"
#include <vector>
#include <string>

int main(int argc, char* argv[])
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    init_checker(argc, argv);

    bool strip = true;
    if (argc > 4 && std::string(argv[4]) == "1") strip = false;

    std::vector<std::string> lines_ans = get_lines(ansf, strip);
    std::vector<std::string> lines_out = get_lines(outf, strip);

    if (lines_ans.size() != lines_out.size())
        quit(WA, "Output doesn't match with the answers.");

    for (size_t i = 0; i < lines_ans.size(); ++i)
    {
        if (lines_ans[i] != lines_out[i])
        {
            quit(WA, "Expected: {}\nFound: {}\non nonempty line {}.",
                lines_ans[i], lines_out[i], i + 1);
        }
    }

    quit(AC, "OK");
}