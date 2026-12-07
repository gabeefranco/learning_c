
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

void proc_stat_free(char **out, int count) {
  if (out == NULL) {
    return;
  }

  for (int i = 0; i < count; i++) {
    free(out[i]);
  }
  free(out);
}

// indexes must be sorted
char **proc_stat_get(pid_t pid, const int indexes[], int count) {

  char path[64];
  snprintf(path, sizeof(path), "/proc/%d/stat", (int)pid);
  FILE *file = fopen(path, "r");

  if (file == NULL)
    return NULL;

  char *buffer = NULL;
  size_t capacity = 0;
  ssize_t size = getdelim(&buffer, &capacity, '\0', file);

  if (size == -1 || ferror(file)) {
    fclose(file);
    free(buffer);
    return NULL;
  }

  fclose(file);

  char *start = strchr(buffer, '(');
  char *end = strrchr(buffer, ')');
  if (!start || !end || end <= start) {
    free(buffer);
    return NULL;
  }

  char **out = calloc(count, sizeof(*out));
  if (out == NULL) {
    free(buffer);
    return NULL;
  }

  char *saveptr;
  char *token = strtok_r(end + 1, " \n", &saveptr);
  int current = 3;
  for (int i = 0; i < count; i++) {
    if (indexes[i] == 1) {
      *(start - 1) = '\0';
      out[i] = strdup(buffer);
    } else if (indexes[i] == 2) {
      *end = '\0';
      out[i] = strdup(start + 1);
    } else {

      while (token != NULL) {
        if (current == indexes[i]) {
          out[i] = strdup(token);
          break;
        }

        token = strtok_r(NULL, " \n", &saveptr);
        current++;
      }
    }

    if (out[i] == NULL) {
      proc_stat_free(out, count);
      free(buffer);
      return NULL;
    }
  }
  free(buffer);
  return out;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
    return 1;
  }

  char *end;
  errno = 0;
  long v = strtol(argv[1], &end, 10);

  if (errno != 0 || end == argv[1] || *end != '\0' || v <= 0 || v > INT_MAX) {
    fprintf(stderr, "Invalid PID\n");
    return 1;
  }

  pid_t pid = (pid_t)v;

  int indexes[] = {2, 3, 20, 24};
  char **values = proc_stat_get(pid, indexes, 4);
  if (values == NULL) {
    fprintf(stderr, "Failed to read process stats\n");
    return 1;
  }

  printf("Name: %s\n", values[0]);
  printf("State: %s\n", values[1]);

  int threads = atoi(values[2]);
  double rss_mb = (double)atol(values[3]) * sysconf(_SC_PAGESIZE) / 1024 / 1024;

  printf("Memory: %.0f MiB\n", rss_mb);
  printf("Threads: %d\n", threads);
  proc_stat_free(values, 4);
}
