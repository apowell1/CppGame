//
//  Utilties_Globals.hpp
//  Flatulan_Game
//
//  Created by owner on 4/20/25.
//

#ifndef Utilties_Globals_hpp
#define Utilties_Globals_hpp

#include <string>
#include <random>
#include <utility>
#include <iostream>

namespace cs31 {

const int MAXROWS = 20;               // max number of rows in a city
const int MAXCOLS = 30;               // max number of columns in a city
const int MAXFLATULANS = 120;         // max number of Flatulans in a game

const int UP      = 0;
const int DOWN    = 1;
const int LEFT    = 2;
const int RIGHT   = 3;
const int NUMDIRS = 4;

int decodeDirection(char direction);
int randInt(int min, int max);
void clearScreen();

}

#endif /* Utilties_Globals_hpp */
