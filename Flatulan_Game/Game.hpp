//
//  Game.hpp
//  Flatulan_Game
//
//

#ifndef Game_hpp
#define Game_hpp

#include "Utilties_Globals.hpp"
#include "City.hpp"

namespace cs31 {

class City;

class Game {
public:
    Game(int rows, int cols, int nFlatulans, int playerHealth);
    ~Game();
    void play();

  private:
    City* mCity;
};

}

#endif
