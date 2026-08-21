//
//  Flatulan.cpp
//  Flatulan_Game
//
//

#include "Flatulan.hpp"
#include "City.hpp"

namespace cs31 {

Flatulan::Flatulan(City* cp, int row, int column) {
    if (cp == nullptr || row < 1 || row > cp->numRows() || column < 1 || column > cp->numColumns()) {
        std::cout << "***** Flatulan created with invalid data!" << std::endl;
        std::exit(1);
    }
    mCity = cp;
    mRow = row;
    mCol = column;
}

int Flatulan::getRow() const {
    return mRow;
}

int Flatulan::getColumn() const {
    return mCol;
}

void Flatulan::move() {
    int direction = randInt(0, NUMDIRS - 1);
    int row = mRow;
    int column = mCol;
    if (direction == UP && row > 1 && !mCity->isPlayerAt(row - 1, column)) mRow--;
    else if (direction == DOWN && row < mCity->numRows() && !mCity->isPlayerAt(row + 1, column)) mRow++;
    else if (direction == LEFT && column > 1 && !mCity->isPlayerAt(row, column - 1)) mCol--;
    else if (direction == RIGHT && column < mCity->numColumns() && !mCity->isPlayerAt(row, column + 1)) mCol++;
}

bool Flatulan::possiblyGetConverted() const {
    return randInt(0, 2) < 2;
}

}
