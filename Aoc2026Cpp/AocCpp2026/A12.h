#pragma once

#include "Table.h"

class Room
{
public:
    char room;
    TableChar_t rooms;
    TableChar_t singleLayout;
    TableChar_t recursiveLayout;

	Room(void) : room(0) {}

    void GenerateRecursiveLayout(map<char, Room>& roomsMap, int8_t n)
    {
        recursiveLayout = singleLayout;
    }

    TableLabirint_t Fill(map<char, Room>& roomsMap)
    {
        size_t nr = rooms.NR();
        size_t nc = rooms.NC();
        vector<vector<char>> vvv;

        for (size_t r = 0; r < nr; ++r)
        {
            vector<vector<char>> vv;

            vv.insert(vv.end(), nr, vector<char>());
            for (size_t c = 0; c < nc; ++c)
            {
                char chRef = rooms.Get(Pos_t(r, c));
                const Room& roomRef = roomsMap[chRef];
                const vector<vector<char> >& tableRef = roomRef.singleLayout.Get();

                for (size_t rr = 0; rr < nr; ++rr)
                {
                    vv[rr].insert(vv[rr].end(), tableRef[rr].begin(), tableRef[rr].end());
                }
            }
            vvv.insert(vvv.end(), vv.begin(), vv.end());
        }

        TableLabirint_t ret;
        ret.Set(vvv);

        return ret;
    }
};

class A12
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    map<char,Room> roomMap;
    int64_t nSum = 0;

public:
    A12(AlgoType at, vector<string>& lines_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

