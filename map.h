/*
 Roles in map file:
   - define GameMap struct that holds all the mutable state
   - declare loadMap, displayMap, freeMap
   - declare allocateGrid, freeGrid helpers
*/
 
#ifndef MAP_H
#define MAP_H
 
/*GameMap struct holds state of the game*/
typedef struct {

    char **grid;        
    int rows;
    int cols;
    int playerRow, playerCol;
    int enemyRow, enemyCol;
    char enemyDir;      
    int treasureRow, treasureCol;
    int goalRow, goalCol;
    int hasTreasure;    
    int treasureExists;

} GameMap;
 

/* Load map from file*/
int loadMap(const char *filename, GameMap *map);
 
/*Print the map with ANSI colours and a '*' border*/
void displayMap(GameMap *map);
 
/*Free all memory inside the grid*/
void freeMap(GameMap *map);
 
/* Helpers*/
char **allocateGrid(int rows, int cols);
void freeGrid(char **grid, int rows);
 
#endif