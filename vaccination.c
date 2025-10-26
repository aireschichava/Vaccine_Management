#include "vaccination.h"
#include "date.h"	 // Include date-related functions
#include "structs.h" // Include struct definitions
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @file project.c
 * @brief This program manages vaccine lots and inoculations, allowing users to
 * add vaccine batches, list available vaccines, apply vaccines to users, remove
 * vaccine lots, delete inoculation records, list user inoculations, and update
 * the current date. The program uses linked lists to store vaccine and
 * inoculation data, and a hash table for efficient user inoculation lookups.
 * @author Aires Nélio Chichava,IST 1111179
 * @date April 1, 2025
 */


 int starts_with_lowercase(const char* name) {
    if (name == NULL || name[0] == '\0') {
        return 0; // Invalid or empty name
    }

    return (name[0] >= 'a' && name[0] <= 'z');
}



/**
 * @brief Trim trailing spaces from a string.
 *
 * This function removes trailing spaces from a given string.
 *
 * @param str The string to be trimmed.
 */
void trimTrailingSpaces(char* str) {
	int len = strlen(str);
	for (int i = len - 1; i >= 0; i--) {
		if (str[i] == ' ') {
			str[i] = '\0';
		} else {
			break;
		}
	}
}

/**
 * @brief Validate the vaccine name.
 *
 * This function checks if the vaccine name is valid.
 *
 * @param name The vaccine name to be validated.
 * @return 1 if the name is valid, 0 otherwise.
 */
int is_valid_name(const char* name) {
	if (name == NULL) {
		return 0;
	}

	size_t num_bytes = strlen(name);
	if (num_bytes == 0 || num_bytes > 50) {
		return 0;
	}

	if (strchr(name, '\n') || strchr(name, '\r') || strchr(name, '\t') ||
		strchr(name, ' ')) {
		return 0;
	}

	return 1;
}

/**
 * @brief Validate the lot ID.
 *
 * This function checks if the lot ID consists only of hexadecimal characters
 * and has a length of 20 characters.
 *
 * @param lot_id The lot ID to be validated.
 * @return 1 if the lot ID is valid, 0 otherwise.
 */
int is_valid_lot_id(const char* lot_id) {
	if (!lot_id) {
		return 0;
	}
	if (strlen(lot_id) > 20) {

		return 0;
	}

	for (int i = 0; lot_id[i]; i++) {
		if (!(lot_id[i] >= '0' && lot_id[i] <= '9') &&
			!(lot_id[i] >= 'A' && lot_id[i] <= 'F')) {
			return 0;
		}
	}
	return 1;
}

/**
 * @brief Validates the dose quantity.
 *
 * @param dose The dose value to validate.
 * @return 1 if the dose is valid, 0 otherwise.
 */
int is_valid_dose(int dose) {
	return dose > 0;
}

/**
 * @brief Parses the 'c' command to add a new vaccine lot.
 *
 * This function parses the input command to add a new vaccine lot to the
 * vaccine list. It validates the lot ID, date, vaccine name, and dose quantity
 * before adding the lot.
 *
 * @param input The input string containing the lot details.
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param current_date The current date.
 * @param language The language code for error messages.
 * @param len The length of the input string.
 */
void parse_command_c(char* input, VaccineList* vaccine_list, Date current_date,
					 int language, int len) {
	char lot_id[len], vaccine_name[len];
	int day, month, year, doses;

	sscanf(input, "c %s %d-%d-%d %d %[^\n]", lot_id, &day, &month, &year,
		   &doses, vaccine_name);

	// validate the input
	if (!validations_command_c(language, lot_id, vaccine_name, day, month, year,
							   doses, current_date, vaccine_list))
		return;

	VaccineLot* newLot = (VaccineLot*)malloc(sizeof(VaccineLot));
	if (newLot == NULL) {
		printf(language == 1 ? "sem memória\n" : "no memory\n");
		return;
	}

	strcpy(newLot->name, vaccine_name);
	trimTrailingSpaces(newLot->name);
	strcpy(newLot->lot_id, lot_id);
	newLot->day = day;
	newLot->month = month;
	newLot->year = year;
	newLot->doses_available = doses;
	newLot->doses_used = 0;

	// add the new lot to the vaccine list of vaccines
	add_vaccine_lot(newLot, vaccine_list, language);
}

