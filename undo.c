/*
    1. before each valid player move, malloc a GameState
        --> copy the current state into it, push to the list.
    2. on 'u', pop the top GameState
        --> Use its values to redraw the affected grid cells
        --> then update the map struct
    3. free the popped GameState.
*/


#include <stdlib.h>
#include "undo.h"
 
/*Snapshot the current state and push it onto the stack*/
void pushUndo(LinkedList *undoList, GameMap *map) {

    GameState *snapshot;
 
    if ((undoList != NULL) && (map != NULL)) {

        snapshot = (GameState*) malloc(sizeof(GameState));

        if (snapshot != NULL ) {

            snapshot-> playerRow = map-> playerRow;
            snapshot-> playerCol = map-> playerCol;
            snapshot-> enemyRow = map-> enemyRow;
            snapshot-> enemyCol = map-> enemyCol;
            snapshot-> enemyDir = map-> enemyDir;
            snapshot-> hasTreasure = map-> hasTreasure;
            snapshot-> treasureExists = map-> treasureExists;
 
            insertFirst( undoList, (void *) snapshot );
        }
    }
}

 
/*Pop the top snapshot, restore the map to that state*/
int popUndo(LinkedList *undoList, GameMap *map) {

    int restored = 0;
    void *data;
    GameState *snapshot;
 
    if ( (undoList != NULL) && (map != NULL) && (!isEmpty(undoList)) ) {

        data = removeFirst(undoList);
        snapshot = (GameState *) data;
 
        if (snapshot != NULL){

            /*clear cells where player and enemy are*/
            map->grid[map->playerRow][map->playerCol] = ' ';
            map->grid[map->enemyRow][map->enemyCol] = ' ';
 
            /*if the treasure was on the map before this move*/
            if ( ((snapshot -> treasureExists) == 1) && ((map -> treasureExists) == 0)) {

                map->grid[map-> treasureRow][map-> treasureCol] = 'T';
            }
 
            /*restore the map struct fields*/
            map-> playerRow = snapshot-> playerRow;
            map-> playerCol = snapshot-> playerCol;
            map-> enemyRow = snapshot-> enemyRow;
            map-> enemyCol = snapshot-> enemyCol;
            map-> enemyDir = snapshot-> enemyDir;
            map-> hasTreasure = snapshot-> hasTreasure;
            map-> treasureExists = snapshot-> treasureExists;
 
            /*redraw player and enemy at their old positions*/
            map-> grid[map-> enemyRow][map-> enemyCol] = map-> enemyDir;
            map-> grid[map-> playerRow][map-> playerCol] = 'P';
 
            free(snapshot);
            restored = 1;
        }
    }
    return restored;
}