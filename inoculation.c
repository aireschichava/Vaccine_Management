#include <stdio.h>      // For printf, sscanf
#include <stdlib.h>     // For malloc, free
#include <string.h>     // For strcmp, strcpy, strlen

#include "structs.h"    // For VaccineList, InoculationList, hashTable, Date, etc.
#include "date.h"       // For is_valid_date, compare_dates, invalid_date_message
#include "inoculation.h" // For function declarations in this file
#include "vaccination.h"



/**
 * @brief Initializes an inoculation record.
 *
 * This function initializes an Inoculation structure by setting its fields to default values.
 *
 * @param inoculation Pointer to the Inoculation structure to be initialized.
 */

void initialize_inoculation(Inoculation* inoculation) {
    inoculation->user = NULL;
    strcpy(inoculation->lot_id, "");
    inoculation->day = 0;
    inoculation->month = 0;
    inoculation->year = 0;
}

/**
 * @brief Initialize the inoculation list.
 *
 * This function initializes the inoculation list by setting the first and last pointers to NULL.
 *
 * @param list Pointer to the InoculationList structure.
 */
void initialize_inoculation_list(InoculationList *list) {
    list->first = NULL;
    list->last = NULL;
}

void initialize_hashTable(hashTable *hashTable) {
    hashTable->capacity = 19997;
    for (int i = 0; i < hashTable->capacity; i++) {
        hashTable->table[i] = NULL;
    }
}
/**
 * @brief Find an inoculation by lot ID.
 *
 * This function searches for an inoculation in the inoculation list by the given lot ID.
 *
 * @param list Pointer to the InoculationList structure.
 * @param lot_id The ID of the lot to be found.
 * @return Pointer to the InoculationNode if found, NULL otherwise.
 */
 InoculationNode* find_inoculation(InoculationList *list, const char *lot_id) {
    for (InoculationNode *current = list->first; current; current = current->next) {
        if (strcmp(current->data.lot_id, lot_id) == 0) {
            return current;
        }
    }
    return NULL;
}


/**
 * @brief Check if a user has already been vaccinated with a specific vaccine on a specific date.
 *
 * This function checks if a user has already been vaccinated with the same vaccine on the same date.
 *
 * @param list Pointer to the InoculationList structure.
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param user The user name.
 * @param vaccine_name The vaccine name.
 * @param current_date The current date.
 * @return 1 if the user has already been vaccinated, 0 otherwise.
 */
 int was_already_vaccinated(hashTable *hashTable, char *user, char *vaccine_name, Date current_date) {
    // Check if the hash table, user, or vaccine_name is NULL
    if (hashTable == NULL || user == NULL || vaccine_name == NULL || hashTable->capacity <= 0) {
        return 0; // Cannot determine vaccination status
    }

    // Look up the user in the hash table
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *ht_node = hashTable->table[key];

    // Traverse the hash table bucket for the user
    while (ht_node != NULL) {
        // Check if the vaccine name matches
        if (strcmp(ht_node->vaccine_name, vaccine_name) == 0) {
            // Check if the user matches
            if (ht_node->value != NULL && ht_node->value->data.user != NULL &&
                strcmp(ht_node->value->data.user, user) == 0) {
                // Check if the date matches
                if (compare_dates(ht_node->value->data.day, ht_node->value->data.month, ht_node->value->data.year,
                                  current_date.day, current_date.month, current_date.year) == 0) {
                    return 1; // User has been vaccinated
                }
            }
        }
        ht_node = ht_node->next;
    }
    return 0; // User has not been vaccinated
}

/**
 * @brief Hash function for the username.
 *
 * This function generates a hash value for a given username.
 *
 * @param username The username to be hashed.
 * @return The hash value of the username.
 */
