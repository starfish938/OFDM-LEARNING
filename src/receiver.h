#pragma once
#include "common.h"

namespace receiver {

double process(const std::vector<cd>& rx,
               const std::vector<int>& tx_bits,
               const std::vector<cd>& h);

std::vector<std::vector<cd>>
get_Z_matrix(const std::vector<cd>& rx, 
             const std::vector<cd>& tx_time);

}