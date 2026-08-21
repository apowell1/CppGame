//
//  Player.cpp
//  Flatulan_Game
//
//

#include "Player.hpp"
#include "City.hpp"

namespace cs31 {

Player::Player(City* cp, int row, int column, int startingHealth) {
    if (cp == nullptr || row < 1 || row > cp->numRows() || column < 1 || column > cp->numColumns()) {
        std::cout << "***** Player created with invalid data! *****" << std::endl;
        exit(1);
    }
    mCity = cp;
    mRow = row;
    mCol = column;
    mAge = 0;
    mHealth = startingHealth;
}

int Player::getRow() const {
    return mRow;
}

int Player::getColumn() const {
    return mCol;
}

int Player::getAge() const {
    return mAge;
}

int Player::getHealth() const {
    return mHealth;
}

bool Player::isPassedOut() const {
    return (mHealth < 1) ;
}

void Player::preach() {
    mAge++;
    mCity->preachToFlatulansAroundPlayer();
}

void Player::move(int direction) {
    mAge++;
    int row = getRow();
  //  cerr << r << ", ";
    int column = getColumn();
 //   cerr << c << endl;
//    cerr << "direction: " << dir << endl;
    if (mCity->determineNewPosition(row, column, direction) == true) {
       // cerr << "detNewTrue" << endl;
        switch (direction) {
              case UP:
                    if (mCity->numFlatulansAt(row - 1, column) == 0) { // if there are no flatulans at the place we want to move
                        mRow--;
                  //   cerr << "playerUP" << endl;
                    }
                     break;
              case DOWN:
                    if (mCity->numFlatulansAt(row + 1, column) == 0) { // if there are no flatulans at the place we want to move
                        mRow++;
                    //    cerr << "playerDOWN" << endl;
                    }
                    break;
              case LEFT:
                    if (mCity->numFlatulansAt(row, column - 1) == 0) { // if there are no flatulans at the place we want to move
                        mCol--;
                      //  cerr << "playerLEFT" << endl;
                    }
                    break;
              case RIGHT:
                    if (mCity->numFlatulansAt(row, column + 1) == 0) { // if there are no flatulans at the place we want to move
                        mCol++;
                       // cerr << "playerRIGHT" << endl;
                    }
                     break;
              default:
                  //  cerr << "playerMoveDefault!!" << endl;
                    break;
            }
        }
}

void Player::getAttacked() {
    mHealth--;
}

}