/**
 * @brief Validates the input for the 'c' command.
 *
 * This function checks if the lot ID, vaccine name, date, and doses are valid.
 *
 * @param language The language code for error messages.
 * @param lot_id The lot ID to be validated.
 * @param vaccine_name The vaccine name to be validated.
 * @param day The day of the date to be validated.
 * @param month The month of the date to be validated.
 * @param year The year of the date to be validated.
 * @param doses The dose quantity to be validated.
 * @param current_date The current date for comparison.
 * @param vaccine_list Pointer to the VaccineList structure.
 */
int validations_command_c(int language, char* lot_id, char* vaccine_name,
						  int day, int month, int year, int doses,
						  Date current_date, VaccineList* vaccine_list) {
	if (vaccine_list->totalbatches >= 1000) {
		printf(language == 1 ? "demasiadas vacina\n" : "too many vaccines\n");
		return 0;
	}

	if (!is_valid_lot_id(lot_id)) {
		printf(language == 1 ? "lote inválido\n" : "invalid batch\n");
		return 0;
	}
	// Validate date and doses
	if (!is_valid_date(day, month, year, current_date)) {
		invalid_date_message(language);
		return 0;
	}
	// Check if the lot ID is valid
	if (!is_valid_name(vaccine_name)) {
		printf(language == 1 ? "nome inválido\n" : "invalid name\n");
		return 0;
	}

	// Check if the vaccine name is valid
	if (!is_valid_dose(doses)) {
		printf(language == 1 ? "quantidade inválida\n" : "invalid quantity\n");
		return 0;
	}

	if(starts_with_lowercase(vaccine_name)) { 
		printf("vaccine name should cannot begin with a lowercase letter\n");
		return 0;
	}

	return 1;
}

/**
 * @brief Checks if a vaccine lot is a duplicate.
 *
 * This function checks if the given vaccine lot ID already exists in the
 * vaccine list.
 *
 * @param list Pointer to the VaccineList structure.
 * @param lot Pointer to the VaccineLot structure to check for duplicates.
 * @param language The language code for error messages.
 * @return 1 if duplicate, 0 otherwise.
 */

int is_duplicate(VaccineList* list, VaccineLot* lot, int language) {

	VaccineNode* current = list->first;
	while (current != NULL) {
		if (strcmp(current->data.lot_id, lot->lot_id) == 0) {
			printf(language == 1 ? "número de lote duplicado\n"
								 : "duplicate batch number\n");
			free(lot);
			return 1;
		}
		current = current->next;
	}
	return 0;
}

/**
 * @brief Adds a new vaccine lot to the vaccine list.
 *
 * This function adds a new vaccine lot to the vaccine list. It checks for
 * duplicate lot IDs and inserts the lot in the correct position based on expiry
 * date and lot ID.
 *
 * @param lot Pointer to the VaccineLot structure to be added.
 * @param list Pointer to the VaccineList structure.
 * @param language The language code for error messages.
 */
void add_vaccine_lot(VaccineLot* lot, VaccineList* list, int language) {

	if (lot == NULL) {
		printf("ERROR: lot is NULL before inserting!\n");
		return;
	}

	// Check for duplicate lot ID
	if (is_duplicate(list, lot, language))
		return;

	VaccineNode* new_node = malloc(sizeof(VaccineNode));
	if (new_node == NULL) {
		printf(language == 1 ? "sem memória\n" : "no memory\n");
		return;
	}

	new_node->data = *lot;
	new_node->next = NULL;
	new_node->lot = lot;

	// insert the new node in list()
	update_vaccine_list(list, new_node);

	list->size++;
	list->totalbatches++;
	printf("%s\n", new_node->data.lot_id);
}

