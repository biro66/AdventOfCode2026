#include "pch.h"
#include "A02.h"

//

A02::A02(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    for (string& s : lines_)
    {
        for (char& ch : s)
        {
			robot.push_back(ch);
        }
        break;
    }
}

void A02::DisplayIt(void)
{
}

void A02::Calc(void)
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

static uint8_t distance(char from, char to)
{
    string def("roygbv");
    size_t iFrom, jFrom;
    uint8_t ret = 0;

    iFrom = def.find(from);
    jFrom = def.find(to);
    if (iFrom < jFrom)
    {
        ret = jFrom - iFrom;
    }
    else
    {
		ret = (jFrom + 6u) - iFrom;
    }
    return ret;
}

void A02::CalcA(void)
{
    size_t n = robot.size();
    char current = 'r';

    nSum = 0;
	for (size_t i = 0; i < n; ++i)
    {
        size_t d = distance(current, robot[i]);
        current = robot[i];
        nSum += d;
    }
}

void A02::CalcB(void)
{
    nSum = 1;
}

int64_t A02::Get(void)
{
    return nSum;
}
