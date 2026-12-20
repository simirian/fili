#include "fs.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

struct termios old_tio;
struct termios new_tio;
size_t selection = 0;
char *origin = NULL;

void term_init();
void term_reset();
void select_next();
void select_previous();
void change_root(char *path);
void render();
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

void change_root(char *name) {
  if (chdir(name) == 0) {
    selection = 0;
    collapse_all_dirs();
    update_entries();
    render();
  }
}

char *create_entry_str(const char *entry) {
  size_t elen = strlen(entry);
  size_t lead = 0;
  size_t last = 0;
  for (size_t i = 0; i < elen; ++i) {
    if (entry[i] == '/') {
      ++lead;
      last = i;
    }
  }
  char *str = malloc(sizeof(char) * (lead * 2 + elen - last + 1));
  for (size_t i = 0; i < lead; ++i) {
    str[i * 2] = ' ';
    str[i * 2 + 1] = ' ';
  }
  memcpy(str + 2 * lead, entry + last + (last > 0), elen - last);
  str[lead * 2 + elen - last] = 0;
  return str;
}

void render() {
  char *cwd = getcwd(NULL, 0);
  fprintf(stderr, "\x1b[H\x1b[J%s\n", cwd);
  free(cwd);
  for (size_t i = 0; i < nentries; ++i) {
    char *entry_str = create_entry_str(entries[i]);
    fprintf(stderr, "%s\n", entry_str);
    free(entry_str);
  }
  fprintf(stderr, "\x1b[%zu;1H", selection + 2);
  fflush(stderr);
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
    update_entries();
    render();
    break;
  case 'V':
    hide_implicit = !hide_implicit;
    update_entries();
    render();
    break;
  case 'l':
    expand_dir(entries[selection]);
    update_entries();
    render();
    break;
  case 'h':
    collapse_dir(entries[selection]);
    update_entries();
    render();
    break;
  }
  return 1;
}

int main(int argc, char **argv) {
  origin = getcwd(NULL, 0);
  term_init();
  update_entries();
  render();
  int result;
  while ((result = handle_input(getchar())) > 0) {
    // spin -,,,-'''-,,,-'''-
  }
  term_reset();
  return -result;
}
