#ifndef DisplayInfos_H
#define DisplayInfos_H

#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>

int lfPrintUserName(lua_State* L);
int lfPrintDesktopEnvironement(lua_State* L);
int lfPrintXdgBackend(lua_State* L);
int lfPrintShell(lua_State* L);


int lfPrintOS(lua_State* L);
int lfPrintDistroName(lua_State* L);
int lfPrintMemory(lua_State* L);
int lfPrintUpTime(lua_State* L);
int lfPrintCPU(lua_State* L);
int lfPrintArchitecture(lua_State* L);
int lfPrintNbPackages(lua_State* L);

#endif
