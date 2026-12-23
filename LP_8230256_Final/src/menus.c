/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.c to edit this template
 */

/*
 * File:   menus.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:28
 */

#include "menus.h"
#include "input.h"
#include "list.h"
#include "search.h"
#include <stdio.h>

/**
 * @brief Displays a menu for managing users (create, edit, remove, view).
 *
 * @param[in] users A pointer to the Users structure containing user information.
 */
void userMenu(Users *users) {
    int option;

    do {
        puts("----------------------------");
        puts("0- Back");
        puts("1- Create User");
        puts("2- Edit User");
        puts("3- Remove User");
        puts("4- View Users");
        puts("----------------------------");

        option = getInt(MIN_VALUE_MENU, MAX_MENU_USER, MSG_OPTION);

        switch (option) {
            case 1:
                createUser(users);
                break;
            case 2:
                modifyUser(users);
                break;
            case 3:
                deleteUser(users);
                break;
            case 4:
                viewUsers(users);
                break;
            default:
                break;
        }
    } while (option != 0);
}

/**
 * @brief Displays the main menu for managing equipment and users.
 *
 * @param[in] users A pointer to the Users structure containing user information.
 * @param[in] equipments A pointer to the Equipments structure containing equipment information.
 */
void mainMenu(Users *users, Equipments *equipments) {
    int option;

    do {
        puts("----------------------------");
        puts("       MAIN MENU");
        puts("----------------------------");
        puts("0- Quit");
        puts("1- Managing Equipment");
        puts("2- Manage Users");
        puts("3- View Equipment History");
        puts("4- Add maintenance to equipment");
        puts("5- Listings");
        puts("6- Search Equipment");
        puts("7- Link Equipment to User");
        puts("----------------------------");
        option = getInt(MIN_VALUE_MENU, MAX_MAIN_MENU, MSG_OPTION);

        switch (option) {
            case 1:
                menuEq(equipments, users);
                break;
            case 2:
                userMenu(users);
                break;
            case 3:
                history(equipments, users);
                break;
            case 4:
                addMaintenance(equipments);
                break;
            case 5:
                menuEquipList(equipments);
                break;
            case 6:
                menuSearch(equipments);
                break;
            case 7:
                linkUser(users, equipments);
                break;
            default:
                break;
        }
    } while (option != 0);
}

/**
 * @brief Displays a menu for managing equipment (create, edit, delete).
 *
 * @param[in] equipments A pointer to the Equipments structure containing equipment information.
 * @param[in] users A pointer to the Users structure containing user information.
 */
void menuEq(Equipments *equipments, Users *users) {
    int option;

    do {
        puts("----------------------------");
        puts("0- Back");
        puts("1- Create Equipment");
        puts("2- Edit Equipment");
        puts("3- Delete Equipment");
        puts("----------------------------");

        option = getInt(MIN_VALUE_MENU, MAX_MENU_EQUIPMENT, MSG_OPTION);

        switch (option) {
            case 1:
                createEquip(equipments);
                break;
            case 2:
                editEquip(equipments, users);
                break;
            case 3:
                deleteEquip(equipments, users);
                break;
            default:
                break;
        }
    } while (option != 0);
}

/**
 * @brief Displays a menu for listing equipments.
 *
 * @param[in] equipments A pointer to the Equipments structure containing equipment information.
 */
void menuEquipList(const Equipments *equipments) {
    int option;

    do {
        puts("----------------------------");
        puts("0- Back");
        puts("1- List Equipments");
        puts("2- List Equipments With No User");
        puts("3- List Equipments For Recycle");
        puts("----------------------------");

        option = getInt(MIN_VALUE_MENU, MAX_MENU_LIST, MSG_OPTION);

        switch (option) {
            case 1:
                listEquip(equipments);
                break;
            case 2:
                listFree(equipments);
                break;
            case 3:
                listForRecycling(equipments);
                break;
            default:
                break;
        }
    } while (option != 0);
}

/**
 * @brief Displays a menu for searching equipments by number or by acquisition date.
 *
 * @param[in] equipments A pointer to the Equipments structure containing equipment information.
 */
void menuSearch(const Equipments *equipments) {
    int option;

    do {
        puts("----------------------------");
        puts("0- Back");
        puts("1- Search by number");
        puts("2- Search by acquisition date");
        puts("----------------------------");

        option = getInt(MIN_VALUE_MENU, MAX_MENU_SEARCH, MSG_OPTION);

        switch (option) {
            case 1:
                searchByNumber(equipments);
                break;
            case 2:
                searchByDate(equipments);
                break;
            default:
                break;
        }
    } while (option != 0);
}
