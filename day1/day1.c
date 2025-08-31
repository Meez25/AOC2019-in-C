#include <stdio.h>
#include <stdlib.h>

int calculate_fuel(int mass);
int calculate_fuel_for_fuel(int mass);

int main(int argc, char *argv[]) {
  int total_first = 0;
  int total_second = 0;
  FILE *ptr = fopen("input.txt", "r");
  if (ptr == NULL) {
    printf("No such file");
    return 0;
  }
  int input_line;
  while (fscanf(ptr, "%d", &input_line) == 1) {
    total_first += calculate_fuel(input_line);
    total_second += calculate_fuel_for_fuel(input_line);
  }
  printf("Part 1 - %d\n", total_first);
  printf("Part 2 - %d\n", total_second);
  fclose(ptr);
  return EXIT_SUCCESS;
}

int calculate_fuel(int mass) {
  int result = mass / 3 - 2;
  // printf("Mass %d - Fuel %d\n", mass, result);
  return result;
}

int calculate_fuel_for_fuel(int mass) {
  int fuel = mass / 3 - 2;
  if (fuel < 0) {
    return 0;
  }
  fuel += calculate_fuel_for_fuel(fuel);
  return fuel;
}
