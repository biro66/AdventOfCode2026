#pragma once


class A03
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    vector<vector<char>>& table;

    int64_t nSum = 0;

public:
    A03(AlgoType at, vector<vector<char>>& table);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

