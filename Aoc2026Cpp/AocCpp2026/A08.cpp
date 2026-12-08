#include "pch.h"
#include "A08.h"

// 

A08::A08(AlgoType at, vector<string>& lines) : algoType(at), nSum(0)
{
    assert(lines.size()==3);
    vector<string> vS0 = SplitString(lines[0], ":");
    vector<string> vS1 = SplitString(lines[1], ":");
    vector<string> vS2 = SplitString(lines[2], ":");

    seed  = vS0[1];
    start = (size_t)atoi(vS1[1].c_str());
    length = (size_t)atoi(vS2[1].c_str());
}

void A08::DisplayIt(void)
{
}

void A08::Calc(void)
{
    if (algoType == AlgoType::A)
    {
        CalcA();
    }
    else
    {
        CalcB();
    }
}

static void reverse(string &s)
{
    size_t i1 = 0;
    size_t i2 = s.size()-1;

    while (i1 < i2)
    {
        std::swap(s[i1], s[i2]);
        ++i1;
        --i2;
    }
}

void A08::CalcA(void)
{
    size_t pos = 0;
    size_t nCopy = 1;
    size_t nLength = start + length;
    string str(seed);

    while(str.length() < nLength)
    {
        string s = str.substr(pos, nCopy);
        
        reverse(s);
		str.append(s);
        ++pos;
        ++nCopy;
    }

    string pwd = str.substr(start-1, length);

    std::cout << std::format("Password: {}\n\n", pwd);

}

void A08::CalcB(void)
{
}

int64_t A08::Get(void)
{
    return nSum;
}