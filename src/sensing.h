#pragma once
#include "common.h"

namespace sensing {

double estimate_range(std::vector<std::vector<cd>>& Z);
double estimate_velocity(std::vector<std::vector<cd>>& Z);

}