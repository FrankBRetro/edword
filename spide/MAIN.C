/* EdWord for SpriNTtoMac: the menu, the tool bars and lists of a document's window. Copyright (c) 2026 Francis C Bullen.
 * SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "FORMS.H"
#include <easy.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BRIDGE.H"
#include "MENU.H"

extern char *_argv[];                           /* from the start-up code */
void bridge_start(void);

#define ROUTINE(name, cmd) void m_##name(FORM *f, CONTROL *c) { (void)f; (void)c; command(cmd); }
COMMANDS(ROUTINE)

#define ENTRY(name, cmd) { cmd, &menu_m_##name },
static const struct
{
    short cmd;
    MENUITEM *item;
} entry[] = { COMMANDS(ENTRY) { 0, NULL } };

static MENUITEM *entry_of(int cmd)
{
    static MENUITEM *of[NCMD];
    int i;
    if (!of[C_NEW])
    {
        for (i = 0; entry[i].cmd; i++)
        {
            of[entry[i].cmd] = entry[i].item;
        }
    }
    return cmd > 0 && cmd < NCMD ? of[cmd] : NULL;
}

void ui_menu(int cmd, int on, int tick)
{
    MENUITEM *m = entry_of(cmd);
    if (m)
    {
        menu_enable(m, on);
        menu_check(m, tick);
    }
}

/* the entries whose texts change: open documents and the user's dictionaries */
static void sync_labels(void)
{
    static char was[NCMD + 1][30];
    int i, k;
    for (k = 0; k < 13; k++)
    {
        int cmd = k < 9 ? C_WIN0 + k : C_UD0 + k - 9;
        const char *s = engine_label(cmd);
        MENUITEM *m = entry_of(cmd);
        s = *s ? s : "-";
        if (!m || !strcmp(s, was[cmd]))
        {
            continue;
        }
        strcpy(was[cmd], s);
        i = !strcmp(s, "-") || (k >= 9 && !(engine_flag(cmd) & 2));
        menu_label(m, i ? "" : s);              /* "": it is left out */
        ui_menu(cmd, engine_flag(cmd) & 2, engine_flag(cmd) & 1);
    }
}

/* ---- the lists above a page ---- */

static void fill_fonts(CONTROL *c)
{
    char *b = malloc(nfonts * 36 + 1), *o = b;
    int i;
    if (!b)
    {
        return;
    }
    *b = 0;
    for (i = 0; i < nfonts; i++)
    {
        o += sprintf(o, "%s%s", i ? "\n" : "", fonts[i].name);
    }
    ctl_set_text(c, b);
    free(b);
}

void main_lists(FORM *f)
{
    fill_fonts(form_control(f, "font"));
}

static void choose(CONTROL *c, int v)
{
    if (ctl_value(c) != v)
    {
        ctl_set(c, v);
    }
}

static void press(CONTROL *c, int button, int on)
{
    if (toolbar_down(c, button) != (on != 0))
    {
        toolbar_press(c, button, on != 0);
    }
}

