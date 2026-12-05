#include "pch.h"
#include "CppUnitTest.h"
#include "..\AocCpp2026\AocLib.h"
#include "..\AocCpp2026\A05.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Aoc2016Test
{
    TEST_CLASS(Aoc2016_05_Test)
    {
    public:

        TEST_METHOD(TestMethod5A1)
        {
            string content(
                "[9] [oct] [oct]"
            );
            vector<Button> buttons = Button::ToVector(content);

            Assert::AreEqual((int64_t)13, Button::Calc(buttons));
        }

        TEST_METHOD(TestMethod5A2)
        {
            string content(
                "[9] [8] [7] [8->9] [7->9]"
            );
            vector<Button> buttons = Button::ToVector(content);

            Assert::AreEqual((int64_t)999, Button::Calc(buttons));
        }

        TEST_METHOD(TestMethod5A3)
        {
            string content(
                "[9] [8] [bksp] [bksp] [1]"
            );
            vector<Button> buttons = Button::ToVector(content);

            Assert::AreEqual((int64_t)1, Button::Calc(buttons));
        }

        TEST_METHOD(TestMethod5A4)
        {
            string content(
                "[0->5]"
            );
            vector<Button> buttons = Button::ToVector(content);

            Assert::AreEqual((int64_t)5, Button::Calc(buttons));
        }

    };
}
