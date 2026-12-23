/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.c to edit this template
 */

/*
 * File:   search.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#include "search.h"
#include "list.h"
#include "input.h"
#include <stdio.h>

/**
 * @brief Finds an equipment by ID.
 *
 * @param equipments Pointer to the Equipments structure.
 * @param id The equipment ID.
 * @return The equipment's index in the array, or NOT_FOUND.
 */
int searchID(const Equipments *equipments, int id) {
    for (int i = 0; i < equipments->counterEq; i++) {
        if (equipments->equipments[i].id_eq == id) {
            return i;
        }
    }
    return NOT_FOUND;
}

/**
 * @brief Asks for an equipment ID and returns its index.
 *
 * @param equipments Pointer to the Equipments structure.
 * @return The equipment's index, or NOT_FOUND (a message is shown).
 */
int readEquipIndex(const Equipments *equipments) {
    int index = searchID(equipments, getInt(MIN_ID, MAX_ID, MSG_EQ_ID));

    if (index == NOT_FOUND) {
        puts(ERROR_NOT_FOUND);
    }
    return index;
}

/**
 * @brief Asks for an equipment ID and shows that equipment.
 */
void searchByNumber(const Equipments *equipments) {
    int index;

    if (verifyCounter(equipments) && (index = readEquipIndex(equipments)) != NOT_FOUND) {
        printEquip(&equipments->equipments[index]);
    }
}

/**
 * @brief Asks for a date and shows all equipment acquired on that date.
 */
void searchByDate(const Equipments *equipments) {
    int counter = 0;
    Date minDate = {MIN_DAY, MIN_MONTH, MIN_YEAR}, date;

    if (!verifyCounter(equipments)) {
        return;
    }

    date = readDate("acquisition", minDate);
    for (int i = 0; i < equipments->counterEq; i++) {
        if (compareDates(equipments->equipments[i].date_aq, date) == 0) {
            printEquip(&equipments->equipments[i]);
            counter++;
        }
    }

    if (counter == 0) {
        puts(ERROR_NOT_FOUND);
    } else {
        printf(MSG_FOUND, counter);
    }
}

/**
 * @brief Verify existence of equipments.
 *
 * @return 1 if there are equipments, 0 otherwise (a message is shown).
 */
int verifyCounter(const Equipments *equipments) {
    if (equipments->counterEq > 0) {
        return 1;
    }
    puts(ERROR_NO_EQUIP);
    return 0;
}
