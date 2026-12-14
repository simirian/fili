#include "fs.h"

#include <dirent.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <termios.h>

char *join_paths(const char *parent, const char *child) {
  if (parent == NULL && child == NULL)
    return NULL;
  if (parent == NULL)
    return strdup(child);
  if (child == NULL)
    return strdup(parent);
  size_t plen = strlen(parent);
  size_t clen = strlen(child);
  char *buf = malloc(plen + clen + 2);
  memcpy(buf, parent, plen);
  buf[plen] = '/';
  memcpy(buf + plen + 1, child, clen);
  buf[plen + 1 + clen] = 0;
  return buf;
}

size_t ndirs = 0;
char **dirs = NULL;

void expand_dir(const char *path) {
  struct stat st;
  if (stat(path, &st) != 0)
    return;
  if (!S_ISDIR(st.st_mode))
    return;
  // TODO at some point it would be smart to test if the loop below or the
  // syscall above is slower
  for (size_t i = 0; i < ndirs; ++i)
    if (strcmp(path, dirs[i]) == 0)
      return;
  if (ndirs == 0)
    dirs = malloc(sizeof(char *) * ++ndirs);
  else
    dirs = realloc(dirs, sizeof(char *) * ++ndirs);
  dirs[ndirs - 1] = strdup(path);
}

void collapse_dir(const char *path) {
  for (size_t i = 0; i < ndirs; ++i) {
    if (strcmp(path, dirs[i]) == 0) {
      free(dirs[i]);
      memmove(dirs + i, dirs + i + 1, sizeof(char *) * (ndirs - i - 1));
      if (ndirs == 1) {
        free(dirs);
        --ndirs;
        dirs = NULL;
      } else {
        dirs = realloc(dirs,  sizeof(char *) * --ndirs);
      }
      return;
    }
  }
}

void collapse_all_dirs() {
  if (dirs) {
    for (size_t i = 0; i < ndirs; ++i)
      free(dirs[i]);
    free(dirs);
    ndirs = 0;
    dirs = NULL;
  }
}

size_t get_dir_index(const char *path) {
  for (size_t i = 0; i < ndirs; ++i)
    if (strcmp(path, dirs[i]) == 0)
      return i;
  return ndirs;
}

size_t centries = 0;
size_t nentries = 0;
char **entries = NULL;
uint8_t hide_implicit = 1;
uint8_t hide_dot = 1;

int filter_entry(const struct dirent *dirent) {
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

int sort_entries(const struct dirent **a, const struct dirent **b) {
  if (((*a)->d_type == DT_DIR) == ((*b)->d_type == DT_DIR))
    return alphasort(a, b);
  if ((*a)->d_type == DT_DIR)
    return -1;
  return 1;
}

void add_path_entry(char *path) {
  if (!entries) {
    entries = malloc(sizeof(char *) * 8);
    centries = 8;
  } else if (nentries == centries) {
    entries = realloc(entries, sizeof(char *) * (centries *= 2));
  }
  entries[nentries++] = path;
}

void add_dir_entries(const char *path) {
  struct dirent **ents;
  size_t nents = scandir(path ? path : ".", &ents, filter_entry, sort_entries);
  for (size_t i = 0; i < nents; ++i) {
    char *childpath = join_paths(path, ents[i]->d_name);
    add_path_entry(childpath);
    FILE *f = fopen("/home/simi/Source/fili/log", "a");
    fprintf(f, "checking for %s in dirs\n", childpath);
    fclose(f);
    if (get_dir_index(childpath) != ndirs) {
      FILE *f = fopen("/home/simi/Source/fili/log", "a");
      fprintf(f, "  found it!\n");
      fclose(f);
      add_dir_entries(childpath);
    }
    free(ents[i]);
  }
  free(ents);
}

void clear_entries() {
  for (size_t i = 0; i < nentries; ++i)
    free(entries[i]);
  free(entries);
  nentries = 0;
  entries = NULL;
  centries = 0;
}

void update_entries() {
  if (entries)
    clear_entries();
  add_dir_entries(NULL);
  entries = realloc(entries, sizeof(char *) * (centries = nentries));
}
