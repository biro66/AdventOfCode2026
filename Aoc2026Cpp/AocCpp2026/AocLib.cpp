// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "pch.h"

#include "AocLib.h"

#define MAX_PATH 260
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>

Clock::Clock(void) 
{
    Start(); 
}

void Clock::Start(void)
{
    start = std::chrono::steady_clock::now(); 
}

double Clock::Ellapsed(void) 
{
    std::chrono::steady_clock::time_point current = std::chrono::steady_clock::now();
    int64_t t = std::chrono::duration_cast<std::chrono::nanoseconds>(current - start).count();
    return (double)t / 1e9;
}

string GetResourcesFN(const char* lpsz)
{
    char buf[MAX_PATH];

    (void)_getcwd(buf, sizeof(buf));
    return string(buf) + "\\Resources\\" + lpsz;
}

string GetResultsFN(const char* lpsz)
{
    char buf[MAX_PATH];

    (void)_getcwd(buf, sizeof(buf));
    return string(buf) + "\\Results\\" + lpsz;
}

string GetResourceContent(const char* lpsz)
{
    string  strFN = GetResourcesFN(lpsz);

    std::ifstream ifs(strFN);
    std::string content((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
    //std::stringstream buffer;
    //buffer << ifs.rdbuf();
    //string content = buffer.str();

    return content;
}

vector<string> GetResourceContentLines(const char* lpsz)
{
    string  strFN = GetResourcesFN(lpsz);
    std::ifstream ifs(strFN);
    string line;
    vector<string> ret;

    while (getline(ifs, line)) {
        ret.push_back(line);
    }
    return ret;
}

char Pos_t::GetDirCh(char chInvalid) const
{
    char    ch = chInvalid;

    if (r == 0)
    {
        if( c == 1)
        {
            ch = '>';
        }
        else if (c == -1)
        {
            ch = '<';
        }
    }
    else if (c == 0)
    {
        if (r == 1)
        {
            ch = 'v';
        }
        else if (r == -1)
        {
            ch = '^';
        }
    }
    return ch;
}

void Pos_t::SetDirCh(char ch)
{
    switch (ch)
    {
    case '^': r -= 1; break;
    case 'v': r += 1; break;
    case '<': c -= 1; break;
    case '>': c += 1; break;
    }
}

char Pos_t::GetDirCh1(char chPrev)
{
    char    ch = '.';

    if (r == 0 && c == 1)    // left
    {
        switch (chPrev)
        {
        case '-': ch = '-'; break;
        case '|': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '-'; break;
        }
    }
    else if (r == 0 && c == -1)    // right
    {
        switch (chPrev)
        {
        case '-': ch = '-'; break;
        case '|': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '-'; break;
        }
    }
    if (r == 1 && c == 0)    // up
    {
        switch (chPrev)
        {
        case '|': ch = '|'; break;
        case '-': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '|'; break;
        }
    }
    else if (r == -1 && c == 0)    // dn
    {
        switch (chPrev)
        {
        case '|': ch = '|'; break;
        case '-': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '|'; break;
        }
    }
    return ch;
}

char Pos_t::GetDirCh2(char chPrev)
{
    char    ch = '.';

    if (r == 0 && c == 1)    // left
    {
        switch (chPrev)
        {
        case '<': ch = '-'; break;
        case '-': ch = '-'; break;
        case '^': ch = '+'; break;
        case '!': ch = '+'; break;
        case '|': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '>'; break;
        }
    }
    else if (r == 0 && c == -1)    // right
    {
        switch (chPrev)
        {
        case '>': ch = '-'; break;
        case '-': ch = '-'; break;
        case '^': ch = '+'; break;
        case '!': ch = '+'; break;
        case '|': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '<'; break;
        }
    }
    if (r == 1 && c == 0)    // up
    {
        switch (chPrev)
        {
        case '^': ch = '|'; break;
        case '|': ch = '|'; break;
        case '>': ch = '+'; break;
        case '<': ch = '+'; break;
        case '-': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '!'; break;
        }
    }
    else if (r == -1 && c == 0)    // dn
    {
        switch (chPrev)
        {
        case '!': ch = '|'; break;
        case '|': ch = '|'; break;
        case '>': ch = '+'; break;
        case '<': ch = '+'; break;
        case '-': ch = '+'; break;
        case '+': ch = '+'; break;
        default:  ch = '^'; break;
        }
    }
    return ch;
}

static std::string trim(std::string const& s)
{
    auto const first{ s.find_first_not_of(' ') };
    if (first == std::string::npos)
        return {};
    auto const last{ s.find_last_not_of(' ') };
    return s.substr(first, (last - first + 1));
}

vector<string> SplitString(string s, string delimiter, bool bKeepEmpty) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    string token;
    vector<string> res;

    while ((pos_end = s.find(delimiter, pos_start)) != string::npos) {
        token = trim(s.substr(pos_start, pos_end - pos_start));
        pos_start = pos_end + delim_len;
        if (bKeepEmpty || !token.empty())
        {
            res.push_back(token);
        }
    }
    if (bKeepEmpty || pos_start < s.length())
    {
        token = trim(s.substr(pos_start));
        res.push_back(token);
    }
    return res;
}

vector<string> SplitString(string s, vector<string> delimiters) {
    vector<string> ret;
    
    ret.push_back(s);
    for (string delimiter : delimiters)
    {
        for (vector<string>::iterator it=ret.begin(); it != ret.end(); ++it)
        {
            vector<string> r = SplitString(*it, delimiter, false);
            if (r.size()>1 || (r.size()==1 && r[0].length() <it->length())  )
            {
                it = ret.erase(it);
                it = ret.insert(it, r.begin(), r.end());
                it += (int64_t)r.size() - 1;
            }
        }
    }
    return ret;
}

string Tok(string &strInp, const char* pTok, size_t& nPos)
{
    string  str;
 
    if (pTok == NULL || *pTok == 0)
    {
        str = strInp.substr(nPos, strInp.length() - nPos);
        nPos = strInp.length();
    }
    else {
        size_t	i = strInp.find(pTok, nPos);
        if (i >= nPos && i < strInp.length()) {
            str = strInp.substr(nPos, i - nPos);
            nPos = i + strlen(pTok);
        }
        else
        {
            str = strInp.substr(nPos, strInp.length() - nPos);
            nPos = strInp.length();
        }
    }
    return str;
}

size_t TokV(string& strInp, vector<string> vTok, size_t& nPos)
{
    size_t  i = 0;
    size_t  iMin = 0;
    size_t  posMin = strInp.length();

    for (i = 0; i < (int)vTok.size(); ++i)
    {
        size_t nPos2 = nPos;

        Tok(strInp, vTok[i].c_str(), nPos2);
        if (nPos2 < posMin)
        {
            iMin = i;
            posMin = nPos2;
        }
    }
    nPos = posMin;
    return iMin;
}

vector<vector<char>> FromContent(string content)
{
    vector<string> lines = SplitString(content, "\n");
    vector < vector<char>> table;
    for (string s : lines)
    {
        vector<char> line;
        for (char ch : s)
        {
            if (ch >= ' ')
            {
                line.push_back(ch);
            }
        }
        table.push_back(line);
    }
    return table;
}

void Display(const vector<vector<char>>& table)
{
    for (const vector<char> vc : table)
    {
        for (const char c : vc)
        {
            cout << c;
        }
        cout << endl;
    }
    cout << endl;
}

void Display(const vector<vector<int>>& table, int w)
{
    for (const vector<int> vi : table)
    {
        for (const int i : vi)
        {
            if (i < INT_MAX)
                cout << std::setw(w) << i;
            else
                cout << "";
        }
        cout << endl;
    }
    cout << endl;
}

void Save(const vector<vector<char>>& table, const char* lpsz)
{
    string  strFN = GetResultsFN(lpsz);
    std::ofstream ofs(strFN);

    for (const vector<char> vc : table)
    {
        for (const char c : vc)
        {
            ofs << c;
        }
        ofs << endl;
    }
    ofs << endl;
}

void Draw(vector<vector<char>>& table, int64_t fromr, int64_t fromc, int64_t tor, int64_t toc, char chEmpty, char chDraw)
{
    int64_t maxc = max(fromc + 1, toc+1);
    if (table.size())
    {
        maxc = max(maxc, (int64_t)table[0].size());
        if (maxc > (int64_t)table[0].size())
        {
            // extend
            int64_t n = (int64_t)(maxc - table[0].size());
            for (vector<char> &r : table) {
                r.insert(r.end(), (size_t)n, chEmpty);
            }
        }
    }
    int64_t maxr = max(fromr + 1, tor + 1);
    if (maxr > (int64_t)table.size())
    {
        // extend
        int64_t n = maxr - (int64_t)table.size();
        vector<char> r;
        r.insert(r.end(), (size_t)maxc, chEmpty);
        table.insert(table.end(), (size_t)n, r);
    }
    table[(size_t)fromr][(size_t)fromc] = chDraw;
    table[(size_t)tor][(size_t)toc] = chDraw;
    if (fromr == tor)
    {
        if (fromc > toc)
        {
            swap(fromc, toc);
        }
        for (int64_t c = fromc; c < toc; ++c)
        {
            table[(size_t)fromr][(size_t)c] = chDraw;
        }
    }
    else
    {
        if (fromr > tor)
        {
            swap(fromr, tor);
        }
        for (int64_t r = fromr; r < tor; ++r)
        {
            table[(size_t)r][(size_t)fromc] = chDraw;
        }
    }
}

void Fill(vector<vector<char>>& table, char ch)
{
    for (vector<char> &row : table)
    {
        for (char &c : row)
        {
            c = ch;
        }
    }
};

void Resize(vector<vector<char>>& table, const vector<vector<char>>& tableSrc, char chMix, string sKeep, size_t nDivider)
{
    size_t nR = tableSrc.size();
    size_t nC = tableSrc[0].size();
    size_t nRN = nR / nDivider + 1;
    size_t nCN = nC / nDivider+1;

    table.clear();
    vector<char> v;
    v.insert(v.end(), nCN, '.');
    table.insert(table.end(), nRN, v);

    size_t iRN = 0;

    for (vector<char>& row : table)
    {
        size_t iCN = 0;
        for (char& cDest : row)
        {
            size_t r1 = min(iRN * nDivider, nR-1);
            size_t r2 = min((iRN+1) * nDivider, nR - 1);
            size_t c1 = min(iCN * nDivider, nC - 1);
            size_t c2 = min((iCN+1) * nDivider, nC - 1);
            char ch = tableSrc[r1][c1];
            char chKeep = 0;

            for (size_t iR=r1; iR<r2; ++iR)
            {
                for (size_t iC = c1; iC < c2; ++iC)
                {
                    if (tableSrc[iR][iC] != ch)
                    {
                        char chCurrent = tableSrc[iR][iC];

                        if (sKeep.find(chCurrent) != string::npos)
                        {
                            chKeep = chCurrent;
                        }

                        if (chKeep)
                        {
                            ch = chKeep;
                        }
                        else
                        {
                            ch = chMix;
                        }
                    }
                }
            }

            cDest = ch;
            ++iCN;
        }
    ++iRN;

    }
};

void Save(vector<vector<char>>& table, const char* lpsz)
{
    string  strFN = GetResultsFN(lpsz);
    std::ofstream ofs(strFN);

    for (vector<char> l : table)
    {
        string  str;
        for (char ch : l)
            str += ch;
        ofs << str << endl;
    }
}

void Save(vector<int64_t>& v, const char* lpsz)
{
    string  strFN = GetResultsFN(lpsz);
    std::ofstream ofs(strFN);

    for (int64_t i64 : v)
    {
        ofs << i64 << endl;
    }
}

int Sum(vector<vector<char>>& table, char ch)
{
    int n = 0;
    for (vector<char> l : table)
    {
        for (char c : l)
        {
            if (c == ch)
            {
                ++n;
            }
        }
    }
    return n;
};

// https://www.geeksforgeeks.org/lcm-of-given-array-elements/
int64_t GreaterCommmonDivisor(int64_t a, int64_t b)
{
    if (b == 0)
        return a;
    return GreaterCommmonDivisor(b, a % b);
}

int64_t LeastCommonMultiple(vector<int64_t> v)
{
    if (v.empty())
        return 0;
    // Initialize result
    int64_t ret = v[0];

    // ans contains LCM of arr[0], ..arr[i]
    // after i'th iteration,
    for (size_t i = 1; i < v.size(); i++)
        ret = (((v[i] * ret)) / (GreaterCommmonDivisor(v[i], ret)));

    return ret;
}

vector<pair<int64_t, int64_t>> BaseFactor(int64_t a)
{
    vector<pair<int64_t, int64_t>> ret;

	for (int64_t b = 2; b * b <= a; ++b)
	{
		if (a % b == 0)
		{
			int64_t n = 0;
			while (a % b == 0)
			{
				a /= b;
				++n;
			}
            ret.push_back({ b, n });
        }
	}
    ret.push_back({ a, 1 });
    return ret;
};

// https://www.geeksforgeeks.org/merging-intervals/
static bool cmpIntervall(const pair<int64_t, int64_t> a, const pair<int64_t, int64_t> b) { return a.first < b.first; }

struct Interval {
    int s, e;
};

void MergeIntervals(vector < pair<int64_t, int64_t>>& v)
{
    sort(v.begin(), v.end(), cmpIntervall);

    int index = 0; // Stores index of last element
    // in output array (modified arr[])

    // Traverse all input Intervals
    for (size_t i = 1; i < v.size(); i++) {
        // If this is not first Interval and overlaps
        // with the previous one
        if (v[(size_t)index].second >= v[i].first) {
            // Merge previous and current Intervals
            v[(size_t)index].second = max(v[(size_t)index].second, v[i].second);
        }
        else {
            index++;
            v[(size_t)index] = v[i];
        }
    }
    // Now arr[0..index-1] stores the merged Intervals
    v.resize((size_t)index+1);
}
