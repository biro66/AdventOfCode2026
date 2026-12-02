#include "pch.h"
#include "A02.h"

//

A02::A02(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    if (!lines_.empty())
    {
        for (vector<string>::const_iterator it=lines_.begin(); it != lines_.end(); ++it)
        {
            const string& s = *it;

            for (const char& ch : s)
            {
				robot.push_back(ch);
            }
        }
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
    else if (algoType == AlgoType::B)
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
        ret = (uint8_t)(jFrom - iFrom);
    }
    else
    {
		ret = (uint8_t)((jFrom + 6u) - iFrom);
    }
    return ret;
}

static bool cmpDistance(char from, char to)
{
    string def("rvbgyo");
    size_t iFrom, jFrom;

    iFrom = def.find(from);
    jFrom = def.find(to);

    return iFrom < jFrom;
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
    vector<char> sortedRobot(robot);
    size_t n = sortedRobot.size();
    char current = 'r';

    nSum = 0;
    sort(sortedRobot.begin(), sortedRobot.end(), cmpDistance);
    for (size_t i = 0; i < n; ++i)
    {
        size_t d = distance(current, sortedRobot[i]);
        current = sortedRobot[i];
        nSum += d;
    }
}

int64_t A02::Get(void)
{
    return nSum;
}
