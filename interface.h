#pragma once
#include "stack.h"
#include "textfile.h"
#include "binaryfile.h"

template <typename T>
class Interface
{
	Stack<T> st;
	BinaryFile<T> bin;
	TextFile<T> txt;

public:
	Interface(const char* base);
	void load(int mode);    // 2 - текст, 3 - бинарный
	void save(int mode);
	void run();
};

#include "interface.cpp"