#include <stdlib.h>
#include "helper.h"
#include <errno.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <signal.h>
#include "cd.h"
#include "exec.h"
#include "config.h"

static volatile sig_atomic_t interrupted = 0;

static void on_sigint(int signo)
{
    (void)signo;
    interrupted = 1;   /* Keep signal handlers minimal */
}


char *get_prompt() {
  // buf for cwd
  char path[MAX_LEN];
  getcwd(path, sizeof(path));
  ;
  // buf for prompt
  char *buf = malloc(sizeof(char) * 99);
  if (status != 0) {
    sprintf(buf, "[%s@\033[32m%s\033[0m](%s) \x1b[31m{%d}\x1b[0m ", username, hostname, str_replace(path, home_dir, "~"), status);
  } else {
    sprintf(buf, "[%s@\033[32m%s\033[0m](%s) \x1b[34m{%d}\x1b[0m ", username, hostname, str_replace(path, home_dir, "~"), status);
  }
  return buf;
}

char *read_input(const char *prompt)
{
  char *input = readline(prompt);
  
  if (input == NULL)
    return NULL;
  
  size_t len = strlen(input);

  while (len > 0 && input[len - 1] == '\\') {
    input[--len] = '\0';
    
    char *part = readline("> ");
    if (part == NULL)
      break;
    
    size_t part_len = strlen(part);
    char *grown = realloc(input, len + part_len + 1);
    if (grown == NULL) {
      free(input);
      free(part);
      return NULL;
    }
    
    input = grown;
    memcpy(input + len, part, part_len + 1);
    len += part_len;
    free(part);
  }
  
  if (len > 0) {
    add_history(input);
    append_history(1, shiro_history_path);
  }
  
  return input;
}

int main() {
  char* input;
  tokens *t;
  char* prompt = get_prompt();
  load_info();
  
  rl_getc_function = getc;

  struct sigaction sa = {0};
  sa.sa_handler = on_sigint;
  sigemptyset(&sa.sa_mask);
  sigaction(SIGINT, &sa, NULL);

  add_token(env, "PERCENT=%");
  add_token(env, "PORT=2222");

  while (1) {
    interrupted = 0;
    prompt = get_prompt();
    input = read_input(prompt);
    
    if (interrupted) {
      continue;
    }
    
    if (!input) {
      exit(-1);
    }

    if (strlen(input) == 0) {
      continue;
    }

    input = str_replace(input, "~", home_dir);
    input = replace_env_vars(input);
    if (strcmp(input, "exit") == 0) {
      return 0;
    }

    if (check_for(input, "|")) {
      commands *c = split_by(input, "|");
      run_piped_commands(c);
      continue;
    }

    if (check_for(input, "&&")) {
      commands *c = split_by(input, "&&");
      for (size_t i = 0; i < c->ptr; i++) {
	exec(c->arr[i]);
      }
      continue;
    }

    t = split_by_whitespace(input);
    exec(t);
    reset_arr(t);
  }
}
