// Checker for comparing floating point values
// Every word is considered as a long double
// Takes 3rd argument exp, default is 9
// Tolerance for floating comparison is 1e-exp (both absolute + relative)

#include "checklib.h"
#include <string>
#include <cstdlib>
#include <cmath>
#include <cctype>
#include <cerrno>

long double eps = 1e-9L;

int parse_exp(std::string s)
{
    if (s.size() > 2) return -1;

    for (char c : s)
    {
        if (!std::isdigit(c)) return -1;
    }

    int exp = std::stoi(s);
    if (exp < 1 || exp > 15) return -1;

    return exp;
}

// Parse floating values from s and save in x
// returns false on invalid string
bool parse_ld(const std::string& s, long double& x)
{
    char* end;
    errno = 0;
    x = strtold(s.c_str(), &end);

    if (end == s.c_str() || *end != '\0') return false;

    if (errno == ERANGE) return false;

    if (!std::isfinite(x)) return false;

    return true;
}

bool comp_float(const long double& x, const long double& y)
{
    long double del = std::abs(x - y);

    return del <= eps || del <= eps * std::max(std::abs(x), std::abs(y));
}

int main(int argc, char* argv[])
{
    init_checker(argc, argv);

    if (argc > 3)
    {
        int exp = parse_exp(std::string(argv[3]));
        
        if (exp == -1)
        {
            quit(ERROR, "Invalid exponent value {}", argv[3]);
        }

        eps = std::pow(10, -exp);
    }

    std::string ans, out;
    int token = 1;
    while (ansf >> ans)
    {
        if (!(outf >> out))
        {
            quit(WA, "Output doesn't match on token {}", token);
        }

        long double ans_val, out_val;
        if (!parse_ld(ans, ans_val))
        {
            quit(ERROR, "Invalid float value on token {} in ans", token);
        }

        if (!parse_ld(out, out_val))
        {
            quit(WA, "Invalid output on token {}", token);
        }

        if (!comp_float(ans_val, out_val))
        {
            quit(WA, "Expected {} but found {} on token {}", ans, out, token);
        }

        ++token;
    }

    if (outf >> out)
    {
        quit(WA, "Output doesn't match with the answers");
    }

    quit(AC, "OK");
}