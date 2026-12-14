#ifndef FILI_FS_H
#define FILI_FS_H

#include <dirent.h>
#include <stddef.h>
#include <stdint.h>

/**
 * Joins two paths together, placing a `/` between them. This function with
 * malloc enough memory to store the new path.
 *
 * @param parent A null-terminated string which holds the parent path.
 * @param child A null-temrinated string which holds the child path.
 * @returns A newly-allocated, null-terminated string to the joined path.
 */
char *join_paths(const char *parent, const char *child);

extern size_t ndirs;
extern char **dirs;

/**
 * Adds a directory to the list of expanded directories.
 * @param path The relative path to the expanded directory.
 */
void expand_dir(const char *path);

/**
 * Removes a directry from the list of expanded directories.
 * @param path The relative path to the directory to collapse.
 */
void collapse_dir(const char *path);

/**
 * Collapses all directories which are currently expanded.
 */
void collapse_all_dirs();

/**
 * Checks if a path leads to an expanded directory.
 * @param path The path to check.
 * @returns the index of the expanded directory, ndirs if it isn't expanded.
 */
size_t get_dir_index(const char *path);

extern size_t nentries;
extern char **entries;
extern uint8_t hide_implicit;
extern uint8_t hide_dot;

/**
 * Filter function for use with `scandir()`.
 * @param dirent The directory entry to check.
 * @returns 1 if the entry should be included, 0 otherwise.
 */
int filter_entry(const struct dirent *dirent);

/**
 * Sort functin for use with `scandir()`.
 * @param a The first directory entry to compare.
 * @param b The second directory entry to compare.
 * @returns How `a` compares to `b`, e.g. -1 if `a` should come first.
 */
int sort_entries(const struct dirent **a, const struct dirent **b);

/**
 * Adds a path to the list of entries.
 * @param path The path to add to the list of entries.
 */
void add_path_entry(char *path);

/**
 * Adds entries from a path to the list of entries.
 * @param path The path to the directory to add entries from.
 */
void add_dir_entries(const char *path);

/**
 * Removes all entires from the list of entries.
 */
void clear_entries();

/**
 * Updates the current list of entries.
 */
void update_entries();

#endif // FILI_FS_H
