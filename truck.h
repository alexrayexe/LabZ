#pragma once
#include "vehicle.h"

enum {
    MIN_PAYLOAD = 1,
    MAX_PAYLOAD = 500
};
enum {
    MIN_VOLUME = 1,
    MAX_VOLUME = 400
};
//грузовой автомобиль
class Truck : public Vehicle
{
protected:
    int payload = 0; // грузоподъёмность (т)
    int body_volume = 0; // объём кузова (м3)
public:
    Truck() = default;
    Truck(int payld, int bd_vol);
    Truck(const Truck& other);
    ~Truck() = default;

    int get_payload();
    int get_body_volume();

    void set_payload(int pyload);
    void set_body_volume(int vol);

    void print_table() override;

    friend ostream& operator<<(ostream& os, const Truck& t);
    friend istream& operator>>(istream& is, Truck& t);

    friend ofstream& operator<<(ofstream& os, const Truck& truck);
    friend ifstream& operator>>(ifstream& is, Truck& truck);

    friend fstream& operator<<(fstream& os, const Truck& truck);
    friend fstream& operator>>(fstream& is, Truck& truck);
};