unsigned long hash_username(const char *username) {
    unsigned long hash = 5381;
    int c;

    while ((c = *username++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash;
}


/**
 * @brief Insert a node into the hash table.
 *
 * This function inserts a node into the hash table.
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param value Pointer to the InoculationNode structure to be inserted.
 */
void insert_hashTable(hashTable *hashTable, InoculationNode *value, char *vaccine_name) {
    
    if (!hashTable || !value) {
        return; // Return failure if hashTable or value is NULL
    }
    int key = hash_username(value->data.user) % hashTable->capacity;
  
    //the hash tbale is a table of pointers of inoNode_hTable node so we need to allocate memory for each node
    inoNode_hTable *new_node =(inoNode_hTable *) malloc(sizeof(inoNode_hTable));//need to freeee
    
    //each inNode_hTable node has a key and a value and a pointer to the next node
    new_node->key = key;
    new_node->value = value;
    strcpy(new_node->vaccine_name,vaccine_name);
    new_node->next = NULL; 

    if (hashTable->table[key]==NULL)
    { // No collision: directly assign the new node
      hashTable->table[key]=new_node;
        return;
    }
    else
    {// Collision Handling: Chaining with Linked List, insert at the beginning
        //hashTable->table[key]; gives us the first node of the linked list
        new_node->next = hashTable->table[key];
        hashTable->table[key] = new_node;//replaces the first node of the linked list with the new node
        return;
    }
   
}

/**
 * @brief Find a node in the hash table.
 *
 * This function finds a node in the hash table by the given username.
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param username The username to be found.
 * @return Pointer to the InoculationNode if found, NULL otherwise.
 */

InoculationNode* find_user_hashTable(hashTable *hashTable, const char *username) {
    if (!hashTable) {
        return NULL; // Return failure if hashTable is NULL
    }
    int key = hash_username(username) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    while (current != NULL) {
        if (strcmp(current->value->data.user, username) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}


/**
 * @brief Apply a vaccine to a user.
 *
 * This function applies a vaccine to a user by finding the best available lot and updating the inoculation list.
 * It also checks if the user has already been vaccinated with the same vaccine on the same date.
 *
 * @param input The input command containing the user name and vaccine name.
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param current_date The current date.
 */
 void parse_command_a(char* input, VaccineList *vaccine_list, 
    InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language) {
    char user[INPUT_BUFFER_SIZE] = {0};
    char vaccine_name[51] = {0};
    Inoculation ino = {0};
    initialize_inoculation(&ino);

    // Parse input
    if (sscanf(input, "a \"%[^\"]\" %50s", user, vaccine_name) != 2) {
        sscanf(input, "a %s %s", user, vaccine_name);
    }

    // Find the best lot
    VaccineNode *current = vaccine_list->first;
    VaccineNode *best_lot = NULL;
    while (current != NULL) {
        if (strcmp(current->data.name, vaccine_name) == 0 &&
            current->data.doses_available > 0 &&
            compare_dates(current->data.day, current->data.month, current->data.year,
                          current_date.day, current_date.month, current_date.year) >= 0) {
            if (best_lot == NULL ||
                compare_dates(current->data.day, current->data.month, current->data.year,
                              best_lot->data.day, best_lot->data.month, best_lot->data.year) < 0) {
                                //here we compared the the lot that we are looping at the momemnt with the lot 
                                //that we had selected as the best lot
                                //incase we do'nt have a best lot yet, then the best lot is the current lot 
                best_lot = current;
            }
        }
        current = current->next;
    }

    // Handle no stock
    if (best_lot == NULL) {
        printf(language == 1 ? "esgotado\n" : "no stock\n");
        return;
    }

    // Check if user is already vaccinated
    if (hash_table != NULL && was_already_vaccinated(hash_table, user, vaccine_name, current_date)) {
        printf(language == 1 ? "já vacinado\n" : "already vaccinated\n");
        return;
    }

    // Update vaccine lot
    best_lot->data.doses_available--;
    best_lot->data.doses_used++;

    // Create inoculation
    ino.user = (char*)malloc(strlen(user) + 1);
    if (ino.user == NULL) {
        printf(language == 1 ? "sem memória\n" : "No memory.\n");
        return;
    }
    strcpy(ino.user, user);
    strcpy(ino.lot_id, best_lot->data.lot_id);
    ino.day = current_date.day;
    ino.month = current_date.month;
    ino.year = current_date.year;

    InoculationNode *new_inoculation = malloc(sizeof(InoculationNode));
    if (new_inoculation == NULL) {
        printf(language == 1 ? "sem memória\n" : "No memory.\n");
        free(ino.user);
        return;
    }

    new_inoculation->data = ino;
    new_inoculation->next = NULL;

    // Insert into inoculation list
    if (inoculation_list->first == NULL) {
        inoculation_list->first = new_inoculation;
        inoculation_list->last = new_inoculation;
    } else {
        inoculation_list->last->next = new_inoculation;
        inoculation_list->last = new_inoculation;
    }

    // Insert into hash table the nodes for better lookup
    insert_hashTable(hash_table, new_inoculation ,vaccine_name);

    // Print the lot ID
    printf("%s\n", best_lot->data.lot_id);
}

/**
 * @brief Remove a vaccine lot from the list.
 *
 * This function removes a vaccine lot from the list if it is not found in the inoculation list.
 * If the lot is found in the inoculation list, it sets the doses available to 0.
 *
 * @param list Pointer to the VaccineList structure.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param lot_id The ID of the lot to be removed.
 */
void parse_command_r(VaccineList* list, InoculationList* inoculation_list, char* lot_id, int language) {
    VaccineNode *current = list->first;
    VaccineNode *previous = NULL, *to_remove = NULL;

    if (current == NULL) {
        if (language == 1)
                printf("%s: lote inexistente\n", lot_id);
            else
                printf("%s: no such batch\n", lot_id);
            return;
    }

    trimTrailingSpaces(current->data.lot_id);
    trimTrailingSpaces(lot_id);

    if (find_inoculation(inoculation_list, lot_id) != NULL) {
        to_remove = find_vaccine_lot_byId(list, lot_id);
        if (to_remove == NULL) {
            if (language == 1)
                printf("%s: lote inexistente\n", lot_id);
            else
                printf("%s: no such batch\n", lot_id);
            return;
        }
        printf("%d\n", to_remove->data.doses_used);
        to_remove->data.doses_available = 0;
        return;
    }
    //removing the lot if it is not found in the inoculation list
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
    if (language == 1)
        printf("%s: lote inexistente\n", lot_id);
    else
        printf("%s: no such batch\n", lot_id);
}



/**
 * @brief Remove a user from the hash table.
 *
 * This function removes a user from the ino nodes by traversing the linked list(all records).
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param user The user name to be removed.
 */
 void remove_user_ino_nodes(InoculationNode *current, 
    InoculationList *inoculation_list, char *user, int language) {
    int count = 0;
    InoculationNode *prev, *temp;

    // Remove all inoculations of the user in the inoculation list
    prev = NULL; // Initialize prev to NULL
    while (current != NULL) {
        if (strcmp(current->data.user, user) == 0) {
            temp = current;
            if (prev == NULL) {
                inoculation_list->first = current->next;
            } else {
                prev->next = current->next;
            }
            current = current->next; // Advance current *before* freeing temp
            free(temp->data.user);
            free(temp);
            count++;
            continue;
        } else {
            prev = current;
            current = current->next;
        }
    }

    if (count == 0) {
        if (language == 1)
            printf("%s: utente inexistente\n", user);
        else
            printf("%s: no such user\n", user);
    }
    if (count > 0) {
        printf("%d\n", count);
    }
    return;
}
/**
 * @brief Remove a user from the inoNodes on a specific date.
 *
 * This function removes a user from the inoculation_list on a specific date by traversing the linked list in the bucket.
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param user The username to be removed.
 * @param day The day of the inoculation.
 * @param month The month of the inoculation.
 * @param year The year of the inoculation.
 */
void remove_user_ino_nodes_date(InoculationNode *current, 
    InoculationList *inoculation_list, char *user, int language,int day, int month, int year) {
    int count = 0,record_found=0,user_found=0;
    InoculationNode *prev, *temp;

    // Remove all inoculations of the user in the inoculation list
    prev = NULL; // Initialize prev to NULL
    while (current != NULL) {
        if (strcmp(current->data.user, user) == 0) {
            user_found = 1;
            if (compare_dates(current->data.year, current->data.month, 
                current->data.day, year, month, day) == 0) {
                record_found = 1;

                // Remove the inoculation from the hash table on the same date in ht
               
                // Remove the inoculation from the inoculation list
                temp = current;
                if (prev == NULL) {
                    inoculation_list->first = current->next;
                } else {
                    prev->next = current->next;
                }
                current = current->next;
                free(temp->data.user);
                free(temp);
                count++;
                continue;
            }
        }
        prev = current;
        current = current->next;
    }
    if (!user_found) {
        if (language == 1)
            printf("%s: utente inexistente\n", user);
        else
            printf("%s: no such user\n", user);

    } else if (!record_found) {
        printf("%d\n", count);
    }
    if (count > 0) {
        printf("%d\n", count);
    }
    return;
}


/**
 * @brief Remove a user from the inoculation list for a specific lot.
 *
 * This function removes a user from the inoculation list for a specific lot by traversing the linked list.
 *
 * @param current Pointer to the current InoculationNode in the list.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param hash_table Pointer to the hashTable structure.
 * @param user The username to be removed.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 * @param day The day of the inoculation.
 * @param month The month of the inoculation.
 * @param year The year of the inoculation.
 * @param lot_id The ID of the lot to be removed.
 */
void remove_user_ino_nodes_lot(InoculationNode *current, InoculationList *inoculation_list,
     char *user, int language,int day, int month, int year, char *lot_id) {
    int count = 0,record_found=0,user_found=0;
    InoculationNode *prev=NULL, *temp=NULL; 

    // Remove all inoculations of the user in the inoculation list
// Initialize prev to NULL
           
    while (current != NULL) {
        if (strcmp(current->data.user, user) == 0) {
            user_found = 1;
            if (compare_dates(current->data.year, current->data.month,
                 current->data.day, year, month, day) == 0) {
                record_found = 1;

                if (strcmp(current->data.lot_id, lot_id) == 0) {
                    temp = current;
                    if (prev == NULL) {
                        inoculation_list->first = current->next;
                    } else {
                        prev->next = current->next;
                    }
                    current = current->next;
                    free(temp->data.user);
                    free(temp);
                    count++;
                    continue;
                }
            }
        }
        prev = current;
        current = current->next;
    }

    if (!user_found) {
        if (language == 1)
            printf("%s: utente inexistente\n", user);
        else
            printf("%s: no such user\n", user);
     
    } else if (!record_found) {
        if (language == 1)
            printf("lote inválido\n");
        else
            printf("invalid date\n");
        
    } else if (count == 0) {
        if (language == 1)
            printf("%s: lote inexistente\n", lot_id);
        else
            printf("%s: no such batch\n", lot_id);
    }
    if (count > 0) {
        printf("%d\n", count);
    }
 
    return; 
}



/**
 * @brief Remove a user from the hash table, its for command d but for the hash table elements
 *
 *we remove all the users htnodes in the hash table since we are deleting all theyre  records
 * This function removes a user from the hash table by traversing the linked list in the bucket.
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param user The username to be removed.
 */

void remove_user_in_hT(hashTable *hashTable, const char *user) {
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    inoNode_hTable *prev = NULL;

    while (current != NULL) {
        if (current->value && current->value->data.user && strcmp(current->value->data.user, user) == 0) {
            if (prev == NULL) {
                hashTable->table[key] = current->next;
            } else {
                prev->next = current->next;
            }
            inoNode_hTable *temp = current;
            current = current->next;
            free(temp);
        } else {
            prev = current;
            current = current->next;
        }
    }
}

/**
 * @brief Remove a user from the hash table on a specific date.
 *
 * This function removes a user from the hash table on a specific date by traversing the linked list in the bucket.
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param user The username to be removed.
 * @param day The day of the inoculation.
 * @param month The month of the inoculation.
 * @param year The year of the inoculation.
 */
void remove_user_in_hT_date(hashTable *hashTable, const char *user, int day, int month, int year) {
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    inoNode_hTable *prev = NULL;

    while (current != NULL) {
        if (current->value && current->value->data.user && strcmp(current->value->data.user, user) == 0 &&
            current->value->data.day == day && current->value->data.month == month &&
             current->value->data.year == year) {

            if (prev == NULL) {
                hashTable->table[key] = current->next;
            } else {
                prev->next = current->next;
            }
            inoNode_hTable *temp = current;
            current = current->next;
            free(temp);
        } else {
            prev = current;
            current = current->next;
        }
    }
}

/**
 * @brief Remove a user from the hash table for a specific lot.
 *
 * This function removes a user from the hash table for a specific lot by traversing the linked list in the bucket.
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param user The username to be removed.
 * @param lot_id The ID of the lot to be removed.
 */
void remove_user_in_hT_lot(hashTable *hashTable, const char *user, const char *lot_id) {
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    inoNode_hTable *prev = NULL;

    while (current != NULL) {
        if (current->value && current->value->data.user && strcmp(current->value->data.user, user) == 0 &&
            strcmp(current->value->data.lot_id, lot_id) == 0) {
            if (prev == NULL) {
                hashTable->table[key] = current->next;
            } else {
                prev->next = current->next;
            }
            inoNode_hTable *temp = current;
            current = current->next;
            free(temp);
        } else {
            prev = current;
            current = current->next;
        }
    }
}


/**
 * @brief Parse and execute the command to delete inoculations.
 *
 * This function parses the input command to delete inoculations from the inoculation list.
 * It can delete all inoculations of a user, all inoculations on a specific date, or a specific inoculation.
 *
 * @param input The input command containing the deletion details.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param current_date The current date.
 */
 void parse_command_d(char *input,hashTable *hash_table, InoculationList *inoculation_list,
     Date current_date, int language) {
    char user[INPUT_BUFFER_SIZE], lot_id[21] = "";
    int day, month, year,parsed = 0;  // Contador de inoculações apagadas
    InoculationNode *current = inoculation_list->first;

    current_date.is_d = 1;
    
    parsed = sscanf(input, "d \"%[^\"]\" %d-%d-%d %20s", user, &day, &month, &year, lot_id);
    if (parsed==0) { 
        parsed = sscanf(input, "d %200s %d-%d-%d %20s", user, &day, &month, &year, lot_id);
    }
      if (parsed == 1) {
        // Remove all inoculations of the user on hash tablein(hashTable,user);
        remove_user_in_hT(hash_table, user);
    
        //remove the user from the inoculation nodes(all inos with the user name)
        remove_user_ino_nodes(current,inoculation_list,user,language);
        return;
    }
    //remove all inos for the user on that specific date 4 because we get the name and the day,month and year
    else if (parsed == 4) {
        if (!is_valid_date(day, month, year,current_date)) {
            
            invalid_date_message(language);
            return;
        }

        //remove all inoculation for a specific user on a specific date inside the hashtable
        remove_user_in_hT_date(hash_table, user,day, month, year);

         //remove all inoculation for a specific user on a specific date inside the inocualtion_list
        remove_user_ino_nodes_date(current, inoculation_list, user,language, day , month, year);
        return;
    }
    //remove inos for a specific user on a specific date for a specific lot
    else if (parsed == 5) {
        if (!is_valid_date(day, month, year,current_date)) {
            
            invalid_date_message(language);
            return;
        }
                // Remove the inoculation from the hash table on the same date in ht for a specific lot
        remove_user_in_hT_lot(hash_table, user,lot_id);

        //remove inoculations for a specific user on a specific date and a specific lot
        remove_user_ino_nodes_lot(current, inoculation_list, user, language, day, month, year, lot_id);
    }
 }


/**
 * @brief List all inoculations for a specific user.
 *
 * This function lists all inoculations for a specific user in the inoculation list.
 * The inoculations are printed in the format: user lot_id day-month-year.
 *
 * @param input The name of the user.
 * @param list Pointer to the InoculationList structure.
 */

 void parse_command_u(char* input, InoculationList* list, int language) {
    InoculationNode* current = list->first;
    int count = 0;
    char name[INPUT_BUFFER_SIZE] = "";

    if (sscanf(input, "u \"%[^\"]\"", name) != 1) {
        sscanf(input, "u %s", name);
    }

    if (strlen(name) == 0) {
        // Print all inoculations if no name is provided
        while (current != NULL) {
            printf("%s %s %02d-%02d-%04d\n", current->data.user,
                 current->data.lot_id, current->data.day, current->data.month, current->data.year);
            current = current->next;
        }
        return;
    }

    current = list->first;
    while (current != NULL) {
        if (strcmp(current->data.user, name) == 0) {
            printf("%s %s %02d-%02d-%04d\n", current->data.user,
                 current->data.lot_id, current->data.day, current->data.month, current->data.year);
            count++;
        }
        current = current->next;
    }

    if (count == 0) {
        if (language == 1)
            printf("%s: utente inexistente\n", name);
        else
            printf("%s: no such user\n", name);
    }
}
