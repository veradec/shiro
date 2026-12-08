// Alias
typedef struct {
  char **key;
  char **value;
  size_t ptr;
  size_t size;
} alias;

int add_alias(alias *a, char *k, char *v) {
  if (a == NULL) return 0;
  if (a->ptr >= a->size) {
    a->size = a->size * 2;
    a->key = realloc(a->key, sizeof(a->key) * (a->size));
    a->value = realloc(a->value, sizeof(a->value) * (a->size));
  }
  a->key[a->ptr] = k;
  a->value[a->ptr] = v;
  a->ptr = a->ptr + 1;
  return 1;
}

alias *init_alias(void) {
    alias *a = malloc(sizeof *a);
    if (a == NULL) return NULL;

    a->size = 3;
    a->ptr = 0;
    a->key = malloc(a->size * sizeof *a->key);
    a->value = malloc(a->size * sizeof *a->value);
    if (a->key == NULL || a->value == NULL) {
        free(a);
        return NULL;
    }

    return a;
}
