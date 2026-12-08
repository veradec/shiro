#pragma once

void where(char *application) {
  for (size_t i = 0; i < PATH->ptr; i++) {
    char *fname = malloc(sizeof(PATH->arr[i])  + sizeof(application));
    sprintf(fname, "%s/%s", PATH->arr[i], application);
    if (access(fname, F_OK) == 0) {
      printf("%s\n", fname);
    }
  }
}
