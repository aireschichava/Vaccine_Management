#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct
{
    char name[51];         // Vaccine name (max. 50 characters + null terminator)
    char batch_number[21]; // Batch number (max. 20 characters + null terminator)
    int day, month, year;  // Expiration date
    int available_doses;   // Remaining doses
} VaccineBatch;

typedef struct
{
    char patient_name[101]; // Patient name (max. 100 characters + null terminator)
    char batch_number[21];  // Batch number (max. 20 characters + null terminator)
    int day, month, year;   // Administration date
} VaccinationRecord;

typedef struct
{
    VaccineBatch *batches;                        // Array of vaccine batches
    int num_batches;                              // Number of batches currently stored
    VaccinationRecord *records;                   // Array of vaccination records
    int num_records;                              // Number of vaccination records
    int current_day, current_month, current_year; // Current system date
} VaccinationSystem;

int is_valid_date(int day, int month, int year)
{
    // Dias por mês (fevereiro com 28 por default)
    int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Ano bissexto
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)))
        days_in_month[2] = 29;

    if (year < 0 || month < 1 || month > 12 || day < 1 || day > days_in_month[month])
        return 0;
    return 1;
}

int is_valid_batch(const char *lot_id) {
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


void initialize_system(VaccinationSystem *system)
{
    system->batches = NULL;
    system->num_batches = 0;
    system->records = NULL;
    system->num_records = 0;
    system->current_day = 1;
    system->current_month = 1;
    system->current_year = 2025;
}

void free_system(VaccinationSystem *system)
{
    if (system->batches)
        free(system->batches);
    if (system->records)
        free(system->records);
}

void *safe_memory(size_t size)
{
    void *ptr = malloc(size);
    if (!ptr)
    {
        fprintf(stderr, "Insufficient memory\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

const char *get_error_message(const char *key, int portuguese_language)
{
    if (portuguese_language)
    {
        if (strcmp(key, "too many vaccines") == 0)
            return "demasiadas vacinas";
        if (strcmp(key, "out of stock") == 0)
            return "esgotado";
        if (strcmp(key, "invalid date") == 0)
            return "data inválida";
        if (strcmp(key, "duplicate batch number") == 0)
            return "número de lote duplicado";
        if (strcmp(key, "user not found") == 0)
            return "usuário não encontrado";
        if (strcmp(key, "invalid command") == 0)
            return "comando inválido";
    }
    return key;
}

void *resize_memory(void *ptr, size_t size)
{
    void *new_ptr = realloc(ptr, size);
    if (!new_ptr && size > 0)
    {
        fprintf(stderr, "Insufficient memory\n");
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

int compare_batches(const VaccineBatch *a, const VaccineBatch *b)
{
    if (a->year != b->year)
        return a->year - b->year;
    if (a->month != b->month)
        return a->month - b->month;
    if (a->day != b->day)
        return a->day - b->day;
    return strcmp(a->batch_number, b->batch_number);
}

void sort_batches(VaccineBatch *batches, int count)
{
    for (int i = 1; i < count; i++)
    {
        VaccineBatch key = batches[i];
        int j = i - 1;
        while (j >= 0 && compare_batches(&key, &batches[j]) < 0)
        {
            batches[j + 1] = batches[j];
            j--;
        }
        batches[j + 1] = key;
    }
}

void add_batch(VaccinationSystem *system, const char *batch_number, const char *name,
               int day, int month, int year, int doses)
{ // VERIFY DATE
    if (!is_valid_date(day, month, year))
    {
        fprintf(stderr, "invalid date\n");
        return;
    }

    if (year < system->current_year ||
        (year == system->current_year && month < system->current_month) ||
        (year == system->current_year && month == system->current_month && day < system->current_day))
    {
        printf("invalid date\n");
        return;
    }
    // VERIFY BATCH NUMBER FORMAT (UPPERCASE)
    if (!is_valid_batch(batch_number))
    {
        printf("invalid batch\n");
        return;
    }
    // CHECKS SIZE OF BATCH AND NAME
    if (strlen(name) > 51)
    {
        printf("invalid name\n");
        return;
    }

    if (system->num_batches >= 1000)
    {
        fprintf(stderr, "Too many vaccines\n");
        return;
    }
    for (int i = 0; i < system->num_batches; i++)
    {
        if (strcmp(system->batches[i].batch_number, batch_number) == 0)
        {
            fprintf(stderr, "Duplicate batch number\n");
            return;
        }
    }
    system->batches = resize_memory(system->batches, sizeof(VaccineBatch) * (system->num_batches + 1));
    VaccineBatch *new_batch = &system->batches[system->num_batches++];
    strcpy(new_batch->batch_number, batch_number);
    strcpy(new_batch->name, name);
    new_batch->day = day;
    new_batch->month = month;
    new_batch->year = year;
    new_batch->available_doses = doses;
}

void list_batches(VaccinationSystem *system)
{
    sort_batches(system->batches, system->num_batches);
    for (int i = 0; i < system->num_batches; i++)
    {
        printf("%s %02d-%02d-%04d %d %s\n",
               system->batches[i].batch_number,
               system->batches[i].day,
               system->batches[i].month,
               system->batches[i].year,
               system->batches[i].available_doses,
               system->batches[i].name);
    }
}

void administer_vaccine(VaccinationSystem *system, const char *patient_name, const char *vaccine_name)
{
    if (!is_valid_date(system->current_day, system->current_month, system->current_year))
    {
        fprintf(stderr, "invalid date\n");
        return;
    }
    // Find a valid batch
    int batch_index = -1;
    for (int i = 0; i < system->num_batches; i++)
    {
        if (strcmp(system->batches[i].name, vaccine_name) == 0 &&
            system->batches[i].available_doses > 0 &&
            !(system->batches[i].year < system->current_year ||
              (system->batches[i].year == system->current_year && system->batches[i].month < system->current_month) ||
              (system->batches[i].year == system->current_year && system->batches[i].month == system->current_month && system->batches[i].day < system->current_day)))
        {
            batch_index = i;
            break;
        }
    }
    if (batch_index == -1)
    {
        fprintf(stderr, "Out of stock\n");
        return;
    }




    // Add vaccination record
    system->records = resize_memory(system->records, sizeof(VaccinationRecord) * (system->num_records + 1));
    VaccinationRecord *new_record = &system->records[system->num_records++];
    strcpy(new_record->patient_name, patient_name);
    strcpy(new_record->batch_number, system->batches[batch_index].batch_number);
    new_record->day = system->current_day;
    new_record->month = system->current_month;
    new_record->year = system->current_year;
    // Decrease dose count
    system->batches[batch_index].available_doses--;
}

void delete_patient_records(VaccinationSystem *system, const char *patient_name)
{
    int deleted = 0;
    for (int i = 0; i < system->num_records; i++)
    {
        if (strcmp(system->records[i].patient_name, patient_name) == 0)
        {
            // Shift records to overwrite the deleted one
            for (int j = i; j < system->num_records - 1; j++)
            {
                system->records[j] = system->records[j + 1];
            }
            system->num_records--;
            i--; // Adjust index after deletion
            deleted = 1;
        }
    }
    if (!deleted)
    {
        fprintf(stderr, "User not found\n");
    }
}

void list_patient_vaccines(VaccinationSystem *system, const char *patient_name)
{
    int found = 0;
    for (int i = 0; i < system->num_records; i++)
    {
        if (strcmp(system->records[i].patient_name, patient_name) == 0)
        {
            printf("%s %s %02d-%02d-%04d\n",
                   system->records[i].batch_number,
                   system->records[i].patient_name,
                   system->records[i].day,
                   system->records[i].month,
                   system->records[i].year);
            found = 1;
        }
    }
    if (!found)
    {
        fprintf(stderr, "User not found\n");
    }
}

void advance_time(VaccinationSystem *system, int day, int month, int year)
{
    if (!is_valid_date(day, month, year) || year < system->current_year ||
        (year == system->current_year && month < system->current_month) ||
        (year == system->current_year && month == system->current_month && day < system->current_day))
    {
        fprintf(stderr, "invalid date\n");
        return;
    }
    system->current_day = day;
    system->current_month = month;
    system->current_year = year;
    printf("%02d-%02d-%04d\n", day, month, year);
}

void delete_batch(VaccinationSystem *system, const char *batch_number)
{
    int batch_index = -1;
    // Find the index of the batch to delete
    for (int i = 0; i < system->num_batches; i++)
    {
        if (strcmp(system->batches[i].batch_number, batch_number) == 0)
        {
            batch_index = i;
            break;
        }
    }
    if (batch_index == -1)
    {
        fprintf(stderr, "%s\n", get_error_message("batch not found", 0));
        return;
    }
    // Shift all subsequent batches one position to the left
    for (int i = batch_index; i < system->num_batches - 1; i++)
    {
        system->batches[i] = system->batches[i + 1];
    }
    // Reduce the number of batches
    system->num_batches--;
    // Resize the array of batches to free unused memory
    system->batches = resize_memory(system->batches, sizeof(VaccineBatch) * system->num_batches);
}

int main(int argc, char *argv[])
{
    int portuguese_language = 0;
    if (argc > 1 && strcmp(argv[1], "pt") == 0)
    {
        portuguese_language = 1;
    }
    VaccinationSystem system;
    initialize_system(&system);
    char command[101];
    while (1)
    {
        // printf("> ");
        if (scanf(" %[^\n]", command) != 1)
            break;
        if (command[0] == 'q')
        {
            break;
        }
        else if (command[0] == 'c')
        {
            char batch_number[21], name[51];
            int day, month, year, doses;
            sscanf(command, "c %s %d-%d-%d %d %s", batch_number, &day, &month, &year, &doses, name);
            add_batch(&system, batch_number, name, day, month, year, doses);
            continue;
        }
       
        else if (command[0] == 'l')
        {
            list_batches(&system);
        }
        else if (command[0] == 'a')
        {
            char patient_name[101], vaccine_name[51];
            sscanf(command, "a \"%[^\"]\" %s", patient_name, vaccine_name);
            administer_vaccine(&system, patient_name, vaccine_name);
        }
        else if (command[0] == 'r')
        {
            char batch_number[21];
            sscanf(command, "r %s", batch_number);
            delete_batch(&system, batch_number);
        }
        else if (command[0] == 'd')
        {
            char patient_name[101];
            sscanf(command, "d \"%[^\"]\"", patient_name);
            delete_patient_records(&system, patient_name);
        }
        else if (command[0] == 'u')
        {
            char patient_name[101];
            sscanf(command, "u \"%[^\"]\"", patient_name);
            list_patient_vaccines(&system, patient_name);
        }
        else if (command[0] == 't')
        {
            int day, month, year;
            sscanf(command, "t %d-%d-%d", &day, &month, &year);
            advance_time(&system, day, month, year);
        }
        else
        {
            continue;
            }
    }
    free_system(&system);
    return 0;
}