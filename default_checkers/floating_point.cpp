// Checker for comparing floating point values
// Every word is considered as a long double
// Takes 4th argument exp, default is 9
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

bool comp_float(const long double& x, const long double& y)
{
    long double del = std::abs(x - y);

    return del <= eps || del <= eps * std::max(std::abs(x), std::abs(y));
}

int main(int argc, char* argv[])
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    init_checker(argc, argv);

    if (argc > 4)
    {
        int exp = parse_exp(std::string(argv[4]));
        
        if (exp == -1)
        {
            quit(ERROR, "Invalid exponent value {}", argv[4]);
        }

        eps = std::pow(10, -exp);
    }

    long double ans, out;
    int token = 1;
    while (read_float(ans, ansf))
    {
        if (!read_float(out, outf))
        {
            quit(WA, "Invalid output on token {}", token);
        }

        if (!comp_float(ans, out))
        {
            quit(WA, "Expected {} but found {} on token {}", ans, out, token);
        }

        ++token;
    }

    std::string s;
    if (ansf >> s)
    {
        quit(ERROR, "Invalid floating point value in answer file on token {}", token);
    }

    if (outf >> s)
    {
        quit(WA, "Output doesn't match with the answers");
    }

    quit(AC, "OK");
}