#include <array>
#include <bit>
#include <bitset>
#include <cstdint>

namespace XunDes {
// Was wanted to make a LUT, but the down is more efficient due to modern C++23.
/*
constexpr uint8_t PC1LUT[] = {};
constexpr uint8_t PC2LUT[] = {};
*/

// https://en.wikipedia.org/wiki/DES_supplementary_material#Permuted_choice_1_(PC-1)
constexpr uint8_t PC1T[56] = {
    57, 49, 41, 33, 25, 17, 9,  1,  58, 50, 42, 34, 26, 18, 10, 2,  59, 51, 43,
    35, 27, 19, 11, 3,  60, 52, 44, 36, 63, 55, 47, 39, 31, 23, 15, 7,  62, 54,
    46, 38, 30, 22, 14, 6,  61, 53, 45, 37, 29, 21, 13, 5,  28, 20, 12, 4};

// https://en.wikipedia.org/wiki/DES_supplementary_material#Permuted_choice_2_(PC-2)
constexpr uint8_t PC2T[48] = {14, 17, 11, 24, 1,  5,  3,  28, 15, 6,  21, 10,
                              23, 19, 12, 4,  26, 8,  16, 7,  27, 20, 13, 2,
                              41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
                              44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32};

// https://en.wikipedia.org/wiki/DES_supplementary_material#Bits_Rotation
constexpr uint8_t ROT[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

// 0xFFFFFFFF-FFFFFFFF = 64bit  Don't remove, it handy.
std::bitset<56> pc1(const std::bitset<64> &x) {
  std::bitset<56> y{0};
  for (uint8_t i = 0; i < 56; i++) {
    y[55 - i] = x[63 - (PC1T[i] - 1)]; // the implementation of DES is LEFT TO
                                       // RIGHT, TnT but in c...
  }
  return y;
}

std::bitset<28> shift_l(std::bitset<28> x) {
  const bool carry = x[27];
  x <<= 1;
  x[0] = carry;
  return x;
}

std::bitset<56> split_h_r(const std::bitset<56> &x) {
  std::bitset<56> y{0};
  auto left = shift_l(std::bit_cast<std::bitset<28>>(x >> 28));
  auto right = shift_l(std::bit_cast<std::bitset<28>>(x));
  y = std::bit_cast<std::bitset<56>>(left) << 28 |
      std::bit_cast<std::bitset<56>>(right);
  return y;
}

std::bitset<48> pc2(const std::bitset<56> &x) {
  std::bitset<48> y{0};
  for (uint8_t i = 0; i < 48; i++) {
    y[47 - i] = x[55 - (PC2T[i] - 1)];
  }
  return y;
}

std::array<std::bitset<48>, 16> UwU_I_am_so_lazy(const std::bitset<64> &x) {
  std::array<std::bitset<48>, 16> subkeys = {};

  auto key56 = pc1(x);
  for (uint8_t i = 0; i < 16; i++) {
    key56 = split_h_r(key56); // please this code is so stupid, VnV
    if (ROT[i] == 2) {
      key56 = split_h_r(key56);
    }
    subkeys[i] = pc2(key56);
  }

  return subkeys;
}
}; // namespace XunDes
