// Default checker to match lines with answer
// Spaces other than the leading and trailing ones matter
// Empty lines are skipped

#include "checklib.h"
#include <vector>
#include <string>

int main(int argc, char* argv[])
{
    init_checker(argc, argv);

    int x;
    bool xr = read_int(x, outf);
    int y;
    bool yr = read_int(y, ansf, 0, 100);

    long double f;
    bool fr = read_float(f, outf);
    
    quit(ERROR, "{} {} {}", x, y, fr);
}