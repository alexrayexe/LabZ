#pragma once
#include <string>
#include "file.h"
#include "exceptions.h"

template <typename T>
class TextFile : public File
{
public:
	TextFile(const char* name) : File(name)
	{
		strcat_s(file_name, FILE_NAME_SIZE, ".txt");     // dumps -> dumps.txt
	}
	~TextFile()
	{
		if (file_i.is_open()) file_i.close();
		if (file_o.is_open()) file_o.close();
	}

	void Open_file_in()
	{
		if (file_i.is_open()) file_i.close();
		file_i.open(file_name, std::ios::in);
		if (!file_i)
			throw FileOpenException(file_name);
	}
	void Open_file_out()                                 // файл очищается
	{
		if (file_o.is_open()) file_o.close();
		file_o.open(file_name, std::ios::out | std::ios::trunc);
		if (!file_o)
			throw FileOpenException(file_name);
	}
	void Close_out()
	{
		if (file_o.is_open()) file_o.close();
	}
	void Write_record_in_file_text(T& obj)
	{
		file_o << obj;
		if (!file_o)
			throw FileException(std::string("Ошибка записи в файл ") + file_name, 13);
	}
	void Read_record_in_file_text(T& obj)
	{
		file_i >> obj;
	}
	bool R_end_file()
	{
		file_i.peek();
		return file_i.eof();
	}
};