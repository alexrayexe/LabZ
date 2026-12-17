#pragma once
#include <fstream>
#include <cstring>

#define FILE_NAME_SIZE 30

class File
{
protected:
	char file_name[FILE_NAME_SIZE];
	std::ifstream file_i;
	std::ofstream file_o;
	std::fstream file_stream;
public:
	File(const char* name)
	{
		strcpy_s(file_name, FILE_NAME_SIZE, name);
	}
};