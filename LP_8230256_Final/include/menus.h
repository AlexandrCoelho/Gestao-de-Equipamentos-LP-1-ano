/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.h to edit this template
 */

/*
 * File:   menus.h
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:28
 */

#ifndef MENUS_H
#define MENUS_H

#include "users.h"
#include "equipments.h"

#define MIN_VALUE_MENU 0
#define MAX_MAIN_MENU 7
#define MAX_MENU_EQUIPMENT 3
#define MAX_MENU_USER 4
#define MAX_MENU_LIST 3
#define MAX_MENU_SEARCH 2
#define MSG_OPTION "Choose an option"

void mainMenu(Users *users, Equipments *equipments);
void userMenu(Users *users);
void menuEq(Equipments *equipments, Users *users);
void menuEquipList(const Equipments *equipments);
void menuSearch(const Equipments *equipments);

#endif /* MENUS_H */
