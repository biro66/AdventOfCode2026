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

    int32_t n = order.size();
    int32_t a = order[n - 1].second;
    int32_t b = order[n - 2].second;
    int32_t c = order[n - 3].second;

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

    int32_t n = order.size();
    int32_t a = order[0].second;
    int32_t b = order[1].second;
    int32_t c = order[2].second;

    nSum = a * b * c;
}

int64_t A01::Get(void)
{
    return nSum;
}
