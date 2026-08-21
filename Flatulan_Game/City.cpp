//
//  City.cpp
//  Flatulan_Game
//
//

#include "City.hpp"
#include "Flatulan.hpp"
#include "Player.hpp"

namespace cs31 {

City::City(int rows, int cols) {
    if (rows <= 0 || cols <= 0 || rows > MAXROWS || cols > MAXCOLS) {
        std::cout << "***** City created with invalid size *****" << std::endl;
        exit(1);
    }
    
    mRows = rows;
    mColumns = cols;
    mNumFlatulans = 0;
    mPlayer = nullptr;
}

City::~City() {
    delete mPlayer;
    for (int i = 0; i < mNumFlatulans; i++) {
        delete mFlatulans[i];
    }
}

int City::numRows() const {
    return mRows;
}

int City::numColumns() const {
    return mColumns;
}

Player* City::getPlayer() const {
    return mPlayer;
}

bool City::isPlayerAt(int row, int column) const {
    return (getPlayer()->getRow() == row && getPlayer()->getColumn() == column);
}

int City::flatulanCount() const {
    return mNumFlatulans;
}

int City::numFlatulansAt(int row, int column) const {
    int count = 0;
    for (int i = 0; i < mNumFlatulans; i++) {
        if (mFlatulans[i]->getRow() == row && mFlatulans[i]->getColumn() == column) {
            count++;
        }
    }
    return count;
}

bool City::determineNewPosition(int& row, int& column, int direction) const // function used as a public way of accessing isInBounds(row, column);
{
    
    switch (direction) // switch through possible directions
    {
        case UP:
            if (!isInBounds(row - 1, column)) {
                return false;
            }
            return true;
        case DOWN:
            if (!isInBounds(row + 1, column)) {
                return false;
            }
            return true;
        case LEFT:
            if (!isInBounds(row, column - 1)) {
                return false;
            }
            return true;
        case RIGHT:
            if (!isInBounds(row, column + 1)) {
                return false;
            }
            return true;
        default:
            // cerr << "determineNewPosition default" << std::std::endl;
            return false;
    }
}

void City::display() const
{
    // Position (row,column) in the city coordinate system is represented in
    // the array element grid[row-1][column-1]
    char grid[MAXROWS][MAXCOLS];
    
    // Fill the grid with dots
    for (int row = 0; row < numRows(); row++) {
        for (int column = 0; column < numColumns(); column++) {
            grid[row][column] = '.';
        }
    }
    for (int row = 0; row < numRows(); row++) {
        for (int column = 0; column < numColumns(); column++) {
            if (numFlatulansAt(row + 1, column + 1) > 8) { // if more than 8 flatulans at said position display the number 9
                grid[row][column] = '9';
            }
            if (numFlatulansAt(row + 1, column + 1) == 1) { // if 1 flatulan at said position display the character F
                grid[row][column] = 'F';
            }
            if (numFlatulansAt(row + 1, column +1 ) <= 8 && numFlatulansAt(row + 1, column + 1) >= 2) { // if there are between 2 and 8 flatulans at said position display the exact number of flatulans
                grid[row][column] = '0' + numFlatulansAt(row+1, column+1);
            }
        }
    }
    // Indicate player's position
    if (mPlayer != nullptr) {
        // Set the char to '@', unless there's also a Flatulan there
        // (which should never happen), in which case set it to ''.
        char& gridChar = grid[mPlayer->getRow() - 1][mPlayer->getColumn() - 1];
        if (gridChar == '.') {
            gridChar = '@';
        } else {
            gridChar = '*';
        }
    }
    // Draw the grid
    clearScreen();
    for (int row = 0; row < numRows(); row++) {
        for (int column = 0; column < numColumns(); column++) {
            std::cout << grid[row][column];
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    
    // Write Flatulan and player info
    std::cout << "There are " << mNumFlatulans << " unconverted Flatulans remaining." << std::endl;
    if (mPlayer == nullptr) {
        std::cout << "There is no player." << std::endl;
    } else {
        std::cout << "The player's row (top to bottom) is: " << mPlayer->getRow() << ", and the player's column (left to right) is: " << mPlayer->getColumn() << std::endl;
        if (mPlayer->getAge() > 0) {
            std::cout << "The player has lasted " << mPlayer->getAge() << " steps." << std::endl;
        } if (mPlayer->isPassedOut()) {
            std::cout << "The player has passed out." << std::endl;
        } else {
            std::cout << "The player's health level is " << mPlayer->getHealth() << std::endl;
        }
    }
}

bool City::addFlatulan(int row, int column)
{
    if (! isInBounds(row, column)) {
        return false;
    }
    if (mNumFlatulans == MAXFLATULANS) { // don't have more than the maximum number of flatulans
        return false;
    }
    if (mPlayer != nullptr  &&  mPlayer->getRow() == row  &&  mPlayer->getColumn() == column) { // Don't add a Flatulan on a spot with a player
        return false;
    }
    
    mFlatulans[mNumFlatulans] = new Flatulan(this, row, column);
    mNumFlatulans++;
    
    return true;
}

bool City::addPlayer(int row, int column, int startingHealth) {
    if (!isInBounds(row, column)) { // don't add a player in an out of bounds position
        return false;
    }
    // Don't add a player if one already exists
    if (mPlayer != nullptr) {
        return false;
    }
    // Don't add a player on a spot with a Flatulan
    if (numFlatulansAt(row, column) > 0) {
        return false;
    }
    // Dynamically allocate a new Player and add it to the city
    mPlayer = new Player(this, row, column, startingHealth);
    return true;
}

void City::preachToFlatulansAroundPlayer()
{
    int pRow = mPlayer->getRow(); // variable for row of player
    int pColumn = mPlayer->getColumn(); // variable for column of player
    
    bool success = false; // variable for to hold status (or success) of conversion, boolean because the conversion is either successful (true) or unsuccessful (false)
    
    for (int k = 0; k < mNumFlatulans; k++) {
        int kFlatulanRow = mFlatulans[k]->getRow(); // variable for row of current flatulan
        int kFlatulanColumn = mFlatulans[k]->getColumn(); // variable for column of current flatulan
        success = mFlatulans[k]->possiblyGetConverted(); // set success variable to outcome of possiblyGetConverted() function
        
        if (kFlatulanRow + 1 <= mRows && kFlatulanColumn + 1 <= mColumns && kFlatulanRow + 1 == pRow && kFlatulanColumn + 1 == pColumn && success == true) { // check if flatulan is up and left of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--; // so that after rearranging the array of flatulans we don't skip over any flatulans
        }
        if (kFlatulanRow + 1 <= mRows && kFlatulanRow + 1 == pRow && kFlatulanColumn == pColumn && success == true) { // check if flatulan is directly up of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
        if (kFlatulanRow + 1 <= mRows && kFlatulanColumn - 1 >= 1 && kFlatulanRow + 1 == pRow && kFlatulanColumn - 1 == pColumn && success == true) { // check if flatulan is up and right of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
        if (kFlatulanColumn + 1 <= mColumns && kFlatulanRow == pRow && kFlatulanColumn + 1 == pColumn && success == true) { // check if flatulan is directly left of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
        if (kFlatulanColumn - 1 >= 1 && kFlatulanRow == pRow && kFlatulanColumn - 1 == pColumn && success == true) { // check if flatulan is directly right of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
        if (kFlatulanRow - 1 >= 1 && kFlatulanColumn + 1 <= mColumns && kFlatulanRow - 1 == pRow && kFlatulanColumn + 1 == pColumn && success == true) { // check if flatulan is down and left of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
        if (kFlatulanRow - 1 >= 1 && kFlatulanRow - 1 == pRow && kFlatulanColumn == pColumn && success == true) { // check if flatulan is directly down of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
        if (kFlatulanRow - 1 >= 1 && kFlatulanColumn - 1 >= 0 && kFlatulanRow - 1 == pRow && kFlatulanColumn - 1 == pColumn && success == true) { // check if flatulan is up and left of player and that flatulan should get converted
            deleteFlatulan(k, mNumFlatulans);
            k--;
        }
    }
}

void City::moveFlatulans()
{
    
    int playerRow = mPlayer->getRow(); // variable for row of player
    int playerColumn = mPlayer->getColumn(); // variable for column of player
    
    for (int k = 0; k < mNumFlatulans; k++) {
        mFlatulans[k]->move();
        int kFlatulanRow = mFlatulans[k]->getRow(); // variable for row of current flatulan
        int kFlatulanColumn = mFlatulans[k]->getColumn(); // variable for column of current flatulan
        
        if (kFlatulanRow + 1 <= mRows && kFlatulanRow + 1 == playerRow && kFlatulanColumn == playerColumn) { // check if flatulan is directly up of player and if so attack player
            mPlayer->getAttacked();
        }
        if (kFlatulanColumn + 1 <= mColumns && kFlatulanRow == playerRow && kFlatulanColumn + 1 == playerColumn) { // check if flatulan is directly left of player and if so attack player
            mPlayer->getAttacked();
        }
        if (kFlatulanColumn - 1 >= 1 && kFlatulanRow == playerRow && kFlatulanColumn - 1 == playerColumn) { // check if flatulan is directly right of player and if so attack player
            mPlayer->getAttacked();
        }
        if (kFlatulanRow - 1 >= 1 && kFlatulanRow - 1 == playerRow && kFlatulanColumn == playerColumn) { // check if flatulan is directly down of player and if so attack player
            mPlayer->getAttacked();
        }
    }
}

bool City::isInBounds(int row, int column) const {
    return (row >= 1  &&  row <= mRows  &&  column >= 1  &&  column <= mColumns);
}

void City::deleteFlatulan(int position, int& totalFlatulans) {
    delete mFlatulans[position];
    totalFlatulans--;
    
    while (position < totalFlatulans) { // rearranges flatulan array to make it contiguous and ordered where the first mNumFlatulans are all flatulans currently in the game
        mFlatulans[position] = mFlatulans[position + 1];
        position++;
    }
    
    mFlatulans[totalFlatulans] = nullptr;
}

}
