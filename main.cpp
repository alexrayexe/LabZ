#include <iostream>
#include <Windows.h>
#include "dump.h"
#include "bus.h"
#include "trolley.h"
#include "funcs.h"
#include "interface.h"

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try
    {
        Interface<Dump>    dumps("dumps");
        Interface<Bus>     buses("buses");
        Interface<Trolley> trolleys("trolleys");

        cout << "Откуда загрузить данные?\n"
            "1 - начать с пустых стеков\n"
            "2 - из текстовых файлов\n"
            "3 - из бинарных файлов\n";
        int src = input_int(cin, 1, 3);
        if (src != 1)
        {
            dumps.load(src);
            buses.load(src);
            trolleys.load(src);
        }

        int type = -1;
        while (type != 0)
        {
            cout << "\n=== Выберите стек ===\n"
                "1 - Самосвалы\n"
                "2 - Автобусы\n"
                "3 - Троллейбусы\n"
                "0 - Выход\n";
            type = input_int(cin, 0, 3);
            switch (type)
            {
            case 1: cout << "\n--- Самосвалы ---\n";   dumps.run();    break;
            case 2: cout << "\n--- Автобусы ---\n";    buses.run();    break;
            case 3: cout << "\n--- Троллейбусы ---\n"; trolleys.run(); break;
            }
        }

        cout << "\nКуда сохранить данные?\n"
            "0 - не сохранять\n"
            "2 - в текстовые файлы\n"
            "3 - в бинарные файлы\n";
        int dst = input_int(cin, 0, 3);
        if (dst != 0)
        {
            dumps.save(dst);
            buses.save(dst);
            trolleys.save(dst);
        }
    }
    catch (const AppException& e)
    {
        cout << "Критическая ошибка " << e.get_code() << ": " << e.what() << endl;
    }

    cout << "Выход из программы" << endl;
    return 0;
}