#include <errno.h>
#include <fcntl.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int runner_run(char *const command_argv[], const char *output, int verbose) {
  if (verbose) {
    fprintf(stderr, "STARTING COMMAND EXECUTION...\n");
  }

  int fd = open(output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    perror("open");
    exit(125);
  }

  fflush(NULL);
  pid_t pid = fork();

  if (pid == -1) {
    perror("fork");
    return 1;
  }
  if (pid == 0) {
    if (output != NULL) {
      if (dup2(fd, 1) == -1 || dup2(fd, 2) == -1) {
        perror("dup2");
        _exit(1);
      }
      close(fd);
    }
    execvp(command_argv[0], command_argv);
    perror("exec");
    _exit(127);
  }

  close(fd);
  pid_t result;
  int status;
  do {
    result = waitpid(pid, &status, 0);
  } while (result == -1 && errno == EINTR);

  if (result == -1) {
    perror("waitpid");
    return 1;
  }

  if (verbose) {

    if (WIFEXITED(status)) {
      fprintf(stderr, "Child exited with status code %d\n",
              WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      fprintf(stderr, "Child killed by signal %d\n", WTERMSIG(status));
    }
  }

  return 0;
}

/*
 * a program that parses argv with getopt_long and spawns a command
 * usage: runner [options] <command...>
 * -v, --verbose      Prints warnings before and after finishing command
 * execution -o, --output FILE  Redirects stdout and stderr to FILE -h, --help
 * Displays this menu
 */
int main(int argc, char *argv[]) {
  int verbose = 0;
  int help = 0;
  char *output = NULL;

  static const struct option long_options[] = {
      {"verbose", no_argument, NULL, 'v'},
      {"output", required_argument, NULL, 'o'},
      {"help", no_argument, NULL, 'h'},
      {0, 0, 0, 0}};

  int opt;

  while ((opt = getopt_long(argc, argv, "+vo:h", long_options, NULL)) != -1) {
    switch (opt) {
    case 'v':
      verbose = 1;
      break;
    case 'h':
      help = 1;
      break;
    case 'o':
      output = optarg;
      break;
    case '?':
      return EXIT_FAILURE;
    }
  }

  if (help == 1) {
    printf(
        "a program that parses argv with getopt_long and spawns a command\n");
    printf("usage: %s [options] <command...>\n", argv[0]);
    printf("-v, --verbose      Prints warnings before and after finishing "
           "command execution\n");
    printf("-o, --output FILE  Redirects stdout and stderr to FILE\n");
    printf("-h, --help         Displays this menu\n");
    return EXIT_SUCCESS;
  }

  if (optind >= argc) {
    fprintf(stderr, "Missing command argument\n");
    return EXIT_FAILURE;
  }

  char **command_argv = argv + optind;
  return runner_run(command_argv, output, verbose);
}
