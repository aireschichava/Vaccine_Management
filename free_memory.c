#include "free_memory.h" // For function declarations
#include "structs.h"	 // For VaccineList, InoculationList, hashTable
#include <stdlib.h>		 // For free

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

/**
 * @brief Free the memory allocated for the hash table.
 *
 * This function frees all the memory allocated for the `inoNode_hTable` nodes
 * in the hash table, including the linked lists in each bucket.
 *
 * @param hash_table Pointer to the hashTable structure.
 */
void free_hashTable(hashTable* hash_table) {
	if (!hash_table) {
		return; // If the hash table is NULL, there's nothing to free
	}

	for (int i = 0; i < hash_table->capacity; i++) {
		inoNode_hTable* current = hash_table->table[i];
		while (current != NULL) {
			inoNode_hTable* temp = current;
			current = current->next;
			free(temp); // Free each node in the linked list
		}
		hash_table->table[i] = NULL; // Set the bucket to NULL after freeing
	}
}

/**
 * @brief Free the memory allocated for the vaccine and inoculation lists.
 *
 * This function frees the memory allocated for the nodes in both the
 * VaccineList and InoculationList. It iterates through each list, freeing the
 * memory for each node and setting the list pointers to NULL.
 *
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param hash_table Pointer to the hashTable structure.
 */
void free_memory(VaccineList* vaccine_list, InoculationList* inoculation_list,
				 hashTable* hash_table) {
	// Free the vaccine list
	while (vaccine_list->first != NULL) {
		VaccineNode* temp = vaccine_list->first;
		vaccine_list->first = vaccine_list->first->next;

		if (temp->lot != NULL) {
			free(temp->lot); // Free the dynamically allocated VaccineLot
		}
		free(temp); // Free the VaccineNode
	}

	// Free the inoculation list
	while (inoculation_list->first != NULL) {
		InoculationNode* temp = inoculation_list->first;
		inoculation_list->first = inoculation_list->first->next;

		if (temp->data.user != NULL) {
			free(temp->data.user); // Free the dynamically allocated user string
		}
		free(temp); // Free the InoculationNode
	}

	// Free the hash table
	free_hashTable(hash_table);
}
