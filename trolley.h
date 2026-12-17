#pragma once
#include "passenger.h"

enum {
    MIN_VOLTAGE = 10,
    MAX_VOLTAGE = 1000
};

class Trolley : public Passenger
{
protected:
    int voltage = 0;    //напряжение на линиях
public:
    Trolley() = default;
    explicit Trolley(int voltg);
    Trolley(const Trolley& other);
    ~Trolley() = default;

    int get_voltage();
    void set_voltage(int vol);

    void print_table() override;

    friend ostream& operator<<(ostream& os, const Trolley& t);
    friend istream& operator>>(istream& is, Trolley& t);

    friend ofstream& operator<<(ofstream& os, const Trolley& trolley);
    friend ifstream& operator>>(ifstream& is, Trolley& trolley);

    friend fstream& operator<<(fstream& os, const Trolley& trolley);
    friend fstream& operator>>(fstream& is, Trolley& trolley);
};