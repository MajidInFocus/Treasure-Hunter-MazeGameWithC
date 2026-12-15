/*
- load map -> while not over: display, read input, dispatch
- Undo:
    - create LinkedList pointer once, before the loop starts
    - Before player move, push a snapshot
    - On 'u', call popUndo() 
    - On exit, freeList() with &free as the freeData function pointer.
 */
 

#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "map.h"
#include "player.h"
#include "enemy.h"
#include "terminal.h"
#include "color.h"
#include "random.h"
#include "linkedlist.h"
#include "undo.h"



/*Return 1 if player and enemy are on the same cell...lost!*/
static int enemyCaughtPlayer(GameMap *map) {

    int caught = 0;
 
    if ( ((map->playerRow) == (map->enemyRow)) && ((map->playerCol) == (map->enemyCol)) ) {
        caught = 1;
    }
    return caught;
}
 

/*Return 1 if player is on goal and has treasure...WON!*/
static int playerWon(GameMap *map) {
    int won = 0;
 
    if ( ((map-> playerRow) == (map-> goalRow)) && ((map-> playerCol) == (map-> goalCol)) && ((map-> hasTreasure == 1)) ){
        
        won = 1;
    }
    return won;
}
 

/*Game loop*/
int runGame(const char *filename) {

    GameMap map;
    LinkedList *undoList;
    char input;
    const char *message = "";
    int gameOver = 0;
    int moved;
    int result = 0;
    void *discard;
 
    /*Start with RNG move to give different enemy movement each time the game is run*/
    initRandom();
 
    if  ( loadMap(filename, &map) != 0 ) {
        printf("Error: Cannot open file '%s'\n", filename);
        result = 1;
    } 
    else {

        /* initialize the undo stack*/
        undoList = createList();
 
        while (!gameOver) {

            system("clear");
            
            displayMap(&map);
 
            if ( playerWon(&map) ) {
                printf("\nYou win!\n");
                gameOver = 1;
            }
            else if ( enemyCaughtPlayer(&map) ) {
                printf("\nLost the game!\n");
                gameOver = 1;
            }
            else {
                /*Display status message*/
                if (message[0] != '\0') {
                    printf("%s\n", message);
                }
                fflush(stdout);
 
                disableBuffer();
                if (scanf(" %c", &input) != 1) {
                    enableBuffer();
                    gameOver = 1;
                }
                else {
                    enableBuffer();
                    message = "";
 
                    switch (input) {
                        case 'w':
                        case 'a':
                        case 's':
                        case 'd':

                            /*Snapshot before moving*/
                            pushUndo(undoList, &map);

                            moved = movePlayer(&map, input);

                            if (moved == 0) {
                                
                                /*discard if nothing changed*/
                                discard = removeFirst(undoList);
                                free(discard);
                            }

                            /*Check for win condition*/
                            else if ( playerWon(&map) ) { }

                            /*Check for enemy catch condition*/
                            else if ( enemyCaughtPlayer(&map) ) { }

                            else {
                                moveEnemy(&map);
                            }
                            break;
 
                        case 'u':
                            if ( popUndo(undoList, &map) ){
                                message = "Undone.";
                            }
                            else {
                                message = "Nothing to undo.";
                            }
                            break;
 
                        case 'q':
                            gameOver = 1;
                            break;
 
                        default:
                            message = "Invalid key.";
                            break;
                    }
                }
            }
        }
 
        /*free the napshots*/
        freeList(undoList, &free);
        freeMap(&map);
    }
 
    return result;
}