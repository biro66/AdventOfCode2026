// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "pch.h"
#include "A01.h"
#include "A02.h"
#include "Amatrix.h"

#pragma warning( disable:4505) // Unreferenced

static void Rmatrix(void)
{
    vector<string> table = {"AB", "AC" };
    Amatrix algo(Amatrix::AlgoType::A, table);

    algo.Calc();

    std::cout << std::format("Amatrix Get()={}\n\n", algo.Get());
}

static void R01(void)
{
    string content = GetResourceContent("data01Small.txt");
    //string content = GetResourceContent("data01Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A01 algo1(A01::AlgoType::A, lines);

    algo1.Calc();
    std::cout << std::format("01A Get() = {}\n\n", algo1.Get());

    A01 algo2(A01::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("01B Get() = {}\n\n", algo2.Get());
}

static void R02(void)
{
    string content = GetResourceContent("data02Small.txt");
    //string content = GetResourceContent("data02Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A02 algo1(A02::AlgoType::A, lines);

    algo1.Calc();
    std::cout << std::format("02A Get() = {}\n\n", algo1.Get());

    A02 algo2(A02::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("02B Get() = {}\n\n", algo2.Get());
}

int main()
{
    std::cout << std::format("Hello Aoc{}!\n\n", 2024);
    try {
        Clock	clock;

        //R01();
        R02();
        std::cout << std::format("    finished! {}\n\n", clock.Ellapsed());
    }catch(...)
    {
        std::cout << std::format("    aborted!\n\n");
    }
}

/*

C++ https://www.reddit.com/user/snakebehindme/

https://www.reddit.com/user/shigawire/


*/