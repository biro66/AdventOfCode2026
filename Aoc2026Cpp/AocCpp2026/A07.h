#pragma once

class Shovel
{
public:
    enum Type { IsAt, IsFrom, IsBetween };

    string name;
    bool bInited;
    Type type;
    Pos_t pos;

    Pos_t refPos;
    string refA;
    string refB;

    Shovel(void);
    Shovel(const string def);

    static bool InitOne(map<string, Shovel>& shovels);
    static void AddMissing(map<string, Shovel>& shovels);
    static size_t CountNotInited(map<string, Shovel>& shovels);
};

class A07
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    map<string,Shovel> shovels;
    int64_t nSum = 0;

public:
    A07(AlgoType at, vector<string>& lines_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

