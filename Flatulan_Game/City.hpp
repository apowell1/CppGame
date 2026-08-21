//
//  City.hpp
//  Flatulan_Game
//
//

#ifndef City_hpp
#define City_hpp

#include "Utilties_Globals.hpp"

namespace cs31 {

class Flatulan;
class Player;

class City {
public:
    City(int rows, int cols);
    ~City();
    int numRows() const;
    int numColumns() const;
    Player* getPlayer() const;
    bool isPlayerAt(int row, int column) const;
    int flatulanCount() const;
    int numFlatulansAt(int row, int column) const;
    bool determineNewPosition(int& row, int& column, int direction) const;
    void display() const;
    bool addFlatulan(int row, int column);
    bool addPlayer(int row, int column, int startingHealth);
    void preachToFlatulansAroundPlayer();
    void moveFlatulans();
    
private:
    int mRows;
    int mColumns;
    Player* mPlayer;
    Flatulan* mFlatulans[MAXFLATULANS];
    int mNumFlatulans;
    bool isInBounds(int row, int column) const;
    void deleteFlatulan(int position, int& amount);
};

}

#endif /* City_hpp */
