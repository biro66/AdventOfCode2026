#include "pch.h"
#include "CppUnitTest.h"
#include "..\AocCpp2026\AocLib.h"
#include "..\AocCpp2026\A04.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Aoc2016Test
{
    TEST_CLASS(Aoc2016_04_Test)
    {
    public:

        TEST_METHOD(TestMethod4A1)
        {
            string content(
                "rgbrgbrgbr"
            );
            vector<vector<char>> lines = FromContent(content);
            A04 algo(A04::AlgoType::A, lines);

            algo.Calc();
            Assert::AreEqual((int64_t)3, algo.Get());
        }

        TEST_METHOD(TestMethod4A2)
        {
            string content(
                "?rv"
                );
            vector<vector<char>> lines = FromContent(content);
            A04 algo(A04::AlgoType::A, lines);

            algo.Calc();
            Assert::AreEqual((int64_t)2, algo.Get());
        }

        TEST_METHOD(TestMethod4A3)
        {
            string content(
                "o??v???y"
            );
            vector<vector<char>> lines = FromContent(content);
            A04 algo(A04::AlgoType::A, lines);

            algo.Calc();
            Assert::AreEqual((int64_t)5, algo.Get());
        }

        TEST_METHOD(TestMethod4A4)
        {
            string content(
                "??bg?v??"
            );
            vector<vector<char>> lines = FromContent(content);
            A04 algo(A04::AlgoType::A, lines);

            algo.Calc();
            Assert::AreEqual((int64_t)4, algo.Get());
        }

        TEST_METHOD(TestMethod4A5)
        {
            string content(
                "??b?????"
            );
            vector<vector<char>> lines = FromContent(content);
            A04 algo(A04::AlgoType::A, lines);

            algo.Calc();
            Assert::AreEqual((int64_t)1, algo.Get());
        }

        TEST_METHOD(TestMethod4A6)
        {
            string content(
                "y?o"
            );
            vector<vector<char>> lines = FromContent(content);
            A04 algo(A04::AlgoType::A, lines);

            algo.Calc();
            Assert::AreEqual((int64_t)3, algo.Get());
        }

    };
}
