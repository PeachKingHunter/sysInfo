#ifndef DisplayInfos_H
#define DisplayInfos_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>

void printOS();
void printDistroName();
void printMemory();
void printUpTime();
void printNbPackages();
void printEnvVar(const char *valName, const char *envValPrefix);
void printCPU();
void printArchitecture();

#endif
