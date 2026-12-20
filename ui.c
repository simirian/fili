#include "ui.h"

#include "fs.h"

#include <asm-generic/ioctls.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

size_t selection = 0;
uint16_t visible_start = 0;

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
  char *str = malloc(sizeof(char) * lead * 2 + elen - last + 1);
  for (size_t i = 0; i < lead; ++i) {
    str[i * 2] = ' ';
    str[i * 2 + 1] = ' ';
  }
  memcpy(str + 2 * lead, entry + last + (last > 0), elen - last);
  str[lead * 2 + elen - last] = 0;
  return str;
}

void full_render() {
  struct winsize ws;
  ioctl(STDERR_FILENO, TIOCGWINSZ, &ws);
  char *cwd = getcwd(NULL, 0);
  // go to line 1 char 1, clear display, print cwd
  fprintf(stderr, "\x1b[H\x1b[J%s", cwd);
  free(cwd);
  uint16_t nprint = nentries < ws.ws_row - 1 ? nentries : ws.ws_row - 1;
  for (size_t i = visible_start; i < visible_start + nprint; ++i) {
    char *entry_str = create_entry_str(entries[i]);
    fprintf(stderr, "\n%s", entry_str);
    free(entry_str);
  }
  // go to line
  fprintf(stderr, "\x1b[%zuH", selection - visible_start + 2);
  fflush(stderr);
}

void select_next() {
  selection += 1;
  struct winsize ws;
  ioctl(STDERR_FILENO, TIOCGWINSZ, &ws);
  if (selection >= nentries) {
    selection = 0;
    visible_start = 0;
    // if we can already see everything
    if (nentries < ws.ws_row - 1) {
      // go to line
      fprintf(stderr, "\x1b[2H");
    }
    // otherwise we have to re-render everything
    // it might be worth scrolling if some lines are already visible
    else {
      full_render();
    }
  } else {
    // if we can see the target line
    if (selection < visible_start + ws.ws_row - 1) {
      // cursor next line
      fprintf(stderr, "\x1b[B");
    }
    // otherwise we scroll
    else {
      visible_start += 1;
      char *cwd = getcwd(NULL, 0);
      char *entry = create_entry_str(entries[selection]);
      // scroll up 1, go to line 1 char 1, clear line, print cwd
      fprintf(stderr, "\x1b[S\x1b[H\x1b[K%s", cwd);
      // go to last line, print entry, move cursor to start of last line
      fprintf(stderr, "\x1b[%huH%s\x1b[G", ws.ws_row, entry);
      free(cwd);
      free(entry);
    }
  }
  fflush(stderr);
}

void select_previous() {
  if (selection == 0) {
    struct winsize ws;
    ioctl(STDERR_FILENO, TIOCGWINSZ, &ws);
    selection = nentries - 1;
    // if we can already see everything
    if (nentries < ws.ws_row) {
      // move to line
      fprintf(stderr, "\x1b[%zuH", selection + 2);
    }
    // otherwise we have to re-render everything
    else {
      visible_start = nentries - ws.ws_row + 1;
      printf("entries: %zu rows: %hu start: %hu\n", nentries, ws.ws_row, visible_start);
      full_render();
    }
  } else {
    selection -= 1;
    // if we can see the target line
    if (selection >= visible_start) {
      // go to line
      fprintf(stderr, "\x1b[%zuH", selection - visible_start + 2);
    }
    // otherwise we scroll
    else {
      visible_start -= 1;
      char *cwd = getcwd(NULL, 0);
      char *entry = create_entry_str(entries[selection]);
      // scroll down 1, go to line 1 char 1, print cwd
      fprintf(stderr, "\x1b[T\x1b[H%s\n", cwd);
      // print entry, clear end of entry line, move to start of entry line
      fprintf(stderr, "%s\x1b[K\x1b[2H", entry);
      free(cwd);
      free(entry);
    }
  }
  fflush(stderr);
}
