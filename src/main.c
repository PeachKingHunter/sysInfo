#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

#include "displayInfos.h"
#include <stdio.h>

#define BUFFER_SIZE 117
#define CONFIG_FOLDER ".config/sysInfo/"
#define CONFIG_FILE "config.lua"

int main(int argc, char **argv) {
  // Clear the beginning of the terminal
  printf("\033[2J\033[H");

  // Print logo
  printf("\033[1;0H\033[0m#===============# ");
  printf("\033[2;0H\033[0m||||||||\033[1;31m#\033[0m|||||||| ");
  printf("\033[3;0H\033[0m|||||||\033[1;31m###\033[0m||||||| ");
  printf("\033[4;0H\033[0m||||||\033[1;31m#####\033[0m|||||| ");
  printf("\033[5;0H\033[0m|||||\033[1;31m#######\033[0m||||| ");
  printf("\033[6;0H\033[0m||||\033[1;31m#########\033[0m|||| ");
  printf("\033[7;0H\033[0m|||\033[1;31m####\033[0m|||\033[1;31m####\033[0m||| ");
  printf("\033[8;0H\033[0m||\033[1;31m#####\033[0m|||\033[1;31m#####\033[0m|| ");
  printf("\033[9;0H\033[0m|\033[1;31m###\033[0m|||||||||\033[1;31m###\033[0m| ");
  printf("\033[10;0H\033[0m#===============#\n");
  int logoSize = 10;

  // Get config folder
  char buffer[BUFFER_SIZE];
  char *homePath = getenv("HOME");
  if (homePath == NULL)
    exit(1);

  strcat(buffer, homePath);
  strcat(buffer, "/");
  strcat(buffer, CONFIG_FOLDER);
  strcat(buffer, CONFIG_FILE);

  // Start lua
  lua_State *L = luaL_newstate();
  luaopen_math(L);
  luaopen_string(L);
  luaopen_base(L);

  // Init file & buffer
  FILE *file = fopen(buffer, "r");
  int nbLine = 1;
  int lineSize = 19;

  // Binding functions
  lua_pushcfunction(L, lfPrintUserName);
  lua_setglobal(L, "printUserName");

  lua_pushcfunction(L, lfPrintDesktopEnvironement);
  lua_setglobal(L, "printDesktopEnvironement");

  lua_pushcfunction(L, lfPrintXdgBackend);
  lua_setglobal(L, "printXdgBackend");

  lua_pushcfunction(L, lfPrintShell);
  lua_setglobal(L, "printShell");

  lua_pushcfunction(L, lfPrintOS);
  lua_setglobal(L, "printOS");

  lua_pushcfunction(L, lfPrintDistroName);
  lua_setglobal(L, "printDistroName");

  lua_pushcfunction(L, lfPrintMemory);
  lua_setglobal(L, "printMemory");

  lua_pushcfunction(L, lfPrintUpTime);
  lua_setglobal(L, "printUpTime");

  lua_pushcfunction(L, lfPrintCPU);
  lua_setglobal(L, "printCPU");

  lua_pushcfunction(L, lfPrintArchitecture);
  lua_setglobal(L, "printArchitecture");

  lua_pushcfunction(L, lfPrintNbPackages);
  lua_setglobal(L, "printNbPackages");

  // Read lines & execute them
  while (fgets(buffer, BUFFER_SIZE, file)) {
    if (nbLine <= logoSize)
      printf("\033[%d;%dH\033[0m", nbLine++, lineSize);
    else
      printf("\033[%d;2H\033[0m", nbLine++);

    luaL_dostring(L, buffer);
  }

  lua_close(L);
  if (nbLine > logoSize) 
    printf("\033[%d;220H\033[0m\n", nbLine-3);
  else 
    printf("\033[10;17H\033[0m");

  return 0;
}


