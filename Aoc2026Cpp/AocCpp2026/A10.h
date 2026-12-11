#pragma once

#include "Table.h"

class Table : public TableLabirint_t
{
public:
    vector<Pos_t> vStart;
    vector<Pos_t> vEnd;

    size_t WalkA(void)
    {
        size_t i, n = vStart.size();
        size_t ret = 0;

        assert(n == vEnd.size());
        for (i = 0; i < n; ++i)
        {
            Pos_t posStart({1,0});
            vector<RelPath> rp = TableLabirint_t::Walk(vStart[i], posStart, vEnd[i]);
            for (RelPath& rp1 : rp)
            {
                ret += rp1.n;
            }
            if (rp.size() > 0)
            {
                ret--;
            }
        }
        return ret;
    }

    vector<string> WalkB(void)
    {
        size_t i, n = vStart.size();
        vector<string> ret;

        assert(n == vEnd.size());
        for (i = 0; i < n; ++i)
        {
            Pos_t posStart({ 1,0 });
            vector<RelPath> rp = TableLabirint_t::Walk(vStart[i], posStart, vEnd[i]);
            string s;
            for (RelPath& rp1 : rp)
            {
                char ch = ' ';
                if (rp1.dir.c == 0)
                {
                    if (rp1.dir.r == -1)
                    {
                        ch = 'U';
                    }
                    else if (rp1.dir.r == 1)
                    {
                        ch = 'D';
                    }
                }
                if (rp1.dir.r == 0)
                {
                    if (rp1.dir.c == -1)
                    {
                        ch = 'L';
                    }
                    else if (rp1.dir.c == 1)
                    {
                        ch = 'R';
                    }
                }
                s.insert(s.end(), rp1.n, ch);
            }
            if (rp.size() > 0)
            {
                s.pop_back();
            }
            ret.push_back(s);
        }
        return ret;
    }
};


class A10
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    vector<Table> tables;
    int64_t nSum = 0;

public:
    A10(AlgoType at, vector<string>& lines);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

