// AocLib.h
//

#pragma once

class Clock
{
    std::chrono::steady_clock::time_point start;
public:
    Clock(void);
    void Start(void);
    double Ellapsed(void);
};

template <class _Tp> 
class AutoArrayPtr {
private:
    _Tp* _M_ptr;

public:
    typedef _Tp element_type;
    AutoArrayPtr(_Tp* __p = 0) : _M_ptr(__p) {}
    AutoArrayPtr(const AutoArrayPtr& __a) : _M_ptr(__a.release()) {}

    AutoArrayPtr& operator=(const AutoArrayPtr& __a) {
        if (&__a != this)  {
            reset(__a.release());
        }
        return *this;
    }

    ~AutoArrayPtr() { reset(); }
    _Tp& operator*() const {
        return *_M_ptr;
    }
    _Tp& operator[](size_t that) const {
        return _M_ptr[that];
    }
    _Tp* get() const {
        return _M_ptr;
    }
    _Tp* release() const {
        _Tp* __tmp = const_cast<AutoArrayPtr <_Tp> *>(this)->_M_ptr;
        const_cast<AutoArrayPtr <_Tp>*>(this)->_M_ptr = 0;
        return __tmp;
    }
    void reset(_Tp* __p = 0) {
        delete[] _M_ptr;
        _M_ptr = __p;
    }
};

class Pos_t
{
public:
    int32_t r = 0;
    int32_t c = 0;

    [[maybe_unused]] Pos_t(void) {}
    [[maybe_unused]] Pos_t(int32_t r, int32_t c) : r(r), c(c) {}
    [[maybe_unused]] Pos_t(size_t r, size_t c) : r((int32_t)r), c((int32_t)c) {}
    [[maybe_unused]] Pos_t(uint32_t r, uint32_t c) : r((int32_t)r), c((int32_t)c) {}

    [[maybe_unused]] bool operator==(const Pos_t& a) const
    {
        return r == a.r && c == a.c;
    }

    [[maybe_unused]] bool operator<(const Pos_t& a) const
    {
        if (r == a.r)
            return c < a.c;
        return r < a.r;
    }
    
    [[maybe_unused]] Pos_t operator+(const Pos_t& a) const
    {
        return Pos_t(r + a.r, c + a.c);
    }
    
    [[maybe_unused]] Pos_t operator-(const Pos_t& a) const
    {
        return Pos_t(r - a.r, c - a.c);
    }
    
    [[maybe_unused]] void fromString(const std::string s)
    {
        extern vector<string> SplitString(string s, string delimiter, bool bKeepEmpty = true);

		vector<string> v = SplitString(s, ",");
		assert(v.size() == 2);
		c = (int32_t)std::stoi(v[0]);
		r = (int32_t)std::stoi(v[1]);
	}

	[[maybe_unused]] string toString(void) const
	{
		return std::format("{},{}", r, c);
    }

    [[maybe_unused]] friend std::ostream& operator<<(std::ostream& os, const Pos_t& obj)
    {
        os << format("[{},{}]", obj.c, obj.r);
        return os;
    }
    //friend std::ostream& operator<<(std::ostream& out, const Pos_t& obj)
    //{
    //    return out << '[' << obj.c << ',' << obj.r << ']';
    //}

    [[maybe_unused]]  Pos_t rotateCW(void)  const { return { c, -r }; }
    [[maybe_unused]]  Pos_t rotateCCW(void) const { return { -c,  r }; }
    [[maybe_unused]]  char GetDirCh(char chInvalid = '?') const;
    [[maybe_unused]]  void SetDirCh(char ch);
    [[maybe_unused]]  char GetDirCh1(char chPrev);
    [[maybe_unused]]  char GetDirCh2(char chPrev); // | - +
};

extern string GetResourcesFN(const char* lpsz);
extern string GetResultsFN(const char* lpsz);

extern string GetResourceContent(const char* lpsz);
extern vector<string> GetResourceContentLines(const char* lpsz);

extern vector<string> SplitString(string s, string delimiter, bool bKeepEmpty=true);
extern vector<string> SplitString(string s, vector<string> delimiters);

extern string Tok(string& strInp, const char* pTok, size_t& nPos);
extern size_t TokV(string& strInp, vector<string> vTok, size_t& nPos);

extern vector<vector<char>> FromContent(string content);

extern void Display(const vector<vector<char>>& table);
extern void Display(const vector<vector<int>>& table, int w);
extern void Save(const vector<vector<char>>& table, const char* lpsz);

extern void Draw(vector<vector<char>>& table, int64_t fromx, int64_t fromy, int64_t tox, int64_t toy, char chEmpty, char chDraw);
extern void Fill(vector<vector<char>>& table, char ch);
extern void Resize(vector<vector<char>>& table, const vector<vector<char>>& tableSrc, char chMix, string sKeep, size_t nDivider);
extern int Sum(vector<vector<char>>& table, char ch);

extern void Save(vector<vector<char>>& table, const char* lpsz);
extern void Save(vector<int64_t>& v, const char* lpsz);

extern int64_t GreaterCommmonDivisor(int64_t a, int64_t b);
extern int64_t LeastCommonMultiple(vector<int64_t> v);
extern vector<pair<int64_t,int64_t>> BaseFactor(int64_t a);

void MergeIntervals(vector < pair<int64_t, int64_t>>& v);

template<class T>
T tabs(T a)
{
    return a < 0 ? -a : a;
}

template<class T>
T tdiff(T a, T b)
{
    return a < b ? b - a : a - b;
}
