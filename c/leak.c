#include <stdio.h>
#include <stdlib.h>

struct S {
  int x;
};

int main(void) {
  struct S *s = malloc(sizeof(*s));
  s->x = 2;
  printf("%d\n", s->x);
  return 0;
}
