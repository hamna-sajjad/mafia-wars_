#include <iostream>
#include "game.h"

using namespace std;

int main()
{
    int n;
    int mafiaCount;

    cout << "================================\n";
    cout << "          MAFIA WARS\n";
    cout << "================================\n";

    // Get total number of players
    n = getNumber(
        "Enter total number of players (minimum 4): ",
        4, 100
    );

    // Get number of Mafia members
    mafiaCount = getNumber(
        "Enter number of Mafia members: ",
        1, n - 3
    );

    // Create dynamic array of players
    Player* players = new Player[n];

    // Initialize players
    for (int i = 0; i < n; i++)
    {
        players[i].id = i + 1;
        players[i].role = CIVILIAN;
        players[i].alive = true;
    }

    // Assign random roles
    assignRoles(players, n, mafiaCount);

    // Display game information
    cout << "\n========== GAME INFORMATION ==========\n";

    cout << "Total Players: " << n << endl;
    cout << "Total Mafia: " << mafiaCount << endl;
    cout << "Doctor: 1\n";
    cout << "Detective: 1\n";
    cout << "Civilians: " << n - mafiaCount - 2 << endl;

    cout << "\nRoles assigned successfully!\n";

    // Reveal roles privately
    pressEnter();
    revealRoles(players, n);

    // Start the game
    runGame(players, n, mafiaCount);

    // Release dynamic memory
    delete[] players;

    cout << "\nThank you for playing Mafia Wars!\n";

    return 0;
}