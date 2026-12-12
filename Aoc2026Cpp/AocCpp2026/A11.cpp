#include "pch.h"
#include "A11.h"

// B: 18446744073605425913 Hi
// B: 4190841593 Lo
// B: 104125702  -

// unit test for first2026 with simple calc, like add  value should be 
A11::A11(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    for (string& s : lines_)
    {
        if (s.empty())
        {
            continue;
        }

		instructions.push_back(Instruction(s));
    }
}

void A11::DisplayIt(void)
{
}

void A11::Calc(void)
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

void A11::CalcA(void)
{
    nSum = Instruction::Calculate(instructions, 2026);

}

int64_t first2026(const vector<Instruction>instructions, int64_t a, int64_t b)
{
    int64_t ra = Instruction::Calculate(instructions, a);
    int64_t rb = Instruction::Calculate(instructions, b);
    bool bFirst = (ra == 2026);

    std::cout << std::format("first2026 a={} b={} ra={} rb={}\n", a, b, ra, rb);

    assert(ra == 2026 || rb == 2026);
    assert(ra != rb);
    while (a != b)
    {
        if (ra == 2026 && rb == 2026)
        {
            assert(b - a < 2);

            break;
        }
        if (b - a == 1)
        {
            if (ra == 2026)
            {
            }
            else if (rb == 2026)
            {
                a = b;
            }
            else
            {
                assert(a);
            }
            break;
        }
        if (ra == 2026)
        {
            int64_t c = (a + b) / 2;
            int64_t rc = Instruction::Calculate(instructions, c);

            if (rc == 2026)
            {
                a = c;
                ra = rc;
            }
            else
            {
                rc = Instruction::Calculate(instructions, c-1);
                if (rc == 2026)
                {
                    a = c - 1;
                    ra = rc;
                }
                else
                {
                    b = c - 1;
                    rb = rc;
                }
            }
        }
        else if (rb == 2026)
        {
            int64_t c = (a + b) / 2;
            int64_t rc = Instruction::Calculate(instructions, c);

            if (rc == 2026)
            {
                b = c;
                rb = rc;
            }
            else
            {
                rc = Instruction::Calculate(instructions, c+1);
                if (rc == 2026)
                {
                    b = c - 1;
                    rb = rc;
                }
                else
                {
                    a = c - 1;
                    ra = rc;
                }
                a = c + 1;
            }
        }
        else
        {
            assert(0);
        }
        a = a;
        b = b;
    }
    int64_t aChk = a;
    int64_t raChk = Instruction::Calculate(instructions, aChk);
    assert(raChk == 2026);
    int64_t bChk = bFirst ? a + 1 : a - 1;
    int64_t rbChk= Instruction::Calculate(instructions, bChk);
    assert(rbChk != 2026);
    return a;
}

int64_t all2026(const vector<Instruction>instructions, int64_t a, int64_t b)
{
    int64_t ret = 0;

    while (a != b)
    {
        int64_t ra = Instruction::Calculate(instructions, a);
        if (ra == 2026)
        {
            ++ret;
        }
        ++a;
    }
    return ret;
}

int64_t any2026(const vector<Instruction>instructions, int64_t a, int64_t b, int64_t n = 256)
{
    int64_t dn = (b - a) / n;
    int64_t ret = 0;

    for(int64_t x=a+dn; x<=b; x+=dn)
    {
        int64_t rx = Instruction::Calculate(instructions, x);
        if (rx == 2026)
        {
            ret = x;
            break;
        }
    }
    return ret;
}

int64_t anyNot2026(const vector<Instruction>instructions, int64_t a, int64_t b, int64_t n = 256)
{
    int64_t dn = (b - a) / n;
    int64_t ret = 0;

    for (int64_t x = a + dn; x < b; x += dn)
    {
        int64_t rx = Instruction::Calculate(instructions, x);
        if (rx == 2026)
        {
            ret = x;
            break;
        }
    }
    return ret;
}

//static void addToInterwall(const vector<Instruction> instructions, vector<pair<int64_t, int64_t>>& vInterwalls, int64_t x1, int64_t x2)
//{
//    int64_t n = x2 - x1 + 1;
//    [[maybe_unused]] int64_t x = anyNot2026(instructions, x1, x2);
//
//    if (n == 0)
//    {
//        vInterwalls.push_back({x1,x2});
//    }
//    else
//    {
//        x = x;
//        assert(0);
//    }
//}

