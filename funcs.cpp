#include "funcs.h"


#define LEN_NUM 9

int input_int(std::istream& in, int min, int max)
{
	bool correct_input = false;
	int num;
	while (!correct_input)
	{
		try
		{
			if (in >> num)
			{
				while (in.peek() == ' ' || in.peek() == '\t')
					in.get();
				if (in.peek() == '\n')
				{
					if (num >= min && num <= max)
						correct_input = true;
					else
						throw RangeException("Недопустимое значение числа.");
				}
				else
					throw ExtraCharException("Неверный ввод. Уберите лишние символы после числа.");
			}
			else
				throw InputException("Неверный ввод. Введите число.");
		}
		catch (const ExtraCharException& e)
		{
			std::cout << e.what() << std::endl;
		}
		catch (const RangeException& e)
		{
			std::cout << e.what() << "Введите число от " << min << " до " << max << std::endl;
		}
		catch (const InputException& e)
		{
			std::cout << e.what() << std::endl;
		}
		in.clear();
		in.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
	}
	return num;
}
MyString input_veh_num(std::istream& in)
{
	MyString str;
	bool correct_str = false;
	while (!correct_str)
	{
		try {
			in >> str;
			if (str.getLen() != LEN_NUM && str.getLen() != LEN_NUM - 1)
				throw InputException("Неверная длина номера! Повторите ввод:"); // 4556 AG-3
			for (int i = 0; i < 4; i++)											// 0123456789
			{
				if (str[i] < '0' || str[i] > '9')
					throw InputFormatException("Неверный ввод. ");
			}
			if (str[4] != ' ')
				str.insert(' ', 4);
			if (str[5] >= 'A' && str[5] <= 'Z' && str[6] >= 'A'
				&& str[6] <= 'Z' && str[7] == '-' && str[8] - '0' >= MIN_REGION && str[8] - '0' <= MAX_REGION)
				correct_str = true;
			else
				throw InputFormatException("Неверный ввод. ");
		}
		catch (const InputFormatException& e)
		{
			cout << e.what() << "Введите госномер типа: 1234 AF-5" << endl;
		}
		catch (const InputException& e)
		{
			cout << e.what() << endl;
		}
	}
	return str;
}
MyString input_word(std::istream& in, int max_len)
{
	bool correct_input = false;
	MyString str;
	bool rus, eng;
	while (!correct_input)
	{
		rus = false;
		eng = false;
		in >> str;
		try {
			if (str.getLen() == 0)
				throw InputException("Недопустимый ввод. Пустая строка.");
			if (str.getLen() > max_len)
				throw InputException("Недопустимый ввод. Слишком длинная строка.");
			for (int i = 0; i < str.getLen(); i++)
			{
				if ((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z'))
					eng = true;
				else
					if ((str[i] >= 'а' && str[i] <= 'я')
						|| (str[i] >= 'А' && str[i] <= 'Я') || str[i] == 'ё' || str[i] == 'Ё')
						rus = true;
					else
						if (str[i] == '-')
						{
							if (i == 0 || i == str.getLen() - 1)
								throw ExtraCharException("Недопустимый ввод. Дефис не может стоять в начале или в конце слова.");
							if (str[i - 1] == '-')
								throw ExtraCharException("Недопустимый ввод. Два дефиса подряд недопустимы.");
						}
						else
							throw ExtraCharException("Недопустимый ввод. Допустимы только буквы.");
				if (rus && eng)
					throw InputException("Недопустимый ввод. Слово не может содержать буквы разных языков.");
			}
			correct_input = true;
		}
		catch (const InputException& e)
		{
			std::cout << e.what() << " Повторите ввод:" << std::endl;
		}
	}
	return str;
}
int read_int_text(std::istream& in)
{
	std::string s;
	if (!std::getline(in, s))
		throw FileFormatException("Неожиданный конец файла");
	size_t pos = 0;
	int v = 0;
	try { v = std::stoi(s, &pos); }
	catch (...) { throw FileFormatException("В файле ожидалось число: " + s); }
	if (pos != s.size())
		throw FileFormatException("В файле ожидалось число: " + s);
	return v;
}

void write_int_bin(std::ostream& out, int v)
{
	out.write(reinterpret_cast<const char*>(&v), sizeof(int));
}

int read_int_bin(std::istream& in)
{
	int v = 0;
	in.read(reinterpret_cast<char*>(&v), sizeof(int));
	if (!in)
		throw FileFormatException("Неожиданный конец бинарного файла");
	return v;
}