#include <stdio.h>
#include <stdlib.h>

#define DEFER_LOOP(setup, cleanup)                                             \
  for (int _i_ = 0, (setup); !_i_, (cleanup); _i_ = 1)

struct S {
  int x;
};

void copy(void) {
  struct S s = {.x = 1};
  struct S t;
  t = s;

  s.x = 2;
  printf("%d\n", s.x);
  printf("%d\n", t.x);
}

void move(void) {
  struct S s = {.x = 1};
  struct S *sp = &s;
  struct S *tp = sp;

  sp->x = 2;
  printf("%d\n", sp->x);
  printf("%d\n", tp->x);
}

void move2(void) {
  struct S *sp = malloc(sizeof(*sp) * 1000);
  struct S *tp = sp;

  sp->x = 2;
  printf("%d\n", sp->x);
  printf("%d\n", tp->x);
  free(sp);
}

#define DeferLoop(begin, end)                                                  \
  for (int _i_ = ((begin), 0); !_i_; _i_ += 1, (end))
#define DeferLoopChecked(begin, end)                                           \
  for (int _i_ = 2 * !(begin); (_i_ == 2 ? ((end), 0) : !_i_); _i_ += 1, (end))

void move3(void) {
  struct S *sp;
  DeferLoop(sp = malloc(sizeof(*sp)), free(sp)) {
    struct S *tp = sp;

    sp->x = 2;
    printf("%d\n", sp->x);
    printf("%d\n", tp->x);
  }
}

int main(void) {
  // copy();
  // move();
  move2();
}
