all: run

install: main
	sudo mv main /usr/local/bin/sysInfo

run: main
	./main

main: main.c displayInfos.c
	gcc -Wall -std=gnu99 -lm -lpthread -o main main.c displayInfos.c
