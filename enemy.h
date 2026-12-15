/* Role in enymy file:
    - include map header to access GameMap struct and grid.
    - declare moveEnemy method that takes a GameMap pointer and updates the enemy's position and direction
 */

#ifndef ENEMY_H
#define ENEMY_H
 
#include "map.h"
 
void moveEnemy(GameMap *map);
 
#endif