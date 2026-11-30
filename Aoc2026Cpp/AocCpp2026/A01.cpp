#include "pch.h"
#include "A01.h"

// 6035: no
// 6441: high
// 6855: no

A01::A01(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    for (string& s : lines_)
    {
        if (s.empty())
        {
            continue;
        }

        int32_t a = (int32_t)std::stoi(s.substr(1));

        if (s[0] == 'L')
        {
            dials.push_back(-a);
        }
        else if (s[0] == 'R')
        {
            dials.push_back(a);
        }
        else
        {
            assert(0);
        }
    }
}

void A01::DisplayIt(void)
{
}

void A01::Calc(void)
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

void A01::CalcA(void)
{
    int32_t number = 50;
    int32_t count = 0;

    for (int32_t a : dials)
    {
        number += a;
        while (number < 0)
        {
            number += 100;
        }
        while (number > 99)
        {
            number -= 100;
        }
        assert(0 <= number && number <= 100);
        if (number == 0)
        {
            ++count;
        }
    }
    nSum = count;
}

void A01::CalcB(void)
{
    int32_t number = 50;
    int32_t count = 0;

    for (int32_t a : dials)
    {
        if (a > 0)
        {
            int32_t b = 100 - number;
            if( b>0 && b <= a )
            {
                a -= b;
                number = 0;
                ++count;
            }
            if (a >= 100)
            {
                count += a / 100;
                a = a % 100;
            }
            number += a;
            if (number >= 100)
            {
                number -= 100;
                ++count;
            }
        }
        else if ((a < 0))
        {
            int32_t b = number;
            a = -a;
            if (b>0 && b <= a)
            {
                a -= b;
                number = 0;
                ++count;
            }
            if (a > 0)
            {
                count += a / 100;
                a = a % 100;
            }
            number -= a;
            if (number < 0)
            {
                number += 100;
            }
        }
        else
        {
            assert(0);
        }
        assert(0 <= number && number <= 100);
    }
    nSum = count;
}

int64_t A01::Get(void)
{
    return nSum;
}
