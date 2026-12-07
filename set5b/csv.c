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
        csv_free(new_reader);

        return NULL;
    }

    new_reader->file = file;

    unsigned char byte;
    
    int inside_quotes = 0;
    int inside_literal = 0;
    int cur_fields = 0;
    int fields = 0;
    int first_fields_ok = 0;

    while (fread(&byte, 1, 1, file) == 1) {
        if (byte == '"') {
            if (inside_quotes == 1) {
                unsigned char next_byte;
                
                // check for double quotes
                if (fread(&next_byte, 1, 1, file) == 1) {
                    if (next_byte == '"') {
                        // enter or exit literal
                        inside_literal = !inside_literal;
                    } else if (inside_literal == 1) {
                        csv_free(new_reader);
                        return NULL;
                    } else {
                        // exit quote mode
                        inside_quotes = 0;
                        fseek(file, -1, SEEK_CUR);
                        continue;
                    }
                } else {
                    // next byte was EOF
                    if (inside_quotes == 1) {
                        break;
                    } else {
                        csv_free(new_reader);
                        return NULL;
                    }
                }
            } else {
                inside_quotes = 1;
                cur_fields++;
                continue;
            }
        } else {
            if (inside_quotes == 0) {
                // new lines create new row, commas create new field
                if (byte == ',' || byte == '\n') {

                    cur_fields++;

                    if (byte == '\n') {
                        if (first_fields_ok == 0) {
                            first_fields_ok = 1;
                            fields = cur_fields;
                        } else if (cur_fields != fields) {
                            csv_free(new_reader);
                            return NULL;
                        }
                        cur_fields = 0;
                    }
                }
            }
        }
    }

    if (inside_quotes == 1) {
        csv_free(new_reader);
        return NULL;
    }

    fseek(file, 0, SEEK_SET);
    return new_reader;
}

CsvRecord* csv_next_record(CsvReader *reader) {
    CsvRecord *record = malloc(sizeof(CsvRecord));
    
    record->count = 0;
    record->fields = NULL;

    unsigned char byte;

    FILE *file = reader->file;

    int inside_quotes = 0;
    int inside_literal = 0;
    int field_size = 0;
    char* field_buff = reader->buffer;
    char* field;

    while (fread(&byte, 1, 1, file) == 1) {
        if (byte == '"') {
            if (inside_quotes == 1) {
                unsigned char next_byte;
                
                // check for double quotes
                if (fread(&next_byte, 1, 1, file) == 1) {
                    if (next_byte == '"') {
                        // enter or exit literal
                        inside_literal = !inside_literal;
                    } else {
                        // exit quote mode
                        inside_quotes = 0;
                        fseek(file, -1, SEEK_CUR);
                        continue;
                    }
                } else if (inside_quotes == 1) break;

                field_size++;
                field_buff[field_size - 1] = (char) next_byte;
            } else {
                inside_quotes = 1;
                continue;
            }
        } else {
            if (inside_quotes == 1) {
                field_size++;
                field_buff[field_size - 1] = (char) byte;
            } else {
                // new lines create new row, commas create new field
                if (byte == ',' || byte == '\n') {
                    record->count++;

                    field = malloc(sizeof(char) * (field_size + 1));
                    memcpy(field, field_buff, field_size);
                    field[field_size] = '\0';
                    
                    record->fields = realloc(record->fields, sizeof(char*) * record->count);
                    record->fields[record->count - 1] = field;
                    
                    field_size = 0;

                    if (byte == '\n') return record;
                } else {
                    field_size++;
                    field_buff[field_size - 1] = (char) byte;
                }
            }
        }
    }

    free(record);

    return NULL;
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
