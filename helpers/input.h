#include "helper.h"
#include <readline/readline.h>
#include <readline/history.h>

char *get_prompt() {
  // buf for cwd
  char path[MAX_LEN];
  getcwd(path, sizeof(path));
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
