#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

ssize_t __print(char* msg, size_t n) {
  return write(STDOUT_FILENO, msg, n);
}

#define print_literal(x) __print(x, sizeof(x)-1)

void print_err() {
  static char err_msg[] = "error\n";
  write(STDOUT_FILENO, err_msg, sizeof(err_msg) - 1);
}

int echo_loop() {
  char buf[128];
  char res[] = "input: ";

  while (1) {
    if (print_literal("snapos> ") <= 0)
      break;
    
    long ret = read(STDIN_FILENO, buf, 128 - 10);
    if (ret < 0) {
      break;
    }

    if (write(STDOUT_FILENO, res, sizeof(res) - 1) <= 0)
      break;

    if (write(STDOUT_FILENO, buf, ret) <= 0)
      break;
  }

  return 0;
}

int main() {
  int fd = open("test_dir/test.txt", 0, 0);
  if (fd < 0) {
    print_err();
    return 1;
  }

  char buf[512];
  ssize_t ret = read(fd, buf, sizeof(buf));
  if (ret < 0) {
    print_err();
    return 1;
  }

  if (write(STDOUT_FILENO, buf, ret) <= 0) {
    print_err();
    return 1;
  }

  if (write(STDOUT_FILENO, "\n", 1) <= 0) {
    print_err();
    return 1;
  }

  ret = fork();
  if (ret == 0) {
    // char msg[] = "ret is 0\n";
    // write(STDOUT_FILENO, msg, sizeof(msg) - 1);
  } else if (ret < 0) {
    char msg[] = "ret is negative\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
  } else {
    char msg[] = "ret is positive\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    uint32_t pid = wait(NULL);
    char msg2[] = "X child is dead\n";
    msg2[0] = '0' + (uint8_t)pid;
    write(STDOUT_FILENO, msg2, sizeof(msg2) - 1);
    echo_loop();
  }
  
  // print_literal("echo loop finished\n");

  // print_literal("last line in main.\n");

  return 0;
}