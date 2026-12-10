#pragma once


class A09
{
public:
    enum class AlgoType : unsigned short { A, B };

	enum class FreeDir : unsigned short { NoneDir = 0, TopDir = 1, RightDir = 2, BottomDir = 4, LeftDir = 8 };

private:
    AlgoType algoType;

    vector<vector<char>>& table;

    int64_t nSum = 0;

public:
    A09(AlgoType at, vector<vector<char>>& table_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);

    uint8_t GetFreeDir(const Pos_t& pos) const;
    static char GetChar(uint8_t dir);

    size_t SimpleFill(void);
    void Count(void);
};

