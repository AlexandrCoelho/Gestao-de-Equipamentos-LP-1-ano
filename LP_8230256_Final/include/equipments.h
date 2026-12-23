/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.h to edit this template
 */

/*
 * File:   equipments.h
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#ifndef EQUIPMENTS_H
#define EQUIPMENTS_H

#include "input.h"
#include "users.h"

#define MSG_EQ_DESCRIPTION "Enter the equipment description"
#define MSG_EQ_CATEGORY "Select the category:\n0-PRINTER\n1-COMPUTER\n2-LAPTOP\n3-MONITOR\n4-ROUTER\n5-SWITCH\n6-TV\n7-PROJECTOR\n8-ACCESS_CONTROLLER\n9-MOUSE\n10-ACCESSORY\n11-OTHER"
#define MSG_STATUS "Enter the equipment status:\n0-Operational\n1-In Maintenance\n2-Non Operational\n3-For Recycling"
#define MSG_INFO "Enter the maintenance information"
#define MSG_TYPE_MAINT "What kind of maintenance is it:\n0-Software Update\n1-Technical\n2-Hardware Replacement"
#define MSG_LINK_USER "Enter the user ID to link (0 to unlink)"

#define MSG_EQUIP_CREATED "Equipment created with ID %d.\n"
#define MSG_EQUIP_EDITED "Equipment updated."
#define MSG_EQUIP_DELETED "Equipment deleted."
#define MSG_CANNOT_DELETE "Only equipment for recycling can be deleted."
#define MSG_RECYCLED "Equipment is for recycling: operation not allowed."
#define MSG_USER_INACTIVE "The user is inactive: cannot receive equipment."
#define MSG_ALREADY_LINKED "Equipment is already linked to this user."
#define MSG_NOT_LINKED "Equipment has no user linked."
#define MSG_LINKED "Equipment %d linked to user %d.\n"
#define MSG_UNLINKED "Equipment %d is now free.\n"
#define MSG_MAINT_ADDED "Maintenance #%d registered.\n"
#define MSG_DATE_AFTER_MAINT "The acquisition date cannot be after the first maintenance (%02d/%02d/%04d).\n"

#define MIN_CATEGORY 0
#define MAX_CATEGORY 11
#define MIN_STATUS 0
#define MAX_STATUS 3
#define MIN_TYPE_MAINT 0
#define MAX_TYPE_MAINT 2
#define SIZE_DESCRIPTION 50
#define SIZE_INFORMATION 50
#define INITIAL_MAX_MAINTENANCE 2

#define EQUIPMENTS_FILE_NAME "eqfile.bin"
#define EQUIPMENTS_FILE_MAGIC 0x45515131

typedef enum {
    PRINTER, COMPUTER, LAPTOP, MONITOR, ROUTER, SWITCH, TV, PROJECTOR, ACCESS_CONTROLLER, MOUSE, ACCESSORY, OTHER
} Category;

typedef enum {
    OPERATIONAL, IN_MAINTENANCE, NON_OPERATIONAL, FOR_RECYCLING
} Status;

typedef enum {
    SOFTWARE_UPDATE, TECHNICAL, HARDWARE_REPLACEMENT
} TypeMaintenance;

typedef struct {
    TypeMaintenance type_maintenance;
    char information[SIZE_INFORMATION];
    int movement_number;
    Date date_maintenance;
} Maintenance;

typedef struct {
    int id_eq;
    char description[SIZE_DESCRIPTION];
    Category category;
    Date date_aq;
    Status status;
    int userId;                 /* 0 = no user linked */
    int countMaintenance;
    int maxMaintenance;
    Maintenance *maintenance;
} Equipment;

typedef struct {
    int counterEq, maxEq, nextId;
    Equipment *equipments;
} Equipments;

void saveFileEquip(const Equipments *equipments);
void loadEquip(Equipments *equipments);
void freeEquip(Equipments *equipments);
void createEquip(Equipments *equipments);
void editEquip(Equipments *equipments, Users *users);
void deleteEquip(Equipments *equipments, Users *users);
void addMaintenance(Equipments *equipments);
void linkUser(Users *users, Equipments *equipments);

const char *categoryName(Category category);
const char *statusName(Status status);
const char *maintenanceName(TypeMaintenance type);

#endif /* EQUIPMENTS_H */
