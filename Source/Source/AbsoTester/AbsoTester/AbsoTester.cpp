/**
* 
* @brief	Tester application to test things or a quick application to do things.
* @authors	SimpleFlyff
*/

#include <iostream>
#include <fstream>



// Start

enum WndCtrlType 
{
	
};


// make 50 of each type and print.
void PrintResdataDefs()
{
	if (std::ofstream ofs("defs.h", std::ios::out | std::ios::binary); ofs.is_open())
	{
		char buff[64] {};
		unsigned long startNum = 0;
		for (int i = 0; i < 200; ++i)
		{
			sprintf_s(buff, _countof(buff), "#define WIDC_KIA%03d %d", i, 1500 + startNum++);
			ofs << buff << '\n';
		}
		ofs.close();
	}
}



int main()
{
	PrintResdataDefs();
	std::cout << "printed" << std::endl;
	std::cin.get();

}
