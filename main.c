#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

struct termios old_tio;
struct termios new_tio;
size_t selection = 0;
size_t nentries = 0;
struct dirent **entries = NULL;
char *origin = NULL;
uint8_t hide_implicit = 1;
uint8_t hide_dot = 1;

int scan_filter(const struct dirent *dirent);
void term_init();
void term_reset();
void select_next();
void select_previous();
void fili_chdir(char *path);
void get_entries();
void render();
int handle_input(char c);

int scan_filter(const struct dirent *dirent) {
  if (hide_implicit)
    if (strcmp(dirent->d_name, ".") == 0 || strcmp(dirent->d_name, "..") == 0)
      return 0;
  if (hide_dot && dirent->d_name[0] == '.') {
    if (dirent->d_name[1] != '.')
      return 0;
    if (dirent->d_name[2] != 0)
      return 0;
  }
  return 1;
}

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

void select_next() {
  selection += 1;
  if (selection >= nentries)
    selection = 0;
  render();
}

void select_previous() {
  if (selection == 0)
    selection = nentries;
  selection -= 1;
  render();
}

void fili_chdir(char *name) {
  if (chdir(name) == 0) {
    selection = 0;
    get_entries();
    render();
  }
}

void get_entries() {
  if (entries) {
    for (size_t i = 0; i < nentries; ++i)
      free(entries[i]);
    free(entries);
  }
  nentries = scandir(".", &entries, scan_filter, NULL);
}

void render() {
  char *cwd = getcwd(NULL, 0);
  fprintf(stderr, "\x1b[H\x1b[J%s %b %b\n", cwd, hide_dot, hide_implicit);
  for (size_t i = 0; i < nentries; ++i)
    fprintf(stderr, "%c %s\n", selection == i ? '>' : ' ', entries[i]->d_name);
  free(cwd);
}

int handle_input(char c) {
  switch (c) {
  case 'q':
    return 0;
  case 'Q':
    return -1;
  case 'o':
    printf("%s\n", entries[selection]->d_name);
    return 0;
  case 'j':
    select_next();
    break;
  case 'k':
    select_previous();
    break;
  case '-':
    fili_chdir("..");
    break;
  case '_':
    fili_chdir(origin);
    break;
  case '\n':
    fili_chdir(entries[selection]->d_name);
    break;
  case 'v':
    hide_dot = !hide_dot;
    get_entries();
    render();
    break;
  case 'V':
    hide_implicit = !hide_implicit;
    get_entries();
    render();
    break;
  }
  return 1;
}

int main(int argc, char **argv) {
  origin = getcwd(NULL, 0);
  term_init();
  get_entries();
  render();
  int result;
  while ((result = handle_input(getchar())) > 0) {
    // spin -,,,-'''-,,,-'''-
  }
  term_reset();
  return -result;
}
