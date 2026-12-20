#ifndef FILI_RENDER_H
#define FILI_RENDER_H

#include <stddef.h>
#include <stdint.h>

extern size_t selection;
extern uint16_t visible_start;

/**
 * Creates the string which will be used to represent an entry.
 * @param entry The entry to be represented by the string.
 */
char *create_entry_str(const char *entry);

/**
 * Fully re-renders the fili window. This should only be used when one of the
 * other ui-updating functions (e.g. `fili_select_next()`) will not work.
 */
void full_render();

/**
 * Selects the next entry in entry list. This will scroll if possible.
 */
void select_next();

/**
 * Selectes the previous entry. This will scroll if possible.
 */
void select_previous();

#endif // FILI_RENDER_H
