#pragma once
#include "vehicle.h"

enum {
	MIN_TOTAL_PLACE = 1,
	MAX_TOTAL_PLACE = 400
};
enum {
	MIN_SEAT_PLACE = 1,
	MAX_SEAT_PLACE = 350
};

class Passenger : public Vehicle
{
protected:
	int total_num_places = 0; // общее кол-во мест
	int num_seat_places = 0;  // кол-во сидений
public:
	Passenger() = default;
	Passenger(int tot_places, int num_seat);
	Passenger(const Passenger& other);
	~Passenger() = default;

	int get_total_num_places();
	int get_num_seat_places();

	void set_total_num_places(int tot_num);
	void set_num_seat_places(int num_seat);

	void print_table() override;

	friend ostream& operator<<(ostream& os, const Passenger& p);
	friend istream& operator>>(istream& is, Passenger& p);

	friend ofstream& operator<<(ofstream& os, const Passenger& passenger);
	friend ifstream& operator>>(ifstream& is, Passenger& passenger);

	friend fstream& operator<<(fstream& os, const Passenger& passenger);
	friend fstream& operator>>(fstream& is, Passenger& passenger);
};