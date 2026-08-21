//
//  Flatulan.hpp
//  Flatulan_Game
//
//

#ifndef Flatulan_hpp
#define Flatulan_hpp

#include "Utilties_Globals.hpp"

namespace cs31 {

class City;

class Flatulan {
public:
    Flatulan(City* cp, int row, int column);
    int getRow() const;
    int getColumn() const;
    void move();
    bool possiblyGetConverted() const;
    
private:
    City* mCity;
    int mRow;
    int mCol;
};

}

#endif /* Flatulan_hpp */
