
#if __cplusplus >= 202002L

#include "phsmethods.h"
#include <array>
#include <string_view>

using namespace cppally;

namespace phsmethods {

namespace impl {

bool is_digit(const char c) noexcept {
  return !(c < '0' || c > '9'); 
}

bool all_valid_digits(std::string_view s) noexcept {
  for (const char c : s) {
    if (!is_digit(c)) {
      return false;
    }
  }
  return true;
}

// Extract number from double digit string
int parse_double_digit(std::string_view s) noexcept {
  return (s[0] - '0') * 10 + (s[1] - '0');
}

// Valid DDMMYY?
// The C++ library chrono is used for thorough validation of dates
// r_date(year, month, day) evaluates to NA on impossible dates
r_date parse_date(std::string_view s, int cutoff_2000 = 68) {
  int day   = parse_double_digit(s.substr(0, 2));
  int month = parse_double_digit(s.substr(2, 2));
  int yy    = parse_double_digit(s.substr(4, 2));
  int year  = yy <= cutoff_2000 ? 2000 + yy : 1900 + yy; // fast_strptime cutoff_2000 = 68
  return r_date(year, month, day);
}

bool valid_date(std::string_view s) {
  r_date d = parse_date(s);
  return !is_na(d);
}

// Assumes `chi.size() == 10`
std::array<int, 10> chi_to_integers(std::string_view chi) noexcept {
  std::array<int, 10> out;
  for (int i = 0; i < 10; ++i) {
    const char c = chi[i];
    out[i] = c - '0';
  }
  return out;
}

// Mod 11: valid if weighted sum of the first nine digits + check digit is divisible by 11 
// weights are (10, 9, 8, ..., 2)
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

// Mod 10 (Luhn): double the 1st, 3rd, ..., 9th digits
// if doubled digit > 9, subtract 9
// checksum is valid if sum of digits (including doubled) + check digit is divisible by 10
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

// Assumes `chi.size() == 10` and all characters are valid digits
bool valid_checksum(std::string_view chi, bool check_mod11, bool check_mod10) noexcept {

  std::array<int, 10> digits = chi_to_integers(chi);

  bool passed = false;

  if (check_mod11) {
    passed = valid_checksum_mod11(digits);
  }

  if (check_mod10 && !passed) {
    passed = valid_checksum_mod10(digits);
  }

  return passed;
}

} // namespace impl

}

#endif
