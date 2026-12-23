/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/*
 * File:   main.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:26
 */

#include "menus.h"
#include <stdlib.h>

int main(void) {
    Users users;
    Equipments equipments;

    loadUser(&users);
    loadEquip(&equipments);
    mainMenu(&users, &equipments);
    saveFileUser(&users);
    saveFileEquip(&equipments);
    free(users.users);
    freeEquip(&equipments);
    return EXIT_SUCCESS;
}
