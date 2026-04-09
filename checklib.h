// Helper library for checkers

#ifndef CHECKLIB_H
#define CHECKLIB_H

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <format>
#include <utility>
#include <vector>
#include <string>
#include <cctype>
#include <climits>
#include <cmath>


// Verdicts
enum Verdict : int {
    AC = 0,
    WA = 1,
    ERROR = 2
};


// Definitions
// =====================================================
// Input streams for answer, output and input of submission
// Must be used after calling init_checker()
std::ifstream ansf, outf, inpf;

// Initializes the checker and opens the input streams from ans, input and output files
// Program is run as ./checker output.txt ans.txt input.txt <options>
void init_checker(int argc, char* argv[]);

// Quit checker with a verdict and a message
// Example: quit(WA, "Expected {}, found {} on line {}", expected, found, line);
template<typename... Args>
void quit(Verdict verdict, std::format_string<Args...> fmt, Args&&... args);

// Extracts the lines from a file into vector<string>
// inpf: input stream to read files from
// strip: ignore leading/trailing spaces or not
std::vector<std::string> get_lines(std::ifstream& inpf, bool strip = true);

// Removes leading and trailing spaces of a string
void trim(std::string& s);

// Reads integer value from given input stream
// T: int or long long expected
// x: the parsed value is assigned to it
// stream: input stream, ansf, outf or inpf
// mn(optional): minimum value for x
// mx(optional): maximum value for x
// Returns bool:
// True if value is successfully read.
// False if eof while reading or value isn't integer or value is not inside the given range[mn, mx]
template<typename T>
bool read_int(T& x, std::ifstream& stream, T mn = std::numeric_limits<T>::min(), T mx = std::numeric_limits<T>::max());

// Reads floating point value from given input stream
// T: float, double or long double expected
// x: the parsed value is assigned to it
// stream: input stream, ansf, outf or inpf
// Returns bool:
// True if value is successfully read.
// False if eof while reading or value isn't a floating point number
template<typename T>
bool read_float(T& x, std::ifstream& stream);


// Implementation
// ======================================================
void init_checker(int argc, char* argv[])
{
    if (argc < 4) quit(ERROR, "Error: not enough arguments provided");
    
    outf.open(argv[1]);
    ansf.open(argv[2]);
    inpf.open(argv[3]);

    if (!ansf.is_open() || !outf.is_open() || !inpf.is_open())
        quit(ERROR, "Error: Can't open answer, input and output files");
}

void trim(std::string& s)
{
    while (!s.empty() && std::isspace((unsigned char)s.back()))
        s.pop_back();

    size_t i = 0;
    while (i < s.size() && std::isspace((unsigned char)s[i]))
        i++;

    s.erase(0, i);
}

std::vector<std::string> get_lines(std::ifstream& inpf, bool strip)
{
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(inpf, line))
    {
        if (strip)
        {
            trim(line);
        }

        if (!line.empty())
            lines.push_back(line);
    }

    return lines;
}

template<typename... Args>
[[noreturn]] void quit(Verdict verdict, std::format_string<Args...> fmt, Args&&... args)
{
    std::cout << std::format(fmt, std::forward<Args>(args)...) << std::endl;
    
    std::exit(verdict);
}

template<typename T>
bool read_int(T& x, std::ifstream& stream, T mn, T mx)
{
    if (!(stream >> x))
    {
        if (!stream.eof())
        {
            stream.clear();
        }

        return false;
    }

    if (stream.peek() == '.')
    {
        return false;
    }

    return x >= mn && x <= mx;
}

template<typename T>
bool read_float(T& x, std::ifstream& stream)
{
    if (!(stream >> x))
    {
        if (!stream.eof())
        {
            stream.clear();
        }

        return false;
    }

    if (!std::isfinite(x)) return false;

    return true;
}

#endif
