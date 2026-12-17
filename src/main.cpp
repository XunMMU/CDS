#include <cstdint>
#include <iostream>
#include <print>

#include "include/des.hpp"
#include "include/helper.cpp"
int main(int argc, char **argv) {
  std::string input;
  std::print("Input:\t0x");
  std::getline(std::cin, input, '\n'); // CWK want ANSI

  uint64_t x = 0;

  switch (XunHelper::check_input(input)) {
  case XunHelper::input_status::NONE:
    std::println("\033[1;93mLazy?\033[m");
    x = XunHelper::generate();
    break;
  case XunHelper::input_status::BYTE:
  case XunHelper::input_status::LESS:
    std::println("\033[1;93mPadding with previous char\033[m");
    x = XunHelper::convert(input);
    break;
  case XunHelper::input_status::MORE:
    std::println("\033[1;93mMore, Chopping...\033[m");
  case XunHelper::input_status::OKAY:
    x = XunHelper::convert(input);
  }

  auto key = std::bitset<64>{x};

  std::println("Key:\t0x{:0>16x}", key.to_ullong());

  auto y = XunDes::UwU_I_am_so_lazy(x);

  for (int8_t i = 0; i < y.size(); i++) {
    std::println("Subkey[{:0>2}]: 0x{:0>12x}", i + 1, y[i].to_ullong());
  }

  return 0;
}
