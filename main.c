#include "displayInfos.h"
#include <stdio.h>

int main(int argc, char **argv) {
  // Clear the beginning of the terminal
  printf("\033[0;0H");
  for (int i = 0; i < 200; i++) {
    printf("\n");
  }
  printf("\033[0;0H");

  int nbLine = 1;
  printf("\033[%d;0H\033[0m#===============# ", nbLine);
  printEnvVar("USER", "User");
  nbLine++;
  printf("\n");
  printf("\033[%d;0H\033[0m||||||||\033[1;31m#\033[0m|||||||| ", nbLine);
  printDistroName();
  nbLine++;
  printf("\033[%d;0H\033[0m|||||||\033[1;31m###\033[0m||||||| ", nbLine);
  printEnvVar("DESKTOP_SESSION", "Desktop Environement");
  nbLine++;
  printf("\033[%d;0H\033[0m||||||\033[1;31m#####\033[0m|||||| ", nbLine);
  printEnvVar("XDG_BACKEND", "XDG Backend");
  nbLine++;
  printf("\033[%d;0H\033[0m|||||\033[1;31m#######\033[0m||||| ", nbLine);
  printOS();

  nbLine++;
  printf("\033[%d;0H\033[0m||||\033[1;31m#########\033[0m|||| ", nbLine);

  nbLine++;
  printf(
      "\033[%d;0H\033[0m|||\033[1;31m####\033[0m|||\033[1;31m####\033[0m||| ",
      nbLine);
  printEnvVar("SHELL", "Shell");
  nbLine++;
  printf(
      "\033[%d;0H\033[0m||\033[1;31m#####\033[0m|||\033[1;31m#####\033[0m|| ",
      nbLine);
  printNbPackages();
  nbLine++;
  printf(
      "\033[%d;0H\033[0m|\033[1;31m###\033[0m|||||||||\033[1;31m###\033[0m| ",
      nbLine);
  printMemory();
  nbLine++;
  printf("\033[%d;0H\033[0m#===============# ", nbLine);
  printUpTime();
  printCPU();
	printArchitecture();

  return 0;
}
