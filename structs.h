#ifndef STRUCTS_H
#define STRUCTS_H

#include <stddef.h>
#define INPUT_BUFFER_SIZE 102400 // Adjusted to a more reasonable size

/**
 * @file structs.h
 * @brief This program manages vaccine lots and inoculations, allowing users to
 * add vaccine batches, list available vaccines, apply vaccines to users, remove
 * vaccine lots, delete inoculation records, list user inoculations, and update
 * the current date. The program uses linked lists to store vaccine and
 * inoculation data, and a hash table for efficient user inoculation lookups.
 * @author Aires Nélio Chichava,IST 1111179
 * @date April 1, 2025
 */

/**
 * @struct Date
 * @brief Represents a date with day, month, year, and a flag for validation.
 */
typedef struct Date {
	int year;
	int month;
	int day;
	int is_d; // A flag for strict date validation (1 for strict, 0 otherwise)
} Date;

/**
 * @struct VaccineLot
 * @brief Represents a vaccine lot with details about its ID, name, and doses.
 */
typedef struct VaccineLot {
	char name[51];
	char lot_id[21];
	int day, month, year;
	int doses_available;
	int doses_used;
} VaccineLot;

/**
 * @struct Inoculation
 * @brief Represents an inoculation record for a user.
 */
typedef struct Inoculation {
	char* user;
	char lot_id[21];
	int day, month, year;
} Inoculation;

/**
 * @struct VaccineNode
 * @brief Represents a node in the vaccine list, storing vaccine lot data.
 */
typedef struct VaccineNode {
	VaccineLot data;
	VaccineLot* lot;
	struct VaccineNode* next;
} VaccineNode;

/**
 * @struct InoculationNode
 * @brief Represents a node in the inoculation list, storing inoculation data.
 */
typedef struct InoculationNode {
	Inoculation data;
	struct InoculationNode* next;
} InoculationNode;

/**
 * @struct VaccineList
 * @brief Represents a linked list of vaccine lots.
 */
typedef struct VaccineList {
	VaccineNode* first;
	VaccineNode* last;
	VaccineNode* first_entry_order;
	VaccineNode* last_entry_order;
	int size;
	int totalbatches;
} VaccineList;

/**
 * @struct InoculationList
 * @brief Represents a linked list of inoculation records.
 */
typedef struct InoculationList {
	InoculationNode* first;
	InoculationNode* last;
} InoculationList;

/**
 * @struct inoNode_hTable
 * @brief Represents a node in the hash table for inoculation records.
 */
typedef struct inoNode_hTable {
	int key;
	InoculationNode* value;
	struct inoNode_hTable* next;
	char vaccine_name[51];
} inoNode_hTable;

/**
 * @struct hashTable
 * @brief Represents a hash table for storing inoculation records.
 */
typedef struct hashTable {
	inoNode_hTable* table[19997]; // Prime number, closest to 20000
	int capacity;
} hashTable;

#endif // STRUCTS_H

// End of structs.h
