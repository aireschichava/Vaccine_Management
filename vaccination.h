#ifndef VACCINATION_H
#define VACCINATION_H

#include "date.h"
#include "structs.h"

/**
 * @brief Trim trailing spaces from a string.
 *
 * This function removes trailing spaces from a given string.
 *
 * @param str The string to be trimmed.
 */

void trimTrailingSpaces(char* str);

/**
 * @brief Validate the vaccine name.
 */
int is_valid_name(const char* name);

/**
 * @brief Parses the 'c' command to add a new vaccine lot.
 */
void parse_command_c(char* input, VaccineList* vaccine_list, Date current_date,
					 int language, int len);

/**
 * @brief Validates the input for the 'c' command.
 *
 * This function checks if the lot ID, vaccine name, date, and doses are valid.
 */
int validations_command_c(int language, char* lot_id, char* vaccine_name,
						  int day, int month, int year, int doses,
						  Date current_date, VaccineList* vaccine_list);

/**
 * @brief Adds a new vaccine lot to the vaccine list.
 */
void add_vaccine_lot(VaccineLot* lot, VaccineList* list, int language);

/**
 * @brief Updates the vaccine list with a new node.
 */
void update_vaccine_list(VaccineList* list, VaccineNode* new_node);

/**
 * @brief Compares two vaccine lots.
 */
int compare_lots(VaccineLot* lot1, VaccineLot* lot2);

/**
 * @brief Finds a vaccine lot by its name in the vaccine list.
 */
VaccineNode* find_vaccine_lot(VaccineList* list, const char* name);

/**
 * @brief Finds a vaccine lot by its ID in the vaccine list.
 */
VaccineNode* find_vaccine_lot_byId(VaccineList* list, const char* lot_id);

// remove the lot from the list
/**
 * @brief Removes a vaccine lot from the list.
 *
 * This function removes a vaccine lot (used in Inoculation.c  in comand_r).
 * If the lot is found in the inoculation list, it sets the doses available to
 * 0.
 *
 * @param list Pointer to the VaccineList structure.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param lot_id The ID of the lot to be removed.
 */
void remove_vaccine_lot(VaccineList* list, char* lot_id, int language);

/**
 * @brief Initializes the vaccine list.
 */
void initialize_vaccine_list(VaccineList* list);

/**
 * @brief Parses the 'l' command to list vaccine lots.
 */
void parse_command_l(char* input, VaccineList* vaccine_list, int language);

/**
 * @brief Prints all vaccines in the vaccine list.
 */
void print_all_vaccines(VaccineList* vaccine_list);

/**
 * @brief Processes the arguments and prints vaccine details.
 */
void print_listed_vaccines(const char* input, VaccineList* vaccine_list,
						   int language);

void print_vaccine_details(VaccineNode* found);

/**
 * @brief Validates the dose quantity.
 */
int is_valid_dose(int dose);


void parse_command_v(char* input, VaccineList* vaccine_list, int language, Date current_date);

int starts_with_lowercase(const char* name);



#endif
