
all: main.o login.o menu.o
	gcc main.o login.o menu.o -o tetris

main.o: main.c menu.h login.h
	gcc -c main.c

login.o: login.c login.h
	gcc -c login.c

menu.o: menu.c menu.h
	gcc -c menu.c

clean:
	del /Q *.o tetris.exe
