// SPDX-License-Identifier: GPL-3.0-or-later
// Log risk per node saved and log cost per bound improved, scaled by 16384.
#ifndef VERIFICATION_H_INCLUDED
#define VERIFICATION_H_INCLUDED

#include <algorithm>

namespace Stockfish::Verification {

constexpr int Shorten[] = {-42019, 191, -57, 19, -5, -13, 8, -39, -1518, -2829, -4302, -3631, -3289, -978, 294, -7555, -3710, -510, -566, 215, 709};
constexpr int Extend[] = {50758, -282, 70, -21, 15, 21, -5, 31, 860, 127, 4096, 0, -1715, 854, -361, 7770, 557, 254, -914, -180, 1202};

constexpr int score(const int (&w)[21], int excess, int lead, int delta, int history, int d, int nominal,
                    int rank, bool cut, bool ttPv, bool hit, bool improving) {
    const int     b   = std::clamp(delta, -160, 160);
    const int     n   = std::min(nominal, 10);
    return w[0] + w[1] * std::min(excess, 12) + w[2] * std::min(excess, 72)
         + w[3] * std::min(excess, 240) + w[4] * std::min(lead, 240) + w[5] * b
         + w[6] * (b < 0 ? -b : b) + w[7] * std::clamp(history / 128, -96, 96)
         + w[8] * std::min(d, 8) + w[9] * (d == 1) + w[10] * n
         + w[11] * (nominal == 2) + w[12] * (nominal == 3)
         + w[13] * std::min(nominal - d, 5) + w[14] * std::min(rank, 16)
         + w[15] * cut + w[16] * ttPv + w[17] * hit + w[18] * improving
         + w[19] * cut * n + w[20] * (cut && d == 1);
}
}  // namespace Stockfish::Verification
#endif
