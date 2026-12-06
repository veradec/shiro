#include "helper.h"
#include <readline/history.h>
#include <readline/readline.h>

void load_config() {
  aliases = init_alias();
  shiro_config_path = malloc(sizeof("/.shirorc") + sizeof(home_dir));
  sprintf(shiro_config_path, "%s/.shirorc", home_dir);
  char str[MAX_LEN] = "";
  char* tmp;
  FILE *rc = fopen(shiro_config_path, "r");
  if (!rc) {
    perror("couldnt read file");
    exit(1);
  }
  while (fgets(str, MAX_LEN, rc) != NULL) {
    tmp = str;
    // Parse Through Alias
    if (starts_with(str, "alias")) {
      tmp = str + 6;
      tmp[strlen(tmp)-1] = '\0';

      char* key = strtok(tmp, "=");
      char *value = strtok(NULL, "=");
      if (value[0] == '"') {
        value = value + 1;
        value[strlen(value)-1] = '\0';
      }

      add_alias(aliases, strdup(key), strdup(value));
      continue;
    }

    // Parse Through Env variables
    if (starts_with(str, "export")) {
      tmp = tmp + 7;
      tmp[strlen(tmp) - 1] = '\0';
      /* add_token(env, tmp); */
      continue;
    }

    // evaluate (run) statements
    if (starts_with(str, "eval")) {
      tmp = tmp + 5;
      tmp[strlen(tmp) - 1] = '\0';
    }

    // base case just run the command
    tokens *t = split_by_whitespace(tmp);
    /* print_tokens(t); */
    exec(t);
  }
}

void load_info() {

  PATH = init_tokens();
  add_token(PATH, "/usr/bin");
  add_token(PATH, "/usr/sbin");
  add_token(PATH, "/usr/local/bin");
  
  // allocating for username  
  username = malloc(sizeof(char) * 99);
  getlogin_r(username, sizeof(username));

  // allocating for home_dir
  home_dir = malloc(sizeof(username) + sizeof("/home/"));
  sprintf(home_dir, "/home/%s", username);

  // env tokens
  env = init_tokens();
  
  // allocating for hostname  
  hostname = malloc(sizeof(char) * 99);
  gethostname(hostname, sizeof(hostname));

  // allocating for last_path
  last_path = malloc(sizeof(char) * 99);

  // allocating for shiro_history_path
  shiro_history_path =
      malloc(sizeof(username) + sizeof("/home/.shiro_history"));
  
  sprintf(shiro_history_path, "/home/%s/.shiro_history", username);
  read_history(shiro_history_path);

  rl_bind_key('\t', rl_complete);

  load_config();
}


