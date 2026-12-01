test_that("Nine-digit numeric strings are padded", {
  expect_equal(
    chi_pad(
      c("123456789", "246789532"),
      chi_check = FALSE
    ),
    c("0123456789", "0246789532")
  )
})

test_that("Other values are unchanged when validation is disabled", {
  chi <- c(
    "12345678",
    "1234567890",
    "01234567890",
    "abcdefghi",
    "",
    NA_character_
  )

  expect_identical(chi_pad(chi, chi_check = FALSE), chi)
})

test_that("Non-character input fails chi_pad", {
  expect_error(
    chi_pad(123),
    "`chi_number` must be a <character> vector, not a <numeric> vector\\.$"
  )
})

test_that("Valid CHI numbers are retained after padding", {
  expect_identical(
    chi_pad(c("101011237", "0101011237", NA_character_)),
    c("0101011237", "0101011237", NA_character_)
  )
})

test_that("Invalid CHI numbers are replaced with NA by default", {
  expect_message(
    result <- chi_pad(c("101011237", "123456789", "abc", NA)),
    "2 CHI numbers"
  )

  expect_identical(
    result,
    c("0101011237", NA_character_, NA_character_, NA_character_)
  )
})

test_that("Existing missing values do not produce warnings", {
  expect_identical(
    expect_silent(chi_pad(NA_character_)),
    NA_character_
  )
})

test_that("CHI validation supports Mod-10 and Mod-11", {
  # Mod-11 only and Mod-10 only, respectively
  expect_identical(
    chi_pad(c("101336489", "101201234")),
    c("0101336489", "0101201234")
  )

  expect_message(
    result <- chi_pad("101201234", check_mod10 = FALSE),
    "1 CHI number"
  )
  expect_identical(result, NA_character_)

  expect_message(
    result <- chi_pad("101336489", check_mod11 = FALSE),
    "1 CHI number"
  )
  expect_identical(result, NA_character_)
})

test_that("Empty input returns an empty character vector", {
  expect_identical(chi_pad(character()), character())
})
