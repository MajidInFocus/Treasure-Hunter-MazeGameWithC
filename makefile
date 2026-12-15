CC = gcc
CFLAGS = -Wall -pedantic -ansi -g
OBJ = main.o game.o map.o player.o enemy.o terminal.o random.o color.o linkedlist.o undo.o
EXEC = labyrinth
 
$(EXEC) : $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)
 
main.o : main.c game.h
	$(CC) $(CFLAGS) -c main.c -o main.o
 
game.o : game.c game.h map.h player.h enemy.h terminal.h random.h linkedlist.h undo.h
	$(CC) $(CFLAGS) -c game.c -o game.o
 
map.o : map.c map.h color.h
	$(CC) $(CFLAGS) -c map.c -o map.o
 
player.o : player.c player.h map.h
	$(CC) $(CFLAGS) -c player.c -o player.o
 
enemy.o : enemy.c enemy.h map.h random.h
	$(CC) $(CFLAGS) -c enemy.c -o enemy.o
 
terminal.o : terminal.c terminal.h
	$(CC) $(CFLAGS) -c terminal.c -o terminal.o
 
color.o : color.c color.h
	$(CC) $(CFLAGS) -c color.c -o color.o
 
random.o : random.c random.h
	$(CC) $(CFLAGS) -c random.c -o random.o
 
linkedlist.o : linkedlist.c linkedlist.h
	$(CC) $(CFLAGS) -c linkedlist.c -o linkedlist.o
 
undo.o : undo.c undo.h linkedlist.h map.h
	$(CC) $(CFLAGS) -c undo.c -o undo.o
 
clean :
	rm -f $(OBJ) $(EXEC)