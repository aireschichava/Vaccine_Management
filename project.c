/* iaed25 - ist1111179 - project */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define INPUT_BUFFER_SIZE 102400 

typedef struct {
    int year;
    int month;
    int day;
    int is_d;
} Date;


typedef struct {
    char name[51];        
    char lot_id[21];      
    int day, month, year;
    int doses_available;  
    int doses_used;       
} VaccineLot;

typedef struct {
    char* user;       
    char lot_id[21];      
    int day, month, year; 
} Inoculation;

//the data is a copy of *lot, we keep track of it becuause when we freed it gave us problems
typedef struct VaccineNode {
    VaccineLot data;
    VaccineLot *lot;

    struct VaccineNode *next;

} VaccineNode;

typedef struct InoculationNode {
    Inoculation data;
    struct InoculationNode *next;
} InoculationNode;

typedef struct {
    InoculationNode *first;
    InoculationNode *last;
} InoculationList;

typedef struct {
    VaccineNode *first;
    VaccineNode *last;
    VaccineNode *first_entry_order;
    VaccineNode *last_entry_order;
    int size;
    int totalbatches; // No inline initialization
} VaccineList;


typedef struct inoNode_hTable {
    int key;
    InoculationNode *value;
    struct inoNode_hTable *next;
    char vaccine_name[51];
} inoNode_hTable;

typedef struct {
    inoNode_hTable* table[19997];//prime number, closest to 20000
    int capacity;
}hashTable;


int isLeapYear(int year);
int is_valid_date(int day, int month, int year, Date current_date);
void parse_command_c(char* input, VaccineList *vaccine_list, Date current_date, int language, int len);
void add_vaccine_lot(VaccineLot *lot, VaccineList *list, int language);
int is_valid_quantity(int quantity);
void initialize_vaccine_list(VaccineList *list);
int compare_lots(VaccineLot *lot1, VaccineLot *lot2);
VaccineNode* find_vaccine_lot(VaccineList *list, const char *name);
void parse_command_l(char* input, VaccineList *vaccine_list, int language);
void parse_command_a(char* input, VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language);
int was_already_vaccinated(hashTable *hashTable, char *user, char *vaccine_name, Date current_date);
InoculationNode* find_inoculation(InoculationList *list, const char *lot_id);
void parse_command_r(VaccineList* list, InoculationList* inoculation_list, char* lot_id, int language);
VaccineNode* find_vaccine_lot_byId(VaccineList *list, const char *lot_id);
void parse_command_d(char *input,hashTable *hashTable, InoculationList *inoculation_list, Date current_date, int language);
void trimTrailingSpaces(char *str);
void free_memory(VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table);
void initialize_date(Date *date);
int compare_dates(int d1, int m1, int y1, int d2, int m2, int y2);
int is_valid_name(const char *name);
int is_valid_lot_id(const char *lot_id);
int is_valid_dose(int dose);
void by_order_entrance(VaccineList *list,VaccineLot lot);
void parse_command_u(char* input, InoculationList* list, int language);
unsigned long hash_username(const char *username);
void insert_hashTable(hashTable *hashTable, InoculationNode *value, char *vaccine_name);
void initialize_hashTable(hashTable *hashTable);
void initialize_inoculation(Inoculation* inoculation);
void remove_user_in_hT(hashTable *hashTable, const char *user);
void remove_user_in_hT_date(hashTable *hashTable, const char *user, int day, int month, int year);
void remove_user_in_hT_lot(hashTable *hashTable, const char *user, const char *lot_id);
void remove_user_ino_nodes(InoculationNode *current,InoculationList *inoculation_list,hashTable *hash_table,char *user,int language);
void remove_user_ino_nodes_date(InoculationNode *current, InoculationList *inoculation_list, hashTable *hash_table, char *user, int language,int day, int month, int year);
void remove_user_ino_nodes_lot(InoculationNode *current, InoculationList *inoculation_list, hashTable *hash_table, char *user, int language,int day, int month, int year, char *lot_id);



