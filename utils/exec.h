#include "../helpers/helper.h"
#include "where.h"
#include "cd.h"

char *get_path_of_executable(char *application) {
  for (size_t i = 0; i < PATH->ptr; i++) {
    char *fname = malloc(sizeof(PATH->arr[i]) + sizeof(alias));
    sprintf(fname, "%s/%s", PATH->arr[i], application);
    if (access(fname, F_OK) == 0) {
      return fname;
    }
  }
  printf("shiro: command not found: %s\n", application);
  return NULL;
}

tokens* change_alias(tokens *t) {
  if (t == NULL || t->ptr == 0) {
    return t;
  }
  char *alias_val = NULL;
  for (size_t i = 0; i < aliases->ptr; i++) {
    if (strcmp(t->arr[0], aliases->key[i]) == 0) {
      alias_val = aliases->value[i];
      break;
    }
  }
  if (alias_val == NULL) {
    return t;
  }

  char *f = strdup(alias_val);
  if (f == NULL) {
    return t;
  }

  tokens* a = split_by_whitespace(f);
  if (a == NULL) {
    free(f);
    return t;
  }

  for (size_t i = 1; i < t->ptr; i++) {
    add_token(a, t->arr[i]);
  } 
  
  return a;
}

char *replace_env_vars(char *input) {
  char *e; int index;
  for (size_t i = 0; i < env->ptr; i++) {
    char* current_env = env->arr[i];
    e = strchr(current_env, '=');
    index = (int)(e - current_env);
    char ss[index+1];
    char val[(sizeof(input) - index)+1];
    strncpy(ss, current_env, index);
    strncpy(val, current_env+index+1, sizeof(input));
    ss[index] = '\0';
    val[sizeof(input)] = '\0';

    memmove(ss + 1, ss, strlen(ss) + 1);
    ss[0] = '$';
    
    if (check_for(input, ss)) {
      input = str_replace(input, ss, val);
    }
  }

  if (check_for(input, "$?")) {
    char status_str[4];
    snprintf(status_str, sizeof(status_str), "%d", status);
    input = str_replace(input, "$?", status_str);
  }
  return input;
}

int _exec(tokens *t) {

  /// ALIAS TO TOKENS
  t = change_alias(t);
  ///////////////////

  if (str_cmp(t->arr[t->ptr-1], "&")) {
    t->ptr = t->ptr-1;
  }

  if (str_cmp(t->arr[0], "if")) {

  }
  if (str_cmp(t->arr[0], "while")) {

  }
  if (str_cmp(t->arr[0], "for")) {
    
  }
  if (str_cmp(t->arr[0], "do")) {

  }

  if (str_cmp(t->arr[0], "where")) {
    char *applications[] = {"where", "cd", "export", "eval", "exit"};

    for (size_t i = 0; i < sizeof(applications)/sizeof(applications[0]); i++) {
      if (strcmp(applications[i], t->arr[1]) == 0) {
        printf("shiro: %s built-in command\n", applications[i]);
        return 0;
      }
    }

    char *reserved[] = {"while", "for", "if", "do"};

    for (size_t i = 0; i < sizeof reserved / sizeof(reserved[0]); i++) {
      if (strcmp(reserved[i], t->arr[1]) == 0) {
        printf("shiro: %s - reserved keyword\n", reserved[i]);
	return 0;
      }
    }
    
    where(t->arr[1]);
    return 0;
  }

  if (str_cmp(t->arr[0], "cd")) {
    if (t->ptr == 1) {
      char *tmp = malloc(sizeof(username) + sizeof("/home/"));
      sprintf(tmp, "/home/%s", username);
      cd(tmp);
      } else {
      cd(t->arr[1]);
      }
    return 0;
  }
  
  if (str_cmp(t->arr[0], "exit")) {
    exit(0);
  }

  if (str_cmp(t->arr[0], "..")) {
    cd("../");
    exit(0);
  }

  if (str_cmp(t->arr[0], "...")) {
    cd("../");
    cd("../");
    exit(0);
  }
  
  if (str_cmp(t->arr[0], "....")) {

    exit(0);
  }


  
  if (str_cmp(t->arr[0], "export")) {
    printf("%s", t->arr[1]);
    return 0;
  }

  if (str_cmp(t->arr[0], "eval")) {
    for (size_t i = 0; i < t->ptr; i++) {
      t->arr[i] = t->arr[i + 1];
    }
    (_exec(t));
  }
  
  char *app_path = get_path_of_executable(t->arr[0]);
  if (!app_path) {
    return -1;
  }

  t->arr[t->ptr] = (char *)NULL;
  return execvp(app_path, t->arr);
}

int exec(tokens *t) {
  pid_t pid = fork();
  if (pid == -1) {
      perror("fork failed");
      return EXIT_FAILURE;
  } else if (pid == 0) {
    
    // exec the command
    status = _exec(t);
    status = status % 256;
    //////////
    
  } else {
    waitpid(pid, &status, 0);
  }
}
