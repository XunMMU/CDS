#include <bitset>
#include <cstdint>
#include <format>
#include <ios>
#include <random>
#include <sstream>
#include <string>
namespace XunHelper {
enum input_status { OKAY, NONE, LESS, MORE, BYTE };
input_status check_input(const std::string &input) {
  if (input.length() == 0) {
    return input_status::NONE;
  }
  if (input.length() == 8) {
    return input_status::BYTE;
  }
  if (input.length() < 16) {
    return input_status::LESS;
  }
  if (input.length() > 16) {
    return input_status::MORE;
  }
  return input_status::OKAY;
}

uint64_t convert(std::string input, bool padding = true) {
  for (uint8_t i = 0; input.length() < 16 && padding; i++) {
    input.push_back(input[i % input.length()]);
  }
  uint64_t a = 0;
  std::istringstream(std::format("{:.16}", input)) >> std::hex >> a;
  return a;
}

uint64_t generate() {
  // hey help me to make it a prime number
  std::mt19937_64 gen(std::time(nullptr));
  std::uniform_int_distribution<uint64_t> distrib(0x1000000000000000);
  return distrib(gen);
}

std::bitset<64> byter(const std::string &input) {
  std::bitset<64> x{0};

  for (const auto &i : input) {
    x <<= 8;
    x |= std::bit_cast<uint8_t>(i);
  }

  return x;
}

}; // namespace XunHelper
