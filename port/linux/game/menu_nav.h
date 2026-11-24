/* Keyboard navigation for a settings list with tabs and groups. */

#ifndef MENU_NAV_H
#define MENU_NAV_H

/* No row or tab was selected. */
#define MENU_NAV_NONE (-1)
/* The Tab key. */
#define MENU_NAV_KEY_TAB 1
/* The Page Up key. */
#define MENU_NAV_KEY_PAGE_UP 2
/* The Page Down key. */
#define MENU_NAV_KEY_PAGE_DOWN 3
/* The first digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_1 4
/* The second digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_2 (MENU_NAV_KEY_DIGIT_1 + 1)
/* The third digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_3 (MENU_NAV_KEY_DIGIT_1 + 2)
/* The fourth digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_4 (MENU_NAV_KEY_DIGIT_1 + 3)
/* The fifth digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_5 (MENU_NAV_KEY_DIGIT_1 + 4)
/* The sixth digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_6 (MENU_NAV_KEY_DIGIT_1 + 5)
/* The seventh digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_7 (MENU_NAV_KEY_DIGIT_1 + 6)
/* The eighth digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_8 (MENU_NAV_KEY_DIGIT_1 + 7)
/* The last ordinary digit shortcut key. */
#define MENU_NAV_KEY_DIGIT_9 (MENU_NAV_KEY_DIGIT_1 + 8)
/* A key with no tab-navigation meaning. */
#define MENU_NAV_KEY_OTHER 20
/* The Control modifier bit. */
#define MENU_NAV_CTRL 1
/* The Shift modifier bit. */
#define MENU_NAV_SHIFT 2
/* The Alt modifier bit. */
#define MENU_NAV_ALT 4

/* A row that keyboard focus may take. */
#define MENU_NAV_ROW 1
/* A visible group heading that keyboard focus skips. */
#define MENU_NAV_HEADING 2
/* A row that is neither shown nor focusable. */
#define MENU_NAV_HIDDEN 3

struct menu_nav_row { int kind; int group; char const *id; };
struct menu_nav_memory { int known; int tab; char id[48]; int index; };

int menu_nav_tab_key(int key, int modifiers, int tab, int count);
int menu_nav_first(struct menu_nav_row const *rows, int count);
int menu_nav_last(struct menu_nav_row const *rows, int count);
int menu_nav_step(struct menu_nav_row const *rows, int count, int from, int direction, int wrap);
int menu_nav_page(struct menu_nav_row const *rows, int count, int from, int direction, int page);
int menu_nav_group(struct menu_nav_row const *rows, int count, int from, int direction, int wrap);
void menu_nav_remember(struct menu_nav_memory *memory, int tab, char const *id, int index);
void menu_nav_forget(struct menu_nav_memory *memory);
int menu_nav_restore(struct menu_nav_memory const *memory, struct menu_nav_row const *rows, int count);
int menu_nav_unreachable(struct menu_nav_row const *rows, int count, int page, int *out, int most);

#endif
