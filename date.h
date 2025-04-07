#ifndef DATE_H
#define DATE_H

#include "structs.h"

/**
 * @brief Initializes a Date structure with default values.
 *
 * @param date Pointer to the Date structure to initialize.
 */
void initialize_date(Date* date);

/**
 * @brief Prints an invalid date message in the specified language.
 *
 * @param language The language for the error message (0 for English, 1 for
 * Portuguese).
 */
void invalid_date_message(int language);

/**
 * @brief Checks if a given year is a leap year.
 *
 * @param year The year to check.
 * @return 1 if the year is a leap year, 0 otherwise.
 */
int isLeapYear(int year);

/**
 * @brief Validates a given date.
 *
 * @param day The day of the date.
 * @param month The month of the date.
 * @param year The year of the date.
 * @param current_date The current date for comparison.
 * @return 1 if the date is valid, 0 otherwise.
 */
int is_valid_date(int day, int month, int year, Date current_date);

/**
 * @brief Compares two dates.
 *
 * @param d1 Day of the first date.
 * @param m1 Month of the first date.
 * @param y1 Year of the first date.
 * @param d2 Day of the second date.
 * @param m2 Month of the second date.
 * @param y2 Year of the second date.
 * @return -1 if the first date is earlier, 1 if the first date is later, 0 if
 * the dates are equal.
 */
int compare_dates(int d1, int m1, int y1, int d2, int m2, int y2);

/**
 * @brief Parses a command to set the current date.
 *
 * @param input The input string containing the command and date.
 * @param current_date Pointer to the Date structure to update.
 * @param language The language for error messages (0 for English, 1 for
 * Portuguese).
 */
void parse_command_t(char* input, Date* current_date, int language);

#endif // DATE_H
