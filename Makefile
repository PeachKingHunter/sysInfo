all: run

install: main
	sudo mv main /usr/local/bin/sysInfo
	mkdir -p ~/.config/sysInfo/
	cp luaScript.lua ~/.config/sysInfo/config.lua

run: main
	./main

main: src/main.c src/displayInfos.c
	gcc -Wall -std=gnu99 -lm -lpthread -llua -o main src/main.c src/displayInfos.c
