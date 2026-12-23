/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.c to edit this template
 */

/*
 * File:   equipments.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#include "equipments.h"
#include "input.h"
#include "list.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Save equipment data (and their maintenances) to file.
 *
 * File format: magic number, number of equipments, next ID, then for each
 * equipment its record followed by its maintenance records.
 * (The maintenance pointer stored in the record is ignored when loading.)
 *
 * @param equipments Pointer to the Equipments structure containing equipment data.
 */
void saveFileEquip(const Equipments *equipments) {
    FILE *equipFile = fopen(EQUIPMENTS_FILE_NAME, "wb");
    int magic = EQUIPMENTS_FILE_MAGIC;

    if (equipFile == NULL) {
        puts("Error saving equipments!");
        return;
    }

    fwrite(&magic, sizeof(int), 1, equipFile);
    fwrite(&equipments->counterEq, sizeof(int), 1, equipFile);
    fwrite(&equipments->nextId, sizeof(int), 1, equipFile);
    for (int i = 0; i < equipments->counterEq; i++) {
        const Equipment *equipment = &equipments->equipments[i];

        fwrite(equipment, sizeof(Equipment), 1, equipFile);
        fwrite(equipment->maintenance, sizeof(Maintenance), equipment->countMaintenance, equipFile);
    }
    fclose(equipFile);
}

/**
 * @brief Allocates the maintenance array of an equipment.
 */
static void allocMaintenance(Equipment *equipment) {
    equipment->maxMaintenance = equipment->countMaintenance > INITIAL_MAX_MAINTENANCE
                                ? equipment->countMaintenance : INITIAL_MAX_MAINTENANCE;
    equipment->maintenance = safeRealloc(NULL, sizeof(Maintenance) * equipment->maxMaintenance);
}

/**
 * @brief Loads equipment information from a file.
 *
 * If the file does not exist or is invalid, the program starts with no equipments.
 *
 * @param[in,out] equipments A pointer to the Equipments structure to which equipment information will be loaded.
 */
void loadEquip(Equipments *equipments) {
    FILE *equipFile = fopen(EQUIPMENTS_FILE_NAME, "rb");
    int magic = 0, count = 0, valid = 0;
    Equipment *equipment;

    equipments->counterEq = 0;
    equipments->nextId = MIN_ID;
    equipments->maxEq = INITIAL_CAPACITY;
    equipments->equipments = NULL;

    if (equipFile != NULL) {
        if (fread(&magic, sizeof(int), 1, equipFile) == 1 && magic == EQUIPMENTS_FILE_MAGIC
            && fread(&count, sizeof(int), 1, equipFile) == 1
            && fread(&equipments->nextId, sizeof(int), 1, equipFile) == 1
            && count >= 0 && equipments->nextId >= MIN_ID) {

            if (count > equipments->maxEq) {
                equipments->maxEq = count * FACTOR;
            }
            equipments->equipments = safeRealloc(NULL, sizeof(Equipment) * equipments->maxEq);

            valid = 1;
            while (valid && equipments->counterEq < count) {
                equipment = &equipments->equipments[equipments->counterEq];
                valid = fread(equipment, sizeof(Equipment), 1, equipFile) == 1
                        && equipment->countMaintenance >= 0;
                if (valid) {
                    allocMaintenance(equipment);
                    equipments->counterEq++;
                    valid = fread(equipment->maintenance, sizeof(Maintenance), equipment->countMaintenance,
                                  equipFile) == (size_t) equipment->countMaintenance;
                }
            }
        }
        if (!valid) {
            printf(MSG_INVALID_FILE, EQUIPMENTS_FILE_NAME);
            for (int i = 0; i < equipments->counterEq; i++) {
                free(equipments->equipments[i].maintenance);
            }
            equipments->counterEq = 0;
            equipments->nextId = MIN_ID;
        }
        fclose(equipFile);
    }

    if (equipments->equipments == NULL) {
        equipments->equipments = safeRealloc(NULL, sizeof(Equipment) * equipments->maxEq);
    }
}

/**
 * @brief Frees all memory used by the equipments and their maintenances.
 */
void freeEquip(Equipments *equipments) {
    for (int i = 0; i < equipments->counterEq; i++) {
        free(equipments->equipments[i].maintenance);
    }
    free(equipments->equipments);
    equipments->equipments = NULL;
    equipments->counterEq = 0;
}

/**
 * @brief Name of a category.
 */
const char *categoryName(Category category) {
    static const char *names[] = {"Printer", "Computer", "Laptop", "Monitor", "Router", "Switch", "TV",
                                  "Projector", "Access Controller", "Mouse", "Accessory", "Other"};

    return (category >= MIN_CATEGORY && category <= MAX_CATEGORY) ? names[category] : "?";
}

