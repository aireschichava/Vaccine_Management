#ifndef INOCULATION_H
#define INOCULATION_H

#include "structs.h"
#include "date.h" 
#define INPUT_BUFFER_SIZE 102400


/**
 * @brief Parses the 'a' command to apply a vaccine to a user.
 */
void parse_command_a(char* input, VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language);

/**
 * @brief Checks if a user has already been vaccinated.
 */
int was_already_vaccinated(hashTable *hashTable, char *user, char *vaccine_name, Date current_date);

/**
 * @brief Finds an inoculation by lot ID.
 */
/**
 * @brief Parses the 'r' command to remove a vaccine lot.
 */
void parse_command_r(VaccineList* list, InoculationList* inoculation_list, char* lot_id, int language);

/**
 * @brief Parses the 'd' command to delete inoculations.
 */
void parse_command_d(char *input, hashTable *hashTable, InoculationList *inoculation_list, Date current_date, int language);

/**
 * @brief Parses the 'u' command to list user inoculations.
 */
void parse_command_u(char* input, InoculationList* list, int language);

/**
 * @brief Hash function for the username.
 */
unsigned long hash_username(const char *username);

/**
 * @brief Inserts a node into the hash table.
 */
void insert_hashTable(hashTable *hashTable, InoculationNode *value, char *vaccine_name);


void initialize_hashTable(hashTable *hashTable);
/**
 * @brief Initializes the hash table.
 */


/**
 * @brief Initializes an inoculation record.
 */

 /**
 * @brief Initializes the inoculation list.
 */
void initialize_inoculation_list(InoculationList *list);

void initialize_inoculation(Inoculation* inoculation);

/**
 * @brief Initializes the vaccine list.
 */
void initialize_vaccine_list(VaccineList *list);


/**
 * @brief Removes a user from the hash table.
 */
void remove_user_in_hT(hashTable *hashTable, const char *user);

/**
 * @brief Removes a user from the hash table on a specific date.
 */
void remove_user_in_hT_date(hashTable *hashTable, const char *user, int day, int month, int year);

/**
 * @brief Removes a user from the hash table for a specific lot.
 */
void remove_user_in_hT_lot(hashTable *hashTable, const char *user, const char *lot_id);

/**
 * @brief Removes a user from the inoculation list.
 */
void remove_user_ino_nodes(InoculationNode *current, InoculationList *inoculation_list, char *user, int language);

/**
 * @brief Removes a user from the inoculation list on a specific date.
 */
void remove_user_ino_nodes_date(InoculationNode *current, InoculationList *inoculation_list, char *user, int language, int day, int month, int year);

/**
 * @brief Removes a user from the inoculation list for a specific lot.
 */
void remove_user_ino_nodes_lot(InoculationNode *current, InoculationList *inoculation_list, char *user, int language, int day, int month, int year, char *lot_id);

#endif
