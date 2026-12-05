#include "pch.h"
#include "A04.h"

// A: 892
// A: 380

A04::A04(AlgoType at, vector<vector<char>>& lines) : algoType(at), nSum(0)
{
    codes = lines;
}

void A04::DisplayIt(void)
{
}

void A04::Calc(void)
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

bool check(vector<char> v, size_t len)
{
    size_t n = (v.size() - 1u) / len + 1;
    size_t pos = 0;
    vector<char> vCode;
    bool ret = true;

    vCode.insert(vCode.end(), len, '?');
    for (size_t i = 0; ret && (i < n); ++i)
    {
		for (size_t iCode = 0; ret && (iCode < len) && (pos < v.size()); ++iCode, ++pos)
        {
            if (vCode[iCode] == '?')
            {
                vCode[iCode] = v[pos];
            }
            else if ((vCode[iCode] == v[pos]) || (v[pos]=='?') )
            {
            }
            else
            {
                ret = false;
            }
        }
    }
    return ret;
}

void A04::CalcA()
{
	for (vector<char> &v : codes)
	{
        size_t size = v.size();
        size_t len = 1;

		for (; len <= size; ++len)
		{
			bool chk = check(v, len);
            if (chk)
            {
                nSum += len;
                break;
            }
		}

        assert(len<=size);
	}
}

void A04::CalcB(void)
{
    vector<char> code;

    for (vector<char>& v : codes)
    {
        code.insert(code.end(), v.begin(), v.end());
    }

    size_t size = code.size();
    size_t len = 1;

    for (; len <= size; ++len)
    {
        bool chk = check(code, len);
        if (chk)
        {
            nSum += len;
            break;
        }
    }

    assert(len <= size);

}

int64_t A04::Get(void)
{
    return nSum;
}
