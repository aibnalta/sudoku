CC = cc
CFLAGS = -c -Wall
LDLIBS = -lncursesW

sudoku: main.o sudoku.o titlescreen.o
	$(CC) -o sudoku main.o sudoku.o titlescreen.o $(LDLIBS)

main.o: main.c sudoku.h
	$(CC) $(CFLAGS) main.c sudoku.h

sudoku.o: sudoku.c sudoku.h
	$(CC) $(CFLAGS) sudoku.c sudoku.h

titlescreen.o: titlescreen.c
	$(CC) $(CFLAGS) titlescreen.c

clean:
	rm -f sudoku main.o sudoku.o titlescreen.o
