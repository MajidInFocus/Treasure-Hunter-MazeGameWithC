 /* Roles in player movement:
    - include map header because 
    - delcare player movement method movePlayer.
*/


#ifndef PLAYER_H
#define PLAYER_H
 
#include "map.h"

int movePlayer(GameMap *map, char direction);
 
#endif
 