void initialize_date(Date *date) {
    date->year = 2025;
    date->month = 1;
    date->day = 1;
    date->is_d = 0;
}

/**
 * @brief Initialize the vaccine list.
 *
 * This function initializes the vaccine list by setting the first, last, and middle pointers to NULL and the size to 0.
 *
 * @param list Pointer to the VaccineList structure.
 */

void initialize_vaccine_list(VaccineList *list) {
    list->first = NULL;
    list->last = NULL;
    list->size = 0;
    list->totalbatches = 0;
    
    // Initialize entry order tracking
    list->first_entry_order = NULL;
    list->last_entry_order = NULL;
}
void initialize_inoculation(Inoculation* inoculation) {
    inoculation->user = NULL;
    strcpy(inoculation->lot_id, "");
    inoculation->day = 0;
    inoculation->month = 0;
    inoculation->year = 0;
}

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
 * @brief Initialize the inoculation list.
 *
 * This function initializes the inoculation list by setting the first pointer to NULL.
 *
 * @param list Pointer to the InoculationList structure.
 */
void trimTrailingSpaces(char *str) {
    int len = strlen(str);
    for(int i = len - 1; i >= 0; i--) {
        if(str[i] == ' ') {
            str[i] = '\0';
        } else {
            break;
        }
    }
}

/**
 * @brief Handle leap years.
 *
 * This function checks if a given year is a leap year.
 *
 * @param year The year to be checked.
 * @return 1 if the year is a leap year, 0 otherwise.
 */
 int isLeapYear(int year) {
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        return 1; // Leap year
    } else {
        return 0; // Not a leap year
    }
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

// Check if a dose quantity is valid(positive integer)
int is_valid_dose(int dose) {
    return (dose >0);
}

