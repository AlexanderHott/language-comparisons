#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum StringOrNumberTag {
  STRING = 0,
  NUMBER = 1,
} StringOrNumberTag;

typedef struct StringOrNumber {
  StringOrNumberTag tag;
  union {
    const char *string;
    int number;
  } data;
} StringOrNumber;

StringOrNumber make_string(const char *str) {
  StringOrNumber value = {.tag = STRING, .data = {.string = str}};
  return value;
}

StringOrNumber make_number(int num) {
  StringOrNumber value = {.tag = NUMBER, .data = {.number = num}};
  return value;
}

const char *get_string(const StringOrNumber *strOrNum) {
  assert(strOrNum->tag == STRING);
  return strOrNum->data.string;
}

int get_number(const StringOrNumber *strOrNum) {
  assert(strOrNum->tag == NUMBER);
  return strOrNum->data.number;
}

typedef struct Vec {
  size_t len;
  size_t cap;
  int *buf;
} Vec;

Vec make_vec(size_t initial_capacity) {
  Vec v;
  v.len = 0;
  v.cap = initial_capacity;
  v.buf = malloc(sizeof(int) * v.cap);
  if (v.buf == NULL) {
    fprintf(stderr, "Failed to allocate memory for Vec.\n");
    exit(EXIT_FAILURE);
  }
  return v;
}

void vec_free(Vec *v) {
  free(v->buf);
  v->buf = NULL;
  v->len = 0;
  v->cap = 0;
}

void vec_push(Vec *v, int value) {
  if (v->len >= v->cap) {
    // Need to grow the buffer
    size_t new_cap = v->cap == 0 ? 1 : v->cap * 2;
    int *new_buf = (int *)realloc(v->buf, sizeof(int) * new_cap);
    if (new_buf == NULL) {
      fprintf(stderr, "Failed to reallocate memory for Vec.\n");
      exit(EXIT_FAILURE);
    }
    v->buf = new_buf;
    v->cap = new_cap;
  }
  v->buf[v->len++] = value;
}

int vec_get(const Vec *v, size_t index) {
  assert(index < v->len);
  return v->buf[index];
}

typedef struct VecIterator {
  int *current; // current element
  int *end;     // end of the vector
} VecIterator;

VecIterator vec_iterator(Vec *v) {
  VecIterator it;
  it.current = v->buf;
  it.end = v->buf + v->len;
  return it;
}

// Check if the iterator has reached the end
int vec_iterator_end(const VecIterator *it) { return it->current == it->end; }

// Advance the iterator to the next element
void vec_iterator_next(VecIterator *it) {
  assert(!vec_iterator_end(it));
  it->current++;
}
int vec_iterator_value(const VecIterator *it) { return *it->current; }

int main(void) {
  // StringOrNumber x = make_string("hi");
  // StringOrNumber *y = &x;
  //
  // if (x.tag == STRING) {
  //   *y = make_number(1);
  //   printf("x says %s\n", get_string(&x)); // segfault
  // }

  Vec v = make_vec(5);
  vec_push(&v, 1);
  vec_push(&v, 2);
  vec_push(&v, 3);

  VecIterator it = vec_iterator(&v);

  while (!vec_iterator_end(&it)) {
    int x = vec_iterator_value(&it);
    printf("%d\n", x);
    vec_push(&v, x);
    vec_iterator_next(&it);
  }

  return EXIT_SUCCESS;
}
