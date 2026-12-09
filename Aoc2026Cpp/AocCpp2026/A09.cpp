#include "pch.h"
#include "A09.h"

// 

A09::A09(AlgoType at, vector<vector<char>>& table_) : algoType(at), table(table_)
{
    for (auto& v : table)
    {
        for (auto& c : v)
        {
            c = c;
        }
    }
}

void A09::DisplayIt(void)
{
    for (auto& v : table)
    {
        for (auto& c : v)
        {
            cout << c;
        }
        cout << '\n';
    }
}

void A09::Calc(void)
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

void A09::CalcA(void)
{
    DisplayIt();
    Count();
}

void A09::CalcB(void)
{
}

int64_t A09::Get(void)
{
    return nSum;
}

static size_t value(char c)
{
	size_t ret = 0;

    switch (c)
    {
    case '|': ret = 2; break;
    case '-': ret = 3; break;
    case 'F': ret = 5; break;
    case '7': ret = 7; break;
    case 'L': ret = 11; break;
    case 'J': ret = 13; break;
    case '#':
    case '.':
    default:
        assert(c == '#');
    }

    return ret;
}

void A09::Count(void)
{
    size_t r = 0;

    for (auto& v : table)
    {
        size_t c = 0;
        for (auto& ch : v)
        {
            size_t factor = 1 + r + 1000 * c;
            size_t a = value(ch);
            nSum += a * factor;
            ++c;
        }
        ++r;
        cout << '\n';
    }

}
