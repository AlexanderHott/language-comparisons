#include <stdio.h>

typedef struct I {
  int num;
} I;

typedef struct O {
  I i;
} O;

// void inc(const O *o) {
// o->i.num += 1;  // compiler error
//
// ((O *)o)->i.num += 1; // totally fine
// ((O *)o)->i.num; // totally fine
// }

typedef union ConstCast {
  const void *ro;
  void *rw;
} ConstCast;

void *const_cast(const void *ptr) {
  const ConstCast cc = {.ro = ptr};
  return cc.rw;
}

typedef struct Counter {
  int value;
} Counter;

void counter_inc(Counter const *counter) {
  // counter->value += 1; // compiler error
  // ((Counter *)counter)->value += 1; // compiler error if `-Wcast-qual`

  void *mut = const_cast(counter);
  ((Counter *)mut)->value += 1;
}
int counter_get(Counter const *counter) { return counter->value; }

int main(void) {
  // O o = { .i = { .num = 10 }};
  // inc(&o);
  // printf("%d\n", o.i.num);

  const Counter counter = {.value = 0};
  printf("%d\n", counter_get(&counter));

  counter_inc(&counter);

  printf("%d\n", counter_get(&counter));

  return 0;
}
