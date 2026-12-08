
#if __cplusplus >= 202002L

#include "phsmethods.h"
#include <array>
#include <string_view>

using namespace cppally;

namespace phsmethods {

namespace impl {

// Extract number from double digit string
int parse_double_digit(std::string_view s) noexcept {
  return (s[0] - '0') * 10 + (s[1] - '0');
}

// Valid DDMMYY?
// The C++ library chrono is used for thorough validation of dates
// r_date(year, month, day) evaluates to NA on impossible dates
r_date parse_date(std::string_view s, int cutoff_2000 = 68) noexcept {
  int day   = parse_double_digit(s.substr(0, 2));
  int month = parse_double_digit(s.substr(2, 2));
  int yy    = parse_double_digit(s.substr(4, 2));
  int year  = yy <= cutoff_2000 ? 2000 + yy : 1900 + yy; // fast_strptime cutoff_2000 = 68
  return r_date(year, month, day);
}

bool valid_date(std::string_view s) noexcept {
  r_date d = parse_date(s);
  return !is_na(d);
}

std::array<int, 10> chi_to_integers(std::string_view chi) noexcept {
  std::array<int, 10> out;
  for (int i = 0; i < 10; ++i) {
    const char c = chi[i];
    out[i] = c - '0';
  }
  return out;
}

bool valid_checksum_mod11(std::array<int, 10> digits) noexcept {
  int tenth_digit = digits[9];
  int sum = 0;
  int weight = 10;
  for (int i = 0; i < 9; ++i) {
    sum += digits[i] * weight;
    --weight;
  }
  return (sum + tenth_digit) % 11 == 0;
}

bool valid_checksum_mod10(std::array<int, 10> digits) noexcept {
  int tenth_digit = digits[9];
  int sum = 0;
  for (int i = 0; i < 9; ++i) {
    int v = digits[i];
    if (i % 2 == 0) {
      v *= 2;
      if (v > 9) {
        v -= 9;
      }
    }
    sum += v;
  }
  return (sum + tenth_digit) % 10 == 0;
}

bool valid_checksum(std::string_view chi, bool check_mod11, bool check_mod10) noexcept {

  std::array<int, 10> digits = chi_to_integers(chi);

  bool passed = false;

  // Mod 11: weighted sum of the first nine digits (weights 10, 9, ..., 2)
  if (check_mod11) {
    passed = passed || valid_checksum_mod11(digits);
  }

  // Mod 10 (Luhn): double the 1st, 3rd, ..., 9th digits, casting out nines
  if (!passed && check_mod10) {
    passed = passed || valid_checksum_mod10(digits);
  }

  return passed;
}

} // namespace impl

}

#endif
