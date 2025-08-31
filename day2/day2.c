#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compute(int *memory, int size);

int main(int argc, char *argv[]) {
  FILE *file = fopen("input.txt", "r");
  if (!file) {
    perror("Erreur d'ouverture");
  }

  int array_size = 100;
  int *memory = malloc(array_size * sizeof(int));
  int n = 0;
  while (fscanf(file, "%d,", &memory[n]) == 1) {
    if (n >= array_size) {
      array_size *= 2;
      memory = realloc(memory, sizeof(int) * array_size);
      if (!memory) {
        perror("Erreur realloc");
        exit(EXIT_FAILURE);
      }
    }
    n++;
  }

  fclose(file);
  int backup[n];
  for (int i = 0; i < n; i++) {
    backup[i] = memory[i];
    // printf("%d,", memory[i]);
  }
  // printf("\n");
  // printf("Capacité allouée : %d entiers (%zu octets)\n", array_size,
  //        array_size * sizeof(int));

  // for (int i = 0; i < n; i++) {
  //   printf("%d,", backup[i]);
  // }
  // printf("\n");
  int part_1 = compute(memory, n);

  printf("Part 1 - %d\n", part_1);

  int part_2 = -1;
  int expected_output = 19690720;
  int found = 0;

  for (int noun = 0; noun < 100; noun++) {
    for (int verb = 0; verb < 100; verb++) {
      memcpy(memory, backup, sizeof(int) * n);
      memory[1] = noun;
      memory[2] = verb;
      part_2 = compute(memory, n);
      if (part_2 == expected_output) {
        found = 1;
        printf("Trouvé !\n");
        printf("Part 2 - noun %d - verb %d\n", noun, verb);
        printf("%d\n", 100 * noun + verb);
      }
    }
  }

  // for (int i = 0; i < n; i++) {
  //   printf("%d,", memory[i]);
  // }
  // printf("\n");
  return EXIT_SUCCESS;
}

int compute(int *memory, int size) {
  for (int i = 0; i < size; i += 4) {
    int first_value;
    int second_value;
    switch (memory[i]) {
    case 1:
      // Next 2 indicates the memory location to get values to add. Third is the
      // location to add the values
      first_value = memory[memory[i + 1]];
      second_value = memory[memory[i + 2]];
      memory[memory[i + 3]] = first_value + second_value;
      // printf("Adding %d to %d at position %d\n", first_value, second_value,
      //        memory[i + 3]);
      break;
    case 2:
      first_value = memory[memory[i + 1]];
      second_value = memory[memory[i + 2]];
      memory[memory[i + 3]] = first_value * second_value;
      // printf("Multiplying %d to %d at position %d\n", first_value,
      // second_value,
      //        memory[i + 3]);
      break;
    case 99:
      return memory[0];
      break;
    default:
      printf("Unsupported OPCODE");
    }
  }
  return memory[0];
}
