#include "pch.h"
#include "A01.h"

// 

A01::A01(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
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
    vector<pair<int32_t, int32_t>> order;

    for (pair<int32_t, int32_t> p : counter)
    {
        order.push_back(make_pair(p.second, p.first));
    }
    sort(order.begin(), order.end());

    size_t n = order.size();
    int32_t a = order[n - 1u].second;
    int32_t b = order[n - 2u].second;
    int32_t c = order[n - 3u].second;

    nSum = a * b * c;
}

void A01::CalcB(void)
{
    vector<pair<int32_t, int32_t>> order;

    for (pair<int32_t, int32_t> p : counter)
    {
        order.push_back(make_pair(p.second, p.first));
    }
    sort(order.begin(), order.end());

    int32_t a = order[0u].second;
    int32_t b = order[1u].second;
    int32_t c = order[2u].second;

    nSum = a * b * c;
}

int64_t A01::Get(void)
{
    return nSum;
}
