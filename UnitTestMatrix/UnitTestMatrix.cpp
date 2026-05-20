#include "pch.h"
#include "CppUnitTest.h"
#include"../StaticLibMatrix/Matrix.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestMatrix
{
    TEST_CLASS(MatrixUnitTest)
    {
    public:
        TEST_METHOD(TestConstructor)
        {

            Matrix<int> m(2, 3);
            Assert::AreEqual(static_cast<size_t>(2), m.getRows());
            Assert::AreEqual(static_cast<size_t>(3), m.getCols());

            for (size_t i = 0; i < m.getRows(); ++i) {
                for (size_t j = 0; j < m.getCols(); ++j) {
                    Assert::AreEqual(0, m[i][j]);
                }
            }
        }
        TEST_METHOD(TestElementByIndex)
        {
            Matrix<double> m(2, 2);
            m[0][1] = 5.5;
            m[1][0] = -2.3;

            Assert::AreEqual(5.5, m[0][1]);
            Assert::AreEqual(-2.3, m[1][0]);
        }

        TEST_METHOD(TestIndexOutOfRangeException)
        {
            Matrix<int> m(2, 2);

            auto func = [&m] { m[2][0] = 10; };
            Assert::ExpectException<std::out_of_range>(func);
        }

        TEST_METHOD(TestAdditionAndAssignment)
        {
            Matrix<int> m1(2, 2);
            Matrix<int> m2(2, 2);

            m1[0][0] = 1;
            m2[0][0] = 3;

            m1[0][1] = 2;
            m2[0][1] = 4;

            m1 += m2;

            Assert::AreEqual(4, m1[0][0]);
            Assert::AreEqual(6, m1[0][1]);
        }

        TEST_METHOD(TestAdditionOperator)
        {
            Matrix<int> m1(1, 2);
            Matrix<int> m2(1, 2);
            m1[0][0] = 5;
            m2[0][0] = 10;

            Matrix<int> res = m1 + m2;

            Assert::AreEqual(15, res[0][0]);
        }

        TEST_METHOD(TestAdditionException)
        {
            Matrix<int> m1(2, 2);
            Matrix<int> m2(3, 3);

            auto func = [&m1, &m2] { m1 += m2; };
            Assert::ExpectException<std::invalid_argument>(func);
        }

        TEST_METHOD(TestUnaryMinusOperator)
        {
            Matrix<int> m(1, 2);
            m[0][0] = 5;
            m[0][1] = -3;

            Matrix<int> res = -m;

            Assert::AreEqual(-5, res[0][0]);
            Assert::AreEqual(3, res[0][1]);
        }

        TEST_METHOD(TestSubtractionAndAssignment)
        {
            Matrix<int> m1(2, 3);
            Matrix<int> m2(2, 3);
            m1[0][0] = 10;
            m2[0][0] = 3;

            m1 -= m2;

            Assert::AreEqual(7, m1[0][0]);
        }

        TEST_METHOD(TestSubtractionOperator)
        {
            Matrix<int> m1(1, 1);
            Matrix<int> m2(1, 1);
            m1[0][0] = 10;
            m2[0][0] = 3;

            Matrix<int> res = m1 - m2;

            Assert::AreEqual(7, res[0][0]);
        }

        TEST_METHOD(TestMultiplyByScalarAssignment)
        {
            Matrix<int> m(2, 2);
            m[0][0] = 2;
            m[1][1] = 3;

            m *= 3;

            Assert::AreEqual(6, m[0][0]);
            Assert::AreEqual(9, m[1][1]);
        }

        TEST_METHOD(TestMultiplyByScalar)
        {
            Matrix<int> m1(5, 3);
            m1[1][2] = 4;
            Matrix<int> res1 = m1 * 2;
            Assert::AreEqual(8, res1[1][2]);

            Matrix<int> m2(1, 1);
            m2[0][0] = 4;
            Matrix<int> res2 = 2 * m2;
            Assert::AreEqual(8, res2[0][0]);
        }

        TEST_METHOD(TestMatrixMultiplication)
        {
          
            Matrix<int> m1(2, 3);
            m1[0][0] = 1; m1[0][1] = 2; m1[0][2] = 3;
            m1[1][0] = 4; m1[1][1] = 5; m1[1][2] = 6;

            Matrix<int> m2(3, 2);
            m2[0][0] = 7;  m2[0][1] = 8;
            m2[1][0] = 9;  m2[1][1] = 10;
            m2[2][0] = 11; m2[2][1] = 12;

            Matrix<int> res = m1 * m2;

            Assert::AreEqual(static_cast<size_t>(2), res.getRows());
            Assert::AreEqual(static_cast<size_t>(2), res.getCols());

            
            Assert::AreEqual(58, res[0][0]);
           
            Assert::AreEqual(64, res[0][1]);
          
            Assert::AreEqual(139, res[1][0]);
       
            Assert::AreEqual(154, res[1][1]);
        }

        TEST_METHOD(TestMatrixMultiplicationException)
        {
            Matrix<int> m1(2, 3);
            Matrix<int> m2(2, 3); 

            auto func = [&m1, &m2] { Matrix<int> res = m1 * m2; };
            Assert::ExpectException<std::invalid_argument>(func);
        }
  
        TEST_METHOD(TestTranspose)
        {
            Matrix<int> m(2, 3);
            m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
            m[1][0] = 4; m[1][1] = 5; m[1][2] = 6;

            Matrix<int> t = m.transpose();

            Assert::AreEqual(static_cast<size_t>(3), t.getRows());
            Assert::AreEqual(static_cast<size_t>(2), t.getCols());

            Assert::AreEqual(1, t[0][0]);
            Assert::AreEqual(4, t[0][1]);
            Assert::AreEqual(2, t[1][0]);
            Assert::AreEqual(5, t[1][1]);
            Assert::AreEqual(3, t[2][0]);
            Assert::AreEqual(6, t[2][1]);
        }

        TEST_METHOD(TestEqualityAndInequality)
        {
            Matrix<int> m1(2, 2);
            Matrix<int> m2(2, 2);
            Matrix<int> m3(3, 1);

            m1[0][0] = 5; m2[0][0] = 5;
            m3[0][0] = 5;

            Assert::IsTrue(m1 == m2);
            Assert::IsFalse(m1 != m2);

            Assert::IsTrue(m1 != m3);
            Assert::IsFalse(m1 == m3);
        }

       
    };
}
