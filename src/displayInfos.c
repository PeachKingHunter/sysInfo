#include "displayInfos.h"
#include <lua.h>
#include <stdio.h>

int lfPrintUserName(lua_State *L) {
  // Get an environement variable & print it
  const char *string = getenv("USER");
  printf("\033[31mUser\033[0m: ");
  printf("%s\n", string);
  return 0;
}

int lfPrintDesktopEnvironement(lua_State *L) {
  // Get an environement variable & print it
  const char *string = getenv("DESKTOP_SESSION");
  printf("\033[31mDesktop Environement\033[0m: ");
  if (string != NULL)
    printf("%s\n", string);
  else
    printf("NONE\n");
  return 0;
}

int lfPrintXdgBackend(lua_State *L) {
  // Get an environement variable & print it
  const char *string = getenv("XDG_BACKEND");
  printf("\033[31mXdg Backend\033[0m: ");
  if (string != NULL)
    printf("%s\n", string);
  else
    printf("NONE\n");
  return 0;
}

int lfPrintShell(lua_State *L) {
  // Get an environement variable & print it
  const char *string = getenv("SHELL");
  printf("\033[31mShell\033[0m: ");
  if (string != NULL)
    printf("%s\n", string);
  else
    printf("NONE\n");
  return 0;
}

// Just print if it's Linux Or Windows
int lfPrintOS(lua_State *L) {
#ifdef __linux__
  printf("\033[31mKernel\033[0m: LINUX\n");
#elif _WIN32
  printf("WINDOWS\n");
#endif
  return 0;
}

// Print the distro of Linux
int lfPrintDistroName(lua_State *L) {
  char res[100];
  res[99] = '\0';
  int resIndex = 0;
  FILE *file = fopen("/etc/os-release", "r");
  if (file == NULL)
    return 0;

  // Search PRETTY_NAME
  char character;
  while (fread(&character, sizeof(char), 1, file)) {

    res[resIndex] = character;
    resIndex++;
    res[resIndex] = '\0';

    // Next Line
    if (character == '\n') {
      resIndex = 0;
      res[resIndex] = '\0';
    }

    // Found PRETTY_NAME
    if (strcmp(res, "PRETTY_NAME") == 0)
      break;
  }

  // Display the distroName
  fread(&character, sizeof(char), 1, file);
  fread(&character, sizeof(char), 1, file);
  printf("\033[31mOperating System\033[0m: ");
  if (strcmp(res, "PRETTY_NAME") == 0) {
    while (fread(&character, sizeof(char), 1, file)) {

      if (character == '"') {
        break;
      }
      printf("%c", character);
    }
  }
  printf("\n");
  fclose(file);
  return 0;
}

int lfPrintMemory(lua_State *L) {
  // Open file
  FILE *file = fopen("/proc/meminfo", "r");
  if (file == NULL)
    return 0;

  // Variables to get
  float memTotal = 0;
  float memAvailable = 0;

  // Get variables in /proc/meminfo
  char buffer[1000];
  while (fgets(buffer, sizeof(buffer), file)) {
    char name[100];
    int size;

    if (sscanf(buffer, "%[^:]: %d ", name, &size) == 0) {
      fclose(file);
      return 0;
    }

    if (strcmp(name, "MemTotal") == 0) {
      memTotal = size / 1024.0 / 1024.0;
    } else if (strcmp(name, "MemAvailable") == 0) {
      memAvailable = size / 1024.0 / 1024.0;
    }
  }

  // Calcul used Memory
  float usedMemory = memTotal - memAvailable;
  float pourcentage = usedMemory / memTotal * 100;

  // Display it
  printf("\033[31mMemory\033[0m: %0.2f on %0.2f Go (%0.2f%%)\n", usedMemory,
         memTotal, pourcentage);
  fclose(file);
  return 0;
}

int lfPrintUpTime(lua_State *L) {
  // Open file
  FILE *file = fopen("/proc/uptime", "r");
  if (file == NULL)
    return 0;

  // Variables
  char buffer[1000];
  int upTime = 0;

  // Get & identify seconds since power on
  if (fgets(buffer, sizeof(buffer), file)) {
    if (sscanf(buffer, "%d. ", &upTime)) {
      printf("\033[31mUpTime\033[0m:");

      // Convert seconds
      int hours = upTime / 60 / 60;
      int minutes = (upTime - hours * 60 * 60) / 60;
      int seconds = upTime - minutes * 60 - hours * 60 * 60;

      // Print formated time
      if (hours > 0)
        printf(" %dh", hours);
      if (minutes > 0)
        printf(" %dm", minutes);
      printf(" %ds", seconds);
      printf("\n");
    }
  }

  fclose(file);
  return 0;
}

int commandOutput(char *buffer, int bufferSize, const char *command) {
  // Créate a process
  FILE *process = popen(command, "r");
  if (process == NULL)
    return -1;

  // Read the output of the process
  if (fgets(buffer, bufferSize, process) != NULL) {
    pclose(process);
    return -1;
  }

  // Close the process
  if (pclose(process) == -1)
    return -1;

  return 0;
}

void printForAPackageManger(const char *name, const char *command) {
  // Variables
  int bufferSize = 100;
  char buffer[bufferSize];

  // Get count
  commandOutput(buffer, bufferSize, command);
  int valTmp = atoi(buffer);

  // Only print if have packages installed
  if (valTmp > 0)
    printf(" %d (%s)\n", valTmp, name);
}

int lfPrintNbPackages(lua_State *L) {
  // Print how much packages for mains package managers
  printf("\033[31mPackages\033[0m:");
  printForAPackageManger("pacman", "pacman -Qq 2> /dev/null | wc -l");
  printForAPackageManger("rpm", "rpm -qa 2> /dev/null | wc -l");
  printForAPackageManger("apt", "apt list --installed 2> /dev/null | wc -l");
  return 0;
}

int lfPrintCPU(lua_State *L) {
  // Open file
  FILE *file = fopen("/proc/cpuinfo", "r");
  if (file == NULL)
    return 0;

  // Variables to get
  float memTotal = 0;
  float memAvailable = 0;

  // Get variables in /proc/meminfo
  char buffer[1000];
  while (fgets(buffer, sizeof(buffer), file)) {
    char *prefix = "model name\t: ";

    if (strncmp(buffer, prefix, strlen(prefix)) == 0) {
      printf("\033[31m"); // Red
      printf("CPU: ");
      printf("\033[0m");                     // White
      printf("%s", buffer + strlen(prefix)); // CPU
      break;
    }
  }

  fclose(file);
  return 0;
}

int lfPrintArchitecture(lua_State *L) {
  // Variables
  int bufferSize = 100;
  char buffer[bufferSize];

  // Get count
  commandOutput(buffer, bufferSize, "uname -m");

  printf("\033[31m"); // Red
  printf("Architecture: ");
  printf("\033[0m"); // White
  printf("%s\n", buffer);
  return 0;
}
