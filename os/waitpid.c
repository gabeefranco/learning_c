#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

pid_t exec(char *const command[]) {
  pid_t pid = fork();
  if (pid == 0) {
    int err = execvp(command[0], command);
    if (err == -1) {
      perror("exec");
      _exit(127);
    }
  } else if (pid == -1) {
    perror("fork");
    return -1;
  }
  return pid;
}

int main(void) {
  char *command[] = {"true", NULL};
  pid_t pid = exec(command);
  if (pid == -1) {
    printf("exec true failed\n");
    return 1;
  }

  int status;
  waitpid(pid, &status, 0);
  if (WIFEXITED(status)) {
    printf("true exited with status %d\n", WEXITSTATUS(status));
  }

  command[0] = "false";
  pid = exec(command);
  if (pid == -1) {
    printf("exec false failed\n");
    return 1;
  }

  waitpid(pid, &status, 0);
  if (WIFEXITED(status)) {
    printf("false exited with status %d\n", WEXITSTATUS(status));
  }

  return 0;
}
