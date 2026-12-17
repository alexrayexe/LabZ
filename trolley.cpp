#include "trolley.h"

Trolley::Trolley(int voltg)
    : voltage(voltg) { }
Trolley::Trolley(const Trolley& other)
    : Passenger(other),
    voltage(other.voltage) { }

int Trolley::get_voltage() { return voltage; }
void Trolley::set_voltage(int vol) { voltage = vol; }

void Trolley::print_table()
{
    cout << "\t===ÒÐÎËËÅÉÁÓÑÛ===" << endl;
    Passenger::print_table();
    cout << setw(15) << left << "Íàïðÿæåíèå (Â)" << "|" << endl;
}
ostream& operator<<(ostream& os, const Trolley& t)
{
    os << static_cast<const Passenger&>(t)
        << setw(15) << left << t.voltage
        << "|";
    return os;
}

istream& operator>>(istream& is, Trolley& t)
{
    is >> static_cast<Passenger&>(t);
    cout << "Íàïðÿæåíèå (Â): ";
    t.voltage = input_int(is, MIN_VOLTAGE, MAX_VOLTAGE);
    return is;
}
std::ofstream& operator<<(std::ofstream& out, const Trolley& t)
{
    out << static_cast<const Passenger&>(t);
    out << t.voltage << '\n';
    return out;
}
std::ifstream& operator>>(std::ifstream& in, Trolley& t)
{
    in >> static_cast<Passenger&>(t);
    t.voltage = read_int_text(in);
    return in;
}
std::fstream& operator<<(std::fstream& out, const Trolley& t)
{
    out << static_cast<const Passenger&>(t);
    write_int_bin(out, t.voltage);
    return out;
}
std::fstream& operator>>(std::fstream& in, Trolley& t)
{
    in >> static_cast<Passenger&>(t);
    t.voltage = read_int_bin(in);
    return in;
}