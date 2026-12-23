/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.h to edit this template
 */

/*
 * File:   list.h
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:30
 */

#ifndef LIST_H
#define LIST_H

#include "equipments.h"

#define NO_EQUIP "No equipments to list!"
#define NO_EQUIP_FREE "No free equipments!"
#define NO_EQUIP_RECY "No recycle equipments!"
#define NO_MAINT "No maintenance registered."

void history(Equipments *equipments, const Users *users);
void listEquip(const Equipments *equipments);
void listFree(const Equipments *equipments);
void listForRecycling(const Equipments *equipments);
void printEquip(const Equipment *equipment);

#endif /* LIST_H */
