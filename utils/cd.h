#pragma once
#include "../helpers/helper.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int cd(char *dir) {
  if (strcmp("-", dir) == 0) {
    if (last_path == NULL || last_path[0] == '\0') {
        return -1;
    }
    
    char target[MAX_LEN];
    char current[MAX_LEN];
    
    snprintf(target, sizeof target, "%s", last_path);
    
    if (getcwd(current, sizeof current) == NULL) {
      perror("getcwd");
        return -1;
    }
    
    if (chdir(target) == -1) {
      perror("cd");
        return -1;
    }
    
    snprintf(last_path, MAX_LEN, "%s", current);
    return 0;
  }

  dir = str_replace(dir, "~", home_dir);

  getcwd(last_path, MAX_LEN);

  
  int res = chdir(dir);

  if (res != 0) {
    printf("shiro: cd: %s doesn't exist\n", dir);
  }
  
  return (res);
}
