#pragma once
#include <string>
#include "file.h"
#include "exceptions.h"

template <typename T>
class BinaryFile : public File
{
	void open_mode(std::ios::openmode extra)
	{
		if (file_stream.is_open())
			file_stream.close();
		file_stream.open(file_name, std::ios::in | std::ios::out | std::ios::binary | extra);
	}
public:
	BinaryFile(const char* name) : File(name)
	{
		strcat_s(file_name, FILE_NAME_SIZE, ".bin");    
		open_mode(std::ios::openmode(0));                
		if (!file_stream)                             
		{
			open_mode(std::ios::trunc);
			if (!file_stream)
				throw FileOpenException(file_name);
		}
	}
	~BinaryFile()
	{
		if (file_stream.is_open())
			file_stream.close();
	}

	void Remote()
	{
		file_stream.clear();
		file_stream.seekg(0, std::ios::beg);
		file_stream.seekp(0, std::ios::beg);
	}
	void Clear_file()
	{
		open_mode(std::ios::trunc);
		if (!file_stream)
			throw FileOpenException(file_name);
	}
	void Write_record_in_file(T& obj)
	{
		file_stream << obj;
		if (!file_stream)
			throw FileException(std::string("Ошибка записи в файл ") + file_name, 13);
	}
	void Read_record_in_file(T& obj)
	{
		file_stream >> obj;
	}
	bool R_end_file()
	{
		file_stream.peek();
		return file_stream.eof();
	}
};