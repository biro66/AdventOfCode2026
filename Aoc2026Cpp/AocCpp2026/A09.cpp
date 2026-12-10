#include "pch.h"
#include "A09.h"

// 2529920424 Low
// 7825045551 Low
// 7949369805 OK

A09::A09(AlgoType at, vector<vector<char>>& table_) : algoType(at), table(table_)
{
    for (auto& v : table)
    {
        for (auto& c : v)
        {
            c = c;
        }
    }
}

void A09::DisplayIt(void)
{
    for (auto& v : table)
    {
        for (auto& c : v)
        {
            cout << c;
        }
        cout << '\n';
    }
}

void A09::Calc(void)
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

void A09::CalcA(void)
{
    while (SimpleFill() > 0)
    {
    }
    Count();
	cout << "" << endl;
}

void A09::CalcB(void)
{
    DisplayIt();
    while (SimpleFill() > 0)
    {
    }
    Count();
    cout << "" << endl;
    DisplayIt();
}

int64_t A09::Get(void)
{
    return nSum;
}

static size_t value(char c)
{
	size_t ret = 0;

    switch (c)
    {
    case '|': ret = 2; break;
    case '-': ret = 3; break;
    case 'F': ret = 5; break;
    case '7': ret = 7; break;
    case 'L': ret = 11; break;
    case 'J': ret = 13; break;
    case '.': ret = 0; break;
    case '#':
    default:
        assert(c == '#');
    }

    return ret;
}

static bool freeTop(char ch)
{
	return ch == '|' || ch == 'F' || ch == '7';
}

static bool freeRight(char ch)
{
	return ch == '-' || ch == 'J' || ch == '7';
}

static bool freeBottom(char ch)
{
	return ch == '|' || ch == 'L' || ch == 'J';
}

static bool freeLeft(char ch)
{
	return ch == '-' || ch == 'F' || ch == 'L';
}

uint8_t A09::GetFreeDir(const Pos_t& pos) const
{
	uint8_t dir = (uint8_t)FreeDir::NoneDir;
    size_t r = (size_t)pos.r;
    size_t c = (size_t)pos.c;

	if (r > 0 && table[r - 1u][c] != '#' && freeTop(table[r - 1u][c]))
        dir |= (uint8_t)FreeDir::TopDir;
	if (c < table.front().size() - 1 && table[r][c + 1u] != '#' && freeRight(table[r][c + 1u]))
        dir |= (uint8_t)FreeDir::RightDir;
	if (r < table.size() - 1u && table[r + 1u][c] != '#' && freeBottom(table[r + 1u][c]))
        dir |= (uint8_t)FreeDir::BottomDir;
	if (c > 0 && table[r][c - 1u] != '#' && freeLeft(table[r][c - 1u]))
        dir |= (uint8_t)FreeDir::LeftDir;

    uint8_t nDir = (uint8_t)(((dir & 1) == 1) + ((dir & 2) == 2) + ((dir & 4) == 4) + ((dir & 8) == 8));

    if( nDir<2 )
    {
        if (r > 0 && table[r - 1u][c] == '.')
            dir |= (uint8_t)FreeDir::TopDir;
        if (c < table.front().size() - 1 && table[r][c + 1u] == '.')
            dir |= (uint8_t)FreeDir::RightDir;
        if (r < table.size() - 1u && table[r + 1u][c] == '.')
            dir |= (uint8_t)FreeDir::BottomDir;
        if (c > 0 && table[r][c - 1u] == '.')
            dir |= (uint8_t)FreeDir::LeftDir;
    }
	return dir;
}

char A09::GetChar(uint8_t dir)
{
	uint8_t nDir = (uint8_t)(((dir & 1) == 1) + ((dir & 2) == 2) + ((dir & 4) == 4) + ((dir & 8) == 8));
	char ret = '.';

	if (nDir == 2)
	{

		if (dir == ((uint8_t)FreeDir::TopDir | (uint8_t)FreeDir::RightDir))
		{
			ret = 'L';
		}
		else if (dir == ((uint8_t)FreeDir::TopDir | (uint8_t)FreeDir::LeftDir))
		{
			ret = 'J';
		}
		else if (dir == ((uint8_t)FreeDir::BottomDir | (uint8_t)FreeDir::RightDir))
		{
			ret = 'F';
		}
		else if (dir == ((uint8_t)FreeDir::BottomDir | (uint8_t)FreeDir::LeftDir))
		{
			ret = '7';
		}
		else if (dir == ((uint8_t)FreeDir::BottomDir | (uint8_t)FreeDir::TopDir))
		{
			ret = '|';
		}
		else if (dir == ((uint8_t)FreeDir::LeftDir | (uint8_t)FreeDir::RightDir))
		{
			ret = '-';
		}
		else
		{
			assert(0);
		}
	}
    return ret;
}

size_t A09::SimpleFill(void)
{
    size_t nr = table.size();
    size_t nc = table.front().size();
    size_t nMod = 0;

    for (size_t r = 0; r<nr; ++r)
    {
        bool bFound = false;

        for (size_t c = 0; c < nc; ++c)
        {
            if (table[r][c] == '.')
            {
                uint8_t dir = GetFreeDir({ r, c });
                char chNew = GetChar(dir);
				if (chNew != '.') 
                {
                    table[r][c] = chNew;
                    ++nMod;
                    if (c > 0 && table[r][c - 1] == '.')
                    {
                        c -= 2;
                        bFound = true;
                    }
                }
            }
        }
        if (r > 0 && bFound)
        {
            r -= 2;
        }
    }

    return nMod;
}

void A09::Count(void)
{
    size_t r = 0;

    for (auto& v : table)
    {
        size_t c = 0;
        for (auto& ch : v)
        {
            size_t factor = 1 + r + 1000 * c;
            size_t a = value(ch);
            nSum += a * factor;
            ++c;
        }
        ++r;
    }
}
