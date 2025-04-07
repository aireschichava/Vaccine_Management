#ifndef INOCULATION_H
#define INOCULATION_H

#include "date.h"
#include "structs.h"

/**
 * @brief Parses the 'a' command to apply a vaccine to a user.
 */
void parse_command_a(char* input, VaccineList* vaccine_list,
					 InoculationList* inoculation_list, hashTable* hash_table,
					 Date current_date, int language);

/**
 * @brief Finds the best available vaccine lot for a user.
 * This function finds the best available vaccine lot for a user based on the
 * current date and the lot's expiration date.
 */
VaccineNode* find_best_lot(VaccineList* vaccine_list, const char* vaccine_name,
						   Date current_date);

/**
 * @brief Checks if a user has already been vaccinated.
 */
int was_already_vaccinated(hashTable* hashTable, char* user, char* vaccine_name,
						   Date current_date);

/**
 * @brief Creates a new inoculation node.
 * This function creates a new inoculation node with the given user, lot ID, and
 date.

 */
InoculationNode* create_inoculation_node(const char* user,
										 VaccineNode* best_lot,
										 Date current_date, int language);

/**
 * @brief inserts in inoculation list the ino.
 */
void insert_in_inoculation_list(InoculationList* list,
								InoculationNode* new_inoculation);

/**
 * @brief Finds an inoculation by lot ID.
 */
/**
 * @brief Parses the 'r' command to remove a vaccine lot.
 */
void parse_command_r(VaccineList* list, InoculationList* inoculation_list,
					 char* lot_id, int language);

/**
 * @brief Parses the 'd' command to delete inoculations.
 */
void parse_command_d(char* input, hashTable* hashTable,
					 InoculationList* inoculation_list, Date current_date,
					 int language);

/**
 * @brief Handles the removal of inoculations for a user.
 * This function removes all inoculations for a user from the hash table and the
 * inoculation list.
 */
void handle_remove_all(char* user, hashTable* hash_table,
					   InoculationNode* current, InoculationList* list,
					   int lang);

/**
 * @brief Handles the removal of inoculations for a user on a specific date.
 * This function removes all inoculations for a user on a specific date from the
 * hash table and the inoculation list.
 */
void handle_remove_by_date(char* user, int day, int month, int year,
						   hashTable* hash_table, InoculationNode* current,
						   InoculationList* list, int lang, Date current_date);

/**
 * @brief Handles the removal of inoculations for a user on a specific date and
 * lot. This function removes all inoculations for a user on a specific date and
 * lot from the hash table and the inoculation list.
 */
void handle_remove_by_date_and_lot(char* user, int day, int month, int year,
								   char* lot_id, hashTable* hash_table,
								   InoculationNode* current,
								   InoculationList* list, int lang,
								   Date current_date);

/**
 * @brief Parses the 'u' command to list user inoculations.
 */
void parse_command_u(char* input, InoculationList* list, int language);

/**
 * @brief Prints the inoculation list.(command u helper)
 */
void print_all_inoculations(InoculationList* list);

/**
 * @brief Prints the inoculation list for a specific user. (command u helper)
 */
void print_user_inoculations(InoculationList* list, char* name, int language);

/**
 * @brief Prints the removal status of a user.
 */
void print_removal_status(int user_found, int record_found, int count,
						  const char* user, const char* lot_id, int language);

/**
 * @brief Hash function for the username.
 */
unsigned long hash_username(const char* username);

/**
 * @brief Inserts a node into the hash table.
 */
void insert_hashTable(hashTable* hashTable, InoculationNode* value,
					  char* vaccine_name);

/**
 * @brief Initializes the hash table.
 */

void initialize_hashTable(hashTable* hashTable);

/**
 * @brief Initializes an inoculation record.
 */

void initialize_inoculation(Inoculation* inoculation);

/**
 * @brief Initializes the inoculation list.
 */
void initialize_inoculation_list(InoculationList* list);

/**
 * @brief Initializes the vaccine list.
 */
void initialize_vaccine_list(VaccineList* list);

/**
 * @brief Removes a user from the hash table.
 */
void remove_user_in_hT(hashTable* hashTable, const char* user);

/**
 * @brief Removes a user from the hash table on a specific date.
 */
void remove_user_in_hT_date(hashTable* hashTable, const char* user, int day,
							int month, int year);

/**
 * @brief Removes a user from the hash table for a specific lot.
 */
void remove_user_in_hT_lot(hashTable* hashTable, const char* user,
						   const char* lot_id);

/**
 * @brief Removes a user from the inoculation list.
 */
void remove_user_ino_nodes(InoculationNode* current,
						   InoculationList* inoculation_list, char* user,
						   int language);

/**
 * @brief Removes the current node from the inoculation list.
 */
void remove_current_node(InoculationList* inoculation_list,
						 InoculationNode** current, InoculationNode** prev);

/**
 * @brief Removes a user from the inoculation list on a specific date.
 */
void remove_user_ino_nodes_date(InoculationNode* current,
								InoculationList* inoculation_list, char* user,
								int language, int day, int month, int year);

/**
 * @brief Removes a user from the inoculation list for a specific lot.
 */
void remove_user_ino_nodes_lot(InoculationNode* current,
							   InoculationList* inoculation_list, char* user,
							   int language, int day, int month, int year,
							   char* lot_id);

/**
 * @brief Prints messages based on the outcome of an operation.
 * This function prints appropriate messages based on whether the user was
 * found, whether a record was found, and the number of records processed.
 */
void print_record_messages(int user_found, int record_found, int count,
						   int language, char* user);

#endif
