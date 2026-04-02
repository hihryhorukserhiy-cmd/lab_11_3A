#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_11_3A/lab_11_3A.cpp"
#include <fstream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestMethod1)
        {
            const char* testFile = "test_students.bin";

            
            Student s1 = { "Kovalenko", 3, MF, 4, 4, 5 };
            Student s2 = { "Petrenko", 2, ME, 5, 5, 4 };
            Student s3 = { "Sidorenko", 1, FI, 5, 4, 3 };

            
            std::ofstream f(testFile, std::ios::binary | std::ios::trunc);
            f.write((char*)&s1, sizeof(Student));
            f.write((char*)&s2, sizeof(Student));
            f.write((char*)&s3, sizeof(Student));
            f.close();

          
            Sort(testFile);
            int result = BinSearch(testFile, "Kovalenko", MF, 5);

            Assert::AreNotEqual(-1, result);
            remove(testFile);
        }
    };
}