/**
 * @brief Updates the vaccine list by inserting a new node in the correct
 * position.
 *
 * This function inserts a new vaccine node into the vaccine list, maintaining
 * the order based on expiry date and lot ID.
 *
 * @param list Pointer to the VaccineList structure.
 * @param new_node Pointer to the VaccineNode to be inserted.
 */
void update_vaccine_list(VaccineList* list, VaccineNode* new_node) {
	if (list->first == NULL) {
		// List is empty, insert as the first and last node
		list->first = new_node;
		list->last = new_node;
	} else if (compare_lots(&new_node->data, &list->first->data) < 0) {
		// Insert at the beginning of the list
		new_node->next = list->first;
		list->first = new_node;
	} else {
		// Insert in the middle or end of the list
		VaccineNode* prev = NULL;
		VaccineNode* current = list->first;
		while (current != NULL &&
			   compare_lots(&new_node->data, &current->data) >= 0) {
			prev = current;
			current = current->next;
		}
		new_node->next = current;
		prev->next = new_node;

		if (current == NULL) {
			// Update the last node if inserted at the end
			list->last = new_node;
		}
	}
}

/**
 * @brief Compares two vaccine lots.
 *
 * This function compares two vaccine lots by expiry date and lot ID.
 *
 * @param lot1 Pointer to the first VaccineLot structure.
 * @param lot2 Pointer to the second VaccineLot structure.
 * @return An integer less than, equal to, or greater than zero if lot1 is less
 * than, equal to, or greater than lot2.
 */
int compare_lots(VaccineLot* lot1, VaccineLot* lot2) {
	if (lot1 == NULL || lot2 == NULL) {
		return 0;
	}

	int cmp = compare_dates(lot1->day, lot1->month, lot1->year, lot2->day,
							lot2->month, lot2->year);
	if (cmp != 0)
		return cmp;
	return strcmp(lot1->lot_id, lot2->lot_id);
}

/**
 * @brief Find a vaccine lot by name.
 *
 * This function searches for a vaccine lot in the vaccine list by the given
 * vaccine name.
 *
 * @param list Pointer to the VaccineList structure.
 * @param name The name of the vaccine to be found.
 * @return Pointer to the VaccineNode if found, NULL otherwise.
 */
VaccineNode* find_vaccine_lot(VaccineList* list, const char* name) {
	for (VaccineNode* current = list->first; current; current = current->next) {
		if (strcmp(current->data.name, name) == 0 &&
			current->data.doses_available > 0) {
			return current;
		}
	}
	return NULL;
}

/**
 * @brief Finds a vaccine lot by its ID in the vaccine list.
 *
 * @param list Pointer to the VaccineList structure.
 * @param lot_id The ID of the vaccine lot to find.
 * @return Pointer to the VaccineNode containing the vaccine lot, or NULL if not
 * found.
 */
VaccineNode* find_vaccine_lot_byId(VaccineList* list, const char* lot_id) {
	for (VaccineNode* current = list->first; current; current = current->next) {
		if (strcmp(current->data.lot_id, lot_id) == 0) {
			return current;
		}
	}
	return NULL;
}

/**
 * @brief Initializes the vaccine list.
 *
 * @param list Pointer to the VaccineList structure to initialize.
 */
void initialize_vaccine_list(VaccineList* list) {
	list->first = NULL;
	list->last = NULL;
	list->size = 0;
	list->totalbatches = 0;
	list->first_entry_order = NULL;
	list->last_entry_order = NULL;
}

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

void remove_vaccine_lot(VaccineList* list, char* lot_id, int language) {
	VaccineNode* current = list->first;
	VaccineNode* previous = NULL;

	while (current != NULL) {
		if (strcmp(current->data.lot_id, lot_id) == 0) {
			if (previous == NULL) {
				list->first = current->next;
			} else {
				previous->next = current->next;
			}

			printf("%d\n", current->data.doses_used);
			free(current->lot);
			free(current);
			list->totalbatches--;
			return;
		}
		previous = current;
		current = current->next;
	}

	printf(language == 1 ? "%s: lote inexistente\n" : "%s: no such batch\n",
		   lot_id);
}

