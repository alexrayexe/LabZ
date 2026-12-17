#include "bus.h"

Bus::Bus(bool lw_flr, bool condit)
    : low_floor(lw_flr), conditioner(condit) { }
Bus::Bus(const Bus& other)
    : Passenger(other),
    low_floor(other.low_floor),
    conditioner(other.conditioner) { }

bool Bus::get_low_floor() { return low_floor; }
bool Bus::get_condenser() { return conditioner; }

void Bus::set_low_floor(bool low_fl) { low_floor = low_fl; }
void Bus::set_condenser(bool con) { conditioner = con; }

void Bus::print_table()
{
    cout << "\t===АВТОБУСЫ===" << endl;
    Passenger::print_table();
    cout << setw(12) << left << "Низкопольный" << "|"
        << setw(12) << left << "Кондиционер" << "|" << endl;
}
ostream& operator<<(ostream& os, const Bus& b)
{
    os << static_cast<const Passenger&>(b)
        << setw(12) << left << (b.low_floor ? "да" : "нет")
        << "|"
        << setw(12) << (b.conditioner ? "да" : "нет")
        << "|";
    return os;
}

istream& operator>>(istream& is, Bus& b)
{
    is >> static_cast<Passenger&>(b);
    cout << "Низкопольный (1/0): ";
    b.low_floor = input_int(is, 0, 1);
    cout << "Кондиционер (1/0): ";
    b.conditioner = input_int(is, 0, 1);
    return is;
}
std::ofstream& operator<<(std::ofstream& out, const Bus& b)
{
    out << static_cast<const Passenger&>(b);
    out << (b.low_floor ? 1 : 0) << '\n' << (b.conditioner ? 1 : 0) << '\n';
    return out;
}
std::ifstream& operator>>(std::ifstream& in, Bus& b)
{
    in >> static_cast<Passenger&>(b);
    b.low_floor = read_int_text(in) != 0;
    b.conditioner = read_int_text(in) != 0;
    return in;
}
std::fstream& operator<<(std::fstream& out, const Bus& b)
{
    out << static_cast<const Passenger&>(b);
    write_int_bin(out, b.low_floor ? 1 : 0);
    write_int_bin(out, b.conditioner ? 1 : 0);
    return out;
}
std::fstream& operator>>(std::fstream& in, Bus& b)
{
    in >> static_cast<Passenger&>(b);
    b.low_floor = read_int_bin(in) != 0;
    b.conditioner = read_int_bin(in) != 0;
    return in;
}