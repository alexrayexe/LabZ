#pragma once
#include <iostream>

class AppException : public std::runtime_error
{
	int code_error;
public:
	explicit AppException(const std::string& msg, int code_er = 0) : std::runtime_error(msg), code_error(code_er) {}
	int get_code() const { return code_error; }
};
class FileException : public AppException
{
public:
	explicit FileException(const std::string& msg, int code_er = 10) : AppException(msg, code_er) {}
};
class FileOpenException : public FileException
{
public:
	explicit FileOpenException(const std::string& file)
		: FileException("Не удалось открыть файл: " + file, 11) {
	}
};
class FileFormatException : public FileException
{
public:
	explicit FileFormatException(const std::string& msg)
		: FileException(msg, 12) {
	}
};
class InputException : public AppException
{
public:
	explicit InputException(const std::string& msg, int code_er = 20) : AppException(msg, code_er) {}
};
class RangeException : public InputException
{
public:
	explicit RangeException(const std::string& msg) : InputException(msg, 21) {}
};
class ExtraCharException : public InputException
{
public:
	explicit ExtraCharException(const std::string& msg) : InputException(msg, 22) {}
};
class InputFormatException : public InputException
{
public:
	explicit InputFormatException(const std::string& msg) : InputException(msg, 23) {}
};