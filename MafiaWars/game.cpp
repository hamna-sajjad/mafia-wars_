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
// Night phase function
void runNightPhase(Player* players, int n)
{
    cout << "\n========== NIGHT PHASE ==========\n";

    int mafiaTarget = -1;
    int doctorTarget = -1;

    // Mafia turn
    if (countAliveRole(players, n, MAFIA) > 0)
    {
        cout << "\nMafia Turn\n";

        mafiaTarget = choosePlayer(
            players, n,
            "Enter player number to attack: ",
            -1, true
        );
    }

    // Doctor turn
    if (countAliveRole(players, n, DOCTOR) > 0)
    {
        cout << "\nDoctor Turn\n";

        doctorTarget = choosePlayer(
            players, n,
            "Enter player number to protect: ",
            -1, false
        );
    }

    // Detective turn
    for (int i = 0; i < n; i++)
    {
        if (players[i].alive && players[i].role == DETECTIVE)
        {
            cout << "\nDetective Turn\n";

            int investigated = choosePlayer(
                players, n,
                "Enter player number to investigate: ",
                players[i].id, false
            );

            if (investigated != -1)
            {
                cout << "\nInvestigation Result: Player "
                    << players[investigated].id
                    << " is "
                    << roleName(players[investigated].role)
                    << endl;
            }

            break;
        }
    }

    // Resolve Mafia attack
    if (mafiaTarget != -1)
    {
        if (mafiaTarget == doctorTarget)
        {
            cout << "\nDoctor saved Player "
                << players[mafiaTarget].id << "!\n";
        }
        else
        {
            players[mafiaTarget].alive = false;

            cout << "\nPlayer "
                << players[mafiaTarget].id
                << " was eliminated.\n";
        }
    }
}