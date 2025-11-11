// https://stackoverflow.com/questions/1642028/what-is-the-operator-in-c-c
#include <stdio.h>

int main(void) {
  int x = 5;

  while (x-- > 0) {
    printf("%d\n", x);
  }

  x = 5;
  while (x--

         > 0)
    printf("%d ", x);
}
