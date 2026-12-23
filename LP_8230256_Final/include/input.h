/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.h to edit this template
 */

/*
 * File:   input.h
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

#define INVALID_VALUE "The entered value is invalid."
#define EMPTY_STRING "The value cannot be empty."
#define MSG_END_OF_INPUT "End of input. Leaving the program."
#define MSG_NO_MEMORY "Not enough memory. Leaving the program."
#define MSG_DATE_TOO_EARLY "The date cannot be before %02d/%02d/%04d.\n"
#define MSG_DATE_IN_FUTURE "The date cannot be in the future."
#define MSG_INVALID_FILE "Invalid or outdated file '%s'. Starting with no data.\n"

#define FACTOR 2
#define INITIAL_CAPACITY 10
#define MIN_ID 1
#define MAX_ID 2147483647
#define NOT_FOUND (-1)

#define MIN_YEAR 2010
#define MIN_MONTH 1
#define MAX_MONTH 12
#define MIN_DAY 1

typedef struct {
    int day, month, year;
} Date;

void cleanInputBuffer(void);
int getInt(int minValue, int maxValue, const char *msg);
void readString(char *string, unsigned int size, const char *msg);
void *safeRealloc(void *ptr, size_t size);

Date today(void);
int daysInMonth(int month, int year);
int compareDates(Date d1, Date d2);
Date readDate(const char *what, Date minDate);
void printDate(Date date);

#endif /* INPUT_H */
