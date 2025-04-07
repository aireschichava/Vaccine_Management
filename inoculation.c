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

void initialize_inoculation(Inoculation* inoculation)
{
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
void initialize_inoculation_list(InoculationList *list)
{
    list->first = NULL;
    list->last = NULL;
}

void initialize_hashTable(hashTable *hashTable)
{
    hashTable->capacity = 19997;
    for (int i = 0; i < hashTable->capacity; i++) {
        hashTable->table[i] = NULL;
    }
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
    InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language)
{
    char user[INPUT_BUFFER_SIZE] = {0};
    char vaccine_name[51] = {0};
    VaccineNode *best_lot = NULL;
    InoculationNode *new_inoculation;

    if (sscanf(input, "a \"%[^\"]\" %50s", user, vaccine_name) != 2)
    {
        sscanf(input, "a %s %s", user, vaccine_name);
    }

    // Find the best lot( closest to expiration date but not expired)
    best_lot=find_best_lot(vaccine_list, vaccine_name, current_date);
    if (best_lot == NULL)
    {
        printf(language == 1 ? "esgotado\n" : "no stock\n");
        return;
    }
    if (hash_table != NULL && was_already_vaccinated(hash_table, user, vaccine_name, current_date))
    {
        printf(language == 1 ? "já vacinado\n" : "already vaccinated\n");
        return;
    }

    new_inoculation = create_inoculation_node(user, best_lot, current_date, language);
    if (new_inoculation == NULL) {
        return;
    }
    insert_in_inoculation_list(inoculation_list, new_inoculation);
    insert_hashTable(hash_table, new_inoculation ,vaccine_name);

    printf("%s\n", best_lot->data.lot_id);
}


/**
 * @brief Creates a new inoculation node.
 *
 * This function initializes an inoculation node with the given user, lot ID, and date.
 * It allocates memory for the node and its fields and returns the new node.
 *
 * @param user The username for the inoculation.
 * @param best_lot Pointer to the VaccineNode containing the lot ID.
 * @param current_date The current date for the inoculation.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 * @return Pointer to the newly created InoculationNode, or NULL if memory allocation fails.
 */
InoculationNode* create_inoculation_node(const char *user, VaccineNode *best_lot, Date current_date, int language)
{
    best_lot->data.doses_available--;
    best_lot->data.doses_used++;

    Inoculation ino;
    ino.user = (char*)malloc(strlen(user) + 1);
    if (ino.user == NULL)
    {
        printf(language == 1 ? "sem memória\n" : "No memory.\n");
        return NULL;
    }
    strcpy(ino.user, user);
    strcpy(ino.lot_id, best_lot->data.lot_id);
    ino.day = current_date.day;
    ino.month = current_date.month;
    ino.year = current_date.year;

    InoculationNode *new_inoculation = malloc(sizeof(InoculationNode));
    if (new_inoculation == NULL)
    {
        printf(language == 1 ? "sem memória\n" : "No memory.\n");
        free(ino.user);
        return NULL;
    }

 
    new_inoculation->data = ino;
    new_inoculation->next = NULL;
    return new_inoculation;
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
 InoculationNode* find_inoculation(InoculationList *list, const char *lot_id)
 {
    for (InoculationNode *current = list->first; current; current = current->next)
    {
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
 int was_already_vaccinated(hashTable *hashTable, char *user, char *vaccine_name, Date current_date)
 {
    // Check if the hash table, user, or vaccine_name is NULL
    if (hashTable == NULL || user == NULL || vaccine_name == NULL || hashTable->capacity <= 0)
    {
        return 0; // Cannot determine vaccination status
    }

    // Look up the user in the hash table
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *ht_node = hashTable->table[key];

    // Traverse the hash table bucket for the user
    while (ht_node != NULL)
    {
        // Check if the vaccine name matches
        if (strcmp(ht_node->vaccine_name, vaccine_name) == 0)
        {
            // Check if the user matches
            if (ht_node->value != NULL && ht_node->value->data.user != NULL &&
                strcmp(ht_node->value->data.user, user) == 0)
                {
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

void insert_in_inoculation_list(InoculationList *inoculation_list, InoculationNode *new_inoculation)
{
    // Insert into inoculation list
    if (inoculation_list->first == NULL)
    {
        inoculation_list->first = new_inoculation;
        inoculation_list->last = new_inoculation;
    } else {
        inoculation_list->last->next = new_inoculation;
        inoculation_list->last = new_inoculation;
    }
}

/**
 * @brief Hash function for the username.
 *
 * This function generates a hash value for a given username.
 *
 * @param username The username to be hashed.
 * @return The hash value of the username.
 */
unsigned long hash_username(const char *username)
{
    unsigned long hash = 5381;
    int c;

    while ((c = *username++))
    {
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
    
    if (!hashTable || !value)
    {
        return; 
    }
    int key = hash_username(value->data.user) % hashTable->capacity;
  
    //the hash tbale is a table of pointers of inoNode_hTable node so we need to allocate memory for each node
    inoNode_hTable *new_node =(inoNode_hTable *) malloc(sizeof(inoNode_hTable));//need to freeee
    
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

InoculationNode* find_user_hashTable(hashTable *hashTable, const char *username) 
{
    if (!hashTable)
    {
        return NULL; // Return failure if hashTable is NULL
    }
    int key = hash_username(username) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    while (current != NULL)
    {
        if (strcmp(current->value->data.user, username) == 0)
        {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

/**
 * @brief Finds the best available vaccine lot for a given vaccine name and date.
 *
 * This function iterates through the vaccine list to find the best lot that matches
 * the given vaccine name, has available doses, and is not expired.
 *
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param vaccine_name The name of the vaccine to search for.
 * @param current_date The current date.
 * @return Pointer to the best VaccineNode, or NULL if no suitable lot is found.
 */
VaccineNode* find_best_lot(VaccineList *vaccine_list, const char *vaccine_name, Date current_date)
{
    VaccineNode *current = vaccine_list->first;
    VaccineNode *best_lot = NULL;

    while (current != NULL)
    {
        if (strcmp(current->data.name, vaccine_name) == 0 &&
            current->data.doses_available > 0 &&
            compare_dates(current->data.day, current->data.month, current->data.year,
                          current_date.day, current_date.month, current_date.year) >= 0) {
            if (best_lot == NULL ||
                compare_dates(current->data.day, current->data.month, current->data.year,
                              best_lot->data.day, best_lot->data.month, best_lot->data.year) < 0) {
                best_lot = current;
            }
        }
        current = current->next;
    }

    return best_lot;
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
void parse_command_r(VaccineList* list, InoculationList* inoculation_list, char* lot_id, int language)
{
    VaccineNode *current = list->first;
    VaccineNode *to_remove = NULL;

    if (current == NULL) 
    {
             printf(language == 1 ? "%s: lote inexistente\n" : "%s: no such batch\n", lot_id);
             return;
    }
    trimTrailingSpaces(current->data.lot_id);
    trimTrailingSpaces(lot_id);

    if (find_inoculation(inoculation_list, lot_id) != NULL)
    {
        to_remove = find_vaccine_lot_byId(list, lot_id);
        if (to_remove == NULL) {
                printf(language == 1 ? "%s: lote inexistente\n" : "%s: no such batch\n", lot_id);
            return;
        }
        printf("%d\n", to_remove->data.doses_used);
        to_remove->data.doses_available = 0;
        return;
    }
    //funtion to remove the lot from the list
    remove_vaccine_lot(list, lot_id, language);
    return;
}

/**
 * @brief Remove a user from the ino node table.
 *
 * This function removes a user from the ino nodes by traversing the linked list(all records).
 *
 * @param hashTable Pointer to the hashTable structure.
 * @param user The user name to be removed.
 */
 void remove_user_ino_nodes(InoculationNode *current, 
            InoculationList *inoculation_list, char *user, int language)
{
    int count = 0,record_found=0, user_found=0;
    InoculationNode *prev;

    // Remove all inoculations of the user in the inoculation list
    prev = NULL; 
    while (current != NULL) {
        if (strcmp(current->data.user, user) == 0)
        {   

            remove_current_node(inoculation_list,  &current, &prev);
            count++;

            continue;
        } else
        {
            prev = current;
            current = current->next;
        }
    }
    record_found=user_found=count;

    print_record_messages(user_found,record_found, count, language, user);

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
    InoculationList *inoculation_list, char *user, int language,int day, int month, int year)
{
    int count = 0,record_found=0,user_found=0;
    InoculationNode *prev;

    // Remove all inoculations of the user in the inoculation list
    prev = NULL; 
    while (current != NULL)
    {
        if (strcmp(current->data.user, user) == 0) 
        {
            user_found = 1;
            if (compare_dates(current->data.year, current->data.month, 
                current->data.day, year, month, day) == 0)
                {
                record_found = 1;

                remove_current_node(inoculation_list,  &current, &prev);
                count++;
                continue;
            }
        }
        prev = current;
        current = current->next;
    }
    print_record_messages(user_found,record_found, count, language, user);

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
     char *user, int language,int day, int month, int year, char *lot_id)
    {
    int count = 0,record_found=0,user_found=0;
    InoculationNode *prev=NULL; 

    // Remove all inoculations of the user in the inoculation list
    while (current != NULL)
    {
        if (strcmp(current->data.user, user) == 0)
        {
            user_found = 1;
            if (compare_dates(current->data.year, current->data.month,
                 current->data.day, year, month, day) == 0) {
                record_found = 1;

                if (strcmp(current->data.lot_id, lot_id) == 0)
                {
                    
                    remove_current_node(inoculation_list, &current, &prev);
                    count++;
                    continue;
                }
            }
        }
        prev = current;
        current = current->next;
    }

    print_removal_status(user_found, record_found, count, user, lot_id, language);
    return;
}


/**
 * @brief Remove the current node from the inoculation list.
 *
 * This function removes the current node from the inoculation list and updates the count of removed nodes.
 *
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param current Pointer to the current InoculationNode in the list.
 * @param prev Pointer to the previous InoculationNode in the list.
 * @param count Pointer to the count of removed nodes.
 *
 *@note that this function uses double pointer to the current node and the previous node because they 
 * are local variables at the caller function and we need to update where they are pointing 
 */
 
 void remove_current_node(InoculationList *inoculation_list, InoculationNode **current, InoculationNode **prev)
 {
    InoculationNode *temp = *current;
//since its the first node(prev==null) we need to update the first node of the list
    if (*prev == NULL)
    {
        inoculation_list->first = (*current)->next;
    } else 
    {
        (*prev)->next = (*current)->next;
    }
    *current = (*current)->next; // Advance current before freeing temp
    free(temp->data.user);
    free(temp);

}


/**
 * @brief Prints the status of a removal operation.
 *
 * This function prints appropriate messages based on whether the user was found,
 * the record was found, and the number of records removed.
 *
 * @param user_found Indicates if the user was found (1 if found, 0 otherwise).
 * @param record_found Indicates if the record was found (1 if found, 0 otherwise).
 * @param count The number of records removed.
 * @param user The username involved in the operation.
 * @param lot_id The lot ID involved in the operation.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 */
 void print_removal_status(int user_found, int record_found, int count, const char *user, const char *lot_id, int language)
 {
    if (!user_found)
    {
        printf(language == 1 ? "%s: utente inexistente\n" : "%s: no such user\n", user);
    } else if (!record_found)
    {
        printf(language == 1 ? "lote inválido\n" : "invalid date\n");
    } else if (count == 0)
    {
        printf(language == 1 ? "%s: lote inexistente\n" : "%s: no such batch\n", lot_id);
    }
    if (count > 0)
    {
        printf("%d\n", count);
    }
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

void remove_user_in_hT(hashTable *hashTable, const char *user)
{
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    inoNode_hTable *prev = NULL;

    while (current != NULL) {
        if (current->value && current->value->data.user && strcmp(current->value->data.user, user) == 0)
        {
            if (prev == NULL)
            {
                hashTable->table[key] = current->next;
            } else {
                prev->next = current->next;
            }
            inoNode_hTable *temp = current;
            current = current->next;
            free(temp);
        } else
        {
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
void remove_user_in_hT_date(hashTable *hashTable, const char *user, int day, int month, int year)
{
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    inoNode_hTable *prev = NULL;

    while (current != NULL)
    {
        if (current->value && current->value->data.user && strcmp(current->value->data.user, user) == 0 &&
            current->value->data.day == day && current->value->data.month == month &&
             current->value->data.year == year)
        {
            if (prev == NULL)
            {
                hashTable->table[key] = current->next;
            } else
            {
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
void remove_user_in_hT_lot(hashTable *hashTable, const char *user, const char *lot_id)
{
    int key = hash_username(user) % hashTable->capacity;
    inoNode_hTable *current = hashTable->table[key];
    inoNode_hTable *prev = NULL;

    while (current != NULL)
    {
        if (current->value && current->value->data.user && strcmp(current->value->data.user, user) == 0 &&
            strcmp(current->value->data.lot_id, lot_id) == 0)
        {
            if (prev == NULL)
            {
                hashTable->table[key] = current->next;
            } else
            {
                prev->next = current->next;
            }
            inoNode_hTable *temp = current;
            current = current->next;
            free(temp);
        } else 
        {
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

void parse_command_d(char *input, hashTable *hash_table, InoculationList *inoculation_list,
                     Date current_date, int language) {
    char user[INPUT_BUFFER_SIZE], lot_id[21] = "";
    int day, month, year, parsed = 0;
    InoculationNode *current = inoculation_list->first;

    current_date.is_d = 1;

    // Parse the input
    parsed = sscanf(input, "d \"%[^\"]\" %d-%d-%d %20s", user, &day, &month, &year, lot_id);
    if (parsed == 0) {
        parsed = sscanf(input, "d %200s %d-%d-%d %20s", user, &day, &month, &year, lot_id);
    }

    // Handle each case based on the parsed input
    if (parsed == 1) 
    {
        handle_remove_all(user, hash_table, current, inoculation_list, language);
    } 
    else if (parsed == 4)
    {
        handle_remove_by_date(user, day, month, year, hash_table, current, inoculation_list, language, current_date);
    } 
    else if (parsed == 5)
    {
        handle_remove_by_date_and_lot(user, day, month, year, lot_id, hash_table, current, inoculation_list, language, current_date);
    }
}

 /**
 * @brief Handles the removal of all inoculations for a user.
 *
 * @param user The username to remove.
 * @param hash_table Pointer to the hash table.
 * @param current Pointer to the first node in the inoculation list.
 * @param list Pointer to the inoculation list.
 * @param lang The language for error messages (0 for English, 1 for Portuguese).
 */
void handle_remove_all(char *user, hashTable *hash_table, InoculationNode *current, InoculationList *list, int lang) {
    // Remove all inoculations of the user from the hash table
    remove_user_in_hT(hash_table, user);

    // Remove all inoculations of the user from the inoculation list
    remove_user_ino_nodes(current, list, user, lang);
}

/**
 * @brief Handles the removal of inoculations for a user on a specific date.
 *
 * @param user The username to remove.
 * @param day The day of the inoculation.
 * @param month The month of the inoculation.
 * @param year The year of the inoculation.
 * @param hash_table Pointer to the hash table.
 * @param current Pointer to the first node in the inoculation list.
 * @param list Pointer to the inoculation list.
 * @param lang The language for error messages (0 for English, 1 for Portuguese).
 * @param current_date The current date.
 */
void handle_remove_by_date(char *user, int day, int month, int year, hashTable *hash_table, InoculationNode *current, InoculationList *list, int lang, Date current_date) {
    // Validate the date
    if (!is_valid_date(day, month, year, current_date)) {
        invalid_date_message(lang);
        return;
    }

    // Remove all inoculations for the user on the specific date from the hash table
    remove_user_in_hT_date(hash_table, user, day, month, year);

    // Remove all inoculations for the user on the specific date from the inoculation list
    remove_user_ino_nodes_date(current, list, user, lang, day, month, year);
}

/**
 * @brief Handles the removal of inoculations for a user on a specific date and lot.
 *
 * @param user The username to remove.
 * @param day The day of the inoculation.
 * @param month The month of the inoculation.
 * @param year The year of the inoculation.
 * @param lot_id The lot ID to remove.
 * @param hash_table Pointer to the hash table.
 * @param current Pointer to the first node in the inoculation list.
 * @param list Pointer to the inoculation list.
 * @param lang The language for error messages (0 for English, 1 for Portuguese).
 * @param current_date The current date.
 */
void handle_remove_by_date_and_lot(char *user, int day, int month, int year, char *lot_id, hashTable *hash_table, InoculationNode *current, InoculationList *list, int lang, Date current_date) {
    // Validate the date
    if (!is_valid_date(day, month, year, current_date)) {
        invalid_date_message(lang);
        return;
    }

    // Remove the inoculation from the hash table for the specific date and lot
    remove_user_in_hT_lot(hash_table, user, lot_id);

    // Remove inoculations for the user on the specific date and lot from the inoculation list
    remove_user_ino_nodes_lot(current, list, user, lang, day, month, year, lot_id);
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

 void parse_command_u(char* input, InoculationList* list, int language)
 {
    char name[INPUT_BUFFER_SIZE] = "";

    // Parse the input to extract the user name
    if (sscanf(input, "u \"%[^\"]\"", name) != 1)
    {
        sscanf(input, "u %s", name);
    }

    if (strlen(name) == 0) 
    {
        // If no name is provided, print all inoculations
        print_all_inoculations(list);
        return;
    }

    // Print inoculations for the specific user
    print_user_inoculations(list, name, language);
}

/**
 * @brief Prints all inoculations in the list.
 *
 * @param list Pointer to the InoculationList structure.
 */
 void print_all_inoculations(InoculationList *list)
 {
    InoculationNode *current = list->first;

    while (current != NULL) 
    {
        printf("%s %s %02d-%02d-%04d\n", current->data.user,
               current->data.lot_id, current->data.day, current->data.month, current->data.year);
        current = current->next;
    }
}

/**
 * @brief Prints inoculations for a specific user.
 *
 * @param list Pointer to the InoculationList structure.
 * @param name The name of the user.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 */
void print_user_inoculations(InoculationList *list, char *name, int language)
{int record_found, user_found, count=0;
    InoculationNode *current = list->first;
   //char * user=name;
    
    while (current != NULL)
    {
        if (strcmp(current->data.user, name) == 0)
        {
            printf("%s %s %02d-%02d-%04d\n", current->data.user,
                   current->data.lot_id, current->data.day, current->data.month, current->data.year);
            count++;
        }
        current = current->next;
    }
    user_found=count;
    record_found=1;
    count=0; //we set it to 1 ando count to 0 because we dont want to trigger 
    // the printf(count) used in other functions inside the funtion
    //print_record_messages;
    print_record_messages(user_found,record_found, count, language, name);
    return;
}

/**
 * @brief Prints messages based on the outcome of an operation.
 *
 * This function prints appropriate messages based on whether the user was found,
 * whether a record was found, and the number of records processed.
 *
 * @param user_found Indicates if the user was found (1 if found, 0 otherwise).
 * @param record_found Indicates if a matching record was found (1 if found, 0 otherwise).
 * @param count The number of records processed (e.g., removed or listed).
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 * @param user The username involved in the operation.
 */

void print_record_messages(int user_found,int record_found, int count, int language, char * user)
{
    if (!user_found)
    {
        printf(language == 1 ? "%s: utente inexistente\n" : "%s: no such user\n", user);

    } else if (!record_found || count > 0)
    {  
        printf("%d\n", count);
    }
}
