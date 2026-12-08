#include "pch.h"
#include "A07.h"

// 16928,11365

Shovel::Shovel(void) : bInited(false), type(IsAt)
{
}

Shovel::Shovel(const string def) : bInited(false), type(IsAt)
{
	vector<string> vS = SplitString(def, " ");
    assert(vS.size() >= 4);
    assert(vS[1].compare("is") == 0);

    name = vS[0];

    if (vS[2].compare("at")==0)
    {
		type = IsAt;
		pos.fromString(vS[3]);
        bInited = true;
    }
	else if (vS[3].compare("from") == 0)
	{
		type = IsFrom;
		refPos.fromString(vS[2]);
		refA = vS[4];
	}
	else if (vS[2].compare("between") == 0)
	{
		type = IsBetween;
		refA = vS[3];
		refB = vS[5];
    }
    else
    {
        assert(0);
    }
};

bool Shovel::InitOne(map<string, Shovel>& shovels)
{
    bool ret = false;

    for (const pair<string, Shovel>& p : shovels)
    {
        const Shovel& s = p.second;

        if (s.bInited)
        {
            continue;
        }
        map<string, Shovel>::iterator itA = shovels.find(s.refA);
        map<string, Shovel>::iterator itB = s.refB.empty() ? shovels.end() : shovels.find(s.refB);

        if (s.type == IsFrom && itA != shovels.end())
		{
            Shovel sNew(s);
            Shovel& sA = itA->second;

			if (sA.bInited)
			{
				sNew.pos = sNew.refPos + sA.pos;
                sNew.bInited = true;
				shovels[sNew.name] = sNew;
                ret = true;
            }
		}
		else if (s.type == IsBetween && itA != shovels.end() && itB != shovels.end())
		{
            Shovel sNew(s);
            Shovel& sA = itA->second;
			Shovel& sB = itB->second;

			if (sA.bInited && sB.bInited)
			{
				sNew.pos.r = (sA.pos.r + sB.pos.r) / 2;
				sNew.pos.c = (sA.pos.c + sB.pos.c) / 2;
				sNew.bInited = true;
				shovels[sNew.name] = sNew;
                ret = true;
			}
		}
    }

    return ret;
}

void Shovel::AddMissing(map<string, Shovel>& shovels)
{
    vector<Shovel> vShovel;

    for (const pair<string, Shovel>& p : shovels)
    {
        const Shovel& shovel = p.second;

        if (!shovel.bInited)
        {
            map<string, Shovel>::iterator itA = shovels.find(shovel.refA);
            map<string, Shovel>::iterator itB = shovel.refB.empty() ? shovels.end() : shovels.find(shovel.refB);

            if (shovel.type == IsFrom && itA == shovels.end())
            {
                Shovel shovelNew;

                shovelNew.name = shovel.refA;
                shovelNew.bInited = false;
                shovelNew.type = IsFrom;
                shovelNew.refA = shovel.name;

                vShovel.push_back(shovelNew);
            }
        }
    }
    for (const Shovel sh : vShovel)
    {
        map<string, Shovel>::iterator it = shovels.find(sh.name);
        if (it == shovels.end())
        {
            shovels[sh.name] = sh;
        }
        else
        {
            assert(it->second.name == sh.name);
        }
    }
}

size_t Shovel::CountNotInited(map<string, Shovel>& shovels)
{
    size_t count = 0;

    for (const pair<string, Shovel>& p : shovels)
    {
        if (!p.second.bInited)
        {
            
            ++count;
        }
    }
    return count;
}

A07::A07(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    for (string& s : lines_)
    {
        Shovel shovel(s);

        shovels[shovel.name] = shovel;
    }
}

void A07::DisplayIt(void)
{
}

void A07::Calc(void)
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

void A07::CalcA(void)
{
    bool bChanged = true;

    while (bChanged)
    {
        std::cout << std::format(".");
        bChanged = Shovel::InitOne(shovels);
    }
    std::cout << std::format("\n");

    map<string, Shovel>::iterator itA = shovels.find("SHOVEL");
    if (itA != shovels.end())
    {
        std::cout << std::format("07a SHOVEL {}, {}\n\n", itA->second.pos.c, itA->second.pos.r);
    }
    else
    {
        std::cout << std::format("NOT found\n");
    }

    itA = shovels.find("DPKR");
    if (itA != shovels.end())
    {
        std::cout << std::format("07a X {}, {}\n\n", itA->second.pos.c, itA->second.pos.r);
    }
    else
    {
        std::cout << std::format("NOT found\n");
    }

    itA = shovels.find("X");
    if (itA != shovels.end())
    {
        std::cout << std::format("07a X {}, {}\n\n", itA->second.pos.c, itA->second.pos.r);
    }
    else
    {
        std::cout << std::format("NOT found\n");
    }
}

void A07::CalcB(void)
{
    bool bChanged = true;

    while (bChanged)
    {
        std::cout << std::format(".");
        bChanged = Shovel::InitOne(shovels);
    }
    std::cout << std::format(" {}/{}\n", Shovel::CountNotInited(shovels), shovels.size());

    Shovel::AddMissing(shovels);
    std::cout << std::format("Added {}/{}\n", Shovel::CountNotInited(shovels), shovels.size());
}

int64_t A07::Get(void)
{
    return nSum;
}
