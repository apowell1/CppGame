//
//  Player.hpp
//  Flatulan_Game
//
//

#ifndef Player_hpp
#define Player_hpp

#include "Utilties_Globals.hpp"

namespace cs31 {

class City;

class Player {
public:
    Player(City* cp, int row, int column, int startingHealth);
    int getRow() const;
    int getColumn() const;
    int getAge() const;
    int getHealth() const;
    bool isPassedOut() const;
    void preach();
    void move(int direction);
    void getAttacked();
    
private:
    City* mCity;
    int mRow;
    int mCol;
    int mAge;
    int mHealth;
};

}

#endif /* Flatulan_hpp */

