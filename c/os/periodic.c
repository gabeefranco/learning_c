#include <stdio.h>
#include <unistd.h>

int main(void) {
  printf("starting execution from main\n");

  pid_t pid = fork();
  int err;
  char *args[] = {"date", NULL};
  switch (pid) {
  case 0:
    printf("IN CHILD: %d\n", getpid());
    err = execvp("date", args);
    if (err == -1) {
      perror("exec");
      _exit(127);
    }
    break;
  case -1:
    perror("fork");
    return 1;
    break;
  default:
    printf("IN PARENT: %d\n", getpid());
    printf("finishing main execution\n");
    return 0;
  }
}
