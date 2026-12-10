#include <iostream>
#include <fstream>
#include <string>
#include "game.h"

using namespace std;

// Count living players of a particular role
int countAliveRole(Player* players, int n, int role)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (players[i].alive && players[i].role == role)
        {
            count++;
        }
    }

    return count;
}

// Select a living player
int choosePlayer(
    Player* players,
    int n,
    string message,
    int excludedId,
    bool excludeMafia)
{
    bool available = false;

    cout << "\nAvailable players:\n";

    for (int i = 0; i < n; i++)
    {
        if (players[i].alive &&
            players[i].id != excludedId &&
            (!excludeMafia || players[i].role != MAFIA))
        {
            cout << "Player " << players[i].id << endl;
            available = true;
        }
    }

    if (!available)
    {
        cout << "No eligible players available.\n";
        return -1;
    }

    while (true)
    {
        int choice = getNumber(message, 1, n);
        int index = choice - 1;

        if (players[index].alive &&
            players[index].id != excludedId &&
            (!excludeMafia || players[index].role != MAFIA))
        {
            return index;
        }

        cout << "Invalid selection! Try again.\n";
    }
}
// Check which team wins
int checkWinner(Player* players, int n)
{
    int mafiaAlive = countAliveRole(players, n, MAFIA);
    int townAlive = 0;

    for (int i = 0; i < n; i++)
    {
        if (players[i].alive && players[i].role != MAFIA)
        {
            townAlive++;
        }
    }

    if (mafiaAlive == 0)
    {
        return 2;
    }

    if (mafiaAlive >= townAlive)
    {
        return 1;
    }

    return 0;
}

// Save game history
void saveHistory(string result, int round)
{
    ofstream file("mafia_history.txt", ios::app);

    if (file.is_open())
    {
        file << "Mafia Wars Game\n";
        file << "Rounds Played: " << round << endl;
        file << "Winner: " << result << endl;
        file << "--------------------------\n";

        file.close();
    }
}