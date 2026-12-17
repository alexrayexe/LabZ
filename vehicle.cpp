#include "vehicle.h"

Vehicle::Vehicle()
{
    model = "Unknown";
    vehicle_number = "Unknown";
}

Vehicle::Vehicle(const char* modl, const char* veh_num, int year)
{
    model = modl;
    vehicle_number = veh_num;
    year_release = year;
}
Vehicle::Vehicle(const Vehicle& other)
{
    model = other.model;
    vehicle_number = other.vehicle_number;
    year_release = other.year_release;
}

MyString Vehicle::get_model() { return model; }
MyString Vehicle::get_vehicle_number() { return vehicle_number; }
int Vehicle::get_year_release() { return year_release; }

void Vehicle::set_model(const MyString& modl) { model = modl; }
void Vehicle::set_vehicle_number(const MyString& num) { vehicle_number = num; }
void Vehicle::set_year_release(int year) { year_release = year; }

bool Vehicle::matches(const MyString& num, const MyString& mdl, int yr)
{
    bool find = true;
    if (num.getLen() > 0)
        find = find && vehicle_number == num;
    if (mdl.getLen() > 0)
        find = find && model == mdl;
    if (yr != 0)
        find = find && yr == year_release;
    return find;
}

void Vehicle::print_table()
{
    cout << "|"
        << setw(LEN_MODEL) << left << "Марка" << "|"
        << setw(LEN_NUMBER + 3) << left << "Госномер" << "|"
        << setw(6) << left << "Год" << "|";
}
ostream& operator<<(ostream& os, const Vehicle& veh)
{
    os << "|"
        << setw(LEN_MODEL) << left << veh.model
        << "|"
        << setw(LEN_NUMBER + 3) << left << veh.vehicle_number
        << "|"
        << setw(6) << veh.year_release
        << "|";
    return os;
}
istream& operator>>(istream& is, Vehicle& veh)
{
    cout << "Марка: ";
    veh.model = input_word(is, LEN_MODEL);
    cout << "Госномер: ";
    veh.vehicle_number = input_veh_num(is);
    cout << "Год выпуска: ";
    veh.year_release = input_int(is, MIN_YEAR, MAX_YEAR);
    return is;
}
std::ofstream& operator<<(std::ofstream& out, const Vehicle& v)
{
    v.model.write_text(out);
    v.vehicle_number.write_text(out);
    out << v.year_release << '\n';
    return out;
}
std::ifstream& operator>>(std::ifstream& in, Vehicle& v)
{
    v.model.read_text(in);
    v.vehicle_number.read_text(in);
    v.year_release = read_int_text(in);
    return in;
}
std::fstream& operator<<(std::fstream& out, const Vehicle& v)
{
    v.model.write_bin(out);
    v.vehicle_number.write_bin(out);
    write_int_bin(out, v.year_release);
    return out;
}
std::fstream& operator>>(std::fstream& in, Vehicle& v)
{
    v.model.read_bin(in);
    v.vehicle_number.read_bin(in);
    v.year_release = read_int_bin(in);
    return in;
}