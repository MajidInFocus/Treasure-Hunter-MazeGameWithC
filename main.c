/* Entry point:
    - Validates command-line args, calls runGame
    - if args not 2, print error message
*/
 

#include <stdio.h>
#include "game.h"
 
int main(int argc, char *argv[]) {
    
    int result = 0;
 
    if (argc != 2) {

        /*Print error message*/
        printf("Error\nA file is missing: %s <map_file>\n", argv[0]);
        
        result = 1;
    }
    else{
        result = runGame(argv[1]);
    }
    return result;
}