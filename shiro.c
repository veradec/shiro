#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <regex.h>
#include <glob.h>

// User Defined 
#include "helper.h"
#include "cd.h"
#include "exec.h"
#include "config.h"
#include "input.h"

static volatile sig_atomic_t interrupted = 0;

static void on_sigint(int signo)
{
    (void)signo;
    interrupted = 1;   /* Keep signal handlers minimal */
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

    // find *[.][extension] using regexp
    // input = replace_kleen(input);
    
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
