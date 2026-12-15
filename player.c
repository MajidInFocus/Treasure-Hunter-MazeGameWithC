#include "player.h"
 

int movePlayer(GameMap *map, char direction) {

    int rowOffset = 0; 
    int colOffset = 0;

    int newRow, newCol; 
    char target;
    int moved = 0;
 
    /*translate direction to offset*/
    switch (direction) {

        case 'w':
            rowOffset = -1;
            break;

        case 's':
            rowOffset = 1;
            break;

        case 'a':
            colOffset = -1;
            break;

        case 'd':
            colOffset = 1;
            break;

        default:
            /*ignore invalid direction*/
            break;
    }
 
    /*If it wasn't a movement key then leave*/
    if ( (rowOffset != 0) || (colOffset != 0) ) {

        newRow = map-> playerRow + rowOffset;
        newCol = map-> playerCol + colOffset;
 
        /*bounds check*/
        if ( (newRow >= 0) && (newRow < (map-> rows)) && (newCol >= 0) && (newCol < (map-> cols) ) ) {

            target = map-> grid[newRow][newCol];
 
            /*collision check*/
            if ((target != '1') && !((target == 'G') && (map-> hasTreasure == 0)) ){

                /*treasure pickup*/
                if (target == 'T') {

                    map-> hasTreasure = 1;
                    map-> treasureExists = 0;
                }
 
                /*update grid and player position*/
                map-> grid[map-> playerRow][map-> playerCol] = ' ';

                map-> grid[newRow][newCol] = 'P';
 
                map-> playerRow = newRow;
                map-> playerCol = newCol;
 
                moved = 1;
            }
        }
    }
 
    return moved;
}