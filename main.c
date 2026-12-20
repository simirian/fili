#include "fs.h"
#include "ui.h"

#include <stdint.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

struct termios old_tio;
struct termios new_tio;
char *origin = NULL;

void term_init();
void term_reset();
void change_root(char *path);
int handle_input(char c);

void term_init() {
  tcgetattr(STDIN_FILENO, &old_tio);
  new_tio = old_tio;
  new_tio.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_tio);
  fprintf(stderr, "\x1b[?1049h");
}

void term_reset() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_tio);
  fprintf(stderr, "\x1b[?1049l");
}

void change_root(char *name) {
  if (chdir(name) == 0) {
    selection = 0;
    collapse_all_dirs();
    update_entries();
    full_render();
  }
}

int handle_input(char c) {
  switch (c) {
  case 'q':
    return 0;
  case 'Q':
    return -1;
  case 'o':
    printf("%s\n", entries[selection]);
    return 0;
  case 'j':
    select_next();
    break;
  case 'k':
    select_previous();
    break;
  case '-':
    change_root("..");
    break;
  case '_':
    change_root(origin);
    break;
  case '\n':
    change_root(entries[selection]);
    break;
  case 'v':
    hide_dot = !hide_dot;
    selection = 0;
    update_entries();
    full_render();
    break;
  case 'V':
    hide_implicit = !hide_implicit;
    selection = 0;
    update_entries();
    full_render();
    break;
  case 'l':
    expand_dir(entries[selection]);
    update_entries();
    full_render();
    break;
  case 'h':
    collapse_dir(entries[selection]);
    update_entries();
    full_render();
    break;
  }
  return 1;
}

int main(int argc, char **argv) {
  origin = getcwd(NULL, 0);
  term_init();
  update_entries();
  full_render();
  int result;
  while ((result = handle_input(getchar())) > 0) {
    // spin -,,,-'''-,,,-'''-
  }
  term_reset();
  return -result;
}
