#include "pch.h"
#include "A10.h"

// A: 45408190464

A10::A10(AlgoType at, vector<string>& lines) : algoType(at), nSum(0)
{
    vector<vector<char>> vTable;
    vector<Pos_t> vStart;
    vector<Pos_t> vEnd;

    for (string& sL : lines)
    {
        if (!sL.empty())
        {
            vector<char> line;
            for (char ch : sL)
            {
                if (ch == '@')
                {
                    Pos_t p;
                    p.c = (int32_t)line.size();
                    p.r = (int32_t)vTable.size();
                    vStart.push_back(p);
                    ch = '.';
                }
                else if (ch == 'S')
                {
                    Pos_t p;
                    p.c = (int32_t)line.size();
                    p.r = (int32_t)vTable.size();
                    vEnd.push_back(p);
                    ch = '.';
                }
                line.push_back(ch);
            }
            vTable.push_back(line);
        }
        else
        {
            Table table;
            table.Set(vTable);
            swap(table.vStart, vStart);
            swap(table.vEnd, vEnd);
            tables.push_back(table);
			vTable.clear();
        }
    }
    if (vTable.size())
    {
        Table table;
        table.Set(vTable);
        swap(table.vStart, vStart);
        swap(table.vEnd, vEnd);
        tables.push_back(table);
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
    nSum = 1;
    for (Table& table : tables)
    {
        size_t a = table.WalkA();
        nSum *= a;
    }
}

void A10::CalcB(void)
{
    nSum = 1;
    for (Table& table : tables)
    {
        vector<string> vS = table.WalkB();
        nSum *= 1;
    }
}

int64_t A10::Get(void)
{
    return nSum;
}
