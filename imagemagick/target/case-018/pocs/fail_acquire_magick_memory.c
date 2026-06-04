#define _GNU_SOURCE

#include <dlfcn.h>
#include <errno.h>
#include <execinfo.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void *(*acquire_magick_memory_fn)(const size_t);

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static size_t call_count = 0;
static size_t fail_call = 0;
static int log_small = 0;
static int initialized = 0;
static int in_hook = 0;
static acquire_magick_memory_fn real_acquire = NULL;

static void initialize(void)
{
  const char *value;

  if (initialized != 0)
    return;
  initialized = 1;
  value = getenv("FAIL_ACQUIRE_MAGICK_MEMORY_CALL");
  if ((value != NULL) && (*value != '\0'))
    fail_call = (size_t) strtoull(value,NULL,10);
  value = getenv("LOG_SMALL_ACQUIRE_MAGICK_MEMORY");
  if ((value != NULL) && (*value != '\0') && (strcmp(value,"0") != 0))
    log_small = 1;
  real_acquire = (acquire_magick_memory_fn) dlsym(RTLD_NEXT,
    "AcquireMagickMemory");
}

void *AcquireMagickMemory(const size_t size)
{
  size_t current;

  if (in_hook != 0)
    return real_acquire != NULL ? real_acquire(size) : NULL;
  in_hook = 1;
  initialize();
  pthread_mutex_lock(&lock);
  current = ++call_count;
  pthread_mutex_unlock(&lock);
  if (((fail_call != 0) && (current == fail_call)) ||
      ((log_small != 0) && ((size == 16) || (size == 32))))
    {
      void *frames[24];
      char **symbols;
      int count;

      errno = ENOMEM;
      count = backtrace(frames,24);
      symbols = backtrace_symbols(frames,count);
      fprintf(stderr,"%s AcquireMagickMemory call %zu size %zu\n",
        ((fail_call != 0) && (current == fail_call)) ?
        "fail_acquire_magick_memory: failing" :
        "fail_acquire_magick_memory: observing",current,size);
      if (symbols != NULL)
        {
          int i;

          for (i=0; i < count; i++)
            fprintf(stderr,"  bt[%d] %s\n",i,symbols[i]);
          free(symbols);
        }
      if ((fail_call == 0) || (current != fail_call))
        {
          in_hook = 0;
          return real_acquire != NULL ? real_acquire(size) : NULL;
        }
      in_hook = 0;
      return NULL;
    }
  in_hook = 0;
  return real_acquire != NULL ? real_acquire(size) : NULL;
}
