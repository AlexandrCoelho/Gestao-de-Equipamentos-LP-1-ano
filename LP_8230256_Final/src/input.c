/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.c to edit this template
 */

/*
 * File:   input.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE_MSG 100

/**
 * @brief Clears the input buffer until the end of the line.
 */
void cleanInputBuffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

/**
 * @brief Leaves the program when there is no more input (avoids infinite loops).
 */
static void exitOnEndOfInput(void) {
    puts(MSG_END_OF_INPUT);
    exit(EXIT_SUCCESS);
}

/**
 * @brief Get an integer value within a specified range.
 * @param minValue The minimum allowed value.
 * @param maxValue The maximum allowed value.
 * @param msg The message prompting the user for input.
 * @return The validated integer value.
 */
int getInt(int minValue, int maxValue, const char *msg) {
    int value, result;

    puts(msg);
    while ((result = scanf("%d", &value)) != 1 || value < minValue || value > maxValue) {
        if (result == EOF) {
            exitOnEndOfInput();
        }
        puts(INVALID_VALUE);
        cleanInputBuffer();
        puts(msg);
    }
    cleanInputBuffer();
    return value;
}

/**
 * @brief Read a non-empty string from the user with a specified maximum length.
 * @param string The buffer to store the string.
 * @param size The size of the buffer.
 * @param msg The message prompting the user for input.
 */
void readString(char *string, unsigned int size, const char *msg) {
    size_t len;

    do {
        puts(msg);

        if (fgets(string, size, stdin) == NULL) {
            exitOnEndOfInput();
        }

        len = strlen(string);
        if (len > 0 && string[len - 1] == '\n') {
            string[--len] = '\0';
        } else {
            cleanInputBuffer();
        }

        if (len == 0) {
            puts(EMPTY_STRING);
        }
    } while (len == 0);
}

/**
 * @brief realloc that leaves the program if there is no memory.
 * @param ptr The block to resize (or NULL to allocate a new one).
 * @param size The new size in bytes.
 * @return The resized block.
 */
void *safeRealloc(void *ptr, size_t size) {
    void *newPtr = realloc(ptr, size);

    if (newPtr == NULL) {
        puts(MSG_NO_MEMORY);
        free(ptr);
        exit(EXIT_FAILURE);
    }
    return newPtr;
}

/**
 * @brief Returns the current system date.
 */
Date today(void) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    Date date = {local->tm_mday, local->tm_mon + 1, local->tm_year + 1900};

    return date;
}

static int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

/**
 * @brief Number of days of a month, considering leap years.
 */
int daysInMonth(int month, int year) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

/**
 * @brief Compare two dates.
 * @param d1 The first date to compare.
 * @param d2 The second date to compare.
 * @return Negative if d1 is earlier, positive if d1 is later, or 0 if they are equal.
 */
int compareDates(Date d1, Date d2) {
    if (d1.year != d2.year) {
        return d1.year - d2.year;
    }
    if (d1.month != d2.month) {
        return d1.month - d2.month;
    }
    return d1.day - d2.day;
}

/**
 * @brief Reads a valid date between minDate and today.
 * @param what Text used in the prompts (ex: "acquisition").
 * @param minDate The earliest date accepted.
 * @return The date entered.
 */
Date readDate(const char *what, Date minDate) {
    Date date, now = today();
    char msg[SIZE_MSG];

    while (1) {
        snprintf(msg, SIZE_MSG, "Enter the %s year (%d-%d)", what, minDate.year, now.year);
        date.year = getInt(minDate.year, now.year, msg);
        snprintf(msg, SIZE_MSG, "Enter the %s month (1-12)", what);
        date.month = getInt(MIN_MONTH, MAX_MONTH, msg);
        snprintf(msg, SIZE_MSG, "Enter the %s day (1-%d)", what, daysInMonth(date.month, date.year));
        date.day = getInt(MIN_DAY, daysInMonth(date.month, date.year), msg);

        if (compareDates(date, minDate) < 0) {
            printf(MSG_DATE_TOO_EARLY, minDate.day, minDate.month, minDate.year);
        } else if (compareDates(date, now) > 0) {
            puts(MSG_DATE_IN_FUTURE);
        } else {
            return date;
        }
    }
}

/**
 * @brief Prints a date as dd/mm/yyyy.
 */
void printDate(Date date) {
    printf("%02d/%02d/%04d", date.day, date.month, date.year);
}
