#pragma once
#include "menu.h"
#include "funcs.h"
#include "interface.h"

template <typename T>
Interface<T>::Interface(const char* base) : bin(base), txt(base)
{
}

template <typename T>
void Interface<T>::load(int mode)
{
	if (mode == 2)
		load_txt(st, txt);
	else if (mode == 3)
		load_bin(st, bin);
}

template <typename T>
void Interface<T>::save(int mode)
{
	if (mode == 2)
		save_txt(st, txt);
	else if (mode == 3)
		save_bin(st, bin);
}

template <typename T>
void Interface<T>::run()
{
	int ch = -1;
	while (ch != 0)
	{
		cout << "\n1) Добавление\n"
			"2) Удаление\n"
			"3) Поиск по фильтру\n"
			"4) Вывод на экран\n"
			"5) Записать в текстовый файл\n"
			"6) Прочитать из текстового файла\n"
			"7) Записать в бинарный файл\n"
			"8) Прочитать из бинарного файла\n"
			"0) Назад\n";
		ch = input_int(cin, 0, 8);

		switch (ch)
		{
		case 1: add_vehicle(st);    break;
		case 2: delete_vehicle(st); break;
		case 3: find_vehicle(st);   break;
		case 4: cout << st;         break;
		case 5: save(2);            break;
		case 6: load(2);            break;
		case 7: save(3);            break;
		case 8: load(3);            break;
		}
	}
}