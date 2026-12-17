#pragma once
#include "passenger.h"

class Bus : public Passenger
{
protected:
    bool low_floor = false; // низкопольный или нет
    bool conditioner = false; // наличие конденционера
public:
    Bus() = default;
    Bus(bool lw_flr, bool condit);
    Bus(const Bus& other);
    ~Bus() = default;

    bool get_low_floor();
    bool get_condenser();

    void set_low_floor(bool low_fl);
    void set_condenser(bool con);

    void print_table() override;

    friend ostream& operator<<(ostream& os, const Bus& b);
    friend istream& operator>>(istream& is, Bus& b);

    friend std::ofstream& operator<<(std::ofstream& out, const Bus& b);
    friend std::ifstream& operator>>(std::ifstream& in, Bus& b);

    friend std::fstream& operator<<(std::fstream& out, const Bus& b);
    friend std::fstream& operator>>(std::fstream& in, Bus& b);
};