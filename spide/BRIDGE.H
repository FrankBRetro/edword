/* Between the EdWord of the folder above and this program's windows. Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#ifndef BRIDGE_H
#define BRIDGE_H
#include <gem.h>
#include <portdefs.h>
#ifndef PORT_H
typedef struct { void *code; long parm; } USERBLK;
#endif
#include "../gemui.h"
#include "../edrsc.h"

/* GEM.C: the commands and documents */
int  engine_start(void);                        /* 0: it cannot work here */
void engine_end(void);
void engine_open(const char *path);
long engine_idle(int busy);                     /* what is done in between; how long until the next time */
void engine_input(void);                        /* a key or a click has come */
int  engine_message(short *msg);                /* files dropped, fonts chosen: 1 if it was that */
const char *engine_label(int cmd);              /* a document in the menu, a user dictionary */
int  engine_flag(int cmd);                      /* 1: ticked, 2: can be chosen */
void engine_bookmark(DOC *d, int n, int set);
void ew_update_menu(DOC *d);

/* GEMWIN.C */
int  view_above(DOC *d);
void view_draw(DOC *d, GRECT *clip);
void look_again(void);                          /* LOOK.C: the colours are to be asked for again */

/* GEMREND.C */
void sample_text(int font, int size, int attr, int x, int y, int h, const short *corners);    /* for the Fonts window, in a rectangle that is h high */

/* MAIN.C and BRIDGE.C */
int  ew_open_window(DOC *d);
void ew_close_window(DOC *d);
void ew_iconify(DOC *d, short *rect);
void ew_uniconify(DOC *d, short *rect);
void ew_tile(int how);
void ui_sync(DOC *d);                           /* the tool bar, the lists and the status line show what the document is */
void ui_menu(int cmd, int on, int tick);
int  ui_window(int win);                        /* is it one of this program's other windows? */
int  answering(struct FORM *f);                 /* is it open already? Then it comes to the front */
int  answer_of(struct FORM *f, DOC *d);         /* waits for a dialog, about a document or NULL, while everything else goes on: 0 is Cancel */
void main_lists(struct FORM *f);                 /* the fonts, for a new window */
void command(int cmd);                          /* do_cmd(), and everything shows it */

/* DRAWING.C, and GEMOBJ.C for it */
typedef struct
{
    int tool, picked, fill, width, color;
} DRAWSTATE;
int  drawing_show(const char *name);            /* the window's number */
void drawing_ready(void);                       /* it can be drawn now */
void drawing_hide(void);
void drawing_gone(void);
void drawing_draw(GRECT *clip);
void drawing_click(int x, int y, int clicks);
int  drawing_key(int ks, int key);
void drawing_state(DRAWSTATE *s);
void drawing_tool(int tool);
void drawing_arrange(int remove);
void drawing_style(int what, int value);        /* 0 fill, 1 line, 2 colour */
#endif
