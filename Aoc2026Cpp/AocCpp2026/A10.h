#pragma once

#include "Table.h"

class Table : public TableChar_t
{
public:
    vector<Pos_t> vStart;
    vector<Pos_t> vEnd;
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

