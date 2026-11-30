#include "pch.h"
#include "CppUnitTest.h"
#include "..\AocCpp2026\AocLib.h"
#include "..\AocCpp2026\matrix.h"
#include "..\AocCpp2026\A01.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

wstring ToString(const pair<int64_t, int64_t>& p)
{
    return std::format(L"[{}-{}]", p.first, p.second);
}

namespace Aoc2016Test
{
    TEST_CLASS(Aoc2015_01_Test)
    {
    public:
        TEST_METHOD(TestMethod1A)
        {
            string content(
                "L68\n"
                "L30\n"
                "R48\n"
                "L5 \n"
                "R60\n"
                "L55\n"
                "L1 \n"
                "L99\n"
                "R14\n"
                "L82\n");
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)3, algo.Get());
        }

        TEST_METHOD(TestMethod1B)
        {
            string content(
                "L68\n"
                "L30\n"
                "R48\n"
                "L5 \n"
                "R60\n"
                "L55\n"
                "L1 \n"
                "L99\n"
                "R14\n"
                "L82\n");
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)6, algo.Get());
        }

        TEST_METHOD(TestMethod2B)
        {
            string content(
                "R1000\n"
            );
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)10, algo.Get());
        }

        TEST_METHOD(TestMethod3B)
        {
            string content(
                "R151\n"
                "R50\n"
                "L51\n"
            );
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)3, algo.Get());
        }

        TEST_METHOD(TestMethod4B)
        {
            string content(
                "R50\n"
                "L100\n"
            );
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)2, algo.Get());
        }

        TEST_METHOD(TestMethod5B)
        {
            string content(
                "L150\n"
            );
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)2, algo.Get());
        }

        TEST_METHOD(TestMethod6B)
        {
            string content(
                "L68\n"
            );
            vector<string> table = SplitString(content, "\n");
            A01 algo(A01::AlgoType::B, table);

            algo.Calc();
            Assert::AreEqual((int64_t)1, algo.Get());
        }
    };
}
