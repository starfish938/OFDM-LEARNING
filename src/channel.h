#pragma once
#include "common.h"

namespace channel {

std::vector<cd> generate_channel();
std::vector<cd> apply(const std::vector<cd>& tx,
                      const std::vector<cd>& h,
                      double snr_dB);
std::vector<cd> apply_with_target(const std::vector<cd>& tx, double snr_dB, Target& target, int symbol_idx);

}