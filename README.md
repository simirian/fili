Fili is an extremely simple terminal file manager which is designed to work with
vi-like keybindings and integrate well with other tools. Or at least, that's the
dream.

# Keybinds

- [x] `q` quits without printing
- [x] `Q` quits with exit code 1 and doesn't print
- [x] `o` quits and prints current selection
    - [ ] should probably print the current selection relative to the origin

## Navigation

- [x] `j` selects the next entry
    - [ ] scroll down
- [x] `k` selects the previous entry
    - [ ] scroll up
- [x] `l` expands a directory
- [ ] `L` recursively expand all directories
- [x] `h` collapses a directory
    - [ ] close parent when closing a non-directory or closed directory child
- [ ] `H` collapses all directories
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
