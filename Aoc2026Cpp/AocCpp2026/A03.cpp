#include "pch.h"
#include "A03.h"

// A: 892
// A: 380

A03::A03(AlgoType at, vector<vector<char>>& table_) : algoType(at), table(table_), nSum(0)
{
    table = table_;

    //Display(table);
}

void A03::DisplayIt(void)
{
}

void A03::Calc(void)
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

static bool isSquare(vector<vector<char>>& table, size_t r, size_t c, size_t c1)
{
    size_t nr = table.size();
    size_t r1 = r + (c1 - c);

    return (r1<nr) && (table[r][c1] == '#') && (table[r1][c] == '#') && (table[r1][c1] == '#');
}

void A03::CalcA(void)
{
    size_t nr = table.size();
    size_t nc = table[0].size();

    for (size_t r = 0; r < nr-1; ++r)
    {
        std::cout << std::format(".");
        for (size_t c = 0; c < nc-1; ++c)
        {
            if (table[r][c] == '#')
            {
                for (size_t c1 = c+1; c1 < nc; ++c1)
                {
                    if (isSquare(table, r, c, c1))
                    {
                        ++nSum;
                    }
                }
            }
        }
    }
    std::cout << std::format("\n");
}

static bool isSquareRotated(vector<vector<char>>& table, size_t r, size_t c, size_t r1, size_t c1)
{
    size_t nr = table.size();
    size_t nc = table[0].size();

    if (r1 >= nr || c1 >= nc || table[r1][c1] != '#')
    {
        return false;
    }

    size_t dr = r1-r;
    size_t dc = c1-c;
    size_t r2 = r1 + dc;
    size_t c2 = c1 - dr;
    if (r2 >= nr || c2 >= nc || table[r2][c2] != '#')
    {
        return false;
    }

    size_t r3 = r + dc;
    size_t c3 = c - dr;
    if (r3 >= nr || c3 >= nc || table[r3][c3] != '#')
    {
        return false;
    }

    return true;
}

void A03::CalcB(void)
{
    size_t nr = table.size();
    size_t nc = table[0].size();

    for (size_t r = 0; r < nr - 1; ++r)
    {
        std::cout << std::format(".");
        for (size_t c = 0; c < nc - 1; ++c)
        {
            if (table[r][c] == '#')
            {
                for (size_t r1 = r + 0; r1 < nr; ++r1)
                {
                    for (size_t c1 = c + 1; c1 < nc; ++c1)
                    {
                        if (isSquareRotated(table, r, c, r1, c1))
                        {
                            ++nSum;
                        }
                    }
                }
            }
        }
    }
    std::cout << std::format("\n");
}

int64_t A03::Get(void)
{
    return nSum;
}
