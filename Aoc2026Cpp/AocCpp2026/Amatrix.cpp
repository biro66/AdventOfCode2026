#include "pch.h"
#include "Amatrix.h"
#include <iterator>
#include <regex>

// A: 29522
// B: 101214869433312
#include "matrix.h"

void f(void)
{
    Matrix<double> A = { {4, 2, 3}, {4, 5, 6}, {7, 8, 5} };
    Matrix<double> B = { {5, 8, 7}, {6, 5, 4}, {3, 2, 4} };

    // Matrix addition
    Matrix<double> C = A + B;
    double det = A.determinant();
    cout << det << endl;
    C.printToStdOut();
}

Amatrix::Amatrix(AlgoType at, [[maybe_unused]]vector<string>& lines) : algoType(at)
{
    f();
}

void Amatrix::DisplayIt(void) const
{
}

void Amatrix::Calc(void)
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

void Amatrix::CalcA(void)
{
}

void Amatrix::CalcB(void)
{
}

int64_t Amatrix::Get(void) const
{
    return nSum;
}
