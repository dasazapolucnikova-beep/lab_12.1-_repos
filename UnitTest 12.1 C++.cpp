#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include "../Project 12.1 C++/binary_ops.h"
#include "../Project 12.1 C++/binary_ops.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestCPP
{
    TEST_CLASS(BinarySplitTests)
    {
    public:
        TEST_METHOD(TestSplitEvenOddMixedNumbers)
        {
            const char* srcFile = "test_src.dat";
            const char* evenFile = "test_even.dat";
            const char* oddFile = "test_odd.dat";

            // 1. Підготовка тестового бінарного файлу
            int input[] = { -4, -3, 0, 7, 12, 15, 8 };
            ofstream fout(srcFile, ios::binary);
            for (int val : input)
                fout.write((char*)&val, sizeof(val));
            fout.close();

            // 2. Виконання тестованої функції
            bool result = SplitEvenOddBIN(srcFile, evenFile, oddFile);
            Assert::IsTrue(result);

            // 3. Перевірка парних чисел: очікуємо {-4, 0, 12, 8}
            int expectedEven[] = { -4, 0, 12, 8 };
            ifstream fEven(evenFile, ios::binary);
            int actual, countEven = 0;
            while (fEven.read((char*)&actual, sizeof(actual)))
            {
                Assert::AreEqual(expectedEven[countEven], actual);
                countEven++;
            }
            Assert::AreEqual(4, countEven);
            fEven.close();

            // 4. Перевірка непарних чисел: очікуємо {-3, 7, 15}
            int expectedOdd[] = { -3, 7, 15 };
            ifstream fOdd(oddFile, ios::binary);
            int countOdd = 0;
            while (fOdd.read((char*)&actual, sizeof(actual)))
            {
                Assert::AreEqual(expectedOdd[countOdd], actual);
                countOdd++;
            }
            Assert::AreEqual(3, countOdd);
            fOdd.close();

            // Очищення тимчасових файлів
            remove(srcFile);
            remove(evenFile);
            remove(oddFile);
        }

        TEST_METHOD(TestNonExistentSourceFile)
        {
            bool result = SplitEvenOddBIN("no_such_file.dat", "e.dat", "o.dat");
            Assert::IsFalse(result);
        }
    };
}