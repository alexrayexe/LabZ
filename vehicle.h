#pragma once
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "MyString.h"
#include "exceptions.h"
#include "funcs.h"

enum parametr_vehicle
{
	LEN_MODEL = 21,
	LEN_NUMBER = 9,
};
enum year_reals
{
	MIN_YEAR = 1900,
	MAX_YEAR = 2026
};

using namespace std;

class Vehicle
{
protected:
	MyString model{ LEN_MODEL };           // Mercedes, Audi...
	MyString vehicle_number{ LEN_NUMBER }; // 5581AB-2,...
	int year_release = 0;                  // 2001
public:
	Vehicle();
	Vehicle(const char* modl, const char* veh_num, int year);
	Vehicle(const Vehicle& other);
	virtual ~Vehicle() = default;

	MyString get_model();
	MyString get_vehicle_number();
	int get_year_release();

	void set_model(const MyString& modl);
	void set_vehicle_number(const MyString& veh_num);
	void set_year_release(int year);

	bool matches(const MyString& num, const MyString& mdl, int yr);

	virtual void print_table();

	friend ostream& operator<<(ostream& os, const Vehicle& veh);
	friend istream& operator>>(istream& is, Vehicle& veh);

	friend ofstream& operator<<(ofstream& os, const Vehicle& veh);
	friend ifstream& operator>>(ifstream& is, Vehicle& veh);

	friend fstream& operator<<(fstream& os, const Vehicle& veh);
	friend fstream& operator>>(fstream& is, Vehicle& veh);
};
