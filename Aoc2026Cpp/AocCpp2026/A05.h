#pragma once

class Button
{
public:
    enum Type : unsigned short { NumberA, MulA, DivA, ChangeAB, Oct, Bksp };
    Type type;
    uint8_t a;
    uint8_t b;

    Button(string s);
    int64_t Do(int64_t value) const;

    static vector<Button> ToVector(string s);
    static int64_t Calc(vector<Button> &v);
    static int64_t Calc(int64_t value, const Button& b);
};

class A05
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

	vector<Button> buttons;

    int64_t nSum = 0;

public:
    A05(AlgoType at, vector<string>& lines);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};
