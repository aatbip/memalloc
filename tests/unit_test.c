#include "../memalloc.h"
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/*Helper function that converts integer to string literal and writes it to stdout.
 * This function doesn't allocate internally and should be used for debugging
 * for benchmarks. Avoid using `printf` which allocates internally and can result
 * in increased memory uses which is non traceable through memalloc during tests and benchmarks.*/
size_t n_write(int n) {
  char r[10]; // INT_MAX is 10 characters
  char *end = r + 10;
  char *q = end;
  unsigned _n = n < 0 ? 0u - n : n;
  *(--q) = '\n';
  while (_n) {
    *(--q) = '0' + (_n % 10);
    _n /= 10;
  }
  if (n < 0)
    *(--q) = '-';
  return write(STDOUT_FILENO, q, end - q);
}

size_t c_write(char *s) {
  size_t n = strlen(s);
  char buf[n + 1];
  memcpy(buf, s, n);
  buf[n] = '\n';
  return write(STDOUT_FILENO, buf, n + 1);
}

int main(void) {
  int *p = memalloc(sizeof(int));
  for (int i = 0; i < 15; i++) {
    memalloc(sizeof(int));
  }
  int *q = memalloc(sizeof(int));
  memfree(p);
  memfree(q);
  void *h;
  memcpy(&h, q, 8);
  n_write(h == (char *)p - 16);
  c_write("hesfjoi");
  return 0;
}
