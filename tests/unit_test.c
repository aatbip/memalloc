#include "../memalloc.h"
#include <stdio.h>

int main(void) {
  int *p;
  for (int i = 0; i < 16; i++) {
    if (i == 14) {
      int *s = memalloc(sizeof(int));
      *s = 99;
    } else if (i == 15) {
      p = memalloc(sizeof(int));
      printf("here: %p\n", p);
      *p = 221;
    } else
      memalloc(sizeof(int));
  }
  int *a = memalloc(sizeof(int));
  int *b = memalloc(sizeof(int));
  memfree(a);
  memfree(b);
  memfree(p);

  printf("p: %p\n", p);
  int *t = memalloc(sizeof(int));
  printf("res: %d\n", *(int *)((char *)t - 32));

  return 0;
}