/**
 * @brief Validate the lot ID.
 *
 * This function checks if the lot ID consists only of hexadecimal characters and has a length of 20 characters.
 *
 * @param lot_id The lot ID to be validated.
 * @return 1 if the lot ID is valid, 0 otherwise.
 */
 int is_valid_lot_id(const char *lot_id) {
    if (!lot_id) {
        return 0;
    }
    if (strlen(lot_id)>20) {
        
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
 * @brief Compare two dates.
 *
 * This function compares two dates and returns an integer indicating their relative order.
 *
 * @param d1 The day of the first date.
 * @param m1 The month of the first date.
 * @param y1 The year of the first date.
 * @param d2 The day of the second date.
 * @param m2 The month of the second date.
 * @param y2 The year of the second date.
 * @return -1 if the first date is earlier, 1 if the first date is later, 0 if the dates are equal.
 */
int compare_dates(int d1, int m1, int y1, int d2, int m2, int y2) {
    if (y1 < y2) return -1; // Date 1 is earlier
    if (y1 > y2) return 1;  // Date 1 is later
    if (m1 < m2) return -1;
    if (m1 > m2) return 1;
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    return 0; // Dates are equal
}

/**
 * @brief Validate the vaccine name.
 *
 * This function checks if the vaccine name is valid.
 *
 * @param name The vaccine name to be validated.
 * @return 1 if the name is valid, 0 otherwise.
 */
int is_valid_name(const char *name) {

    if (name == NULL) {
        return 0;
    }

    size_t num_bytes = strlen(name);  

 
    if (num_bytes == 0 || num_bytes > 50) {
        return 0;
    }
    
    if (strchr(name, '\n') || strchr(name, '\r') || strchr(name, '\t') || strchr(name, ' ')) {
        return 0;
    }

    return 1; 
}

/**
 * @brief Parse and execute the command to add a vaccine lot.
 *
 * This function parses the input command to add a new vaccine lot to the vaccine list.
 * It validates the lot ID, date, vaccine name, and dose quantity before adding the lot.
 *
 * @param input The input command containing the lot details.
 * @param vaccine_list Pointer to the VaccineList structure.
 */
void parse_command_c(char* input, VaccineList *vaccine_list, Date current_date,int language,int len)
 {  
    char lot_id[len], vaccine_name[len];
    int day, month, year, doses;
    

    if (vaccine_list->totalbatches >=1000) {
        if (language == 1)
            printf("demasiadas vacina\n");
        else
            printf("too many vaccines\n");
        return;
    }

    // Parse input (simplified example)
    sscanf(input, "c %s %d-%d-%d %d %[^\n]", lot_id, &day, &month, &year, &doses, vaccine_name);
    
    if (!is_valid_lot_id(lot_id)) {
        if (language == 1)
            printf("lote inválido\n");
        else
         printf("invalid batch\n");
        return;
        
    }
   
    // Validate date and doses
    if (!is_valid_date(day, month, year,current_date) ) {
        if (language == 1)
            printf("data inválida\n");
         else
        printf("invalid date\n");
        return;
    }

    if (!is_valid_name(vaccine_name))
    {   if (language == 1)
            printf("nome inválido\n");
        else
             printf("invalid name\n");
        return;
    }

    if (!is_valid_dose(doses)) {
        if (language == 1)
            printf("quantidade inválida\n");
        else
        printf("invalid quantity\n");
        return;
    }

    VaccineLot* newLot = (VaccineLot*)malloc(sizeof(VaccineLot));
    if (newLot == NULL)
    {   if (language == 1)
            printf("sem memória\n");
        else
            printf("no memory\n");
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

    add_vaccine_lot(newLot, vaccine_list,language);

}

/**
 * @brief Compare two vaccine lots by expiry date and lot ID.
 *
 * This function compares two vaccine lots first by their expiry date, and if the dates are the same, by their lot ID.
 *
 * @param lot1 Pointer to the first VaccineLot structure.
 * @param lot2 Pointer to the second VaccineLot structure.
 * @return An integer less than, equal to, or greater than zero if the first lot is found, respectively, to be less than, to match, or to be greater than the second lot.
 */
int compare_lots(VaccineLot *lot1, VaccineLot *lot2) {

    if (lot1==NULL ) {
       
        return 0;
    }
    if (lot2==NULL) {
   
        return 0;
    }
    
    int cmp = compare_dates(lot1->day, lot1->month, lot1->year, lot2->day, lot2->month, lot2->year);
    if (cmp != 0) return cmp;
    return strcmp(lot1->lot_id, lot2->lot_id);
}


/**
 * @brief Add a vaccine lot to the vaccine list.
 *
 * This function adds a new vaccine lot to the vaccine list. It first checks for duplicate lot IDs
 * and prints an error message if a duplicate is found. If no duplicate is found, it creates a new
 * node for the vaccine lot and inserts it into the list in the correct position based on the expiry
 * date and lot ID. The function also updates the size and middle pointer of the list.
 *
 * @param lot Pointer to the VaccineLot structure to be added.
 * @param list Pointer to the VaccineList structure.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 */
 void add_vaccine_lot(VaccineLot *lot, VaccineList *list, int language) {
    if (lot == NULL) {
        printf("ERROR: lot is NULL before inserting!\n");
        return;
    }

    if (lot->lot_id[0] == '\0') {
        printf("ERROR: lot_id is empty before inserting!\n");
        return;
    }

    // Check for duplicate lot IDs
    VaccineNode *current = list->first;
    while (current != NULL) {
        if (strcmp(current->data.lot_id, lot->lot_id) == 0) {
            printf(language == 1 ? "número de lote duplicado\n" : "duplicate batch number\n");
            free(lot);
            return; 
        }
        current = current->next;
    }
    // Create a new node
    VaccineNode *new_node = malloc(sizeof(VaccineNode));
    if (new_node == NULL) {
        if (language == 1)
            printf("sem memória\n");
        else
            printf("no memory\n");
        return;
    }

    new_node->data = *lot;  // Copy the lot data
    new_node->next = NULL;
    new_node->lot = lot;
  
    // Add the new node to the list(in order of entrance)
    //by_order_entrance(list,*lot);

    // Add the new node to the list by expiry date and lot ID
    // If list is empty, insert as first and last node
    if (list->first == NULL) {
        list->first = new_node;
        list->last = new_node;
    } else if (compare_lots(&new_node->data, &list->first->data) < 0) {
        // Insert at the beginning
        new_node->next = list->first;
        list->first = new_node;
    } else {
        // Find the correct position (ordered by expiry date and lot_id)
        VaccineNode *prev = NULL;
        current = list->first;
        
        while (current != NULL && compare_lots(lot, &current->data) >= 0) {
            prev = current;
            current = current->next;
        }

        // Insert after `prev`
        new_node->next = current;
        prev->next = new_node;

        // Update last if inserted at the end
        if (current == NULL) {
            list->last = new_node;
        }
    }

    list->size++;
    list->totalbatches++;

    printf("%s\n", new_node->data.lot_id);
}

/**
 * @brief Find a vaccine lot by name.
 *
 * This function searches for a vaccine lot in the vaccine list by the given vaccine name.
 *
 * @param list Pointer to the VaccineList structure.
 * @param name The name of the vaccine to be found.
 * @return Pointer to the VaccineNode if found, NULL otherwise.
 */
VaccineNode* find_vaccine_lot(VaccineList *list, const char *name) {
    for (VaccineNode *current = list->first; current; current = current->next) {
        if (strcmp(current->data.name, name) == 0 && current->data.doses_available > 0) {
            return current;
        }
    }
    return NULL;
}

/**
 * @brief Find a vaccine lot by lot ID.
 *
 * This function searches for a vaccine lot in the vaccine list by the given lot ID.
 *
 * @param list Pointer to the VaccineList structure.
 * @param lot_id The ID of the lot to be found.
 * @return Pointer to the VaccineNode if found, NULL otherwise.
 */
VaccineNode* find_vaccine_lot_byId(VaccineList *list, const char *lot_id) {
    for (VaccineNode *current = list->first; current; current = current->next) {
        if (strcmp(current->data.lot_id, lot_id) == 0) {
            return current;
        }
    }
    return NULL;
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
 * @brief List all vaccines or a specific vaccine.
 *
 * This function lists all vaccines in the vaccine list or a specific vaccine if provided in the input command.
 * The vaccines are listed in chronological order of their expiry date and alphabetical order of their lot ID.
 *
 * @param input The input command containing the vaccine name (optional).
 * @param vaccine_list Pointer to the VaccineList structure.
 */
void parse_command_l(char* input, VaccineList *vaccine_list, int language) {
    char vaccine_name[51];
    int offset = 0;
    VaccineNode *found;
 
    // Verifica se o comando foi invocado sem argumentos
    if (strlen(input) < 2) {
        // Imprime todas as vacinas por ordem cronológica da validade do lote e alfabética do lote
        VaccineNode *current = vaccine_list->first;
        while (current != NULL) {
            printf("%s %s %02d-%02d-%04d %d %d\n", current->data.name, current->data.lot_id, current->data.day, current->data.month, current->data.year, current->data.doses_available, current->data.doses_used);
            current = current->next;
        }
        return;
    }
   // Processa os argumentos fornecidos
    while (sscanf(input + offset + 1, " %50s", vaccine_name) == 1) {
        offset += strlen(vaccine_name) + 1; // Move the offset 

        found = vaccine_list->first;
        int found_any = 0;

        while (found != NULL) {  // Iterate over the list
            if (strcmp(found->data.name, vaccine_name) == 0) {
                printf("%s %s %02d-%02d-%04d %d %d\n", found->data.name, found->data.lot_id, 
                    found->data.day, found->data.month, found->data.year, 
                    found->data.doses_available, found->data.doses_used);
                found_any = 1;
            }
            found = found->next;  // Move to the next node
        }

        if (!found_any) {
            if (language == 1) {
                printf("%s: vacina inexistente\n", vaccine_name);
            } else {
            printf("%s: no such vaccine\n", vaccine_name);
        }
    }

}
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
 void parse_command_a(char* input, VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language) {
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
 void remove_user_ino_nodes(InoculationNode *current, InoculationList *inoculation_list, hashTable *hash_table, char *user, int language) {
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
void remove_user_ino_nodes_date(InoculationNode *current, InoculationList *inoculation_list, hashTable *hash_table, char *user, int language,int day, int month, int year) {
    int count = 0,record_found=0,user_found=0;
    InoculationNode *prev, *temp;

    // Remove all inoculations of the user in the inoculation list
    prev = NULL; // Initialize prev to NULL
    while (current != NULL) {
        if (strcmp(current->data.user, user) == 0) {
            user_found = 1;
            if (compare_dates(current->data.year, current->data.month, current->data.day, year, month, day) == 0) {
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
void remove_user_ino_nodes_lot(InoculationNode *current, InoculationList *inoculation_list, hashTable *hash_table, char *user, int language,int day, int month, int year, char *lot_id) {
    int count = 0,record_found=0,user_found=0;
    InoculationNode *prev=NULL, *temp=NULL; 

    // Remove all inoculations of the user in the inoculation list
// Initialize prev to NULL
           
    while (current != NULL) {
        if (strcmp(current->data.user, user) == 0) {
            user_found = 1;
            if (compare_dates(current->data.year, current->data.month, current->data.day, year, month, day) == 0) {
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
            current->value->data.day == day && current->value->data.month == month && current->value->data.year == year) {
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
 void parse_command_d(char *input,hashTable *hash_table, InoculationList *inoculation_list, Date current_date, int language) {
    char user[INPUT_BUFFER_SIZE], lot_id[21] = "";
    int day, month, year,parsed = 0,count =0,user_found = 0,record_found = 0;  // Contador de inoculações apagadas
    InoculationNode *current = inoculation_list->first, *prev = NULL, *temp;

    current_date.is_d = 1;
    
    parsed = sscanf(input, "d \"%[^\"]\" %d-%d-%d %20s", user, &day, &month, &year, lot_id);
    if (parsed==0) { 
        parsed = sscanf(input, "d %200s %d-%d-%d %20s", user, &day, &month, &year, lot_id);
    }
    
      if (parsed == 1) {
        // Remove all inoculations of the user on hash tablein(hashTable,user);
        remove_user_in_hT(hash_table, user);
    
        //remove the user from the inoculation nodes(all inos with the user name)
        remove_user_ino_nodes(current,inoculation_list,hash_table,user,language);
        return;

    }
    //remove all inos for the user on that specific date 4 because we get the name and the day,month and year
    else if (parsed == 4) {
        if (!is_valid_date(day, month, year,current_date)) {
            if (language == 1)
                printf("data inválida\n");
            else
                printf("invalid date\n");
            return;
        }

        //remove all inoculation for a specific user on a specific date inside the hashtable
        remove_user_in_hT_date(hash_table, user,day, month, year);

         //remove all inoculation for a specific user on a specific date inside the inocualtion_list
        remove_user_ino_nodes_date(current, inoculation_list, hash_table, user,language, day , month, year);
        return;
    }
    //remove inos for a specific user on a specific date for a specific lot
    else if (parsed == 5) {
        if (!is_valid_date(day, month, year,current_date)) {
            
            if (language == 1)
                printf("data inválida\n");
            else
                printf("invalid date\n");
            return;
        }
                // Remove the inoculation from the hash table on the same date in ht for a specific lot
        remove_user_in_hT_lot(hash_table, user,lot_id);

        //remove inoculations for a specific user on a specific date and a specific lot
        remove_user_ino_nodes_lot(current, inoculation_list, hash_table, user, language, day, month, year, lot_id);

    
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
            printf("%s %s %02d-%02d-%04d\n", current->data.user, current->data.lot_id, current->data.day, current->data.month, current->data.year);
            current = current->next;
        }
        return;
    }

    current = list->first;
    while (current != NULL) {
        if (strcmp(current->data.user, name) == 0) {
            printf("%s %s %02d-%02d-%04d\n", current->data.user, current->data.lot_id, current->data.day, current->data.month, current->data.year);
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
 
/**
 * @brief Parse and execute the command to update the current date.
 *
 * This function parses the input command to update the current date.
 *
 * @param input The input command containing the new date.
 * @param current_date Pointer to the Date structure.
 */
void parse_command_t(char * input, Date *current_date, int language) {
    int day, month, year;
    if (sscanf(input, "t %d-%d-%d", &day, &month, &year) != 3) {
        printf("%02d-%02d-%04d\n",current_date->day, current_date->month, current_date->year);
        return;
    }

    if (!is_valid_date(day, month, year, *current_date)) {
        if (language == 1)
             printf("data inválida\n");
        else{
            printf("invalid date\n");
        }
        
        return;
    }
    current_date->day = day;
    current_date->month = month;
    current_date->year = year;
    printf("%02d-%02d-%04d\n",current_date->day, current_date->month, current_date->year);

}

/**
 * @brief Free the memory allocated for the hash table.
 *
 * This function frees all the memory allocated for the `inoNode_hTable` nodes
 * in the hash table, including the linked lists in each bucket.
 *
 * @param hash_table Pointer to the hashTable structure.
 */
 void free_hashTable(hashTable *hash_table) {
    if (!hash_table) {
        return;
    }
    for (int i = 0; i < hash_table->capacity; i++) {
        inoNode_hTable *current = hash_table->table[i];
        while (current != NULL) {
            inoNode_hTable *temp = current;
            current = current->next;
            free(temp);
        }
        hash_table->table[i] = NULL;
    }
}
/**
 * @brief Free the memory allocated for the vaccine and inoculation lists.
 *
 * This function frees the memory allocated for the nodes in both the VaccineList and InoculationList.
 * It iterates through each list, freeing the memory for each node and setting the list pointers to NULL.
 *
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param inoculation_list Pointer to the InoculationList structure.
 */
void free_memory(VaccineList *vaccine_list, InoculationList *inoculation_list,hashTable *hash_table) {
    while (vaccine_list->first != NULL) {
        VaccineNode *temp = vaccine_list->first;
        vaccine_list->first = vaccine_list->first->next;
        free(temp->lot);
        free(temp);
    }
    while (inoculation_list->first != NULL) {
        InoculationNode *temp = inoculation_list->first;
        inoculation_list->first = inoculation_list->first->next;
        if (temp->data.user != NULL) {
            free(temp->data.user);
        }
        free(temp);
    }
    free_hashTable(hash_table);
}

int main(int argc , char *argv[]) {

    int language = 0;
    if (argc > 1) {
        if (strcmp(argv[1], "pt") == 0) {
            language = 1;
        }
    }

    VaccineList vaccine_list;
    InoculationList inoculation_list;
    Date current_date;
    initialize_date(&current_date);
    initialize_inoculation_list(&inoculation_list);
    initialize_vaccine_list(&vaccine_list);
    hashTable hash_table;
    initialize_hashTable(&hash_table);


    char input[INPUT_BUFFER_SIZE];
    while (fgets(input, INPUT_BUFFER_SIZE, stdin) != NULL) {
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (input[0] == 'c') {
            parse_command_c(input, &vaccine_list, current_date,language,len);
        } else if (input[0] == 'l') {
            parse_command_l(input, &vaccine_list,language);
        } else if (input[0] == 'a') {
            parse_command_a(input, &vaccine_list, &inoculation_list, &hash_table, current_date, language);        } else if (input[0] == 'r') {
            parse_command_r(&vaccine_list, &inoculation_list, input+2,language);
        } else if (input[0] == 'd') {
            parse_command_d(input,&hash_table, &inoculation_list, current_date,language);
        } else if (input[0] == 'u') {
            parse_command_u(input, &inoculation_list,language);
        } else if (input[0] == 't') {
            parse_command_t(input, &current_date,language);
        } else if (input[0] == 'q') {
            free_memory(&vaccine_list, &inoculation_list,&hash_table);
            break;
        }
        else
        continue;
        
    }

    return 0;
}


