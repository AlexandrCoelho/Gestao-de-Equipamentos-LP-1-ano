/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.h to edit this template
 */

/*
 * File:   users.h
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#ifndef USERS_H
#define USERS_H

#include "input.h"

#define SIZE_ACRONYM 50
#define SIZE_NAME 50
#define SIZE_FUNCTION 50

#define MSG_NAME "Enter the user's name"
#define MSG_ACRONYM "Enter the user's acronym"
#define MSG_FUNCTION "Enter the user's function"
#define MSG_ID_USER "Enter the user ID"
#define MSG_MODIFY "\n1- Change Name\n2- Change Acronym\n3- Change Function\n4- Change State (active/inactive)\n0- Leave"
#define MSG_CHANGE_STATE "The user has equipment linked, so the user's status has been set to inactive."
#define MSG_USER_HAS_EQUIP "Warning: this user still has %d equipment(s) linked.\n"
#define MSG_USER_CREATED "User created with ID %d.\n"
#define MSG_USER_DELETED "User deleted."
#define NO_USERS "No users!"
#define USER_NOT_FOUND "User not found!"

#define USER_FILE_NAME "userfile.bin"
#define USER_FILE_MAGIC 0x55535231

typedef enum {ACTIVE, INACTIVE} StatusUser;

typedef struct {
    int idCode_user;
    int numberEq;
    char acronym[SIZE_ACRONYM];
    char name[SIZE_NAME];
    char function[SIZE_FUNCTION];
    StatusUser state;
} User;

typedef struct {
    int count_user, max_user, nextId;
    User *users;
} Users;

void saveFileUser(const Users *users);
void loadUser(Users *users);
int searchUser(const Users *users, int id);
int readUserIndex(const Users *users);
int verifyUsers(const Users *users);
void createUser(Users *users);
void modifyUser(Users *users);
void deleteUser(Users *users);
void printUser(const User *user);
void viewUsers(const Users *users);

#endif /* USERS_H */
