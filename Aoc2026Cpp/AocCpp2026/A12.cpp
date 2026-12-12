#include "pch.h"
#include "A12.h"

// 

A12::A12(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    Room room;
    vector<vector<char>> v;
    int pass = 0;

    for (string& s : lines_)
    {
        if (s.empty())
        {
            if (pass == 3)
            {
                roomMap[room.room] = room;
                room = Room(); // Reset the room
                pass = 0;
            }
            else
            {
                if (pass == 1)
                {
                    room.rooms.Set(v);
                    assert(room.rooms.NR() == room.rooms.NC());
                    v.clear();
                }
                else if (pass == 2)
                {
                    room.singleLayout.Set(v);
                    assert(room.singleLayout.NR() == room.singleLayout.NC());
                    v.clear();
                }
                pass++;
            }
        }
        else if (pass == 0)
        {
            //Room "t":
            vector<string> vS = SplitString(s, "\"");
            assert(vS.size() == 3);
            room.room = vS[1][0];
        }
        else if (pass == 1)
        {
            //Room layout
            v.push_back(vector<char>(s.begin(), s.end()));
        }
        else if (pass == 2)
        {
            //Room labirith
            v.push_back(vector<char>(s.begin(), s.end()));
        }
    }
    if (pass == 2)
    {
        room.singleLayout.Set(v);
        assert(room.singleLayout.NR() == room.singleLayout.NC());
        roomMap[room.room] = room;
    }
    else
    {
        assert(pass == 0);
    }
}

void A12::DisplayIt(void)
{
}

void A12::Calc(void)
{
    if (algoType == AlgoType::A)
    {
        CalcA();
    }
    else
    {
        CalcB();
    }
}

void A12::CalcA(void)
{
    Room roomT = roomMap['T'];
    
    roomT.rooms.Display();
    roomT.singleLayout.Display();


    roomT.GenerateRecursiveLayout(roomMap, 1);
    TableLabirint_t lab = roomT.Fill(roomMap);
    lab.AddFrame();
    lab.Display();

    Pos_t posStart(lab.NR() / 2, (size_t)1);
    Pos_t posEnd(lab.NR() / 2, lab.NC() - 2);
    char ch1 = lab.Get(posStart);
    char ch2 = lab.Get(posEnd);
    assert(ch1 == '.');
    assert(ch2 == '.');
    vector<RelPath> vRP = lab.Walk(posStart, { 1,0 }, posEnd);
    nSum = (int64_t)RelPath::Length(vRP);

    TableChar_t newLab = lab.DrawDirection(vRP, posStart);
    newLab.Display();

}

void A12::CalcB(void)
{
}

int64_t A12::Get(void)
{
    return nSum;
}
