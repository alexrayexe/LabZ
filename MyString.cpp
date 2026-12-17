#include "MyString.h"

void MyString::insert(char ch, int pos)
{
	if (pos < 0 || pos > len)
		return;
	char* new_str = new char[len + 2];
	for (int i = 0; i < pos; i++)
		new_str[i] = data[i];
	new_str[pos] = ch;
	for (int i = pos; i < len; i++)
		new_str[i + 1] = data[i];
	new_str[len + 1] = '\0';
	delete[] data;
	data = new_str;
	len++;
}

MyString operator + (const char* left, const MyString& right)
{
	return MyString(left) + right;
}
MyString MyString::operator + (const MyString& right)
{
	MyString new_str;
	new_str.len = len + right.len;
	new_str.data = new char[new_str.len + 1];

	strcpy_s(new_str.data, new_str.len + 1, data);
	strcat_s(new_str.data, new_str.len + 1, right.data);

	return new_str;
}
MyString MyString::operator + (const char* right)
{
	return *this + MyString(right);
}
MyString MyString::operator - (const MyString& right)
{
	MyString res(*this);
	char* pos = strstr(res.data, right.data);
	if (pos) {
		char* after = pos + strlen(right.data);
		while (*after != '\0')
		{
			*pos = *after;
			pos++;
			after++;
		}
		*pos = '\0';
	}
	res.len = static_cast<int>(strlen(res.data));
	return res;
}
MyString& MyString::operator = (const MyString& right)
{
	if (this != &right) {
		delete[] data;
		len = right.len;
		data = new char[len + 1];
		strcpy_s(data, len + 1, right.data);
	}
	return *this;
}
MyString& MyString::operator = (const char* right)
{
	delete[] data;
	len = static_cast<int>(strlen(right));
	data = new char[len + 1];
	strcpy_s(data, len + 1, right);
	return *this;
}
MyString& MyString::operator += (const MyString& right)
{
	*this = *this + right;
	return *this;
}
MyString& MyString::operator ++ ()
{
	if (data == nullptr)
		return *this;

	for (int i = 0; i < len; ++i)
		data[i]++;

	return *this;
}

MyString MyString::operator ++ (int)
{
	MyString temp(*this);
	++(*this);
	return temp;
}
MyString& MyString::operator--()
{
	if (data == nullptr)
		return *this;

	for (int i = 0; i < len; ++i)
		--data[i];

	return *this;
}
MyString MyString::operator -- (int)
{
	MyString temp(*this);
	--(*this);
	return temp;
}
bool MyString::operator <= (const MyString& str)
{
	return strcmp(this->data, str.data) <= 0;
}
bool MyString::operator < (const MyString& str)
{
	return strcmp(this->data, str.data) < 0;
}
bool MyString::operator >= (const MyString& str)
{
	return strcmp(this->data, str.data) >= 0;
}
bool MyString::operator > (const MyString& str)
{
	return strcmp(this->data, str.data) > 0;
}
bool MyString::operator == (const MyString& str)
{
	return strcmp(this->data, str.data) == 0;
}
bool MyString::operator != (const MyString& str)
{
	return strcmp(this->data, str.data) != 0;
}
char& MyString::operator [] (int index)
{
	return data[index];
}
char MyString::operator [] (int index) const
{
	return data[index];
}
MyString MyString::operator()(int start, int end)
{
	if (start <0 || start > end || end >= len)
		return MyString("");
	MyString ret_str;
	ret_str.len = end - start + 1;
	ret_str.data = new char[ret_str.len + 1];
	for (int i = start, j = 0; i <= end; i++, j++)
		ret_str.data[j] = data[i];
	ret_str.data[ret_str.len] = '\0';
	return ret_str;
}
istream& operator >> (istream& is, MyString& str)
{
	char buffer[SIZE_BUFFER];
	is.getline(buffer, SIZE_BUFFER);
	delete[] str.data;
	str.len = static_cast<int>(strlen(buffer));
	str.data = new char[str.len + 1];
	strcpy_s(str.data, str.len + 1, buffer);
	return is;
}
ostream& operator << (ostream& os, const MyString& str)
{
	os << str.data;
	return os;
}
void MyString::write_text(std::ostream& out) const
{
	out << (data ? data : "") << '\n';
}

void MyString::read_text(std::istream& in)
{
	std::string s;
	if (!std::getline(in, s))
		throw FileFormatException("Неожиданный конец файла");
	*this = s.c_str();
}

void MyString::write_bin(std::ostream& out) const
{
	out.write(reinterpret_cast<const char*>(&len), sizeof(int));
	if (len > 0)
		out.write(data, len);
}

void MyString::read_bin(std::istream& in)
{
	int l = 0;
	in.read(reinterpret_cast<char*>(&l), sizeof(int));
	if (!in || l < 0 || l > 1000)
		throw FileFormatException("Повреждён бинарный файл (длина строки)");
	char* nd = new char[l + 1];
	if (l > 0)
		in.read(nd, l);
	nd[l] = '\0';
	if (!in)
	{
		delete[] nd;
		throw FileFormatException("Неожиданный конец бинарного файла");
	}
	delete[] data;
	data = nd;
	len = l;
}
