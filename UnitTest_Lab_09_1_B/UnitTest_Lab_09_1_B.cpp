#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_09_1_B/Lab_09_1_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab091B
{
    TEST_CLASS(UnitTestLab091B)
    {
    public:

        TEST_METHOD(TestCountGoodPhysics)
        {
            // Створюємо тестовий набір даних
            const int N = 4;
            Student* s = new Student[N];

            // Студент 1: Фізика 5 (має врахувати)
            s[0].physics = 5;

            // Студент 2: Фізика 4 (має врахувати)
            s[1].physics = 4;

            // Студент 3: Фізика 3 (не має враховувати)
            s[2].physics = 3;

            // Студент 4: Фізика 2 (не має враховувати)
            s[3].physics = 2;

            int actual = CountGoodPhysics(s, N);
            int expected = 2;

            Assert::AreEqual(expected, actual);

            delete[] s;
        }
    };
}