#include <stdio.h>
#include <stdlib.h>

struct S {
  int x;
};

void fn(void) {
  struct S *s = malloc(sizeof(*s));
  s->x = 2;
  printf("%d\n", s->x);
}

int main(void) {
  fn();
  return 0;
}
