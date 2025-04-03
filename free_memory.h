#ifndef FREE_MEMORY_H
#define FREE_MEMORY_H

#include "structs.h" // For VaccineList, InoculationList, hashTable

/**
 * @brief Frees all memory allocated for the hash table.
 *
 * This function iterates through the hash table and frees all dynamically
 * allocated memory for the nodes in each bucket.
 *
 * @param hash_table Pointer to the hashTable structure to free.
 */
void free_hashTable(hashTable *hash_table);



/**
 * @brief Frees all memory allocated for the vaccine list, inoculation list, and hash table.
 *
 * This function frees all dynamically allocated memory for the VaccineList,
 * InoculationList, and hashTable structures, ensuring no memory leaks.
 *
 * @param vaccine_list Pointer to the VaccineList structure to free.
 * @param inoculation_list Pointer to the InoculationList structure to free.
 * @param hash_table Pointer to the hashTable structure to free.
 */
void free_memory(VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table);

#endif


