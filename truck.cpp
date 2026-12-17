#include "truck.h"

Truck::Truck(int payld, int bd_vol)
    : payload(payld), body_volume(bd_vol) { }
Truck::Truck(const Truck& other)
    : Vehicle(other),
    payload(other.payload),
    body_volume(other.body_volume) { }

int Truck::get_payload() { return payload; }
int Truck::get_body_volume() { return body_volume; }

void Truck::set_payload(int pyload) { payload = pyload; }
void Truck::set_body_volume(int vol) { body_volume = vol; }

void Truck::print_table()
{
    Vehicle::print_table();
    cout << setw(9) << left << "Грузоп." << "|"
        << setw(7) << left << "Объём" << "|";
}
ostream& operator<<(ostream& os, const Truck& t)
{
    os << static_cast<const Vehicle&>(t)
        << setw(9) << left << t.payload
        << "|"
        << setw(7) << t.body_volume
        << "|";
    return os;
}

istream& operator>>(istream& is, Truck& t)
{
    is >> static_cast<Vehicle&>(t);
    cout << "Грузоподъёмность(т): ";
    t.payload = input_int(is, MIN_PAYLOAD, MAX_PAYLOAD);
    cout << "Объём кузова(м3): ";
    t.body_volume = input_int(is, MIN_VOLUME, MAX_VOLUME);
    return is;
}
std::ofstream& operator<<(std::ofstream& out, const Truck& t)
{
    out << static_cast<const Vehicle&>(t);
    out << t.payload << '\n' << t.body_volume << '\n';
    return out;
}
std::ifstream& operator>>(std::ifstream& in, Truck& t)
{
    in >> static_cast<Vehicle&>(t);
    t.payload = read_int_text(in);
    t.body_volume = read_int_text(in);
    return in;
}
std::fstream& operator<<(std::fstream& out, const Truck& t)
{
    out << static_cast<const Vehicle&>(t);
    write_int_bin(out, t.payload);
    write_int_bin(out, t.body_volume);
    return out;
}
std::fstream& operator>>(std::fstream& in, Truck& t)
{
    in >> static_cast<Vehicle&>(t);
    t.payload = read_int_bin(in);
    t.body_volume = read_int_bin(in);
    return in;
}