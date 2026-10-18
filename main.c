#include <dirent.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

struct termios old_tio;
struct termios new_tio;
size_t selection = 0;
size_t nentries = 0;
struct dirent **entries;

void term_init();
void term_reset();
void select_next();
void select_previous();
int handle_input(char c);
void get_entries();
void render();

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

void select_next() {
  get_entries();
  selection += 1;
  if (selection >= nentries)
    selection = 0;
  render();
}

void select_previous() {
  get_entries();
  if (selection == 0)
    selection = nentries;
  selection -= 1;
  render();
}

int handle_input(char c) {
  switch (c) {
  case '\n':
    return 0;
  case 'j':
    select_next();
    break;
  case 'k':
    select_previous();
    break;
  }
  return 1;
}

void get_entries() { nentries = scandir(".", &entries, NULL, NULL); }

void render() {
  printf("\x1b[H\x1b[J");
  for (size_t i = 0; i < nentries; ++i) {
    printf("%c %s\n", selection == i ? '>' : ' ', entries[i]->d_name);
  }
}

int main(int argc, char **argv) {
  term_init();
  get_entries();
  render();
  while (handle_input(getchar())) {
    // spin -,,,-'''-,,,-'''-
  }
  term_reset();
  return 0;
}
