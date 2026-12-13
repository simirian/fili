Fili is an extremely simple terminal file manager which is designed to work with
vi-like keybindings and integrate well with other tools. Or at least, that's the
dream.

# Keybinds

- [x] `q` quits without printing
- [x] `Q` quits with exit code 1 and doesn't print
- [x] `o` quits and prints current selection

## Navigation

- [x] `j` selects the next entry
- [x] `k` selects the previous entry
- [ ] `h` collapses a directory
- [ ] `l` expands a directory
- [x] `-` moves up a directory
- [x] `_` moves to the origin (where `fili` was invoked)
- [x] `\n` moves into the selected directory
- [ ] `m` shows marked files instead of the current directory
- [ ] `M` shows the trash can

## Appearance

- [x] `v` toggles visibility of hidden files
- [x] `V` toggles visibility of `.` and `..`
- [ ] `i` changes the stat mode between none, status line, and columns
- [ ] `f` toggles the file type indicator like `ls -F`

## Editing Files

- [ ] `c` creates a new file
- [ ] `r` renames selected file
- [ ] `d` trashes selected file or deletes a trashed file
- [ ] `y` yanks or un-yanks a file
- [ ] `p` pastes yanked files
