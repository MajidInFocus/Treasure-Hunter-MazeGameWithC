 /* Role in undo:
    - define a GameState struct to snapshot the mutable state of the game.
    - declare pushUndo and popUndo functions to manage the undo stack.
*/
 

#ifndef UNDO_H
#define UNDO_H

#include "map.h"
#include "linkedlist.h"
 

/* only snapshot
 - the things that change in a single step
 - and we redraw the affected cells when we pop 
 */
typedef struct {

    int playerRow;
    int playerCol;
    int enemyRow;
    int enemyCol;
    char enemyDir;
    int hasTreasure;     
    int treasureExists;

} GameState;
 

void pushUndo(LinkedList *undoList, GameMap *map);
int popUndo(LinkedList *undoList, GameMap *map);
 
#endif