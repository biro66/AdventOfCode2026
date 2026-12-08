#include "pch.h"
#include "A08.h"

// 

A08::A08(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    for (string& s : lines_)
    {
        if (s.empty())
        {
            continue;
        }

        int32_t a = (int32_t)std::stoi(s.substr(0));

        counter[a]++;
    }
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

void A08::CalcA(void)
{
}

void A08::CalcB(void)
{
}

int64_t A08::Get(void)
{
    return nSum;
}
