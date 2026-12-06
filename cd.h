#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int cd(char *dir) {
  if (strcmp("-", dir) == 0) {
    if (last_path == NULL || last_path[0] == '\0') {
        return -1;
    }
    
    char target[1024];
    char current[1024];
    
    snprintf(target, sizeof target, "%s", last_path);
    
    if (getcwd(current, sizeof current) == NULL) {
      perror("getcwd");
        return -1;
    }
    
    if (chdir(target) == -1) {
      perror("cd");
        return -1;
    }
    
    snprintf(last_path, 1024, "%s", current);
    return 0;
  }

  dir = str_replace(dir, "~", home_dir);

  getcwd(last_path, 1024);

  
  int res = chdir(dir);
  if (res != 0) {
    printf("shiro: cd: %s doesn't exist\n", dir);
  }
  return (res);
}
