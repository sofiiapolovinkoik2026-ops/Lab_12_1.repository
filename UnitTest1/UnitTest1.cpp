#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../Lab_12_1/lab_12_1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest121CPP
{
    TEST_CLASS(UnitTest121CPP)
    {
    public:
        TEST_METHOD(TestFindMinMax_CPP)
        {
            const char* testFile = "test_cpp.bin";

            // Підготовка тестового бінарного файлу засобами С++
            ofstream fout(testFile, ios::binary);
            Assert::IsTrue(fout.is_open());

            double data[] = { 14.5, -8.2, 3.0, 42.7, -19.4, 0.5 };
            for (double v : data)
            {
                fout.write((char*)&v, sizeof(v));
            }
            fout.close();

            // Виклик тестованої функції
            double minVal = 0.0, maxVal = 0.0;
            bool status = FindMinMax_CPP(testFile, minVal, maxVal);

            // Перевірка результатів
            Assert::IsTrue(status);
            Assert::AreEqual(-19.4, minVal, 1e-6);
            Assert::AreEqual(42.7, maxVal, 1e-6);

            remove(testFile);
        }
    };
}