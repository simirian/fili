#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <dirent.h>

struct termios old_tio;
struct termios new_tio;

void term_init() {
  tcgetattr(STDIN_FILENO, &old_tio);
  new_tio = old_tio;
  new_tio.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_tio);
  printf("\x1b[?1049h");
}

void term_reset() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_tio);
  printf("\x1b[?1049l");
}

int handle_input(char c) {
  switch (c) {
    case '\n':
      return 0;
  }
  return 1;
}

void render() {
  printf("\x1b[H\x1b[J");
  struct dirent **dirs;
  int ndirs = scandir(".", &dirs, NULL, NULL);
  for (size_t i = 0; i < ndirs; ++i) {
    printf("%s\n", dirs[i]->d_name);
  }
}

int main(int argc, char **argv) {
  term_init();
  do {
    render();
  } while (handle_input(getchar()));
  term_reset();
  return 0;
}
