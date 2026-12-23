/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/file_header.c to edit this template
 */

/*
 * File:   users.c
 * Author: claud
 *
 * Created on 7 de fevereiro de 2024, 18:29
 */

#include "users.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Save user data to a file.
 *
 * File format: magic number, number of users, next ID, users.
 *
 * @param users Pointer to the Users structure containing user data.
 */
void saveFileUser(const Users *users) {
    FILE *userFile = fopen(USER_FILE_NAME, "wb");
    int magic = USER_FILE_MAGIC;

    if (userFile == NULL) {
        puts("Error saving users!");
        return;
    }

    fwrite(&magic, sizeof(int), 1, userFile);
    fwrite(&users->count_user, sizeof(int), 1, userFile);
    fwrite(&users->nextId, sizeof(int), 1, userFile);
    fwrite(users->users, sizeof(User), users->count_user, userFile);
    fclose(userFile);
}

/**
 * @brief Load user data from a file.
 *
 * If the file doesn't exist or is invalid, the program starts with no users.
 *
 * @param users Pointer to the Users structure to store loaded user data.
 */
void loadUser(Users *users) {
    FILE *userFile = fopen(USER_FILE_NAME, "rb");
    int magic = 0, valid = 0;

    users->count_user = 0;
    users->nextId = MIN_ID;
    users->max_user = INITIAL_CAPACITY;
    users->users = NULL;

    if (userFile != NULL) {
        if (fread(&magic, sizeof(int), 1, userFile) == 1 && magic == USER_FILE_MAGIC
            && fread(&users->count_user, sizeof(int), 1, userFile) == 1
            && fread(&users->nextId, sizeof(int), 1, userFile) == 1
            && users->count_user >= 0 && users->nextId >= MIN_ID) {

            if (users->count_user > users->max_user) {
                users->max_user = users->count_user * FACTOR;
            }
            users->users = safeRealloc(NULL, sizeof(User) * users->max_user);
            valid = fread(users->users, sizeof(User), users->count_user, userFile)
                    == (size_t) users->count_user;
        }
        if (!valid) {
            printf(MSG_INVALID_FILE, USER_FILE_NAME);
            users->count_user = 0;
            users->nextId = MIN_ID;
        }
        fclose(userFile);
    }

    if (users->users == NULL) {
        users->users = safeRealloc(NULL, sizeof(User) * users->max_user);
    }
}

/**
 * @brief Search for a user by ID code.
 *
 * @param users The Users structure containing user data.
 * @param id The ID code to search for.
 * @return The index of the user if found, or NOT_FOUND.
 */
int searchUser(const Users *users, int id) {
    for (int i = 0; i < users->count_user; i++) {
        if (users->users[i].idCode_user == id) {
            return i;
        }
    }
    return NOT_FOUND;
}

/**
 * @brief Asks for a user ID and returns the user's index.
 *
 * @param users The Users structure containing user data.
 * @return The index of the user, or NOT_FOUND (a message is shown).
 */
int readUserIndex(const Users *users) {
    int index = searchUser(users, getInt(MIN_ID, MAX_ID, MSG_ID_USER));

    if (index == NOT_FOUND) {
        puts(USER_NOT_FOUND);
    }
    return index;
}

/**
 * @brief Verify existence of users.
 *
 * @param users The Users structure containing user data.
 * @return 1 if users exist, 0 if no users exist (a message is shown).
 */
int verifyUsers(const Users *users) {
    if (users->count_user > 0) {
        return 1;
    }
    puts(NO_USERS);
    return 0;
}

/**
 * @brief Create a new user.
 *
 * Prompts for the name, acronym and function. The array grows by FACTOR when full.
 * Each user gets a unique ID that is never reused.
 *
 * @param users Pointer to the Users structure containing user data.
 */
void createUser(Users *users) {
    User *user;

    if (users->count_user == users->max_user) {
        users->max_user *= FACTOR;
        users->users = safeRealloc(users->users, sizeof(User) * users->max_user);
    }

    user = &users->users[users->count_user];
    readString(user->name, SIZE_NAME, MSG_NAME);
    readString(user->acronym, SIZE_ACRONYM, MSG_ACRONYM);
    readString(user->function, SIZE_FUNCTION, MSG_FUNCTION);
    user->numberEq = 0;
    user->state = ACTIVE;
    user->idCode_user = users->nextId++;
    users->count_user++;

    printf(MSG_USER_CREATED, user->idCode_user);
    saveFileUser(users);
}

/**
 * @brief Modify user information (name, acronym, function or state).
 *
 * @param users Pointer to the Users structure containing user data.
 */
void modifyUser(Users *users) {
    int index, option;
    User *user;

    if (!verifyUsers(users) || (index = readUserIndex(users)) == NOT_FOUND) {
        return;
    }
    user = &users->users[index];

    do {
        printUser(user);
        option = getInt(0, 4, MSG_MODIFY);

        switch (option) {
            case 1:
                readString(user->name, SIZE_NAME, MSG_NAME);
                break;
            case 2:
                readString(user->acronym, SIZE_ACRONYM, MSG_ACRONYM);
                break;
            case 3:
                readString(user->function, SIZE_FUNCTION, MSG_FUNCTION);
                break;
            case 4:
                user->state = (user->state == ACTIVE) ? INACTIVE : ACTIVE;
                if (user->state == INACTIVE && user->numberEq > 0) {
                    printf(MSG_USER_HAS_EQUIP, user->numberEq);
                }
                break;
            default:
                break;
        }
        saveFileUser(users);
    } while (option != 0);
}

/**
 * @brief Delete a user.
 *
 * If the user has no linked equipments, the record is removed.
 * Otherwise the user's state is changed to inactive.
 *
 * @param users Pointer to the Users structure containing user data.
 */
void deleteUser(Users *users) {
    int index;

    if (!verifyUsers(users) || (index = readUserIndex(users)) == NOT_FOUND) {
        return;
    }

    if (users->users[index].numberEq == 0) {
        for (int i = index; i < users->count_user - 1; i++) {
            users->users[i] = users->users[i + 1];
        }
        users->count_user--;
        puts(MSG_USER_DELETED);
    } else {
        users->users[index].state = INACTIVE;
        puts(MSG_CHANGE_STATE);
    }
    saveFileUser(users);
}

/**
 * @brief Print the details of one user.
 */
void printUser(const User *user) {
    printf("\nUser ID: %d", user->idCode_user);
    printf("\nUser name: %s", user->name);
    printf("\nUser acronym: %s", user->acronym);
    printf("\nUser function: %s", user->function);
    printf("\nUser state: %s", user->state == ACTIVE ? "active" : "inactive");
    printf("\nLinked equipments: %d\n", user->numberEq);
}

/**
 * @brief View all users.
 *
 * @param users The Users structure containing user data.
 */
void viewUsers(const Users *users) {
    if (verifyUsers(users)) {
        for (int i = 0; i < users->count_user; i++) {
            printUser(&users->users[i]);
        }
    }
}
