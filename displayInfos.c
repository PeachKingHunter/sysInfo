#include "displayInfos.h"
#include <stdio.h>

// Just print if it's Linux Or Windows
void printOS() {
#ifdef __linux__
  printf("\033[31mKernel\033[0m: LINUX\n");
#elif _WIN32
  printf("WINDOWS\n");
#endif
}

// Print the distro of Linux
void printDistroName() {
  char res[100];
  res[99] = '\0';
  int resIndex = 0;
  FILE *file = fopen("/etc/os-release", "r");
  if (file == NULL)
    return;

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
}

void printMemory() {
  // Open file
  FILE *file = fopen("/proc/meminfo", "r");
  if (file == NULL)
    return;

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
      return;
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
}

void printUpTime() {
  // Open file
  FILE *file = fopen("/proc/uptime", "r");
  if (file == NULL)
    return;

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

void printNbPackages() {
  // Print how much packages for mains package managers
  printf("\033[31mPackages\033[0m:");
  printForAPackageManger("pacman", "pacman -Qq 2> /dev/null | wc -l");
  printForAPackageManger("rpm", "rpm -qa 2> /dev/null | wc -l");
  printForAPackageManger("apt", "apt list --installed 2> /dev/null | wc -l");
}

void printEnvVar(const char *valName, const char *envValPrefix) {
  // Verif entry
  if (valName == NULL || envValPrefix == NULL)
    return;

  // Get an environement variable & print it
  const char *string = getenv(valName);
  if (string != NULL)
    printf("\033[31m%s\033[0m: %s\n", envValPrefix, string);
}

void printCPU() {
  // Open file
  FILE *file = fopen("/proc/cpuinfo", "r");
  if (file == NULL)
    return;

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
}

void printArchitecture() {
  // Variables
  int bufferSize = 100;
  char buffer[bufferSize];

  // Get count
  commandOutput(buffer, bufferSize, "uname -m");

  printf("\033[31m"); // Red
  printf("Architecture: ");
  printf("\033[0m"); // White
  printf("%s\n", buffer);
}
