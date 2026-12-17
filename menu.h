#pragma once
#include "stack.h"
#include "textfile.h"
#include "binaryfile.h"
#include "exceptions.h"

template<typename T>
void add_vehicle(Stack<T>& st)
{
    T new_car;
    cout << "Добавление нового транспортного средства:" << endl;
    cin >> new_car;
    st.push(new_car);
}
template<typename T>
void find_vehicle(Stack<T>& st)
{
    if (st.get_size() == 0)
    {
        cout << "Стек пуст!" << endl;
        return;
    }
    MyString num = "", model = "";
    int year = 0;
    int choice = 4;
    while (choice != 0)
    {
        cout << "1) Госномер транспортного средства";
        if (num != "")
            cout << "(отмена)";
        cout << endl << "2) Марка транспортного средства";
        if (model != "")
            cout << "(отмена)";
        cout << endl << "3) Год выпуска";
        if (year != 0)
            cout << "(отмена)";
        cout << endl << "0) Применить фильтр" << endl;
        cout << "Выберите параметр для поиска:" << endl;
        choice = input_int(cin, 0, 3);
        switch (choice)
        {
        case 1:
            if (num != "")
            {
                cout << "Фильтр \"Госномер\" отменён" << endl;
                num = "";
            }
            else
            {
                cout << "Введите госномер транспортного средства:" << endl;
                num = input_veh_num(cin);
            }
            break;
        case 2:
            if (model != "")
            {
                cout << "Фильтр \"Марка\" отменён" << endl;
                model = "";
            }
            else
            {
                cout << "Введите марку транспортного средства:" << endl;
                model = input_word(cin, LEN_MODEL);
            }
            break;
        case 3:
            if (year != 0)
            {
                cout << "Фильтр \"Год выпуска\" отменён" << endl;
                year = 0;
            }
            else
            {
                cout << "Введите год выпуска" << endl;
                year = input_int(cin, MIN_YEAR, MAX_YEAR);
            }
            break;
        case 0:
            cout << "Фильтр применён" << endl;
            break;
        }
    }
    bool found = false;
    for (int i = st.get_size(); i >= 1; i--)
    {
        T* cur = st.find(i);
        if (cur->matches(num, model, year))
        {
            if (!found)
                cur->print_table();
            cout << *cur << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Ничего не найдено!" << endl;
}
template<typename T>
void delete_vehicle(Stack<T>& st)
{
    if (st.get_size() == 0)
    {
        cout << "Стек пуст!" << endl;
        return;
    }
    cout << "Введите госномер удаляемого транспортного средства:" << endl;
    MyString num;
    cin >> num;
    bool found = false;
    for (int i = st.get_size(); i >= 1; i--)
    {
        if (st.find(i)->get_vehicle_number() == num)
        {
            cout << "Транспортное средство с номером " << num << " удалено" << endl;
            st.pop(i);
            found = true;
        }
    }
    if (!found)
        cout << "Не найдено транспорта с таким госномером!" << endl;
}
template <typename T>
void save_bin(Stack<T>& st, BinaryFile<T>& f)
{
    try
    {
        f.Clear_file();
        for (int i = 1; i <= st.get_size(); i++)
            f.Write_record_in_file(*st.find(i));
        f.Remote();
        cout << "Сохранено записей: " << st.get_size() << endl;
    }
    catch (const FileException& e) { cout << e.what() << endl; }
}

template <typename T>
void load_bin(Stack<T>& st, BinaryFile<T>& f)
{
    try
    {
        Stack<T> tmp;
        T obj;
        f.Remote();
        while (!f.R_end_file())
        {
            f.Read_record_in_file(obj);
            tmp.push(obj);
        }
        st = tmp;
        cout << "Загружено записей: " << st.get_size() << endl;
    }
    catch (const FileException& e) { cout << e.what() << " (стек не изменён)" << endl; }
}

template <typename T>
void save_txt(Stack<T>& st, TextFile<T>& f)
{
    try
    {
        f.Open_file_out();
        for (int i = 1; i <= st.get_size(); i++)
            f.Write_record_in_file_text(*st.find(i));
        f.Close_out();
        cout << "Сохранено записей: " << st.get_size() << endl;
    }
    catch (const FileException& e) { cout << e.what() << endl; }
}

template <typename T>
void load_txt(Stack<T>& st, TextFile<T>& f)
{
    try
    {
        Stack<T> tmp;
        T obj;
        f.Open_file_in();
        while (!f.R_end_file())
        {
            f.Read_record_in_file_text(obj);
            tmp.push(obj);
        }
        st = tmp;
        cout << "Загружено записей: " << st.get_size() << endl;
    }
    catch (const FileException& e) { cout << e.what() << " (стек не изменён)" << endl; }
}