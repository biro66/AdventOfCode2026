// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "pch.h"
#include "A01.h"
#include "A02.h"
#include "A03.h"
#include "A04.h"
#include "A05.h"
#include "A06.h"
#include "A07.h"
#include "A08.h"
#include "A09.h"
#include "A10.h"
#include "A11.h"
#include "A12.h"

#pragma warning( disable:4505) // Unreferenced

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

static void R03(void)
{
    string content = GetResourceContent("data03Small.txt");
    vector<vector<char>> table = FromContent(content);

    //A03 algo1(A03::AlgoType::A, table);
    //
    //algo1.Calc();
    //std::cout << std::format("03A Get() = {}\n\n", algo1.Get());

    A03 algo2(A03::AlgoType::B, table);
    
    algo2.Calc();
    std::cout << std::format("03B Get() = {}\n\n", algo2.Get());
}

static void R04(void)
{
    string content = GetResourceContent("data04Big.txt");
    //string content = GetResourceContent("data04Small.txt");
    vector<vector<char>> table = FromContent(content);

    //A04 algo1(A04::AlgoType::A, table);
    //
    //algo1.Calc();
    //std::cout << std::format("04 Get() = {}\n\n", algo1.Get());

    A04 algo2(A04::AlgoType::B, table);
    
    algo2.Calc();
    std::cout << std::format("034 Get() = {}\n\n", algo2.Get());
}

static void R05(void)
{
    //string content = GetResourceContent("data05Small.txt");
    string content = GetResourceContent("data05Big.txt");
    vector<string> lines = SplitString(content, "\n");

    A05 algo1(A05::AlgoType::A, lines);
    algo1.Calc();
    std::cout << std::format("05 Get() = {}\n\n", algo1.Get());

    A05 algo2(A05::AlgoType::B, lines);
    algo2.Calc();
    std::cout << std::format("034 Get() = {}\n\n", algo2.Get());
}

static void R06(void)
{
    //string content = GetResourceContent("data06Small.txt");
    //string content = GetResourceContent("data06Test5x5.txt");
    string content = GetResourceContent("data06Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A06 algo1(A06::AlgoType::A, lines);
    
    //algo1.Calc();
    std::cout << std::format("06A Get() = {}\n\n", algo1.Get());

    A06 algo2(A06::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("06B Get() = {}\n\n", algo2.Get());
}

static void R07(void)
{
    //string content = GetResourceContent("data07Small.txt");
    string content = GetResourceContent("data07Big.txt");
    vector<string> lines = SplitString(content, "\n");
    //A07 algo1(A07::AlgoType::A, lines);

    //algo1.Calc();
    //std::cout << std::format("07A Get() = {}\n\n", algo1.Get());

    A07 algo2(A07::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("07B Get() = {}\n\n", algo2.Get());
}

static void R08(void)
{
    string content = GetResourceContent("data08Small.txt");
    //string content = GetResourceContent("data08Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A08 algo1(A08::AlgoType::A, lines);

    algo1.Calc();
    std::cout << std::format("08A Get() = {}\n\n", algo1.Get());

    A08 algo2(A08::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("08B Get() = {}\n\n", algo2.Get());
}

static void R09(void)
{
    //string content = GetResourceContent("data09Count2.txt");
    //string content = GetResourceContent("data09Smaller.txt");
    string content = GetResourceContent("data09Small.txt");
    //string content = GetResourceContent("data09Larger.txt");
    //string content = GetResourceContent("data09Big.txt");
    vector<vector<char>> table = FromContent(content);
    A09 algo1(A09::AlgoType::A, table);

    algo1.Calc();
    std::cout << std::format("09A Get() = {}\n\n", algo1.Get());

    A09 algo2(A09::AlgoType::B, table);

    algo2.Calc();
    std::cout << std::format("09B Get() = {}\n\n", algo2.Get());
}

static void R10(void)
{
    string content = GetResourceContent("data10Small.txt");
    //string content = GetResourceContent("data10Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A10 algo1(A10::AlgoType::A, lines);

    algo1.Calc();
    std::cout << std::format("10A Get() = {}\n\n", algo1.Get());

    A10 algo2(A10::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("10B Get() = {}\n\n", algo2.Get());
}

static void R11(void)
{
    //string content = GetResourceContent("data11Small.txt");
    string content = GetResourceContent("data11Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A11 algo1(A11::AlgoType::A, lines);

    algo1.Calc();
    std::cout << std::format("11A Get() = {}\n\n", algo1.Get());

    A11 algo2(A11::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("11B Get() = {}\n\n", algo2.Get());
}

static void R12(void)
{
    string content = GetResourceContent("data12Small.txt");
    //string content = GetResourceContent("data12Big.txt");
    vector<string> lines = SplitString(content, "\n");
    A12 algo1(A12::AlgoType::A, lines);

    algo1.Calc();
    std::cout << std::format("12A Get() = {}\n\n", algo1.Get());

    A12 algo2(A12::AlgoType::B, lines);

    algo2.Calc();
    std::cout << std::format("12B Get() = {}\n\n", algo2.Get());
}

int main()
{
    std::cout << std::format("Hello Aoc{}!\n\n", 2024);
    try {
        Clock	clock;

        //R01();
        //R02();
        //R03();
        //R04();
        //R05();
        //R06();
        //R07();
        //R08();
        //R09();
        //R10();
        //R11();
        R12();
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