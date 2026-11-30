#' @title Add a leading zero to nine-digit CHI numbers
#'
#' @description `chi_pad()` prefixes nine-digit CHI numbers with a leading
#' zero. By default, all CHI numbers are then validated using [chi_check()],
#' with any invalid values replaced with `NA`.
#'
#' @details The Community Health Index (CHI) is a register of all patients in
#' NHS Scotland. A CHI number is a unique, ten-digit identifier assigned to
#' each patient on the index.
#'
#' The first six digits of a CHI number are a patient's date of birth in
#' DD/MM/YY format. The first digit of a CHI number must, therefore, be 3 or
#' less. Depending on the source, CHI numbers are sometimes missing a leading
#' zero.
#'
#' While a CHI number is made up exclusively of numeric digits, it cannot be
#' stored with `numeric` class in R. This is because leading zeros in
#' numeric values are silently dropped, a practice not exclusive to R. For this
#' reason, `chi_pad()` accepts input values of `character` class
#' only, and returns values of the same class.
#'
#' If validation is enabled, a warning message is displayed indicating the
#' number of invalid values replaced with `NA`, excluding existing missing
#' values.
#'
#' @inheritParams chi_check
#' @param chi_check logical, whether to validate CHI numbers after padding
#' using [chi_check()]. Defaults to `TRUE`. If `FALSE`, values that do not
#' consist of exactly nine numeric digits are returned unchanged.
#'
#' @return A character vector of the same length as the input, with
#' nine-digit CHI numbers padded and, if validation is enabled, invalid
#' CHI numbers replaced with `NA`.
#'
#' @examples
#' chi_pad(c("101011237", "101201234"))
#'
#' # Invalid CHI numbers are replaced with NA by default
#' chi_pad(c("101011237", "123456789"))
#'
#' # Pad CHI numbers without validating them
#' chi_pad(c("101011237", "123456789"), chi_check = FALSE)
#' @export
chi_pad <- function(
  chi_number,
  chi_check = TRUE,
  check_mod11 = TRUE,
  check_mod10 = TRUE
) {
  if (!inherits(chi_number, "character")) {
    cli::cli_abort(
      "{.arg chi_number} must be a {.cls character} vector, not a {.cls {class(chi_number)}} vector."
    )
  }

  # Pad the 9-digit numbers first
  if (any(nchar(chi_number) == 9L, na.rm = TRUE)) {
    chi_number <- sub("^([0-9]{9})$", "0\\1", chi_number, perl = TRUE)
  }

  # Check the CHI after padding
  if (chi_check) {
    na_count <- sum(is.na(chi_number))
    valid_chi <- chi_check(
      chi_number,
      check_mod11 = check_mod11,
      check_mod10 = check_mod10
    ) ==
      "Valid CHI"

    chi_number[!valid_chi] <- NA_character_

    new_na_count <- sum(is.na(chi_number)) - na_count

    if (new_na_count > 0) {
      cli::cli_alert_warning(
        "{format(new_na_count, big.mark = ',')} {cli::qty(new_na_count)} CHI number{?s} {?is/are} invalid even after padding and will be set as {.val NA}."
      )
    }
  }

  return(chi_number)
}