/**
 * @brief Name of an equipment status.
 */
const char *statusName(Status status) {
    static const char *names[] = {"Operational", "In Maintenance", "Non Operational", "For Recycling"};

    return (status >= MIN_STATUS && status <= MAX_STATUS) ? names[status] : "?";
}

/**
 * @brief Name of a maintenance type.
 */
const char *maintenanceName(TypeMaintenance type) {
    static const char *names[] = {"Software Update", "Technical", "Hardware Replacement"};

    return (type >= MIN_TYPE_MAINT && type <= MAX_TYPE_MAINT) ? names[type] : "?";
}

/**
 * @brief Removes the user from an equipment, keeping the user's counter right.
 */
static void releaseEquip(Equipment *equipment, Users *users) {
    int userIndex;

    if (equipment->userId == 0) {
        return;
    }

    userIndex = searchUser(users, equipment->userId);
    if (userIndex != NOT_FOUND && users->users[userIndex].numberEq > 0) {
        users->users[userIndex].numberEq--;
    }
    equipment->userId = 0;
}

/**
 * @brief Changes the status; equipment for recycling loses its user.
 */
static void setStatus(Equipment *equipment, Status status, Users *users) {
    equipment->status = status;
    if (status == FOR_RECYCLING && equipment->userId != 0) {
        printf(MSG_UNLINKED, equipment->id_eq);
        releaseEquip(equipment, users);
    }
}

static void saveAll(const Equipments *equipments, const Users *users) {
    saveFileEquip(equipments);
    saveFileUser(users);
}

/**
 * @brief Create a new equipment.
 *
 * Prompts for the description, category, acquisition date and status.
 * Each equipment gets a unique ID that is never reused.
 *
 * @param equipments Pointer to the Equipments structure containing equipment data.
 */
void createEquip(Equipments *equipments) {
    Equipment *equipment;
    Date minDate = {MIN_DAY, MIN_MONTH, MIN_YEAR};

    if (equipments->counterEq == equipments->maxEq) {
        equipments->maxEq *= FACTOR;
        equipments->equipments = safeRealloc(equipments->equipments, sizeof(Equipment) * equipments->maxEq);
    }

    equipment = &equipments->equipments[equipments->counterEq];
    readString(equipment->description, SIZE_DESCRIPTION, MSG_EQ_DESCRIPTION);
    equipment->category = getInt(MIN_CATEGORY, MAX_CATEGORY, MSG_EQ_CATEGORY);
    equipment->date_aq = readDate("acquisition", minDate);
    equipment->status = getInt(MIN_STATUS, MAX_STATUS, MSG_STATUS);
    equipment->userId = 0;
    equipment->countMaintenance = 0;
    allocMaintenance(equipment);
    equipment->id_eq = equipments->nextId++;
    equipments->counterEq++;

    printf(MSG_EQUIP_CREATED, equipment->id_eq);
    saveFileEquip(equipments);
}

/**
 * @brief Reads an acquisition date that is not after the first maintenance.
 */
static Date readAcquisitionDate(const Equipment *equipment) {
    Date minDate = {MIN_DAY, MIN_MONTH, MIN_YEAR}, date, first;

    while (1) {
        date = readDate("acquisition", minDate);
        if (equipment->countMaintenance == 0) {
            return date;
        }

        first = equipment->maintenance[0].date_maintenance;
        for (int i = 1; i < equipment->countMaintenance; i++) {
            if (compareDates(equipment->maintenance[i].date_maintenance, first) < 0) {
                first = equipment->maintenance[i].date_maintenance;
            }
        }
        if (compareDates(date, first) <= 0) {
            return date;
        }
        printf(MSG_DATE_AFTER_MAINT, first.day, first.month, first.year);
    }
}

/**
 * @brief Edits information for a specific equipment.
 *
 * Prompts for an equipment ID and then for the new description, category,
 * acquisition date and status. The ID is kept.
 *
 * @param[in,out] equipments A pointer to the Equipments structure containing equipment information.
 * @param[in,out] users A pointer to the Users structure (to release the user of recycled equipment).
 */
void editEquip(Equipments *equipments, Users *users) {
    int index;
    Equipment *equipment;

    if (!verifyCounter(equipments) || (index = readEquipIndex(equipments)) == NOT_FOUND) {
        return;
    }
    equipment = &equipments->equipments[index];

    printEquip(equipment);
    readString(equipment->description, SIZE_DESCRIPTION, MSG_EQ_DESCRIPTION);
    equipment->category = getInt(MIN_CATEGORY, MAX_CATEGORY, MSG_EQ_CATEGORY);
    equipment->date_aq = readAcquisitionDate(equipment);
    setStatus(equipment, getInt(MIN_STATUS, MAX_STATUS, MSG_STATUS), users);

    puts(MSG_EQUIP_EDITED);
    saveAll(equipments, users);
}

