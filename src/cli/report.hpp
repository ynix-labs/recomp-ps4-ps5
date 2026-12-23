#pragma once
#include "loader/types/ps4_binary.hpp"
void print_report_json(const ps4::loader::Ps4Binary& bin);
void print_function_location(const ps4::loader::Ps4Binary& bin, uint64_t address);
