#pragma once
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/wait.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>
#include <glob.h>

#include "string_functions.h"
#include "tokens.h"
#include "commands.h"
#include "alias.h"

#define MAX_LEN 1024

// GLOBAL VARIABLES
int status;
int pid_counter = 0;
int pid_process_number = 0;

alias* aliases;

tokens* PATH;
tokens* env;

char* username;
char* hostname;
char* last_path;
char* shiro_history_path;
char* shiro_config_path;
char* home_dir;

// method def
int _exec(tokens *x);
int exec(tokens *x);
/////

tokens *split_by_whitespace(char *input) {
  tokens *t = init_tokens();
  if (t == NULL) return NULL;

  char *token = strtok(input, " \t\n\r");
  bool did_it_expand = false;
  while (token != NULL) {

    if (strchr(token, '*')) {
      token = str_replace(token, "~", home_dir);
      glob_t matches = {0};
      int rc = glob(token, 0, NULL, &matches);
      
      if (rc == GLOB_NOMATCH) {
        fprintf(stderr, "shiro: no matches found for: %s\n", token);
        return NULL;
      } else if (rc != 0) {
	fprintf(stderr, "glob() failed: %d\n", rc);
      } else {
        did_it_expand = true;
	for (size_t i = 0; i < matches.gl_pathc; ++i) {
          if (!add_token(t, matches.gl_pathv[i])) {
	    return NULL;
          }
	}
      }
    }

    if (!did_it_expand) {
      if (!add_token(t, token)) {
	return NULL;
      }
    }
    
    token = strtok(NULL, " \t\n\r");
  }

  return t;
}

commands *split_by(char *input, char* delim)
{
    if (input == NULL)
        return NULL;

    commands *c = init_commands();
    if (c == NULL)
        return NULL;

    char *saveptr = NULL;
    char *command = strtok_r(input, delim, &saveptr);

    while (command != NULL) {
        tokens *args = split_by_whitespace(command);
        if (args == NULL || !add_command(c, args)) {
            /* Free args and c here if your API requires it. */
            return NULL;
        }

        command = strtok_r(NULL, delim, &saveptr);
    }

    return c;
}

int run_piped_commands(commands *c) {
    int prev_read = -1;

    for (size_t i = 0; i < c->ptr; i++) {
        int next_pipe[2] = {-1, -1};

        if (i + 1 < c->ptr && pipe(next_pipe) == -1) {
            perror("pipe");
            if (prev_read != -1)
                close(prev_read);
            return 1;
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            if (prev_read != -1)
                close(prev_read);
            if (next_pipe[0] != -1)
                close(next_pipe[0]);
            if (next_pipe[1] != -1)
                close(next_pipe[1]);
            return 1;
        }

        if (pid == 0) {
            if (prev_read != -1 &&
                dup2(prev_read, STDIN_FILENO) == -1) {
                perror("dup2 stdin");
                _exit(1);
            }

            if (next_pipe[1] != -1 &&
                dup2(next_pipe[1], STDOUT_FILENO) == -1) {
                perror("dup2 stdout");
                _exit(1);
            }

            if (prev_read != -1)
                close(prev_read);
            if (next_pipe[0] != -1)
                close(next_pipe[0]);
            if (next_pipe[1] != -1)
                close(next_pipe[1]);

            _exec(c->arr[i]);
            perror("exec");
            _exit(127);
        }

        if (prev_read != -1)
            close(prev_read);
        if (next_pipe[1] != -1)
            close(next_pipe[1]);

        prev_read = next_pipe[0];
    }

    if (prev_read != -1)
        close(prev_read);

    for (size_t i = 0; i < c->ptr; i++) {
        while (wait(NULL) == -1) {
            if (errno == EINTR)
                continue;
            perror("wait");
            return 1;
        }
    }

    return 0;
}
