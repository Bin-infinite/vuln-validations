#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef FILE *(*fdopen_fn)(int, const char *);

FILE *fdopen(int fd, const char *mode)
{
  static fdopen_fn real_fdopen = NULL;
  char link_path[64];
  char target[PATH_MAX];
  ssize_t length;

  if (real_fdopen == NULL)
    real_fdopen = (fdopen_fn) dlsym(RTLD_NEXT, "fdopen");

  (void) snprintf(link_path, sizeof(link_path), "/proc/self/fd/%d", fd);
  length = readlink(link_path, target, sizeof(target) - 1);
  if (length >= 0)
    {
      target[length] = '\0';
      if ((mode != NULL) && (strchr(mode, 'w') != NULL) &&
          (strstr(target, "/magick-") != NULL))
        {
          errno = EMFILE;
          return NULL;
        }
    }

  return real_fdopen(fd, mode);
}
