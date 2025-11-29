//
// Created By CNL
// 29th Nov. 2025
// 

#include <string>
#include <windows.h>
#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <ctime>

namespace EcI
{
	std::ofstream writeLog;
	class __init_t
	{
	public:
		__init_t()
		{
			writeLog.open("EcI.log");
			//writeLog << "Success";
		}
	};
	inline __init_t Init;
	static std::string ToBin(const int k)
	{
		std::string result;
		for (int i = 1; i <= 8; i++)
		{
			result.push_back(((k >> (8 - i)) & 1) + '0');
		}
		return result;
	}
	static const int ToInt(const std::string k)
	{
		int result(0);
		for (const char& it : k)
		{
			result <<= 1;
			result += it - '0';
		}
		return result;
	}
	//bool Format(std::string& k)
	//{
	//	std::string Result;
	//	bool Flag = 0;
	//	for (auto it : k)
	//	{
	//		if (it != '/')
	//		{
	//			if (Flag == 1)
	//			{
	//				return 1; // error

	//			}
	//			Result.push_back(Flag);
	//		}
	//		else
	//		{
	//			if (Flag == 1)
	//			{
	//				Result.push_back('/');
	//			}
	//			Flag = !Flag;
	//		}
	//	}
	//	return Flag;
	//}
	static bool CompareStrIgoreCase(std::string a, std::string b)
	{
		if (a.size() != b.size())
		{
			return 0;
		}
		for (size_t i = 0; i <= a.size(); i++)
		{
			if (tolower(a[i]) != tolower(b[i]))
			{
				return 0;
			}
		}
		return 1;
	}
	static std::string C_RemoveSpace(std::string Str)
	{
		int beginPos(0), endPos(Str.size() - 1);
		for (int i = 0; i < Str.size(); i++)
		{
			if (Str[i] != ' ')
			{
				beginPos = i;
				break;
			}
		}
		for (int i = Str.size() - 1; i >= 0; i--)
		{
			if (Str[i] != ' ')
			{
				endPos = i;
				break;
			}
		}
		return Str.substr(beginPos, endPos - beginPos + 1);
	}
	static void RemoveSpace(std::string& Str)
	{
		std::string Result;
		for (auto it : Str)
		{
			if (it != ' ')
			{
				Result.push_back(it);
			}
		}
		Str = Result;
	}
	/*void PrintTime()
	{
		auto now = std::chrono::system_clock::now();
		std::time_t current_time = std::chrono::system_clock::to_time_t(now);
		std::tm local_time;
		localtime_s(&local_time, &current_time);

		std::cout << "["
			<< std::setw(4) << std::setfill('0') << (local_time.tm_year + 1900) << "-"
			<< std::setw(2) << (local_time.tm_mon + 1) << "-"
			<< std::setw(2) << local_time.tm_mday << " "
			<< std::setw(2) << local_time.tm_hour << ":"
			<< std::setw(2) << local_time.tm_min << ":"
			<< std::setw(2) << local_time.tm_sec << "]";
	}*/
	static void EcI_ToBin(std::string Str)
	{
		/*bool exitCode = Format(Str);
		if (exitCode)
		{
			std::cerr << "Format Error!" << std::endl;
			return;
		}*/
		//PrintTime();
		for (auto it : Str)
		{
			std::cout << ToBin(it) << ' ';
		}
		std::cout << std::endl;
	}
	static void EcI_ToStr(std::string Bin)
	{
		RemoveSpace(Bin);
		if (Bin.size() & 7) // 等同于 Bin.size() % 8 != 0
		{
			std::cerr << "Size Error!\n";
			return;
		}
		for (int i = 0; i < Bin.size(); i += 8)
		{
			putchar(ToInt(Bin.substr(i, 8)));
		}
		std::cout << std::endl;
	}
	static void ShowHelp()
	{
		std::cout << R"(Commands:
  trs    [string] 转换)
  mode   切换模式
  exit   退出
  help   显示帮助
  about  关于 EcI

)";
	}
	static void ShowAbout()
	{
		std::cout << R"(About EcI
  Version: Re 6.0
  Author: CNL(https://space.bilibili.com/3546767803026063/)
          Mrdm(https://space.bilibili.com/701081938/)
  This is a project I did with my classmates when I first started learning programming. I have now refactored it. 
  It's very simple: converting between strings and binary.

)";
	}
	int EcIShell()
	{
		bool Mode = 0;
		// 0: toBin
		// 1: toInt
		while (true)
		{
			HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
			//SetConsoleTextAttribute(hConsole, 10); // 3: 浅绿色
			std::cout << (Mode ? "EcI:ToStr>>  " : "EcI:ToBin>> ");
			//SetConsoleTextAttribute(hConsole, 7); // 7: 亮灰色
			std::string Command;
			SetConsoleTextAttribute(hConsole, 14);
			getline(std::cin, Command);
			SetConsoleTextAttribute(hConsole, 7);
			Command = C_RemoveSpace(Command);
			//if (Command == "exit")
			if (Command.empty())
			{
				std::cout << std::endl << std::endl;
				continue;
			}
			else if (CompareStrIgoreCase(Command, "exit"))
			{
				return 0;
			}
			else if (CompareStrIgoreCase(Command, "mode"))
			{
				Mode = !Mode;
				continue;
			}
			else if (CompareStrIgoreCase(Command, "help"))
			{
				ShowHelp();
				continue;
			}
			else if (CompareStrIgoreCase(Command, "about"))
			{
				ShowAbout();
				continue;
			}
			//std::cout << Command.substr(0, 4) << " E\n";
			//std::cout << Command.size() << '\n';
			//std::string s = Command.substr(0, 4);
			//std::cout << '(' << s << ')' << '\n';
			else if (CompareStrIgoreCase(Command.substr(0, 4), "trs "))
			{
				if (Mode == 0)
				{
					HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
					SetConsoleTextAttribute(hConsole, 14);
					EcI_ToBin(Command.substr(4));
					SetConsoleTextAttribute(hConsole, 7);
				}
				else
				{
					EcI_ToStr(Command.substr(4));
				}
			}
			else if (CompareStrIgoreCase(Command, "trs"))
			{
				HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
				SetConsoleTextAttribute(hConsole, 4); // 4: 红色
				std::cerr << "Input String is Empty." << std::endl;
				SetConsoleTextAttribute(hConsole, 7); // 7: 亮灰色
			}
			else
			{
				HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
				SetConsoleTextAttribute(hConsole, 4); // 4: 红色
				std::cerr << "Unknown Command: " << Command << std::endl;
				SetConsoleTextAttribute(hConsole, 7); // 7: 亮灰色
			}
			std::cout << std::endl;
		}
		// Hello World!
		// 01001000 01100101 01101100 01101100 01101111 00100000 01010111 01101111 01110010 01101100 01100100 00100001
		return 0;
	}

	static void PrintTitle()
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hConsole, 11); // 11: 青色
		std::cout << "EcI(Re) [Version: Re:6.0]" << std::endl;
		SetConsoleTextAttribute(hConsole, 7); // 7: 亮灰色
		std::cout << "made by CNL & MRDM" << std::endl;
		std::cout << std::endl;
	}
}

