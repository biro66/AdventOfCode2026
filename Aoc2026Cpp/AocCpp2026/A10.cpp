#include "pch.h"
#include "A10.h"

// 

A10::A10(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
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

void A10::DisplayIt(void)
{
}

void A10::Calc(void)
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

void A10::CalcA(void)
{
}

void A10::CalcB(void)
{
}

int64_t A10::Get(void)
{
    return nSum;
}
