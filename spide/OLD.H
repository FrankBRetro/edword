/* For the files that take in a source of the GEM EdWord in the folder above. Its page view, commands, keyboard, clipboard, printing and script commands
 * stay as they are. What it asks of windows, menus and dialogs goes to this program's own: see BRIDGE.C.
 * Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#ifndef OLD_H
#define OLD_H
#include <port.h>
#include <portform.h>

#undef wind_get
#define wind_get ew_wind_get
#undef wind_set
#define wind_set ew_wind_set
#undef wind_set_str
#define wind_set_str ew_wind_name
short ew_wind_get(int win, int what, short *a, short *b, short *c, short *d);
short ew_wind_set(int win, int what, int a, int b, int c, int d);
short ew_wind_name(int win, int what, const char *name);

#undef menu_icheck
#define menu_icheck ew_menu_icheck
#undef menu_ienable
#define menu_ienable ew_menu_ienable
short ew_menu_icheck(void *tree, int item, int on);
short ew_menu_ienable(void *tree, int item, int on);
#undef menu_bar
#define menu_bar(tree, on) ((void)0)
#undef menu_tnormal
#define menu_tnormal(tree, title, on) ((void)0)
#undef menu_register
#define menu_register(id, name) ((void)0)
typedef struct { char *unshift, *shift, *caps; } _KEYTAB;
#define Keytbl(a, b, c) ((_KEYTAB *)(Keytbl)())
typedef struct { OBJECT *mn_tree; short mn_menu, mn_item, mn_scroll, mn_keystate; } MENU;
short menu_popup(MENU *a, short x, short y, MENU *b);
#define objc_change(t, o, d, x, y, w, h, s, r) ((void)0)       /* only in what is not linked: popup menus are BRIDGE.C's */
short graf_slidebox(void *tree, int parent, int object, int upright);
short graf_watchbox(void *tree, int object, int in, int out);

#define FA_DIR 0x10
#ifndef APP_ERROR
#define APP_ERROR 1
#endif
#endif
