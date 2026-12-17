#include "passenger.h"

Passenger::Passenger(int tot_places, int num_seat)
    : total_num_places(tot_places), num_seat_places(num_seat) { }
Passenger::Passenger(const Passenger& other)
    : Vehicle(other),
    total_num_places(other.total_num_places),
    num_seat_places(other.num_seat_places) { }

int Passenger::get_total_num_places() { return total_num_places; }
int Passenger::get_num_seat_places() { return num_seat_places; }

void Passenger::set_total_num_places(int tot_num) { total_num_places = tot_num; }
void Passenger::set_num_seat_places(int num_seat) { num_seat_places = num_seat; }

void Passenger::print_table()
{
    Vehicle::print_table();
    cout << setw(11) << left << "Всего мест" << "|"
        << setw(8) << left << "Сидячих" << "|";
}
ostream& operator<<(ostream& os, const Passenger& p)
{
    os << static_cast<const Vehicle&>(p)
        << setw(11) << left << p.total_num_places
        << "|"
        << setw(8) << p.num_seat_places
        << "|";
    return os;
}

istream& operator>>(istream& is, Passenger& p)
{
    is >> static_cast<Vehicle&>(p);
    cout << "Всего мест: ";
    p.total_num_places = input_int(is, MIN_TOTAL_PLACE, MAX_TOTAL_PLACE);
    cout << "Мест сидя: ";
    p.num_seat_places = input_int(is, MIN_SEAT_PLACE, MAX_SEAT_PLACE);
    return is;
}
std::ofstream& operator<<(std::ofstream& out, const Passenger& p)
{
    out << static_cast<const Vehicle&>(p);
    out << p.total_num_places << '\n' << p.num_seat_places << '\n';
    return out;
}
std::ifstream& operator>>(std::ifstream& in, Passenger& p)
{
    in >> static_cast<Vehicle&>(p);
    p.total_num_places = read_int_text(in);
    p.num_seat_places = read_int_text(in);
    return in;
}
std::fstream& operator<<(std::fstream& out, const Passenger& p)
{
    out << static_cast<const Vehicle&>(p);
    write_int_bin(out, p.total_num_places);
    write_int_bin(out, p.num_seat_places);
    return out;
}
std::fstream& operator>>(std::fstream& in, Passenger& p)
{
    in >> static_cast<Vehicle&>(p);
    p.total_num_places = read_int_bin(in);
    p.num_seat_places = read_int_bin(in);
    return in;
}