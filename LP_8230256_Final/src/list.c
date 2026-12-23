/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.c to edit this template
 */

/*
 * File:   list.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:30
 */

#include "list.h"
#include "search.h"
#include <stdio.h>

/**
 * @brief Swap two Maintenance structures.
 *
 * @param a Pointer to the first Maintenance structure.
 * @param b Pointer to the second Maintenance structure.
 */
static void swap(Maintenance *a, Maintenance *b) {
    Maintenance temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Sort the maintenances of an equipment by date.
 *
 * @param equipment The equipment whose maintenances are to be sorted.
 */
static void sortMaintenance(Equipment *equipment) {
    for (int i = 0; i < equipment->countMaintenance; i++) {
        for (int j = i + 1; j < equipment->countMaintenance; j++) {
            if (compareDates(equipment->maintenance[i].date_maintenance,
                             equipment->maintenance[j].date_maintenance) > 0) {
                swap(&equipment->maintenance[i], &equipment->maintenance[j]);
            }
        }
    }
}

/**
 * @brief Display an equipment, its current user and its maintenance history sorted by date.
 *
 * @param equipments The Equipments structure containing information about all equipments.
 * @param users The Users structure (to show the name of the current user).
 */
void history(Equipments *equipments, const Users *users) {
    int index, userIndex;
    Equipment *equipment;
    const Maintenance *maintenance;

    if (!verifyCounter(equipments) || (index = readEquipIndex(equipments)) == NOT_FOUND) {
        return;
    }
    equipment = &equipments->equipments[index];

    printEquip(equipment);
    if (equipment->userId != 0) {
        userIndex = searchUser(users, equipment->userId);
        printf("Current user: %s\n", userIndex != NOT_FOUND ? users->users[userIndex].name : "(deleted)");
    }

    puts("------ Maintenance history ------");
    if (equipment->countMaintenance == 0) {
        puts(NO_MAINT);
    }

    sortMaintenance(equipment);
    for (int i = 0; i < equipment->countMaintenance; i++) {
        maintenance = &equipment->maintenance[i];
        printf("#%d  ", maintenance->movement_number);
        printDate(maintenance->date_maintenance);
        printf("  %s  %s\n", maintenanceName(maintenance->type_maintenance), maintenance->information);
    }
}

/**
 * @brief List all equipments, excluding those marked for recycling.
 *
 * @param equipments Pointer to the Equipments structure containing equipments information.
 */
void listEquip(const Equipments *equipments) {
    int counter = 0;

    for (int i = 0; i < equipments->counterEq; i++) {
        if (equipments->equipments[i].status != FOR_RECYCLING) {
            printEquip(&equipments->equipments[i]);
            counter++;
        }
    }

    if (counter == 0) {
        puts(NO_EQUIP);
    }
}

/**
 * @brief List equipments that are not linked to any user.
 *
 * @param equipments Pointer to the Equipments structure containing equipments information.
 */
void listFree(const Equipments *equipments) {
    int counter = 0;

    for (int i = 0; i < equipments->counterEq; i++) {
        if (equipments->equipments[i].userId == 0) {
            printEquip(&equipments->equipments[i]);
            counter++;
        }
    }

    if (counter == 0) {
        puts(NO_EQUIP_FREE);
    }
}

/**
 * @brief List equipments marked for recycling.
 *
 * @param equipments Pointer to the Equipments structure containing equipments information.
 */
void listForRecycling(const Equipments *equipments) {
    int counter = 0;

    for (int i = 0; i < equipments->counterEq; i++) {
        if (equipments->equipments[i].status == FOR_RECYCLING) {
            printEquip(&equipments->equipments[i]);
            counter++;
        }
    }

    if (counter == 0) {
        puts(NO_EQUIP_RECY);
    }
}

/**
 * @brief Print details of an equipment.
 *
 * @param equipment Pointer to the Equipment structure containing details of the equipment.
 */
void printEquip(const Equipment *equipment) {
    printf("\nEquipment id: %d", equipment->id_eq);
    printf("\nEquipment description: %s", equipment->description);
    printf("\nEquipment category: %s", categoryName(equipment->category));
    printf("\nEquipment acquisition date: ");
    printDate(equipment->date_aq);
    printf("\nEquipment status: %s", statusName(equipment->status));
    if (equipment->userId != 0) {
        printf("\nEquipment user: %d", equipment->userId);
    } else {
        printf("\nEquipment user: none");
    }
    printf("\nEquipment number of maintenances: %d\n", equipment->countMaintenance);
}
