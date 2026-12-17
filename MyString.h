#pragma once
#include <string>
#include <iostream>
#include "exceptions.h"

#define SIZE_BUFFER 81

using namespace std;

class MyString
{
	char* data = nullptr;
	int len = 0;

public:
	MyString() : data{ nullptr }, len(0)
	{
	}
	MyString(const char* str)
	{
		len = static_cast<int>(strlen(str));
		data = new char[len + 1];
		strcpy_s(data, len + 1, str);
	}
	MyString(int lenght)
	{
		len = lenght;
		data = new char[len + 1];
		data[0] = '\0';
	}
	MyString(const MyString& other)
	{
		len = other.len;
		if (len != 0) {
			data = new char[len + 1];
			strcpy_s(data, len + 1, other.data);
		}
		else
			data = nullptr;

	}
	~MyString()
	{
		delete[] data;
	}
	int getLen() const { return len; }

	void insert(char ch, int pos);

	friend MyString operator + (const char* left, const MyString& right);
	MyString operator + (const MyString& right);
	MyString operator + (const char* right);
	MyString operator - (const MyString& right);
	MyString& operator = (const MyString& right);
	MyString& operator = (const char* right);
	MyString& operator += (const MyString& right);
	MyString& operator ++ ();
	MyString operator ++ (int);
	MyString& operator -- ();
	MyString operator -- (int);
	bool operator <= (const MyString& str);
	bool operator >= (const MyString& str);
	bool operator <  (const MyString& str);
	bool operator >  (const MyString& str);
	bool operator == (const MyString& str);
	bool operator != (const MyString& str);
	char& operator [] (int index);
	char operator [] (int index) const;
	MyString operator()(int start, int end);
	friend istream& operator >> (istream& is, MyString& str);
	friend ostream& operator << (ostream& os, const MyString& str);
	void write_text(std::ostream& out) const;
	void read_text(std::istream& in);
	void write_bin(std::ostream& out) const;
	void read_bin(std::istream& in);
};