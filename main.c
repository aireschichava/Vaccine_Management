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
 * @author Aires Nélio Chichava,IST 1111179
 * @date April 2, 2025
  */


void parse_commands(char *input, VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language);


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

    parse_commands(input, &vaccine_list, &inoculation_list, &hash_table, current_date, language);    return 0;
}


/** @brief Parses and executes commands based on user input.
 *
 * This function reads user input, identifies the command type, and calls the appropriate function
 * to handle the command. It continues to read commands until the 'q' command is encountered.
 *
 * @param input The input buffer for user commands.
 * @param vaccine_list Pointer to the VaccineList structure.
 * @param inoculation_list Pointer to the InoculationList structure.
 * @param hash_table Pointer to the hashTable structure.
 * @param current_date The current date for comparison.
 * @param language The language for error messages (0 for English, 1 for Portuguese).
 */


void parse_commands(char *input, VaccineList *vaccine_list, InoculationList *inoculation_list, hashTable *hash_table, Date current_date, int language)
{  
    while (fgets(input, INPUT_BUFFER_SIZE, stdin) != NULL) {

        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (input[0] == 'c') {
            parse_command_c(input, vaccine_list, current_date, language, len);
        } else if (input[0] == 'l') {
            parse_command_l(input, vaccine_list, language);
        } else if (input[0] == 'a') {
            parse_command_a(input, vaccine_list, inoculation_list, hash_table, current_date, language);
        } else if (input[0] == 'r') {
            parse_command_r(vaccine_list, inoculation_list, input + 2, language);
        } else if (input[0] == 'd') {
            parse_command_d(input, hash_table, inoculation_list, current_date, language);
        } else if (input[0] == 'u') {
            parse_command_u(input, inoculation_list, language);
        } else if (input[0] == 't') {
            parse_command_t(input, &current_date, language);
        } else if (input[0] == 'q') {
            free_memory(vaccine_list, inoculation_list, hash_table);
            break;
        }
        continue;
    }

}
