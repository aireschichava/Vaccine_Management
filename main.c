#include <stdio.h>     
#include <stdlib.h>    
#include <string.h>    

#include "structs.h"   
#include "date.h"       
#include "vaccination.h" 
#include "inoculation.h"
#include "free_memory.h" 


/* iaed25 - ist1111179 - project */

/**
 * @file project.c
 * @brief This program manages vaccine lots and inoculations, allowing users to add vaccine batches,
 *        list available vaccines, apply vaccines to users, remove vaccine lots, delete inoculation records,
 *        list user inoculations, and update the current date. The program uses linked lists to store
 *        vaccine and inoculation data, and a hash table for efficient user inoculation lookups.
 * @author Aires Nélio Chichava
 * @date April 2, 2025
  */

int main(int argc, char *argv[]) {
    char input[INPUT_BUFFER_SIZE];
    int language = 0;

    if (argc > 1) {
        if (strcmp(argv[1], "pt") == 0) {
            language = 1;
        }
    }

    // Initialize data structures
    VaccineList vaccine_list;
    InoculationList inoculation_list;
    Date current_date;
    initialize_date(&current_date);
    initialize_inoculation_list(&inoculation_list);
    initialize_vaccine_list(&vaccine_list);
    hashTable hash_table;
    initialize_hashTable(&hash_table);

    // Process input commands
    while (fgets(input, INPUT_BUFFER_SIZE, stdin) != NULL) {
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (input[0] == 'c') {
            parse_command_c(input, &vaccine_list, current_date, language, len);
        } else if (input[0] == 'l') {
            parse_command_l(input, &vaccine_list, language);
        } else if (input[0] == 'a') {
            parse_command_a(input, &vaccine_list, &inoculation_list, &hash_table, current_date, language);
        } else if (input[0] == 'r') {
            parse_command_r(&vaccine_list, &inoculation_list, input + 2, language);
        } else if (input[0] == 'd') {
            parse_command_d(input, &hash_table, &inoculation_list, current_date, language);
        } else if (input[0] == 'u') {
            parse_command_u(input, &inoculation_list, language);
        } else if (input[0] == 't') {
            parse_command_t(input, &current_date, language);
        } else if (input[0] == 'q') {
            free_memory(&vaccine_list, &inoculation_list, &hash_table);
            break;
        } else 
            continue;
        
    }

    return 0;
}
