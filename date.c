#include <stdio.h>      // For printf
#include "date.h"       // For Date structure and function declarations

/**
 * @brief Initializes a Date structure with default values.
 *
 * @param date Pointer to the Date structure to initialize.
 */
void initialize_date(Date *date) {
    date->year = 2025;
    date->month = 1;
    date->day = 1;
    date->is_d = 0; // Default value for is_d
}


/**
 * @brief Prints an invalid date message in the specified language.
 *
 * @param language The language for the error message (0 for English, 1 for Portuguese).
 */
void invalid_date_message(int language) {
    if (language == 1) {
        printf("data inválida\n");
    } else {
        printf("invalid date\n");
    }
    return;


}

/**
 * @brief Checks if a given year is a leap year.
 *
 * @param year The year to check.
 * @return 1 if the year is a leap year, 0 otherwise.
 */
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/**
 * @brief Validate the date.
 *
 * This function checks if a given date is valid.
 *
 * @param day The day of the date.
 * @param month The month of the date.
 * @param year The year of the date.
 * @return 1 if the date is valid, 0 otherwise.
 */
 int is_valid_date(int day, int month, int year,Date current_date) {
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int comp;
    // Check year and month
    comp=compare_dates(day, month, year,current_date.day ,current_date.month , current_date.year);
    if (month < 1 || month > 12) {
        return 0;
    }

    if(current_date.is_d == 1) {
        if (comp>0) return 0;
    }
    else
        if (comp<0) return 0;

    if (month == 2 && isLeapYear(year)) days_in_month[1] = 29;
    
    // Check day
    return (day >= 1 && day <= days_in_month[month - 1]);
}

/**
 * @brief Compares two dates.
 *
 * @param d1 Day of the first date.
 * @param m1 Month of the first date.
 * @param y1 Year of the first date.
 * @param d2 Day of the second date.
 * @param m2 Month of the second date.
 * @param y2 Year of the second date.
 * @return -1 if the first date is earlier, 1 if the first date is later, 0 if the dates are equal.
 */
int compare_dates(int d1, int m1, int y1, int d2, int m2, int y2) {
    if (y1 < y2 || (y1 == y2 && m1 < m2) || (y1 == y2 && m1 == m2 && d1 < d2)) {
        return -1;
    }
    if (y1 > y2 || (y1 == y2 && m1 > m2) || (y1 == y2 && m1 == m2 && d1 > d2)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Parse and execute the command to update the current date.
 *
 * This function parses the input command to update the current date.
 *
 * @param input The input command containing the new date.
 * @param current_date Pointer to the Date structure.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 */
void parse_command_t(char *input, Date *current_date, int language) {
    int day, month, year;

    if (sscanf(input, "t %d-%d-%d", &day, &month, &year) != 3) {
        printf("%02d-%02d-%04d\n", current_date->day, current_date->month, current_date->year);
        return;
    }

    if (!is_valid_date(day, month, year, *current_date)) {
        invalid_date_message(language);
        return;
    }

    current_date->day = day;
    current_date->month = month;
    current_date->year = year;
    printf("%02d-%02d-%04d\n", current_date->day, current_date->month, current_date->year);
}
