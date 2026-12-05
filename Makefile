all: app

app: main.o clothing.o
 gcc -o app main.o clothing.o

main.o: main.c clothing.h
 gcc -c main.c

clothing.o: clothing.c clothing.h
 gcc -c clothing.c

run: app
 ./app

clean:
 rm -f main.o clothing.o app
