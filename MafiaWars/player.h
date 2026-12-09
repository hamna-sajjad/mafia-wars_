#ifndef PLAYER_H
#define PLAYER_H

#include <string>

const int CIVILIAN = 0;
const int MAFIA = 1;
const int DOCTOR = 2;
const int DETECTIVE = 3;

struct Player
{
    int id;
    int role;
    bool alive;
};

int getNumber(std::string message, int minimum, int maximum);

void pressEnter();
void clearScreen();

void assignRoles(Player* players, int n, int mafiaCount);

std::string roleName(int role);

void revealRoles(Player* players, int n);

void displayAlivePlayers(Player* players, int n);

#endif
