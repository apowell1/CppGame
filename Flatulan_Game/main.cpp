//
//  main.cpp
//  Flatulan_Game
//
//

#include "Game.hpp"
using namespace cs31;

int main() {
    // Create a game

    Game g(9, 9, 15, 12); // 9x9 board with 15 Flatulans and Player of 12 health levels.
    g.play();  // Play the game
    
    return 0;
}
