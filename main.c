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


    //  if (input[0] == 'c') {
    //         parse_command_c(input, &vaccine_list, current_date, language, len);
    //     } else if (input[0] == 'l') {
    //         parse_command_l(input, &vaccine_list, language);
    //     } else if (input[0] == 'a') {
    //         parse_command_a(input, &vaccine_list, &inoculation_list, &hash_table, current_date, language);
    //     } else if (input[0] == 'r') {
    //         parse_command_r(&vaccine_list, &inoculation_list, input + 2, language);
    //     } else if (input[0] == 'd') {
    //         parse_command_d(input, &hash_table, &inoculation_list, current_date, language);
    //     } else if (input[0] == 'u') {
    //         parse_command_u(input, &inoculation_list, language);
    //     } else if (input[0] == 't') {
    //         parse_command_t(input, &current_date, language);
    //     } else if (input[0] == 'q') {
    //         free_memory(&vaccine_list, &inoculation_list, &hash_table);
    //         break;
    //     } else 



//MANUAL:
        /*
     * __q__ - termina o programa:
     *     Formato de entrada: `q`
     *     Formato de saída: NADA
     * 
     * __c__ - introduz no sistema um novo lote de uma vacina:
     *     Formato de entrada: `c <lote> <dia>-<mes>-<ano> <número-de-doses> <nome-da-vacina>`
     *     Formato de saída: `<lote>`. Insere as doses do lote da vacina indicada.
     * 
     * __l__ - lista os lotes das vacinas criadas:
     *     Formato de entrada: `l [<nome-da-vacina> { <nome-da-vacina> } ]`
     *     Formato de saída: Imprime informação de cada vacina com o formato
     *      `<nome-da-vacina> <lote> <dia>-<mes>-<ano> <número-de-doses-disponíveis> <número-de-aplicações>`.
     *     Imprime as vacinas por ordem cronológica da validade do lote e alfabética do lote para vacinas com a mesma validade.
     *     Imprime todas as vacinas caso seja invocado sem argumentos.
     *     Imprime as vacinas cujos nomes são indicados, separados por um espaço (` `), pela ordem que são indicados nos argumentos.
     *     Lotes apagados (ver adiante) não são listados.
     * 
     * __a__ - aplica uma dose da vacina a um utente:
     *     Formato de entrada: `a <nome-do-utente> <nome-da-vacina>`
     *     Formato de saída: Imprime a designação do lote aplicado ao utente, devendo ser escolhido o lote com pelo menos uma dose disponível com validade mais antiga mas ainda válida face à data atual.
     * 
     * __r__ - retira a disponibilidade de uma vacina:
     *     Formato de entrada: `r <lote>`
     *     Formato de saída: `<número-de-doses-já-aplicadas>`. Apaga o lote da vacina indicado caso não tenham sido efetuadas inoculações do lote ou, caso tenha havido inoculações, o lote passa a indicar como sendo constituído pelo número de doses já inoculadas, não ficando doses disponíveis.
     * 
     * __d__ - apaga o registo de aplicações da vacina:
     *     Formato de entrada: `d <nome-do-utente> [ <data-de-aplicação> [ <lote> ]]`
     *     Formato de saída: `<número-de-aplicações-apagadas>`. Se o `<lote>` for omitido devem ser apagadas todas as aplicações de vacinas do utente para aquele dia. Se apenas for indicado o `<nome-do-utente>` devem ser apagadas todas as aplicações desse utente.
     * 
     * __u__ - lista as todas as aplicações ou as aplicações de um utente:
     *     Formato de entrada: `u [<nome-do-utente>]`
     *     Formato de saída: `<nome-do-utente> <lote> <dia>-<mes>-<ano>` por cada inoculação, por ordem cronológica de aplicação.
     * 
     * __t__ - avança o tempo simulado:
     *     Formato de entrada: `t [<dia>-<mes>-<ano>]`
     *     Formato de saída: `<dia>-<mes>-<ano>` da nova data ou data data atual se for omitido o argumento.
     */