/**
 * @brief List all vaccines or a specific vaccine.
 *
 * This function lists all vaccines in the vaccine list or a specific vaccine if
 * provided in the input command. The vaccines are listed in chronological order
 * of their expiry date and alphabetical order of their lot ID.
 *
 * @param input The input command containing the vaccine name (optional).
 * @param vaccine_list Pointer to the VaccineList structure.
 */

void parse_command_l(char* input, VaccineList* vaccine_list, int language) {
	// Check if the command was invoked without arguments
	if (strlen(input) < 2) {
		print_all_vaccines(vaccine_list);
		return;
	}

	// Process the provided arguments
	print_listed_vaccines(input, vaccine_list, language);
}

/**
 * @brief Prints all vaccines in the vaccine list.
 *
 * This function iterates through the vaccine list and prints all vaccines
 * in chronological order of their expiry date and alphabetical order of their
 * lot ID.
 *
 * @param vaccine_list Pointer to the VaccineList structure.
 */
void print_all_vaccines(VaccineList* vaccine_list) {
	VaccineNode* current = vaccine_list->first;

	while (current != NULL) {
		print_vaccine_details(current);
		current = current->next;
	}
}

/**
 * @brief Processes the arguments and prints vaccine details.
 *
 * This function iterates through the vaccine list and prints the details of the
 * specified vaccines. If a vaccine is not found, it prints an appropriate error
 * message.
 *
 * @param input The input string containing vaccine names.
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param language The language code for error messages (0 for English, 1 for
 * Portuguese).
 */
void print_listed_vaccines(const char* input, VaccineList* vaccine_list,
						   int language) {
	char vaccine_name[51];
	int offset = 0;
	VaccineNode* found;

	// Process the provided arguments
	while (sscanf(input + offset + 1, " %50s", vaccine_name) == 1) {
		offset += strlen(vaccine_name) + 1; // Move the offset

		found = vaccine_list->first;
		int found_any = 0;

		// Iterate over the list to find the vaccine
		while (found != NULL) {
			if (strcmp(found->data.name, vaccine_name) == 0) {
				// printf("%s %s %02d-%02d-%04d %d %d\n", found->data.name,
				// found->data.lot_id,
				//        found->data.day, found->data.month, found->data.year,
				//        found->data.doses_available, found->data.doses_used);
				print_vaccine_details(found);
				found_any = 1;
			}
			found = found->next; // Move to the next node
		}
		// Print error message if the vaccine is not found
		if (!found_any) {
			printf(language == 1 ? "%s: vacina inexistente\n"
								 : "%s: no such vaccine\n",
				   vaccine_name);
		}
	}
}

/**
 * @brief Prints the details of a vaccine.
 *
 * This function prints the details of a vaccine, including its name, lot ID,
 * expiry date, doses available, and doses used.
 *
 * @param vaccine Pointer to the VaccineLot structure containing the vaccine
 * details.
 */
void print_vaccine_details(VaccineNode* found) {
	printf("%s %s %02d-%02d-%04d %d %d\n", found->data.name, found->data.lot_id,
		   found->data.day, found->data.month, found->data.year,
		   found->data.doses_available, found->data.doses_used);
}



void parse_command_v(char* input, VaccineList* vaccine_list, int language, Date current_date) {
    char lot_id[21] = "";
    int day, month, year;
    VaccineNode* lot = NULL;

    // Parse the input command
    if (sscanf(input, "v %20s %d-%d-%d", lot_id, &day, &month, &year) != 4) {
        return;
    }

    // Validate the date
    if (!is_valid_date(day, month, year, current_date)) {
        invalid_date_message(language);
        return;
    }

    // Find the vaccine lot by ID
    lot = find_vaccine_lot_byId(vaccine_list, lot_id);
    if (lot == NULL) {
        printf(language == 1 ? "%s: lote inexistente\n" : "%s: no such batch\n", lot_id);
        return;
    }

    // Update the expiry date of the lot
    lot->data.day = day;
    lot->data.month = month;
    lot->data.year = year;

    printf(language == 1 ? "data de validade atualizada\n" : "expiry date updated\n");
}



