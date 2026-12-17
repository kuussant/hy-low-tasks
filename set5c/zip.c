#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "zip.h"

typedef struct ZipReader {
    FILE *file;
    long file_pos;
} ZipReader;

ZipReader* zip_open(char *filename) {
    ZipReader *new_reader = malloc(sizeof(ZipReader));
    FILE *file = fopen(filename, "rb");

    new_reader->file = file;
    new_reader->file_pos = 0;

    return new_reader;
}

static int read_bytes(FILE *file, void *buff, long off, size_t n) {
    if (fseek(file, off, SEEK_SET) != 0) return 0;

    return fread(buff, 1, n, file) == n;
}

ZipEntry* zip_next_entry(ZipReader *reader) {
    FILE *file = reader->file;
    ZipEntry *new_entry = malloc(sizeof(ZipEntry));

    long pos = reader->file_pos;
    int res = 0;
    int name_len = 0;
    int exfield_len = 0;

    if (!read_bytes(file, &res, pos, 4) || res != 0x04034B50) {
        free(new_entry);
        return NULL;
    }

    res = 0;

    read_bytes(file, &name_len, pos + 26, 2);
    read_bytes(file, &exfield_len, pos + 28, 2);

    // filename
    char *name_buff = malloc(name_len + 1);
    name_buff[name_len] = '\0';

    read_bytes(file, name_buff, pos + 30, name_len);
    new_entry->filename = name_buff;
    
    // last date modified
    struct tm *modified = &new_entry->modified;

    read_bytes(file, &res, pos + 12, 2);
    modified->tm_year = (res >> 9) + 80;
    modified->tm_mon = ((res >> 5) & 15) - 1;
    modified->tm_mday = res & 31;

    read_bytes(file, &res, pos + 10, 2);
    modified->tm_hour = (res >> 11);
    modified->tm_min = (res >> 5) & 63;
    modified->tm_sec = (res & 31) * 2;
    
    // compression method
    read_bytes(file, &res, pos + 8, 2);
    new_entry->comp_method = res;
    
    // original size
    read_bytes(file, &res, pos + 22, 4);
    new_entry->orig_size = res;
    
    // compressed size
    read_bytes(file, &res, pos + 18, 4);
    new_entry->comp_size = res;

    // update file pos for next entry
    reader->file_pos = pos + 30 + name_len + exfield_len + new_entry->comp_size;

    return new_entry;
}

void zip_free_entry(ZipEntry *entry) {
    free(entry->filename);
    free(entry);
}

void zip_free(ZipReader *reader) {
    fclose(reader->file);
    free(reader);
}
