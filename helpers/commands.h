// Commands
typedef struct {
  tokens** arr;
  size_t ptr;
  size_t size;
} commands;

commands *init_commands() {
  commands *c = malloc(sizeof(commands));
  if (c == NULL) {
    return NULL;
  }
  c->ptr=0;
  c->size = 3;
  c->arr = malloc(sizeof(char *)*c->size);
  return c;
}

int add_command(commands *c, tokens *ts) {
  if (c == NULL) return 0;
  if (c->ptr >= c->size) {
    c->size = c->size * 2;
    c->arr = realloc(c->arr, sizeof(c->arr) * (c->size));
  }
  c->arr[c->ptr] = ts;
  c->ptr = c->ptr + 1;
  return 1;
}
