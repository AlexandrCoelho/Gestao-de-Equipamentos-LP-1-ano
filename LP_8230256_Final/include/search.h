/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.h to edit this template
 */

/*
 * File:   search.h
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#ifndef SEARCH_H
#define SEARCH_H

#include "equipments.h"

#define MSG_EQ_ID "Enter the equipment id"
#define ERROR_NOT_FOUND "Equipment not found!"
#define ERROR_NO_EQUIP "No equipments!"
#define MSG_FOUND "%d equipment(s) found.\n"

int searchID(const Equipments *equipments, int id);
int readEquipIndex(const Equipments *equipments);
void searchByNumber(const Equipments *equipments);
void searchByDate(const Equipments *equipments);
int verifyCounter(const Equipments *equipments);

#endif /* SEARCH_H */
