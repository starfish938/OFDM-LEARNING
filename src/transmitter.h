#pragma once
#include "common.h"

namespace transmitter {

std::vector<int> generate_bits();
std::vector<cd> ofdm_modulate(const std::vector<int>& bits);

}