/* everything in the window that tells what the document is, if it is not right already */
void ui_sync(DOC *d)
{
    FORM *f;
    CONTROL *c;
    PARA *p;
    char b[8];
    int i, n;
    sync_labels();
    for (f = form_next(NULL); f && f->data != d; f = form_next(f))
    {
    }
    if (!d || !f || !d->used || f->iconified || !f->win || !d->nlines)
    {
        return;
    }
    c = form_control(f, "info");
    if (strcmp(ctl_text(c), d->info + (*d->info == ' ')))
    {
        ctl_set_text(c, d->info + (*d->info == ' '));
    }
    p = doc_para_at(d, d->cursor);
    choose(form_control(f, "style"), p->toc <= 3 ? p->toc : 0);
    choose(form_control(f, "font"), d->ins.font);
    c = form_control(f, "size");
    for (i = 0; i < NSIZES && sizes[i] != d->ins.size; i++)
    {
    }
    if (i == NSIZES && c->tag != d->ins.size)   /* one that is not in the list gets a line, too */
    {
        char line[60];
        sprintf(b, "%d", d->ins.size);
        sprintf(line, "8\n9\n10\n12\n14\n18\n24\n36\n%s\nOther...", b);
        ctl_set_text(c, line);
        c->tag = d->ins.size;
    }
    choose(c, i);
    c = form_control(f, "zoom");
    for (i = 0; i < NZOOM && zooms[i] != d->zoom; i++)
    {
    }
    choose(c, d->fitw == FIT_WIDTH ? NZOOM : d->fitw == FIT_PAGE ? NZOOM + 1 : i < NZOOM ? i : -1);
    c = form_control(f, "looks");
    press(c, 0, d->ins.attr & A_BOLD);
    press(c, 1, d->ins.attr & A_ITALIC);
    press(c, 2, d->ins.attr & A_UNDER);
    for (n = 0; n < 4; n++)
    {
        press(c, 4 + n, p->just == n);
    }
    press(c, 9, p->list == LIST_BULLET);
    press(c, 10, p->list == LIST_NUMBER);
    press(form_control(f, "bar"), 4, d->view == VIEW_PREVIEW);
    c = form_control(f, "more");
    press(c, 6, d->view == VIEW_SPLIT);
    press(c, 7, d->split2);
    press(c, 8, pref_rulers);
    press(c, 9, pref_guides);
}

/* after a command that a button gave: one that was pressed and has changed nothing comes up again */
static void bar_command(FORM *f, int cmd)
{
    if (cmd)
    {
        command(cmd);
    }
    if (f->win && f->data)
    {
        ui_sync(f->data);
    }
}

void on_bar(FORM *f, CONTROL *c)
{
    static const short cmd[] = { C_NEW, C_OPEN, C_SAVE, C_PRINT, C_PREVIEW, C_PDF, 0, C_UNDO, C_REDO, 0, C_CUT, C_COPY, C_PASTE, 0 };
    bar_command(f, cmd[ctl_value(c)]);
}

void on_more(FORM *f, CONTROL *c)
{
    static const short cmd[] = { C_FIND, C_SPELL, 0, C_TBLINS, C_PGBRK, 0, C_SPLIT, C_SPLITWIN, C_RULERS, C_GUIDES };
    bar_command(f, cmd[ctl_value(c)]);
}

void on_looks(FORM *f, CONTROL *c)
{
    static const short cmd[] = { C_BOLD, C_ITALIC, C_UNDER, 0, C_JLEFT, C_JCENTRE, C_JRIGHT, C_JFULL, 0, C_BULLETS, C_NUMBERS };
    bar_command(f, cmd[ctl_value(c)]);
}

void on_style(FORM *f, CONTROL *c)
{
    static const short cmd[] = { C_BODY, C_HEAD1, C_HEAD2, C_HEAD3 };
    bar_command(f, cmd[ctl_value(c)]);
}

void on_font(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    engine_input();
    apply_style(d, AP_FONT, (int)ctl_value(c));
    ui_sync(d);
}

void on_size(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    char b[20];
    int n = atoi(ctl_line(c, b, sizeof b));
    if (n)
    {
        engine_input();
        apply_style(d, AP_SIZE, n);
        ui_sync(d);
    }
    else
    {
        bar_command(f, C_SIZEOTHER);
    }
}

void on_zoom(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    int v = (int)ctl_value(c);
    engine_input();
    if (v < NZOOM)
    {
        set_zoom(d, zooms[v]);
    }
    else
    {
        set_fit_width(d, v == NZOOM ? FIT_WIDTH : FIT_PAGE);
    }
    ui_sync(d);
}

void app_start(void)
{
    int i;
    if (!engine_start())
    {
        app_quit();
        return;
    }
    bridge_start();
    for (i = 1; _argv[i]; i++)
    {
        engine_open(_argv[i]);
    }
    if (!top_doc())
    {
        do_cmd(C_NEW);
    }
    if (top_doc())
    {
        ew_update_menu(top_doc());
    }
}
