#pragma once


class A06
{
public:
    enum class AlgoType : unsigned short { A, B };
    typedef unsigned int DistanceType;
    const DistanceType maxDistance = UINT16_MAX;

private:
    AlgoType algoType;

    multimap<int32_t, int32_t> connections;
    int64_t nSum = 0;

    // for calculation
    vector<int32_t> vSidesAll;
    multimap<int32_t, int32_t> connectionsTemporary;

public:
    A06(AlgoType at, vector<string>& lines_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);

    vector<A06::DistanceType> getTopRow(const size_t n, const size_t m, int32_t& nextCornerId);
    Pos_t getPos(const Matrix<A06::DistanceType>& map);
};