/**
 * @brief Delete an equipment.
 *
 * Only equipment with the status "for recycling" can be deleted.
 *
 * @param equipments Pointer to the Equipments structure containing equipment data.
 * @param users Pointer to the Users structure (to keep the user's counter right).
 */
void deleteEquip(Equipments *equipments, Users *users) {
    int index;

    if (!verifyCounter(equipments) || (index = readEquipIndex(equipments)) == NOT_FOUND) {
        return;
    }

    if (equipments->equipments[index].status != FOR_RECYCLING) {
        puts(MSG_CANNOT_DELETE);
        return;
    }

    releaseEquip(&equipments->equipments[index], users);
    free(equipments->equipments[index].maintenance);
    for (int i = index; i < equipments->counterEq - 1; i++) {
        equipments->equipments[i] = equipments->equipments[i + 1];
    }
    equipments->counterEq--;
    puts(MSG_EQUIP_DELETED);
    saveAll(equipments, users);
}

/**
 * @brief Adds a maintenance record to a specific equipment.
 *
 * The maintenance date cannot be before the acquisition date nor in the future.
 * The maintenance array grows by FACTOR when full.
 *
 * @param equipments Pointer to the Equipments structure containing information about all equipments.
 */
void addMaintenance(Equipments *equipments) {
    int index;
    Equipment *equipment;
    Maintenance *maintenance;

    if (!verifyCounter(equipments) || (index = readEquipIndex(equipments)) == NOT_FOUND) {
        return;
    }
    equipment = &equipments->equipments[index];

    if (equipment->status == FOR_RECYCLING) {
        puts(MSG_RECYCLED);
        return;
    }

    if (equipment->countMaintenance == equipment->maxMaintenance) {
        equipment->maxMaintenance *= FACTOR;
        equipment->maintenance = safeRealloc(equipment->maintenance,
                                             sizeof(Maintenance) * equipment->maxMaintenance);
    }

    maintenance = &equipment->maintenance[equipment->countMaintenance];
    readString(maintenance->information, SIZE_INFORMATION, MSG_INFO);
    maintenance->type_maintenance = getInt(MIN_TYPE_MAINT, MAX_TYPE_MAINT, MSG_TYPE_MAINT);
    maintenance->date_maintenance = readDate("maintenance", equipment->date_aq);
    maintenance->movement_number = ++equipment->countMaintenance;

    printf(MSG_MAINT_ADDED, maintenance->movement_number);
    saveFileEquip(equipments);
}

/**
 * @brief Links a user to an equipment (or unlinks it, with user ID 0).
 *
 * Equipment for recycling cannot be linked and inactive users cannot receive equipment.
 * If the equipment was linked to another user, that user's counter is updated.
 *
 * @param[in,out] users A pointer to the Users structure containing user information.
 * @param[in,out] equipments A pointer to the Equipments structure containing equipment information.
 */
void linkUser(Users *users, Equipments *equipments) {
    int equipIndex, userIndex, userId;
    Equipment *equipment;

    if (!verifyCounter(equipments) || (equipIndex = readEquipIndex(equipments)) == NOT_FOUND) {
        return;
    }
    equipment = &equipments->equipments[equipIndex];

    userId = getInt(0, MAX_ID, MSG_LINK_USER);

    if (userId == 0) {
        if (equipment->userId == 0) {
            puts(MSG_NOT_LINKED);
        } else {
            releaseEquip(equipment, users);
            printf(MSG_UNLINKED, equipment->id_eq);
            saveAll(equipments, users);
        }
        return;
    }

    if (equipment->status == FOR_RECYCLING) {
        puts(MSG_RECYCLED);
        return;
    }
    if ((userIndex = searchUser(users, userId)) == NOT_FOUND) {
        puts(USER_NOT_FOUND);
        return;
    }
    if (users->users[userIndex].state != ACTIVE) {
        puts(MSG_USER_INACTIVE);
        return;
    }
    if (equipment->userId == userId) {
        puts(MSG_ALREADY_LINKED);
        return;
    }

    releaseEquip(equipment, users);
    equipment->userId = userId;
    users->users[userIndex].numberEq++;
    printf(MSG_LINKED, equipment->id_eq, userId);
    saveAll(equipments, users);
}
