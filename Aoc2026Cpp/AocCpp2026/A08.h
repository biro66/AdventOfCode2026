#pragma once


class A08
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    string seed;
	size_t start;
	size_t length;
    
    int64_t nSum = 0;

public:
    A08(AlgoType at, vector<string>& lines_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

