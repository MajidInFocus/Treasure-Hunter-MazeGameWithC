/* Tasks:
    - Allocate for a 2D char grid
    - Load 'map' coordinate from a file
    - Display map with ANSI colour codes
    - Free allocation
 
 Display chars used inside the grid: 
 - '1' = wall
 - 'P' = player
 - 'G' = goal
 - 'T' = treasure,
 - '<' '>' '^' 'v' = enemy facing each direction
 - ' ' = empty.
 */
 
#include <stdio.h>
#include <stdlib.h>
#include "map.h"
#include "color.h"
 

/*Allocate a 2D char grid: rows pointers, each pointing to cols chars*/
char **allocateGrid(int rows, int cols){

    int i;
    char **grid;
 
    grid = (char **) malloc(rows * sizeof(char*));
    for (i = 0; i < rows; i++) {
        grid[i] = (char*) malloc(cols * sizeof(char));
    }

    return grid;
}
 

/*Free the grid: free each row first, then the array of pointers*/
void freeGrid(char **grid, int rows){

    int i;

    for (i = 0; i < rows; i++) {
        free(grid[i]);
    }
    free(grid);
}
 

/*Load map from file*/
/*Returns 0 on success, 1 if file can't be opened*/
int loadMap(const char *filename, GameMap *map) {

    FILE *openFile;
    int i, j;
    int tempInt;
    int result = 0;

    openFile = fopen(filename, "r"); 

    if (openFile == NULL) {
        result = 1;
    }
    else {

        /*First line rows cols*/
        fscanf(openFile, "%d %d", &map-> rows, &map-> cols); 
 
        /*Allocate the grid*/
        map-> grid = allocateGrid(map-> rows, map-> cols);
 
        /*In default case, no treasure picked up*/
        map -> hasTreasure = 0;
        map -> treasureExists = 1;
 

        /*Read rows*cols ints, translate each to a display char*/
        for (i = 0; i < (map->rows); i++) {

            for (j = 0; j < (map->cols); j++) {

                fscanf(openFile, "%d", &tempInt);
                switch (tempInt) {

                    /*Case 1: wall, store '1' for collisions checking*/
                    case 1:
                        map-> grid[i][j] = '1';
                        break;

                    /*Case 2-4: store char and record their coordinates*/
                    case 2:
                        map -> grid[i][j] = 'G';
                        map -> goalRow = i;
                        map -> goalCol = j;
                        break;
                    case 3:
                        map -> grid[i][j] = 'T';
                        map -> treasureRow = i;
                        map -> treasureCol = j;
                        break;
                    case 4:
                        map -> grid[i][j] = 'P';
                        map -> playerRow = i;
                        map -> playerCol = j;
                        break;

                    /*Case 5: store char, record coordinates & set initial position*/
                    case 5:
                        map -> grid[i][j] = '<';
                        map -> enemyRow = i;
                        map -> enemyCol = j;
                        map -> enemyDir = '<';
                        break;

                    /*Any other value (i.e. 0) will be Empty space*/
                    default:
                        map-> grid[i][j] = ' ';
                }
            }
        }
        fclose(openFile);
    }
    return result;
}
 

/* Display map with ANSI colours + '*' border*/
void displayMap(GameMap *map) {

    int i, j;
    char character;
  
    /*Top border*/
    for (j = 0; j < (map->cols + 2); j++) {
        printf("*");
    }
    printf("\n");
 

    /*Each row: 
        - left with *
        - then cells
        - then right with * 
    */
    for (i = 0; i < map->rows; i++) {
        printf("*");
        for (j = 0; j < map->cols; j++) {
            character = map->grid[i][j];
            switch (character) {
                /*wall*/
                case '1':   
                    setBackground("white");
                    printf(" ");
                    setBackground("reset");
                    break;
                    
                /*goal*/
                case 'G':   
                    setBackground("green");
                    printf("G");
                    setBackground("reset");
                    break;

                /*treasure*/
                case 'T':   
                    setBackground("yellow");
                    printf("T");
                    setBackground("reset");
                    break;

                /*player*/
                case 'P':   
                    setBackground("blue");
                    printf("P");
                    setBackground("reset");
                    break;

                /*enemy directions*/
                case '<': 
                case '>': 
                case '^': 
                case 'v': 
                    if (map-> hasTreasure) {
                        /*furious with red BG + white FG*/
                        setForeground("white");
                        setBackground("red");
                        printf("%c", character);
                        setForeground("reset");
                        setBackground("reset");
                    }
                    else {
                        /*otherwise normal red FG*/
                        setForeground("red");
                        printf("%c", character);
                        setForeground("reset");
                    }
                    break;

                /*empty space with black assumming terminal is black*/
                default:    
                    printf(" "); 
            }
        }
        printf("*\n");
    }
    /*Bottom border*/
    for (j = 0; j < (map->cols + 2); j++)  {
        printf("*");
    }
    printf("\n");
 
    /*Instructions for inputs*/
    printf("\tTO MOVE\n\nUp: w\t\tDown: s\nLeft: a\t\tRight: d\n\tUndo: u\n\n\tQuit: q\n");
}


/*Free the map struct*/
void freeMap(GameMap *map) {
    
    freeGrid(map-> grid, map->rows);
}