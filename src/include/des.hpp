#include <array>
#include <bitset>
#include <cstdint>

#include "des.cpp"

namespace XunDes {
// https://en.wikipedia.org/wiki/DES_supplementary_material#Permuted_choice_1_(PC-1)
extern const uint8_t PC1T[];

// https://en.wikipedia.org/wiki/DES_supplementary_material#Permuted_choice_2_(PC-2)
extern const uint8_t PC2T[];

// https://en.wikipedia.org/wiki/DES_supplementary_material#Bits_Rotation
extern const uint8_t ROT[];

/**
 * @brief Permutation-C 1
 *
 *
 * @param x: 64bit keys as input
 * @return 56bit keys
 */
std::bitset<56> pc1(const std::bitset<64> &x);

std::bitset<28> shift_l(std::bitset<28> x);

std::bitset<56> split_h_r(const std::bitset<56> &x);

std::bitset<48> pc2(const std::bitset<56> &x);

std::array<std::bitset<48>, 16> UwU_I_am_so_lazy(const std::bitset<64> &x);
}; // namespace XunDes
