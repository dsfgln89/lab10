#include "pch.h"
#include "CppUnitTest.h"
#include"../StaticLibIndexers/Indexer.h"
#include"../StaticLibIndexers/Indexers.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestIndexers
{
	TEST_CLASS(IndexerTests)
    {
    public:
        TEST_METHOD(TestIndexer)
        {
            int arr[5] = { 5, 10, 15, 20, 25 };
            
            Indexer<int> indexer(arr, 5, 1, 3);

            Assert::AreEqual(1, indexer.getStart());
            Assert::AreEqual(3, indexer.getLength());

   
            Assert::AreEqual(10, indexer[0]);
            Assert::AreEqual(15, indexer[1]);
            Assert::AreEqual(20, indexer[2]);
         

            indexer[1] = 100;
            Assert::AreEqual(100, arr[2]);
        }

        TEST_METHOD(TestIndexerExceptions)
        {
            int arr[5] = { 1, 2, 3, 4, 5 };
           
            auto f1 = [&arr] { Indexer<int> idx(arr, 5, -1, 3); };
            Assert::ExpectException<std::out_of_range>(f1);

            auto f2 = [&arr] { Indexer<int> idx(arr, 5, 1, 0); };
            Assert::ExpectException<std::out_of_range>(f2);

            auto f3 = [&arr] { Indexer<int> idx(arr, 5, 2, 4); };
            Assert::ExpectException<std::out_of_range>(f3);
        }

        TEST_METHOD(TestIndexerOutOfRangeAccess)
        {
            int arr[3] = { 1, 2, 3 };
            Indexer<int> idx(arr, 3, 0, 2); 

            auto f1 = [&idx] { int x = idx[-1]; };
            Assert::ExpectException<std::out_of_range>(f1);

            auto f2 = [&idx] { int x = idx[2]; };
            Assert::ExpectException<std::out_of_range>(f2);
        }
    };

    TEST_CLASS(IndexersTests)
    {
    public:
        TEST_METHOD(TestIndexersValidSubMatrixAccess)
        {
           
            int** arr = new int* [4];
            for (int i = 0; i < 4; ++i) {
                arr[i] = new int[4];
                for (int j = 0; j < 4; ++j) {
                    arr[i][j] = i + j; 
                }
            }
           // 0 1 2 3 
           // 1 2 3 4
           // 2 3 4 5
           // 3 4 5 6
            
            Indexers<int> subArr(arr, 1, 1, 2, 2);
            //2 3
            //3 4
            Assert::AreEqual(2, subArr.getRows());
            Assert::AreEqual(2, subArr.getCols());

            Assert::AreEqual(2, subArr[0][0]); 
            Assert::AreEqual(3, subArr[0][1]); 
            Assert::AreEqual(3, subArr[1][0]); 
            Assert::AreEqual(4, subArr[1][1]); 

            
            subArr[0][0] = 999;
            Assert::AreEqual(999, arr[1][1]);

         
            for (int i = 0; i < 4; ++i) 
                delete[] arr[i];
            delete[] arr;
        }

        TEST_METHOD(TestIndexersExceptions)
        {
            int** arr = new int* [4];
            for (int i = 0; i < 4; ++i) {
                arr[i] = new int[4];
                for (int j = 0; j < 4; ++j) {
                    arr[i][j] = i + j;
                }
            }
            // 0 1 2 3 
            // 1 2 3 4
            // 2 3 4 5
            // 3 4 5 6

            Indexers<int> subArr(arr, 1, 1, 2, 2);
            //2 3
            //3 4
           
            auto f1 = [&subArr] {subArr[2][1]; };
            Assert::ExpectException<std::out_of_range>(f1);
            auto f2 = [&subArr] {subArr[0][3]; };
            Assert::ExpectException<std::out_of_range>(f2);

            for (int i = 0; i < 4; ++i)
                delete[] arr[i];
            delete[] arr;
        }
    };
}
