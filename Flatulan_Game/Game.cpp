//
//  Game.cpp
//  Flatulan_Game
//
// 
//
//

#include "Game.hpp"
#include "City.hpp"
#include "Player.hpp"

namespace cs31 {

Game::Game(int rows, int cols, int numFlatulans, int playerHealth) {
    if (numFlatulans < 0) {
        std::cout << "***** Cannot create Game with negative number of Flatulans! *****" << std::endl;
        exit(1);
    }
    if (numFlatulans > MAXFLATULANS) {
        std::cout << "***** Trying to create Game with " << numFlatulans
        << " Flatulans; only " << MAXFLATULANS << " are allowed!" << std::endl;
        exit(1);
    }
    if (rows == 1  &&  cols == 1  &&  numFlatulans > 0) {
        std::cout << "***** Cannot create Game with nowhere to place the Flatulans!" << std::endl;
        exit(1);
    }
    
    // Create city
    mCity = new City(rows, cols);
    
    // Add player
    int playerRow = randInt(1, rows);
    int playerColumn = randInt(1, cols);
    mCity->addPlayer(playerRow, playerColumn, playerHealth);
    
    // Populate with Flatulans
    while (numFlatulans > 0) {
        int flatulanRow = randInt(1, rows);
        int flatulanColumn = randInt(1, cols);
        // Don't put a Flatulan where the player is
        if ( flatulanRow != playerRow  ||  flatulanColumn != playerColumn) {
            mCity->addFlatulan(flatulanRow, flatulanColumn);
            numFlatulans--;
        }
    }
}

Game::~Game() {
    delete mCity;
}

void Game::play() {
    mCity->display();
    Player* p = mCity->getPlayer();
    if (p == nullptr)
        return;
    
    while ( ! p->isPassedOut()  &&  mCity->flatulanCount() > 0) {
        std::cout << "Move (u/d/l/r//q): ";
        std::string action;
        getline(std::cin,action);
        if (action.size() == 0) { // player preaches
            p->preach();
        } else {
            switch (action[0]) {
                default:   // if bad move, nobody moves
                    std::cout << '\a' << std::endl;  // beep
                    continue;
                case 'q':
                    return;
                case 'u':
                case 'd':
                case 'l':
                case 'r':
                    p->move(decodeDirection(action[0]));
                    std::cout << "movecalled" << std::endl;
                    break;
            }
        }
        mCity->moveFlatulans();
        mCity->display();
    }
    if (p->isPassedOut()) {
        std::cout << "You lose." << std::endl;
    }
    else {
        std::cout << "You win." << std::endl;
    }
}

}
