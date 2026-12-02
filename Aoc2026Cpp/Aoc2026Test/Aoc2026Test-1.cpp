#include "pch.h"
#include "CppUnitTest.h"
#include "..\AocCpp2026\AocLib.h"
//#include "..\AocCpp2026\matrix.h"
#include "..\AocCpp2026\A02.h"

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
        TEST_METHOD(TestMethod2A)
        {
            string content(
                "obbvb\n"
                );
            vector<string> table = SplitString(content, "\n");
            A02 algo(A02::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)16, algo.Get());
        }

        TEST_METHOD(TestMethod2B)
        {
            string content(
                "roygbv\n"
            );
            vector<string> table = SplitString(content, "\n");
            A02 algo(A02::AlgoType::A, table);

            algo.Calc();
            Assert::AreEqual((int64_t)11, algo.Get());
        }
    };
}