static void checkInterwall(const vector<Instruction> instructions, vector<pair<int64_t, int64_t>>& vInterwalls)
{
    for (const pair<int64_t, int64_t>& p : vInterwalls)
    {
        assert(Instruction::Calculate(instructions, p.first-1) > 2026);
        assert(Instruction::Calculate(instructions, p.first) == 2026);
        assert(Instruction::Calculate(instructions, p.second) == 2026);
        assert(Instruction::Calculate(instructions, p.second+1) > 2026);
    }
}

int64_t countInterwall(vector<pair<int64_t, int64_t>>& vInterwalls)
{
	int64_t ret = 0;
	for (const pair<int64_t, int64_t>& p : vInterwalls)
	{
		ret += (p.second - p.first + 1);
	}
	return ret;
}

int64_t findUntil2026(const vector<Instruction>instructions, int64_t a0)
{
    int64_t a = a0;
    int64_t r = Instruction::Calculate(instructions, a);
    assert(r == 2026);
    int64_t d = 1000;

    while (r == 2026)
    {
        a += d;
        r = Instruction::Calculate(instructions, a);
        d *= 10;
        if (d > 1'000'000'000)
        {
            d = 1'000'000'000;
        }
        //std::cout << std::format("U a={} d={} r={}\n", a, d, r);
    }

    r = Instruction::Calculate(instructions, a);
    assert(r != 2026);
    a = first2026(instructions, a0, a);
    r = Instruction::Calculate(instructions, a);
    assert(r == 2026);
    r = Instruction::Calculate(instructions, a+1);
    assert(r != 2026);

    return a;
}

int64_t findFirst2026(const vector<Instruction>instructions, int64_t a0)
{
    int64_t a = a0;
    int64_t r = Instruction::Calculate(instructions, a);
    if (r == 2026)
    {
        return findUntil2026(instructions, a0);
    }
    assert(r != 2026);
    int64_t d = 1;
    int64_t r1 = r;
    int count = 0;

    while (r != 2026)
    {
        a += d;
        r1 = Instruction::Calculate(instructions, a);
        if (r1<10'000)
        {
            a = first2026(instructions, a - d, a);
            break;
        }
        d = (r1 - 2026) / 2;
        if (d < 1)
        {
            d = 1;
        }
        r = r1;
        //std::cout << std::format("F a={} d={} r={}\n", a, d, r);
        if (count++ == 50)
        {
            assert(0);
            break;
        }
    }

    r1 = Instruction::Calculate(instructions, a-1);
    assert(r1 != 2026);

    return a;
}

void A11::CalcB(void)
{
    if (instructions.size() == 154)
    {
        //int64_t w = first2026(instructions, -59315966464048, -59307855353048);

        vector<pair<int64_t, int64_t>> vInterwalls;
        int64_t a0 = INT64_MIN / 2;

        while (1)
        {
            int64_t a1 = findFirst2026(instructions, a0);
            int64_t a2 = findUntil2026(instructions, a1);
            vInterwalls.push_back({ a1, a2 });
            a0 = a1 + 1;

            std::cout << std::format("U a1={} a2={}\n", a1, a2);
        }
        
        checkInterwall(instructions, vInterwalls);
        nSum = countInterwall(vInterwalls);

        //int64_t x1 = first2026(instructions, 0, INT32_MAX/2); // INT64_MIN / 2, INT32_MIN
        //int64_t x2 = first2026(instructions, INT32_MAX/2, INT32_MAX);
        //
        //addToInterwall(instructions, vInterwalls, x1, x2);

        //std::cout << std::format("{}-{}={}\n", x1, x2, 0);
        //
        //int64_t r_min = Instruction::Calculate(instructions, INT32_MIN);
        //int64_t r_max = Instruction::Calculate(instructions, INT32_MAX);
        //
        //int64_t A1 = first2026(instructions, -74'000'000, -73'900'000);
        //int64_t A2 = first2026(instructions, 30'000'000, 30'200'000);
        ////uint64_t maxN = (uint64_t)-1;
        //uint64_t maxN = (uint32_t)-1;
        //uint64_t N = (uint64_t)(A2 - A1 + 1);
        //uint64_t S = maxN - N;
        //std::cout << std::format("{}-{}={}\n", maxN, N, S);
        //
        //x1 = any2026(instructions, INT32_MIN, 73'000'000);
        //x2 = any2026(instructions, 30'000'000, INT32_MAX);
        //std::cout << std::format("x1={} x2={}\n", x1, x2);

    }
    else if(instructions.size() == 12)
    {
        nSum = all2026(instructions, -1000, 2000);
    }
    else
    {
        assert(0);
    }
}

int64_t A11::Get(void)
{
    return nSum;
}
