#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"

typedef struct CsvReader {
    FILE *file;
    char buffer[256];
} CsvReader;

CsvReader* csv_open(char *filename) {
    CsvReader *new_reader = malloc(sizeof(CsvReader));
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("error opening file\n");
        free(new_reader);

        return NULL;
    }

    new_reader->file = file;
    
    int is_first_line = 1;
    int first_line_separs = 0;
    int separs = 0;
    char *line = fgets(new_reader->buffer, sizeof(new_reader->buffer), new_reader->file);

    if (line == NULL) {
        csv_free(new_reader);

        return NULL;
    }

    while (line != NULL) {
        for (int i = 0; line[i]; i++) {
            if (line[i] == ',') {
                separs++;
            }
        }
        
        if (is_first_line == 1) {
            first_line_separs = separs;
            is_first_line = 0;
        }
        
        if (first_line_separs != separs) {
            csv_free(new_reader);

            return NULL;
        }
        
        line = fgets(new_reader->buffer, sizeof(new_reader->buffer), new_reader->file);
        separs = 0;
    }
    
    rewind(new_reader->file);

    return new_reader;
}

CsvRecord* csv_next_record(CsvReader *reader) {
    CsvRecord *record = malloc(sizeof(CsvRecord));
    
    record->count = 0;
    record->fields = NULL;

    char *line = fgets(reader->buffer, sizeof(reader->buffer), reader->file);
    
    if (line == NULL) {
        free(record);
        return NULL;
    }

    int size = 0;
    char *field;
    int start_of_field = 0;
    int count;

    for (int i = 0; line[i]; i++) {
        if (line[i] != ',' && line[i] != '\n') {
            size += 1;
        } else {
            count = ++record->count;
            
            field = malloc(sizeof(char) * (size + 1));
            memcpy(field, line + start_of_field, size);
            field[size] = '\0';

            record->fields = realloc(record->fields, sizeof(char*) * count);
            record->fields[count - 1] = field;

            size = 0;
            start_of_field = i + 1;
        }
    }

    return record;
}

void csv_free_record(CsvRecord *record) {
    for (int i = 0; i < record->count; i++) {
        free(record->fields[i]);
    }
    free(record->fields);
    free(record);
}

void csv_free(CsvReader *reader) {
    fclose(reader->file);
    free(reader);
}
