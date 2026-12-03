#include "pch.h"
#include "CppUnitTest.h"
#include "..\AocCpp2026\AocLib.h"
#include "..\AocCpp2026\A02.h"
#include "..\AocCpp2026\A03.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

wstring ToString(const pair<int64_t, int64_t>& p)
{
    return std::format(L"[{}-{}]", p.first, p.second);
}

namespace Aoc2016Test
{
    TEST_CLASS(Aoc2015_02_Test)
    {
    public:
        TEST_METHOD(TestMethod2A1)
        {
            string content(
                "obbvb\n"
                );
            vector<string> table = SplitString(content, "\n");
            A02 algo(A02::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)16, algo.Get());
        }

        TEST_METHOD(TestMethod2A2)
        {
            string content(
                "roygbv\n"
            );
            vector<string> table = SplitString(content, "\n");
            A02 algo(A02::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)11, algo.Get());
        }

        TEST_METHOD(TestMethod2B1)
        {
            string content(
                "vrvbvg\n"
            );
            vector<string> table = SplitString(content, "\n");
            A02 algo(A02::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)33, algo.Get());
        }
    };

    TEST_CLASS(Aoc2015_03_Test)
    {
    public:
        TEST_METHOD(TestMethod3A1)
        {
            string content(
                "#...#\n"
                ".....\n"
                ".....\n"
                ".....\n"
                "#...#"
            );
            vector<vector<char>> table = FromContent(content);
            A03 algo(A03::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)1, algo.Get());
        }

        TEST_METHOD(TestMethod3A2)
        {
            string content(
                "#.###\n"
                ".##.#\n"
                "##.##\n"
                ".#.#.\n"
                ".##.#"
            );
            vector<vector<char>> table = FromContent(content);
            A03 algo(A03::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)1, algo.Get());
        }

       TEST_METHOD(TestMethod3B1)
        {
            string content(
                ".#...\n"
                "....#\n"
                ".....\n"
                "#....\n"
                "...#."
            );
            vector<vector<char>> table = FromContent(content);
            A03 algo(A03::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)1, algo.Get());
        }

    };
}
