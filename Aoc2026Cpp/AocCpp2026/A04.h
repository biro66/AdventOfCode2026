#pragma once


class A04
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

	vector<vector<char>> codes;

    int64_t nSum = 0;

public:
    A04(AlgoType at, vector<vector<char>>& lines);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

