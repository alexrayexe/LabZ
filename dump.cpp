#include "dump.h"

Dump::Dump()
{
    material_body = "Unknown";
    type_discharge = "Unknown";
}

Dump::Dump(const char* material, const char* type)
{
    material_body = material;
    type_discharge = type;
}
Dump::Dump(const Dump& other)
    : Truck(other),
    material_body(other.material_body),
    type_discharge(other.type_discharge) { }

MyString Dump::get_material_body() { return material_body; }
MyString Dump::get_type_discharge() { return type_discharge; }

void Dump::set_material_body(const MyString& mater) { material_body = mater; }
void Dump::set_type_discharge(const MyString& type) { type_discharge = type; }

void Dump::print_table()
{
    cout << "\t===САМОСВАЛЫ===" << endl;
    Truck::print_table();
    cout << setw(LEN_MATERIAL_BODY + 3) << left << "Материал" << "|"
        << setw(LEN_TYPE_DISCHARGE) << left << "Разгрузка" << "|" << endl;
}
ostream& operator<<(ostream& os, const Dump& d)
{
    os << static_cast<const Truck&>(d)
        << setw(LEN_MATERIAL_BODY + 3) << left << d.material_body
        << "|"
        << setw(LEN_TYPE_DISCHARGE) << d.type_discharge
        << "|";
    return os;
}

istream& operator>>(istream& is, Dump& d)
{
    is >> static_cast<Truck&>(d);
    cout << "Материал кузова: ";
    d.material_body = input_word(is);
    cout << "Тип разгрузки: ";
    d.type_discharge = input_word(is);
    return is;
}
std::ofstream& operator<<(std::ofstream& out, const Dump& d)
{
    out << static_cast<const Truck&>(d);
    d.material_body.write_text(out);
    d.type_discharge.write_text(out);
    return out;
}
std::ifstream& operator>>(std::ifstream& in, Dump& d)
{
    in >> static_cast<Truck&>(d);
    d.material_body.read_text(in);
    d.type_discharge.read_text(in);
    return in;
}
std::fstream& operator<<(std::fstream& out, const Dump& d)
{
    out << static_cast<const Truck&>(d);
    d.material_body.write_bin(out);
    d.type_discharge.write_bin(out);
    return out;
}
std::fstream& operator>>(std::fstream& in, Dump& d)
{
    in >> static_cast<Truck&>(d);
    d.material_body.read_bin(in);
    d.type_discharge.read_bin(in);
    return in;
}