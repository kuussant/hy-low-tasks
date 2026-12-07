#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "local.h"
#include "csv.h"

#define GRAY "\033[90m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"
#define CLEAR_PREVIOUS_LINE "\033[1A\033[2K\r"

static const char *current_test = NULL;

void testing(const char *name) {
    current_test = name;
    printf(GRAY "[" YELLOW "testing" GRAY "]" RESET " %s\n", name);
    fflush(stdout);
}

void test_ok(void) {
    printf(CLEAR_PREVIOUS_LINE GRAY "[" GREEN "ok" GRAY "]" RESET " %s\n",
           current_test);
}

void test_failed(void) {
    printf(CLEAR_PREVIOUS_LINE GRAY "[" RED "failed" GRAY "]" RESET " %s\n",
           current_test);
}

void test_assert_impl(char *condition, int result) {
    if (result) return;

    test_failed();
    printf("Wrong answer: %s\n", condition);
    exit(0);
}

#define test_assert(condition) test_assert_impl(#condition, condition)

void test1(void) {
    char *data[5][4] = {{"Pac-Man", "1980", "Eat the maze", "150"},
                        {"Donkey Kong", "1981", "Rise above the barrels", "120"},
                        {"Tetris", "1984", "Fit in or fade out", "80"},
                        {"The Legend of Zelda", "1986", "Courage opens every dungeon", "120"},
                        {"Zero Wing", "1989", "All your base are belong to us", "100"}};

    CsvReader *reader = csv_open("test1.csv");
    test_assert(reader != NULL);
    CsvRecord *record;
    int count = 0;
    while (record = csv_next_record(reader)) {
        test_assert(record->count == 4);
        for (int i = 0; i < 4; i++) {
            test_assert(strcmp(record->fields[i], data[count][i]) == 0);
        }
        csv_free_record(record);
        count++;
    }
    test_assert(count == 5);
    csv_free(reader);
}

void test2(void) {
    char *data[5][4] = {{"Pac-Man", "1980", "One, two, three", "150"},
                        {"Donkey Kong", "1981", "", "120"},
                        {"Tetris", "1984", "Blocks fall, \"panic\" rises", "80"},
                        {"The Legend of Zelda", "1986", "Courage \"opens\" every dungeon", "120"},
                        {"Zero Wing", "1989", "All your base\nare belong to us", "100"}};

    CsvReader *reader = csv_open("test2.csv");
    test_assert(reader != NULL);
    CsvRecord *record;
    int count = 0;
    while (record = csv_next_record(reader)) {
        test_assert(record->count == 4);
        for (int i = 0; i < 4; i++) {
            test_assert(strcmp(record->fields[i], data[count][i]) == 0);
        }
        csv_free_record(record);
        count++;
    }
    test_assert(count == 5);
    csv_free(reader);
}

void test3(void) {
    char *data[3][1] = {{"all, your, base, are, belong, to, us"},
                        {"\"all\" \"your\" \"base\""},
                        {"all\nyour\nbase\nare\nbelong\nto\nus"}};

    CsvReader *reader = csv_open("test3.csv");
    test_assert(reader != NULL);
    CsvRecord *record;
    int count = 0;
    while (record = csv_next_record(reader)) {
        test_assert(record->count == 1);
        for (int i = 0; i < 1; i++) {
            test_assert(strcmp(record->fields[i], data[count][i]) == 0);
        }
        csv_free_record(record);
        count++;
    }
    test_assert(count == 3);
    csv_free(reader);
}

void fail(char *filename) {
    CsvReader *reader = csv_open(filename);
    test_assert(reader == NULL);
}

int main(void) {
    printf("Local tests:\n");
    printf("****************************************\n");

    local_tests();

    // return 0;
    
    printf("\n\nServer tests:\n");
    printf("****************************************\n");

    testing("test1.csv");
    test1();
    test_ok();

    testing("test2.csv");
    test2();
    test_ok();

    testing("test3.csv");
    test3();
    test_ok();

    testing("fail1.csv");
    fail("fail1.csv");
    test_ok();

    
    testing("fail2.csv");
    fail("fail2.csv");
    test_ok();
    
    testing("fail3.csv");
    fail("fail3.csv");
    test_ok();
    
    testing("fail4.csv");
    fail("fail4.csv");
    test_ok();
    
    testing("fail5.csv");
    fail("fail5.csv");
    test_ok();
    
    printf("Set 5b OK\n");

    return 0;
}
