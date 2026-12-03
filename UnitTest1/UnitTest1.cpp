#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#define UNIT_TEST
#include "C:\Users\sasab\source\repos\LR12.3B\LR12.3B\LR12.3B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTests
{
    TEST_CLASS(FileTests)
    {
    public:
        TEST_METHOD(CheckFileFunctions)
        {
            Student a = {}, b = {}, c = {};
            strcpy_s(a.surname, sizeof(a.surname), "Zhuk"); a.specialty = CS; a.course = 2;
            strcpy_s(b.surname, sizeof(b.surname), "Koval"); b.specialty = INF; b.course = 1;
            strcpy_s(c.surname, sizeof(c.surname), "Bondar"); c.specialty = INF; c.course = 1;

            a.physics = a.math = 5;
            b.physics = 5; b.math = 4;
            c.physics = c.math = 3;

            setThird(a, 5);
            setThird(b, 5);
            setThird(c, 3);

            const char* src = "test.dat";
            const char* idxName = "test.idx";
            remove(src);
            remove(idxName);

            ofstream f(src, ios::binary);
            Assert::IsTrue(f.is_open());
            f.write((char*)&a, sizeof(a));
            f.write((char*)&b, sizeof(b));
            f.write((char*)&c, sizeof(c));
            f.close();

            Assert::IsTrue(static_cast<bool>(buildIndex(src, idxName)));

            fstream data(src, ios::in | ios::binary);
            fstream idx(idxName, ios::in | ios::binary);
            Assert::IsTrue(static_cast<bool>(compare(readAt(data, 0), a) == 0));
            Assert::IsTrue(static_cast<bool>(
                readIndex(idx, 0) == 2 &&
                readIndex(idx, 1) == 1 &&
                readIndex(idx, 2) == 0));
            data.close();
            idx.close();

            Assert::IsTrue(static_cast<bool>(binarySearch(src, idxName, c) == 2));

            Student missing = c;
            strcpy_s(missing.surname, sizeof(missing.surname), "Other");
            Assert::IsTrue(static_cast<bool>(binarySearch(src, idxName, missing) == -1));

            Assert::IsTrue(static_cast<bool>(physicalSort(src)));
            data.open(src, ios::in | ios::binary);
            Assert::IsTrue(static_cast<bool>(compare(readAt(data, 0), c) == 0));
            Assert::IsTrue(static_cast<bool>(compare(readAt(data, 1), b) == 0));
            Assert::IsTrue(static_cast<bool>(compare(readAt(data, 2), a) == 0));
            data.close();

            remove(src);
            remove(idxName);
        }
    };
}
