#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <glob.h>

// User Defined 
#include "./helpers/helper.h"
#include "./utils/exec.h"
#include "./helpers/config.h"
#include "./helpers/input.h"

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
    if (t) {
      exec(t);
      reset_arr(t);
    }
  }
}
