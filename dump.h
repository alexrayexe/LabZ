#pragma once
#include "truck.h"

enum truck_param
{
    LEN_MATERIAL_BODY = 21,
    LEN_TYPE_DISCHARGE = 11
};

// самосвал
class Dump : public Truck
{
protected:
    MyString material_body{ LEN_MATERIAL_BODY };   // материал кузова(сталь, алюминий)
    MyString type_discharge{ LEN_TYPE_DISCHARGE }; // тип разгрузки(боковой, задний)
public:
    Dump();
    Dump(const char* material, const char* type);
    Dump(const Dump& other);
    ~Dump() = default;

    MyString get_material_body();
    MyString get_type_discharge();

    void set_material_body(const MyString& mater);
    void set_type_discharge(const MyString& type);

    void print_table() override;

    friend ostream& operator<<(ostream& os, const Dump& d);
    friend istream& operator>>(istream& is, Dump& d);

    friend ofstream& operator<<(ofstream& os, const Dump& dump);
    friend ifstream& operator>>(ifstream& is, Dump& dump);

    friend fstream& operator<<(fstream& os, const Dump& dump);
    friend fstream& operator>>(fstream& is, Dump& dump);
};