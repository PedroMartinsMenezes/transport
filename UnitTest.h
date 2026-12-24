#pragma once
#include <string>

#ifndef UnitTest_H
#define UnitTest_H


class UnitTest
{
public:
	static void RunTest(std::string test);
	static void Test();
	static void Test1();
	static void Test_Thread();
	static void Test_Scatter2DIso();
	static void Test_Scatter2DAniso_ToG0_FromG0();
	static void Test_Scatter2DAniso_ToG1_FromOthers();
};

#endif