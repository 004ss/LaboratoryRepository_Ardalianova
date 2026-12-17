#include "pch.h"
#include "CppUnitTest.h"
#include "../LabWork2_ArdalianovaSofiia/LabWork2_ArdalianovaSofiia.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
	// Tests for the function calculate(x, n)
	TEST_CLASS(calculate_Tests)
	{
	public:
		// First expression (x < 0): y = sum (i-3+x)^2 - 5x 
		TEST_METHOD(calculate_xMinus2n5_24returned) // usual value
		{
			double x = -2;
			int n = 5;
			double expected = 24;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		TEST_METHOD(calculate_xMinus3n3_40returned) // smallest allowed n = 3 (border value of n)
		{
			double x = -3;
			int n = 3;
			double expected = 40;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		TEST_METHOD(calculate_xMinus0_5n3_5returned) // fractional x
		{
			double x = -0.5;
			int n = 3;
			double expected = 5;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// Second expression (x >= 0): y = sum prod (i+j)/(2(1+x)^2)
		TEST_METHOD(calculate_x1n5_1_4766returned) // usual value
		{
			double x = 1;
			int n = 5;
			double expected = 1.4766;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		TEST_METHOD(calculate_x0_5n3_1_9753returned) // fractional x
		{
			double x = 0.5;
			int n = 3;
			double expected = 1.9753;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// Border between the two expressions (x = 0)
		TEST_METHOD(calculate_xMinus0_001n3_1_007returned) // x just below 0 uses the first expression
		{
			double x = -0.001;
			int n = 3;
			double expected = 1.007;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		TEST_METHOD(calculate_x0n3_10returned) // x = 0 uses the second expression
		{
			double x = 0;
			int n = 3;
			double expected = 10;

			double actual = calculate(x, n);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// Wrong n: the function must throw an exception
		TEST_METHOD(calculate_n2_exceptionThrown) // n = 2
		{
			double x = -2;
			int n = 2;

			Assert::ExpectException<invalid_argument>([&]() { calculate(x, n); });
		}
	};

	// Tests for the function checkValidInput(s): the line must be a number

	TEST_CLASS(checkValidInput_Tests)
	{
	public:
		// Correct numbers: the function returns the number 
		TEST_METHOD(checkValidInput_minus3_minus3returned) // whole negative number
		{
			string s = "-3";
			double expected = -3;

			double actual = checkValidInput(s);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(checkValidInput_1dot5_1_5returned) // decimal number with a dot
		{
			string s = "1.5";
			double expected = 1.5;

			double actual = checkValidInput(s);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(checkValidInput_1comma5_1_5returned) // decimal number with a comma (1,5 -> 1.5)
		{
			string s = "1,5";
			double expected = 1.5;

			double actual = checkValidInput(s);

			Assert::AreEqual(expected, actual);
		}

		// Wrong input: the function must throw an exception 
		TEST_METHOD(checkValidInput_1f_exceptionThrown) // letter after the number
		{
			string s = "1f";

			Assert::ExpectException<invalid_argument>([&]() { checkValidInput(s); });
		}

		TEST_METHOD(checkValidInput_abc_exceptionThrown) // only letters, no number
		{
			string s = "abc";

			Assert::ExpectException<invalid_argument>([&]() { checkValidInput(s); });
		}

		TEST_METHOD(checkValidInput_twoDots_exceptionThrown) // two decimal points
		{
			string s = "1.5.2";

			Assert::ExpectException<invalid_argument>([&]() { checkValidInput(s); });
		}

		TEST_METHOD(checkValidInput_emptyLine_exceptionThrown) // empty line (only Enter was pressed)
		{
			string s = "";

			Assert::ExpectException<invalid_argument>([&]() { checkValidInput(s); });
		}
	};

	// Tests for the functions that check a, b, h and n
	TEST_CLASS(checkValidParams_Tests)
	{
	public:
		// Range a, b: a must be less than or equal to b 
		TEST_METHOD(checkValidRange_aMinus2b2_noException) // correct range a < b
		{
			double a = -2;
			double b = 2;

			checkValidRange(a, b);    // the test fails if an exception is thrown
		}

		TEST_METHOD(checkValidRange_aEqualsB_noException) // a = b is allowed (border value, calculation at one point)
		{
			double a = 2;
			double b = 2;

			checkValidRange(a, b);    // the test fails if an exception is thrown
		}

		TEST_METHOD(checkValidRange_a5b2_exceptionThrown) // a > b is not allowed
		{
			double a = 5;
			double b = 2;

			Assert::ExpectException<invalid_argument>([&]() { checkValidRange(a, b); });
		}

		// Step h: h must be greater than 0 
		TEST_METHOD(checkValidStep_0_1_noException) // correct step
		{
			double h = 0.1;

			checkValidStep(h);    // the test fails if an exception is thrown
		}

		TEST_METHOD(checkValidStep_0_exceptionThrown) // h = 0 is not allowed (border value)
		{
			double h = 0;

			Assert::ExpectException<invalid_argument>([&]() { checkValidStep(h); });
		}

		TEST_METHOD(checkValidStep_minus1_exceptionThrown) // negative step is not allowed
		{
			double h = -1;

			Assert::ExpectException<invalid_argument>([&]() { checkValidStep(h); });
		}

		// n: n must be an integer and n > 2 
		TEST_METHOD(checkValidN_3_3returned) // smallest allowed n (border value)
		{
			double n = 3;
			int expected = 3;

			int actual = checkValidN(n);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(checkValidN_2_exceptionThrown) // n = 2 is not allowed (border value)
		{
			double n = 2;

			Assert::ExpectException<invalid_argument>([&]() { checkValidN(n); });
		}

		TEST_METHOD(checkValidN_4_6_exceptionThrown) // n must be an integer
		{
			double n = 4.6;

			Assert::ExpectException<invalid_argument>([&]() { checkValidN(n); });
		}
	};

	// Tests for the function checkMenuOption(s): only 1, 2, 3 or 4
	TEST_CLASS(checkMenuOption_Tests)
	{
	public:
		// Correct menu options (borders of the range 1-4) 
		TEST_METHOD(checkMenuOption_1_1returned) // first option
		{
			string s = "1";
			int expected = 1;

			int actual = checkMenuOption(s);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(checkMenuOption_4_4returned) // last option
		{
			string s = "4";
			int expected = 4;

			int actual = checkMenuOption(s);

			Assert::AreEqual(expected, actual);
		}

		// Wrong menu options: the function must throw an exception
		TEST_METHOD(checkMenuOption_0_exceptionThrown) // number less than 1
		{
			string s = "0";

			Assert::ExpectException<invalid_argument>([&]() { checkMenuOption(s); });
		}

		TEST_METHOD(checkMenuOption_5_exceptionThrown) // number greater than 4
		{
			string s = "5";

			Assert::ExpectException<invalid_argument>([&]() { checkMenuOption(s); });
		}

		TEST_METHOD(checkMenuOption_1_5_exceptionThrown) // decimal number
		{
			string s = "1.5";

			Assert::ExpectException<invalid_argument>([&]() { checkMenuOption(s); });
		}

		TEST_METHOD(checkMenuOption_abc_exceptionThrown) // letters instead of a number
		{
			string s = "abc";

			Assert::ExpectException<invalid_argument>([&]() { checkMenuOption(s); });
		}

		TEST_METHOD(checkMenuOption_emptyLine_exceptionThrown) // empty line (only Enter was pressed)
		{
			string s = "";

			Assert::ExpectException<invalid_argument>([&]() { checkMenuOption(s); });
		}
	};

	// Tests for the function countPoints(a, b, h)
	TEST_CLASS(countPoints_Tests)
	{
	public:
		// Number of points in the range 
		TEST_METHOD(countPoints_aMinus2b2h1_5returned) // usual range: x = -2, -1, 0, 1, 2
		{
			double a = -2;
			double b = 2;
			double h = 1;
			int expected = 5;

			int actual = countPoints(a, b, h);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(countPoints_aEqualsB_1returned) // a = b: calculation at one point
		{
			double a = -2;
			double b = -2;
			double h = 1;
			int expected = 1;

			int actual = countPoints(a, b, h);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(countPoints_a0b0_3h0_1_4returned) // b is not lost because of rounding errors (0.3 / 0.1 = 2.999...)
		{
			double a = 0;
			double b = 0.3;
			double h = 0.1;
			int expected = 4;

			int actual = countPoints(a, b, h);

			Assert::AreEqual(expected, actual);
		}

		TEST_METHOD(countPoints_a0b1h0_3_4returned) // b is not reached: x = 0, 0.3, 0.6, 0.9
		{
			double a = 0;
			double b = 1;
			double h = 0.3;
			int expected = 4;

			int actual = countPoints(a, b, h);

			Assert::AreEqual(expected, actual);
		}

		// Wrong range or step: the function must throw an exception
		TEST_METHOD(countPoints_aGreaterThanB_exceptionThrown) // a > b
		{
			double a = 5;
			double b = 2;
			double h = 1;

			Assert::ExpectException<invalid_argument>([&]() { countPoints(a, b, h); });
		}

		TEST_METHOD(countPoints_h0_exceptionThrown) // h = 0
		{
			double a = 0;
			double b = 1;
			double h = 0;

			Assert::ExpectException<invalid_argument>([&]() { countPoints(a, b, h); });
		}
	};
}