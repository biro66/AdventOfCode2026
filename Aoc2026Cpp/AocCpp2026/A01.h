#pragma once


class A01
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    vector<int32_t> dials;
    int64_t nSum = 0;

public:
    A01(AlgoType at, vector<string>& lines_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

