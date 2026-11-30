all: main

main:
	gcc main.c colors.c tools.c -o main -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
