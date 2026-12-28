#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
  int fd = open("job1.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    perror("open");
  }
  int r = dup2(fd, 1);
  if (r == -1) {
    perror("dup2(fd, 1)");
    return 1;
  }
  r = dup2(fd, 2);
  if (r == -1) {
    perror("dup2(fd, 2)");
    return 1;
  }

  close(fd);

  r = write(1, "stdout\n", 7);
  if (r == -1) {
    perror("write(1, ...)");
    return 1;
  }
  r = write(2, "stderr\n", 7);
  if (r == -1) {
    perror("write(2, ...)");
    return 1;
  }

  return 0;
}
