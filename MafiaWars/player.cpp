#include <iostream>
#include <limits>
#include <algorithm>
#include <random>
#include <cstdlib>
#include <string>

#include "player.h"

using namespace std;

// Input validation
int getNumber(string message, int minimum, int maximum)
{
    int number;

    while (true)
    {
        cout << message;

        if (cin >> number)
        {
            if (number >= minimum && number <= maximum)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return number;
            }
        }

        cout << "Invalid input! Please try again.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Wait for Enter
void pressEnter()
{
    cout << "\nPress Enter to continue...";
    cin.get();
}

// Clear console screen
void clearScreen()
{
    system("cls");
}

// Assign random roles
void assignRoles(Player* players, int n, int mafiaCount)
{
    int* order = new int[n];

    for (int i = 0; i < n; i++)
    {
        order[i] = i;
        players[i].role = CIVILIAN;
    }

    random_device rd;
    mt19937 gen(rd());

    shuffle(order, order + n, gen);

    for (int i = 0; i < mafiaCount; i++)
    {
        players[order[i]].role = MAFIA;
    }

    if (mafiaCount + 1 < n)
    {
        players[order[mafiaCount]].role = DOCTOR;
        players[order[mafiaCount + 1]].role = DETECTIVE;
    }

    delete[] order;
}

// Return role name
string roleName(int role)
{
    switch (role)
    {
    case CIVILIAN:
        return "Civilian";

    case MAFIA:
        return "Mafia";

    case DOCTOR:
        return "Doctor";

    case DETECTIVE:
        return "Detective";

    default:
        return "Unknown";
    }
}

// Reveal roles privately
void revealRoles(Player* players, int n)
{
    for (int i = 0; i < n; i++)
    {
        clearScreen();

        cout << "Player " << players[i].id << endl;
        cout << "Pass the screen to this player.\n";

        pressEnter();

        clearScreen();

        cout << "Your role is: "
            << roleName(players[i].role) << endl;

        cout << "\nRemember your role!\n";

        pressEnter();
    }

    clearScreen();
}

// Display living players
void displayAlivePlayers(Player* players, int n)
{
    cout << "\nLiving Players:\n";

    for (int i = 0; i < n; i++)
    {
        if (players[i].alive)
        {
            cout << "Player " << players[i].id << endl;
        }
     }
}