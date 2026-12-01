#include "../memalloc.h"
#include <assert.h>
#include <bits/pthreadtypes.h>
#include <limits.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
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

/*Freelist is unsharded i.e. it can connect chunks in two different fastbins of same size class and tcache. The two
 * fastbins can be spatially away from each other thus spatial locality is not followed.
 * Unsharded freelist can also definitely cause false sharing?-I don't think false sharing can happen here because
 * false sharing happens if cache line is shared between two threads on two diff CPUs. However, in this case, freelist
 * is shared only between chunks of same size class and thread.
 * */
void test__freebin_unsharded() {
  // chunks at freebin[1] block are allocated for 16 times
  int *p = memalloc(sizeof(int));
  for (int i = 2; i <= 15; i++) {
    memalloc(sizeof(int));
  }

  // This call should create another block in fastbin arena for freebin[1] chunks
  int *q = memalloc(sizeof(int));

  memfree(p);
  // head -> q -> p
  memfree(q);

  void *t;
  memcpy(&t, q, sizeof(void *));

  // `q` should point to the head of `p` even though they are different fastbin[] blocks of the same size class and
  // same tcache. However, they can be far away from each other if other size classes or threads have allocated in
  // between. Unsharded freelist doesn't follow spatial locality.
  assert(t == (char *)p - 16);
}

/*As of now, remote free works but not in the intended way (so remote free is faulty).
 * 1. If `tcache` of main thread was not initialized, then seg fault occurs (try testing by removing `memalloc(12)` in
 * main thread).
 * 2. Remote free seems to be working if `tcache` is initialized as shown in the `test__remote_free`. However, it is not
 * the intended strategy. freelist of the freeing thread is getting updated but a rather better policy would be to
 * identify the freebin of the thread that allocated the chunk, then update the freelist of it. `assert(p=q)` confirms
 * that the freelist of main thread gets the chunk which is not intentional. This can cause false sharing and doesn't
 * follow spatial locality principle.
 * */
void *routine(void *arg) {
  int *p = memalloc(sizeof(int));
  *p = 21;
  return p;
}
void test__remote_free() {
  memalloc(12); // this allocation initializes tcache
  void *p;
  pthread_t t1;
  pthread_create(&t1, NULL, routine, NULL);
  pthread_join(t1, (void *)&p);
  memfree(p);
  int *q = memalloc(sizeof(int));
  assert(p == q);
}

int main(void) {
  // test__freebin_unsharded();
  // test__remote_free();

  for (int i = 0; i < 64; i++) {
    memalloc(1024);
  }
  exit(EXIT_SUCCESS);
}
