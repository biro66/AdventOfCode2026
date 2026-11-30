#pragma once

class Amatrix
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    int64_t nSum = 0;

public:
    Amatrix(AlgoType at, vector<string>& table_);

    void DisplayIt(void) const;

    void Calc(void);
    int64_t Get(void) const;

private:
    void CalcA(void);
    void CalcB(void);
};
