#include <stdio.h>
#include "enemy.h"
#include "random.h" 
 
/*Lookup table for direction offsets and display chars*/
enum { DIR_UP = 0, DIR_RIGHT = 1, DIR_DOWN = 2, DIR_LEFT = 3 };
 
/*up, right, down, left ...indexed by direction */
static const int DROW[4] = {-1,0,1,0}; 
static const int DCOL[4] = {0,1,0,-1};
 
/*Display chars indexed by direction*/
static const char DIR_CHAR[4] = { '^', '>', 'v', '<' };
 

/*Convert current direction char stored in map to 0..3 index*/
static int charToDir(char character) {

    int direction; 

    switch (character) {

        case '^':
         direction = DIR_UP;
         break;

        case '>':
         direction =  DIR_RIGHT;
         break;

        case 'v':
         direction = DIR_DOWN;
         break;

        case '<':
         direction =  DIR_LEFT;
         break;

        /*By default facing left */
        default:
         direction = DIR_LEFT; 
         break;
    }
    return direction;
}
 

/*helper function to check if enemy can enter a cell*/
static int enemyCanEnter(GameMap *map, int targetRow, int targetCol) {

    int ok = 0;
    char cell;
 
    if ( (targetRow >= 0) && (targetRow < (map->rows)) && (targetCol >= 0) && (targetCol < (map->cols)) ) {

        cell = map->grid[targetRow][targetCol];

        if (cell != '1' && cell != 'T' && cell != 'G') {
            ok = 1;
        }
    }
    return ok;
}
 

/*helper function to check neighbouring cells*/
static void checkNeighbours(GameMap *map, int dir, int *frontFree, int *leftFree, int *rightFree) {
    
    int forwardDir = dir; 
    int leftDir = (dir + 3) % 4;   
    int rightDir = (dir + 1) % 4;   
 
    *frontFree = enemyCanEnter(map, map->enemyRow + DROW[forwardDir], map->enemyCol + DCOL[forwardDir]);
    *leftFree = enemyCanEnter(map, map->enemyRow + DROW[leftDir], map->enemyCol + DCOL[leftDir]);
    *rightFree = enemyCanEnter(map, map->enemyRow + DROW[rightDir], map->enemyCol + DCOL[rightDir]);
}


/*Enemy movemenet method */
static void enemyStep(GameMap *map) {

    /*current direction as 0-3 index */
    int dir = charToDir(map-> enemyDir);   

    int frontFree, leftFree, rightFree;
    int freeCount;

    /*0 = forward 1 = left & 2 = right*/          
    int choice; 

    /*default to going forward if free*/    
    int newDir = dir;       
    int newRow, newCol;
 
    checkNeighbours(map, dir, &frontFree, &leftFree, &rightFree);

    freeCount = frontFree + leftFree + rightFree;
 
    if (freeCount == 0) {
        /*rotate 180*/
        newDir = (dir + 2) % 4;
    }
    else if ( ((frontFree) && !(leftFree)) && !(rightFree) ) {
        /*forward*/
        newDir = dir;
    }
    else if ( (!(frontFree) && (leftFree)) && !(rightFree) ) {
        /*rotate CCW*/
        newDir = (dir + 3) % 4;
    }
    else if ( (!(frontFree) && !(leftFree)) && ((rightFree)) ) {
        /*rotate CW*/
        newDir = (dir + 1) % 4;
    }

    else {
        /*Intersection...2 or 3 options are free*/
        choice = randomUCP(0, freeCount - 1);
 
        if (frontFree && choice == 0) {
            /*go forward*/
            newDir = dir;   
        }
        else {
            /*shift the indices of the remaining options.*/
            if (frontFree) {
                choice--; 
            }
            /*CCW*/
            if (leftFree && choice == 0) {
                newDir = (dir + 3) % 4;  
            }
            /*CW*/
            else {
                newDir = (dir + 1) % 4;  
            }
        }
    }
 
    /*calculate target cell using newDir*/
    newRow = map->enemyRow + DROW[newDir];
    newCol = map->enemyCol + DCOL[newDir];
 
    /*Update grid*/
    map->grid[map->enemyRow][map->enemyCol] = ' ';
 
    map->enemyRow = newRow;
    map->enemyCol = newCol;
    map->enemyDir = DIR_CHAR[newDir];
 

    /*If the enemy stepped onto the player the grid cell is P */
    map-> grid[map->enemyRow][map->enemyCol] = map->enemyDir;
}


/*Movementcall method*/
void moveEnemy(GameMap *map) {

    int steps;
    int i;

    if (map->hasTreasure) {
        steps = 3;
    }
    else {
        steps = 2;
    }
    
    /*kee calling enemyStep and break if player is caught*/
    for (i = 0; i < steps; i++) {

        enemyStep(map);
        
        /*player is found*/
        if ( ((map->enemyRow) == (map->playerRow)) && ((map->enemyCol) == (map->playerCol)) ) {
            /*break out of loop*/
            i = steps;   
        }
    }
}