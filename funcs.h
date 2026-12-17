#pragma once
#include <iostream>
#include "exceptions.h"
#include "MyString.h"

#define MIN_REGION 1
#define MAX_REGION 8

int input_int(std::istream& in, int min = INT_MIN, int max = INT_MAX);
MyString input_veh_num(std::istream& in);
MyString input_word(std::istream& in, int max_len = INT_MAX);
int  read_int_text(std::istream& in);
void write_int_bin(std::ostream& out, int v);
int  read_int_bin(std::istream& in);