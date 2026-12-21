/* Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see LICENSE) */
/*
 * gemtwin.c - tool windows that hold a dialog: Find and Replace,
 *             Spelling, Thesaurus; and the suggestions popup of
 *             spelling as you type
 *
 * Each window holds an ordinary object tree from the resource file,
 * drawn through the window's rectangle list. Edit fields are edited with
 * objc_edit(); Tab moves between them. The documents stay usable while
 * the windows are open: they act on the document used last.
 */
#include <gem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gemui.h"
#include "edrsc.h"

#define TWKIND (NAME | CLOSER | MOVER)

typedef struct {
    int    open, curs;
    short  wh, ed, idx, def;            /* window, edit field with the cursor */
    DLG   *gp;                          /* allocated when first opened, then kept */
    char   name[48];
    void (*act)(short item, int clicks);
    int  (*build)(void);
    void (*changed)(short item);        /* a radio button or check box changed */
    void (*topped)(void);               /* the window came to the top          */
    void (*closed)(void);               /* it is closing (Esc, closer, Close)  */
} TWIN;

static int tw_top(TWIN *t)
{
    short h, d1, d2, d3;
    wind_get(0, WF_TOP, &h, &d1, &d2, &d3);
    return t->open && h == t->wh;
}

static void tw_place(TWIN *t)
{
    GRECT w;
    wind_get(t->wh, WF_WORKXYWH, &w.g_x, &w.g_y, &w.g_w, &w.g_h);
    t->gp->o[0].ob_x = w.g_x;
    t->gp->o[0].ob_y = w.g_y;
}

static void tw_cursor(TWIN *t, int on)
{
    if (t->ed < 0 || !tw_top(t) || on == t->curs) return;
    wind_update(BEG_UPDATE);
    graf_mouse(M_OFF, NULL);
    if (on) objc_edit(t->gp->o, t->ed, 0, &t->idx, ED_INIT);
    else objc_edit(t->gp->o, t->ed, 0, &t->idx, ED_END);
    graf_mouse(M_ON, NULL);
    wind_update(END_UPDATE);
    t->curs = on;
}

static void tw_draw(TWIN *t, GRECT *area)
{
    GRECT r, a = *area;
    wind_update(BEG_UPDATE);
    graf_mouse(M_OFF, NULL);
    wind_get(t->wh, WF_FIRSTXYWH, &r.g_x, &r.g_y, &r.g_w, &r.g_h);
    while (r.g_w && r.g_h) {
        short x1 = r.g_x > a.g_x ? r.g_x : a.g_x, y1 = r.g_y > a.g_y ? r.g_y : a.g_y;
        short x2 = (r.g_x + r.g_w < a.g_x + a.g_w) ? r.g_x + r.g_w : a.g_x + a.g_w;
        short y2 = (r.g_y + r.g_h < a.g_y + a.g_h) ? r.g_y + r.g_h : a.g_y + a.g_h;
        if (x2 > x1 && y2 > y1) objc_draw(t->gp->o, 0, 8, x1, y1, x2 - x1, y2 - y1);
        wind_get(t->wh, WF_NEXTXYWH, &r.g_x, &r.g_y, &r.g_w, &r.g_h);
    }
    graf_mouse(M_ON, NULL);
    wind_update(END_UPDATE);
    t->curs = 0;                     /* drawing the field removed the cursor */
    tw_cursor(t, 1);
}

static void tw_redraw(TWIN *t)
{
    GRECT w;
    if (!t->open) return;
    wind_get(t->wh, WF_WORKXYWH, &w.g_x, &w.g_y, &w.g_w, &w.g_h);
    tw_draw(t, &w);
}

static void tw_close(TWIN *t)
{
    if (!t->open) return;
    if (t->closed) t->closed();
    winpos_save(t->name, t->wh);
    wind_close(t->wh);
    wind_delete(t->wh);
    t->open = 0;
    t->wh = -1;
}

/* open the window (or bring it to the top); at_bottom: under the
 * documents' text, else at the right */
static int tw_open(TWIN *t, int title, int at_bottom)
{
    short x, y, w, h;
    if (t->open) { wind_set(t->wh, WF_TOP, 0, 0, 0, 0); return 1; }
    if (!t->build()) return 0;
    tw_place(t);
    wind_calc(WC_BORDER, TWKIND, 0, 0, t->gp->w, t->gp->h, &x, &y, &w, &h);
    /* at the mouse pointer, where the user is working (on a big screen
     * the desk's edges can be a long way from the document); kept on
     * the desk */
    {
        short mx, my, mb, ks;
        graf_mkstate(&mx, &my, &mb, &ks);
        x = (short)(mx - w / 2);
        y = (short)(my + 16);
        if (y + h > desk.g_y + desk.g_h) y = (short)(my - h - 16);   /* above it, if there's no room below */
    }
    (void)at_bottom;
    sprintf(t->name, " %s ", L(title));
    winpos_clamp(&x, &y, w, h);
    t->wh = wind_create(TWKIND, x, y, w, h);
    if (t->wh < 0) { alert(1, 3, AL_NO_WINDOWS, AB_OK); return 0; }
    wind_set_str(t->wh, WF_NAME, t->name);
    t->open = 1;
    t->curs = 0;
    t->ed = t->gp->edit1;
    t->idx = 0;
    wind_open(t->wh, x, y, w, h);
    tw_place(t);
    return 1;
}

static void tw_msg(TWIN *t, short *msg)
{
    GRECT r;
    switch (msg[0]) {
    case WM_REDRAW:
        r.g_x = msg[4]; r.g_y = msg[5]; r.g_w = msg[6]; r.g_h = msg[7];
        tw_draw(t, &r);
        break;
    case WM_TOPPED:
        wind_set(t->wh, WF_TOP, 0, 0, 0, 0);
        if (t->topped) t->topped();
        tw_cursor(t, 1);
        break;
    case WM_CLOSED:
        tw_close(t);
        break;
    case WM_MOVED:
        wind_set(t->wh, WF_CURRXYWH, msg[4], msg[5], msg[6], msg[7]);
        tw_place(t);
        break;
    case WM_BOTTOMED:
        wind_set(t->wh, WF_BOTTOM, 0, 0, 0, 0);
        break;
    }
}

static short item_of(TWIN *t, short obj)
{
    short i;
    for (i = 0; i < t->gp->nit; i++) if (t->gp->it[i].obj == obj) return i;
    return -1;
}

static void tw_click(TWIN *t, short mx, short my, short clicks)
{
    short o, mb, ks, x, y;
    OBJECT *tr = t->gp->o;
    if (!t->open) return;
    /* a window behind: to the front, and the click counts too */
    if (!tw_top(t)) { wind_set(t->wh, WF_TOP, 0, 0, 0, 0); if (t->topped) t->topped(); tw_cursor(t, 1); }
    o = objc_find(tr, 0, 8, mx, my);
    if (o <= 0 || (tr[o].ob_state & OS_DISABLED)) return;
    if (tr[o].ob_flags & OF_EDITABLE) {
        if (o != t->ed) { tw_cursor(t, 0); t->ed = o; tw_cursor(t, 1); }
        return;
    }
    if (!(tr[o].ob_flags & OF_SELECTABLE)) return;
    if (!(tr[o].ob_flags & OF_EXIT)) {
        /* check boxes and radio buttons */
        wind_update(BEG_UPDATE);
        if (tr[o].ob_flags & OF_RBUTTON) {
            short p = o, k;
            while (tr[p].ob_next >= 0 && tr[tr[p].ob_next].ob_tail != p) p = tr[p].ob_next;
            p = tr[p].ob_next;      /* the parent */
            /* (only the selected bit changes: the rest of the state is
             * the look, MagiC's round button and its shortcut letter) */
            for (k = tr[p].ob_head; k != p && k >= 0; k = tr[k].ob_next)
                if (k != o && (tr[k].ob_state & OS_SELECTED))
                    objc_change(tr, k, 0, desk.g_x, desk.g_y, desk.g_w, desk.g_h, tr[k].ob_state & ~OS_SELECTED, 1);
            objc_change(tr, o, 0, desk.g_x, desk.g_y, desk.g_w, desk.g_h, tr[o].ob_state | OS_SELECTED, 1);
        } else
            objc_change(tr, o, 0, desk.g_x, desk.g_y, desk.g_w, desk.g_h, tr[o].ob_state ^ OS_SELECTED, 1);
        do graf_mkstate(&x, &y, &mb, &ks); while (mb & 1);
        wind_update(END_UPDATE);
        if (t->changed) t->changed(item_of(t, o));
        return;
    }
    /* press feedback, act on release over the button */
    wind_update(BEG_UPDATE);
    objc_change(tr, o, 0, desk.g_x, desk.g_y, desk.g_w, desk.g_h, tr[o].ob_state | OS_SELECTED, 1);
    do graf_mkstate(&x, &y, &mb, &ks); while (mb & 1);
    objc_change(tr, o, 0, desk.g_x, desk.g_y, desk.g_w, desk.g_h, tr[o].ob_state & ~OS_SELECTED, 1);
    wind_update(END_UPDATE);
    if (objc_find(tr, 0, 8, x, y) == o) t->act(item_of(t, o), clicks);
}

static void tw_key(TWIN *t, short ks, short key)
{
    short scan = (key >> 8) & 0xff;
    (void)ks;
    edlog("tool window %d: key %04x, field %d (cursor %d, top %d)", t->wh, (unsigned short)key, t->ed, t->curs, tw_top(t));
    if (!t->open) return;
    if (scan == 0x1C || scan == 0x72) { t->act(t->def, 1); return; }    /* Return: default button */
    if (scan == 0x01) { tw_close(t); return; }                         /* Esc */
    if (t->ed < 0) return;
    if (scan == 0x0F || scan == 0x50 || scan == 0x48) {                 /* Tab, arrows: next field */
        short i, first = -1, next = -1, prev = -1, last = -1;
        for (i = 1; i < t->gp->n; i++)
            if (t->gp->o[i].ob_flags & OF_EDITABLE) {
                if (first < 0) first = i;
                if (i > t->ed && next < 0) next = i;
                if (i < t->ed) prev = i;
                last = i;
            }
        tw_cursor(t, 0);
        t->ed = scan == 0x48 ? (prev >= 0 ? prev : last) : (next >= 0 ? next : first);
        tw_cursor(t, 1);
        return;
    }
    tw_cursor(t, 1);
    {
        short np = t->idx;
        if (field_edit(t->gp->o, t->ed, key, &np)) {       /* the text edited here, the field drawn again */
            GRECT fr;
            tw_cursor(t, 0);
            objc_offset(t->gp->o, t->ed, &fr.g_x, &fr.g_y);
            fr.g_w = t->gp->o[t->ed].ob_width; fr.g_h = t->gp->o[t->ed].ob_height;
            tw_draw(t, &fr);                             /* (which puts the cursor at the end) */
            wind_update(BEG_UPDATE);
            graf_mouse(M_OFF, NULL);
            {
                int n;
                for (n = t->idx - np; n > 0; n--) objc_edit(t->gp->o, t->ed, 0x4B00, &t->idx, ED_CHAR);
            }
            graf_mouse(M_ON, NULL);
            wind_update(END_UPDATE);
            return;
        }
    }
    wind_update(BEG_UPDATE);
    graf_mouse(M_OFF, NULL);
    objc_edit(t->gp->o, t->ed, key, &t->idx, ED_CHAR);
    graf_mouse(M_ON, NULL);
    wind_update(END_UPDATE);
}

static void show_obj(TWIN *t, short item, int show)
{
    short o = t->gp->it[item].obj;
    if (show) t->gp->o[o].ob_flags &= ~OF_HIDETREE;
    else t->gp->o[o].ob_flags |= OF_HIDETREE;
}

static void set_disabled(TWIN *t, short item, int dis)
{
    short o = t->gp->it[item].obj, ul = t->gp->it[item].ul;
    unsigned short st = (unsigned short)t->gp->o[o].ob_state;
    if (dis) st |= OS_DISABLED; else st &= ~OS_DISABLED;
    /* MagiC draws the shortcut letter black in a grey label: none while
     * it's disabled */
    if ((st & 0x8000) && (st & OS_WHITEBAK))
        st = (unsigned short)((st & ~0x7F00) | ((dis || ul < 0 ? 0x7F : ul) << 8));
    t->gp->o[o].ob_state = (short)st;
}

static DOC *live_doc(DOC *d) { return d && d->used ? d : active_doc(); }

/* the window's dialog from the resource file: no frame, no title */
static int tw_tree(TWIN *t, int tree)
{
    if (!t->gp && (t->gp = (DLG *)calloc(1, sizeof(DLG))) == NULL) { alert(1, 3, AL_NO_MEMORY, AB_OK); return 0; }
    if (!dlg_load(t->gp, tree)) return 0;
    t->gp->framed = 0;
    return 1;
}

/* ================================================================= */
/*  Find and replace                                                  */
/* ================================================================= */

static TWIN fw;
static char f_what[41], f_with[41], f_status[48];
static short f_ewhat, f_ewith, f_case, f_word, f_back, f_next, f_rep, f_all, f_close, f_stat;

static int f_flags(void)
{
    if (!fw.gp) return 0;
    return (dlg_on(fw.gp, f_case) ? FIND_CASE : 0) | (dlg_on(fw.gp, f_word) ? FIND_WORD : 0) |
           (dlg_on(fw.gp, f_back) ? FIND_BACK : 0);
}

static int f_build(void)
{
    DLG *g;
    if (!tw_tree(&fw, RT_FIND)) return 0;
    g = fw.gp;
    f_ewhat = WFD_WHAT; f_ewith = WFD_WITH; f_case = WFD_CASE; f_word = WFD_WORD; f_back = WFD_BACK;
    f_stat = WFD_STATUS; f_next = WFD_NEXT; f_rep = WFD_REP; f_all = WFD_ALL; f_close = WFD_CLOSE;
    dlg_edtext(g, f_ewhat, f_what);
    dlg_edtext(g, f_ewith, f_with);
    f_status[0] = 0;
    dlg_str(g, f_stat, f_status);
    dlg_tree_end(g);
    fw.def = f_next;
    return 1;
}

static void f_say(int text, long n)
{
    sprintf(f_status, L(text), n);
    tw_redraw(&fw);
}

static int f_dir = -1;          /* Find Next / Previous: forward 0, back 1; -1 as the window says */

/* find from the caret (or after the selection); wraps once */
static int f_find(DOC *d)
{
    long from, e, s, a, b;
    int flags = f_flags();
    if (f_dir >= 0) flags = (flags & ~FIND_BACK) | (f_dir ? FIND_BACK : 0);
    if (!f_what[0]) return 0;
    if (doc_sel(d, &a, &b)) from = flags & FIND_BACK ? a : b;
    else from = d->cursor;
    s = find_next(d, from, f_what, flags, &e);
    if (s < 0) s = find_next(d, flags & FIND_BACK ? d->len : 0, f_what, flags, &e);
    if (s < 0) { f_say(S_NOT_FOUND, 0); return 0; }
    select_range(d, s, e);
    f_say(S_BLANK, 0);
    return 1;
}

static void f_act(short it, int clicks)
{
    DOC *d = live_doc(NULL);
    long a, b, e;
    (void)clicks;
    if (it == f_close) { tw_close(&fw); return; }
    if (!d) return;
    if (d->view != VIEW_DOC && d->cv.dirty) apply_codes(d);
    if (it == f_next) f_find(d);
    else if (it == f_rep) {
        int flags = f_flags() & ~FIND_BACK;
        if (doc_sel(d, &a, &b) && find_next(d, a, f_what, flags, &e) == a && e == b) {
            doc_replace(d, a, b, f_with);
            d->cursor = a + (long)strlen(f_with);
            d->anchor = -1;
            after_edit(d, a);
        }
        f_find(d);
    } else if (it == f_all) {
        int n;
        if (!f_what[0]) return;
        busy_ptr(1);
        n = find_replace_all(d, f_what, f_with, f_flags(), 0);
        busy_ptr(0);
        if (n) doc_changed(d);
        f_say(S_N_REPLACED, n);
    }
}

void find_open(DOC *d)
{
    long a, b, k;
    fw.act = f_act;
    fw.build = f_build;
    if (!fw.open && doc_sel(d, &a, &b) && b - a < 40) {
        for (k = a; k < b && !ISEND(d->text[k].ch); k++) f_what[k - a] = (char)d->text[k].ch;
        f_what[k - a] = 0;
    }
    tw_open(&fw, S_FIND_TITLE, 1);
    (void)f_ewhat; (void)f_ewith; (void)f_stat;
}

/* Find Next (F3, Control-G) and Previous (Shift-F3, Control-Shift-G):
 * the last text searched for, whether the window is open or not */
void find_again_dir(DOC *d, int back)
{
    if (!f_what[0]) { find_open(d); return; }
    if (!fw.gp || !fw.gp->nit) { fw.act = f_act; fw.build = f_build; if (!f_build()) return; }
    f_dir = back;
    f_find(d);
    f_dir = -1;
}

void find_again(DOC *d) { find_again_dir(d, 0); }

static int  f_owns(short wh) { return fw.open && wh == fw.wh; }
static void f_msg(short *m) { tw_msg(&fw, m); }
static void f_click(short x, short y, short c) { tw_click(&fw, x, y, c); }
static void f_key(short ks, short k) { tw_key(&fw, ks, k); }
static void f_close_tool(void) { tw_close(&fw); }
static void f_docgone(DOC *d) { (void)d; }
const TOOL find_tool = { f_owns, f_msg, f_click, f_key, f_close_tool, f_docgone };

/* ================================================================= */
/*  Spelling                                                          */
/* ================================================================= */

/* The spelling check runs in its own window. Before acting on a word it
 * checks the word is still where it was, in case the text was edited. */

static TWIN sw;
static struct {
    int    ns, wrapped, done;
    DOC   *d;
    long   s, e, from, start;
    char   word[WORDMAX], sug[6][WORDMAX], head[80], chg[WORDMAX];
    short  sb[6], ech, rep, ign, iga, add, stp, head_i;
} sp;

/* load the dictionaries when first needed */
int spell_ensure(int quiet)
{
    char path[300];
    if (!spell_main_loaded()) {
        int ok;
        sprintf(path, "%s%s", progdir, spell_dic_name(spell_lang));
        edlog("spelling: loading %s", path);
        busy_begin(L(S_LOADING_DIC));
        ok = spell_load_main(path);
        busy_end();
        if (!ok) {
            if (!quiet) alert(1, 3, AL_NO_DIC, AB_OK);
            if (!spell_nuser) return 0;
        }
    }
    if (spell_nuser == 0) {
        sprintf(path, "%sUSER.UDC", progdir);
        spell_user_load(path, 1);
        update_menu(top_doc());
    }
    return 1;
}

static int sp_build(void)
{
    DLG *g;
    int i;
    static const short sb[6] = { WSP_SUG0, WSP_SUG1, WSP_SUG2, WSP_SUG3, WSP_SUG4, WSP_SUG5 };
    if (!tw_tree(&sw, RT_SPELL)) return 0;
    g = sw.gp;
    sp.head_i = WSP_HEAD; sp.ech = WSP_CHG;
    dlg_str(g, sp.head_i, sp.head);
    dlg_edtext(g, sp.ech, sp.chg);
    for (i = 0; i < 6; i++) { sp.sb[i] = sb[i]; dlg_str(g, sp.sb[i], sp.sug[i]); }
    sp.rep = WSP_REP; sp.ign = WSP_IGN; sp.iga = WSP_IGA; sp.add = WSP_ADD; sp.stp = WSP_STOP;
    dlg_tree_end(g);
    sw.def = sp.rep;
    return 1;
}

void spell_close(void)
{
    tw_close(&sw);
    update_menu(top_doc());
    update_winmenu();
}

DOC *spell_doc(void) { return sw.open ? sp.d : NULL; }

/* the check is over: say so in the window, which stays open (no alert to
 * hold up the other windows) until Stop or its closer */
static void sp_done(void)
{
    int i;
    sp.done = 1;
    strcpy(sp.head, L(S_SPELL_DONE));
    sp.chg[0] = 0;
    sw.idx = 0;
    for (i = 0; i < 6; i++) { sp.sug[i][0] = 0; show_obj(&sw, sp.sb[i], 0); }
    set_disabled(&sw, sp.rep, 1);
    set_disabled(&sw, sp.ign, 1);
    set_disabled(&sw, sp.iga, 1);
    set_disabled(&sw, sp.add, 1);
    sw.def = sp.stp;
    tw_redraw(&sw);
}

/* show the next misspelt word, or finish: at the end of the document it
 * goes on from the start, without asking, up to where it began */
static void sp_find(void)
{
    DOC *d = sp.d;
    long s, e;
    int i;

    for (;;) {
        busy_ptr(1);
        s = spell_next(d, sp.from, &e, sp.word);
        busy_ptr(0);
        if (sp.wrapped && (s < 0 || s >= sp.start)) s = -1;
        else if (s < 0 && !sp.wrapped && sp.start > 0) {
            sp.wrapped = 1;
            sp.from = 0;
            continue;
        }
        break;
    }
    if (s < 0) { sp_done(); return; }
    sp.s = s;
    sp.e = e;
    select_range(d, s, e);
    busy_ptr(1);
    sp.ns = spell_suggest(sp.word, sp.sug, 6);
    busy_ptr(0);
    sprintf(sp.head, "%s  %.31s", L(S_NOT_IN_DIC), sp.word);
    strcpy(sp.chg, sp.ns > 0 ? sp.sug[0] : sp.word);
    for (i = 0; i < 6; i++) {
        if (i >= sp.ns) sp.sug[i][0] = 0;
        show_obj(&sw, sp.sb[i], i < sp.ns);
    }
    set_disabled(&sw, sp.add, spell_active < 0);
    sw.idx = (short)strlen(sp.chg);
    tw_redraw(&sw);
}

/* is the word still where we found it? */
static int sp_still_there(void)
{
    DOC *d = sp.d;
    long n = (long)strlen(sp.word), i;
    if (!d->used || sp.e > d->len || sp.e - sp.s != n) return 0;
    for (i = 0; i < n; i++) if (d->text[sp.s + i].ch != (unsigned char)sp.word[i]) return 0;
    return 1;
}

static void sp_act(short it, int clicks)
{
    DOC *d = sp.d;
    const char *with = NULL;
    int i;
    (void)clicks;
    if (it == sp.stp) { spell_close(); return; }
    if (sp.done) return;
    if (!sp_still_there()) {
        /* the text changed under us: look again from there */
        sp.from = sp.s <= d->len ? sp.s : d->len;
        sp_find();
        return;
    }
    for (i = 0; i < sp.ns; i++) if (it == sp.sb[i]) with = sp.sug[i];
    if (it == sp.rep) with = sp.chg;
    if (with) {
        if (strcmp(with, sp.word)) {
            long delta = (long)strlen(with) - (sp.e - sp.s);
            doc_replace(d, sp.s, sp.e, with);
            d->cursor = sp.s + (long)strlen(with);
            d->anchor = -1;
            after_edit(d, sp.s);
            if (sp.s < sp.start) sp.start += delta;
            sp.e += delta;
        }
    } else if (it == sp.iga) { spell_ignore(sp.word); refresh_text(d); }
    else if (it == sp.add) { spell_user_add(sp.word); update_menu(d); refresh_text(d); }
    else if (it != sp.ign) return;
    sp.from = sp.e;
    sp_find();
}

void spell_run(DOC *d)
{
    long a, b;
    if (!spell_ensure(0)) return;
    if (d->view != VIEW_DOC && d->cv.dirty) apply_codes(d);
    sw.act = sp_act;
    sw.build = sp_build;
    sp.head[0] = 0; sp.chg[0] = 0;
    if (!tw_open(&sw, S_SPELL_TITLE, 1)) return;
    sp.d = d;
    sp.wrapped = sp.done = 0;
    set_disabled(&sw, sp.rep, 0);
    set_disabled(&sw, sp.ign, 0);
    set_disabled(&sw, sp.iga, 0);
    sw.def = sp.rep;
    sp.start = sp.from = doc_sel(d, &a, &b) ? a : d->cursor;
    sp_find();
}

static int  s_owns(short wh) { return sw.open && wh == sw.wh; }
static void s_msg(short *m) { tw_msg(&sw, m); if (m[0] == WM_TOPPED) update_menu(sp.d); }
static void s_click(short x, short y, short c) { tw_click(&sw, x, y, c); }
static void s_key(short ks, short k) { tw_key(&sw, ks, k); }
static void s_close_tool(void) { tw_close(&sw); }
static void s_docgone(DOC *d) { if (sw.open && sp.d == d) spell_close(); }
const TOOL spell_tool = { s_owns, s_msg, s_click, s_key, s_close_tool, s_docgone };

/* ---- spelling as you type: the suggestions popup ------------------------ */

void live_popup(DOC *d, long a, long b, short mx, short my)
{
    char word[WORDMAX], sug[6][WORDMAX];
    const char *items[10];
    int n, i, k = 0, sel, ign, add;
    long j;
    if (b - a >= WORDMAX) return;
    for (j = a; j < b; j++) word[j - a] = (char)d->text[j].ch;
    word[b - a] = 0;
    busy_ptr(1);
    n = spell_suggest(word, sug, 6);
    busy_ptr(0);
    for (i = 0; i < n; i++) items[k++] = sug[i];
    if (!n) items[k++] = L(S_NO_SUGGESTIONS);
    items[k++] = "-";
    ign = k; items[k++] = L(S_IGNORE_ALL);
    add = k; items[k++] = L(S_ADD_TO_DIC);
    sel = popup(items, k, -1, mx, (short)(my + hchar));
    if (sel >= 0 && sel < n) {
        doc_replace(d, a, b, sug[sel]);
        d->cursor = a + (long)strlen(sug[sel]);
        d->anchor = -1;
        after_edit(d, a);
    } else if (sel == ign) { spell_ignore(word); refresh_text(d); }
    else if (sel == add) {
        if (spell_active < 0) spell_ensure(1);
        spell_user_add(word);
        refresh_text(d);
        update_menu(d);
    }
}

/* ================================================================= */
/*  Thesaurus                                                         */
/* ================================================================= */

#define TH_MEAN 6
#define TH_SYN  10
static TWIN tw;
static struct {
    DOC   *d;
    long   a, b;                       /* the word in the document */
    THSRES r;
    int    cur;
    char   word[WORDMAX], with[WORDMAX], mean[TH_MEAN][36], syn[TH_SYN][WORDMAX], msg[60];
    short  eword, look, mb[TH_MEAN], sb[TH_SYN], ewith, rep, cls, msg_i;
} th;

static int th_build(void)
{
    DLG *g;
    int i;
    static const short mb[TH_MEAN] = { WTH_M0, WTH_M1, WTH_M2, WTH_M3, WTH_M4, WTH_M5 };
    static const short sb[TH_SYN] = { WTH_S0, WTH_S1, WTH_S2, WTH_S3, WTH_S4, WTH_S5, WTH_S6, WTH_S7, WTH_S8, WTH_S9 };
    if (!tw_tree(&tw, RT_THES)) return 0;
    g = tw.gp;
    th.eword = WTH_WORD; th.look = WTH_LOOK; th.ewith = WTH_WITH; th.msg_i = WTH_MSG; th.rep = WTH_REP; th.cls = WTH_CLOSE;
    dlg_edtext(g, th.eword, th.word);
    dlg_edtext(g, th.ewith, th.with);
    dlg_str(g, th.msg_i, th.msg);
    for (i = 0; i < TH_MEAN; i++) { th.mb[i] = mb[i]; th.mean[i][0] = 0; dlg_str(g, mb[i], th.mean[i]); }
    for (i = 0; i < TH_SYN; i++) { th.sb[i] = sb[i]; th.syn[i][0] = 0; dlg_str(g, sb[i], th.syn[i]); }
    dlg_tree_end(g);
    tw.def = th.rep;
    return 1;
}

static const char *pos_name(char p)
{
    switch (p) {
    case 'n': return L(S_POS_N);
    case 'v': return L(S_POS_V);
    case 'a': return L(S_POS_A);
    case 'r': return L(S_POS_R);
    }
    return "";
}

/* show the synonyms of meaning m */
static void th_show_sense(int m)
{
    int i;
    th.cur = m;
    for (i = 0; i < TH_SYN; i++) {
        int on = m < th.r.nsense && i < th.r.nsyn[m];
        if (on) strcpy(th.syn[i], th.r.syn[m][i]); else th.syn[i][0] = 0;
        show_obj(&tw, th.sb[i], on);
    }
    for (i = 0; i < TH_MEAN; i++) {
        short o = tw.gp->it[th.mb[i]].obj;
        if (i == m) tw.gp->o[o].ob_state |= OS_CHECKED | OS_SELECTED; else tw.gp->o[o].ob_state &= ~(OS_CHECKED | OS_SELECTED);
    }
    if (m < th.r.nsense && th.r.nsyn[m] > 0) strcpy(th.with, th.r.syn[m][0]);
}

static void th_lookup(void)
{
    int i;
    char path[300];
    if (!thes_ready()) {
        sprintf(path, "%sEDWORD.THS", progdir);
        if (!thes_open(path)) { alert(1, 3, AL_NO_THS, AB_OK); return; }
    }
    busy_ptr(1);
    thes_lookup(th.word, &th.r);
    busy_ptr(0);
    for (i = 0; i < TH_MEAN; i++) {
        int on = i < th.r.nsense;
        if (on) sprintf(th.mean[i], "%s %.16s", pos_name(th.r.pos[i]), th.r.gloss[i]);
        else th.mean[i][0] = 0;
        show_obj(&tw, th.mb[i], on);
    }
    if (th.r.nsense) {
        if (strcmp(th.r.word, th.word)) sprintf(th.msg, L(S_TH_BASE), th.r.word);
        else th.msg[0] = 0;
    } else {
        sprintf(th.msg, L(S_TH_NONE), th.word);
        th.with[0] = 0;
    }
    th_show_sense(0);
    tw_redraw(&tw);
}

/* keep the word's capital letter */
static void match_case(const char *orig, char *rep)
{
    if (orig[0] && st_upper((unsigned char)orig[0]) == (unsigned char)orig[0] && st_isalpha((unsigned char)orig[0]))
        rep[0] = (char)st_upper((unsigned char)rep[0]);
}

static void th_act(short it, int clicks)
{
    DOC *d = th.d;
    int i;
    if (it == th.cls) { tw_close(&tw); return; }
    if (it == th.look) { th_lookup(); return; }
    for (i = 0; i < TH_MEAN; i++) if (it == th.mb[i]) { th_show_sense(i); tw_redraw(&tw); return; }
    for (i = 0; i < TH_SYN; i++)
        if (it == th.sb[i]) {
            if (clicks >= 2) {                  /* look up the synonym itself */
                strcpy(th.word, th.syn[i]);
                th_lookup();
                return;
            }
            strcpy(th.with, th.syn[i]);
            tw_redraw(&tw);
            return;
        }
    if (it == th.rep && d && d->used && th.with[0] && th.b > th.a && th.b <= d->len) {
        char orig[WORDMAX], w[WORDMAX];
        long k;
        for (k = th.a; k < th.b && k - th.a < WORDMAX - 1; k++) orig[k - th.a] = (char)d->text[k].ch;
        orig[k - th.a] = 0;
        strcpy(w, th.with);
        match_case(orig, w);
        doc_replace(d, th.a, th.b, w);
        d->cursor = th.a + (long)strlen(w);
        th.b = d->cursor;
        d->anchor = th.a;
        after_edit(d, th.a);
        tw_close(&tw);
    }
}

/* the thesaurus file is open, and its index in memory (about 30 KB), only
 * while its window is */
static void th_closed(void) { thes_close(); }

void thes_run(DOC *d)
{
    long a, b, pos;
    char w[WORDMAX];
    tw.act = th_act;
    tw.build = th_build;
    tw.closed = th_closed;
    if (d->view != VIEW_DOC && d->cv.dirty) apply_codes(d);
    pos = doc_sel(d, &a, &b) ? a : d->cursor;
    if (!word_at(d, pos, &a, &b, w, WORDMAX) && !(pos > 0 && word_at(d, pos - 1, &a, &b, w, WORDMAX))) {
        a = b = pos;
        w[0] = 0;
    }
    th.d = d; th.a = a; th.b = b;
    strcpy(th.word, w);
    th.with[0] = 0;
    th.msg[0] = 0;
    if (b > a) select_range(d, a, b);
    if (!tw_open(&tw, S_THES_TITLE, 0)) return;
    if (w[0]) th_lookup();
    else tw_redraw(&tw);
}

static int  t_owns(short wh) { return tw.open && wh == tw.wh; }
static void t_msg(short *m) { tw_msg(&tw, m); }
static void t_click(short x, short y, short c) { tw_click(&tw, x, y, c); }
static void t_key(short ks, short k) { tw_key(&tw, ks, k); }
static void t_close_tool(void) { tw_close(&tw); }
static void t_docgone(DOC *d) { if (tw.open && th.d == d) tw_close(&tw); }
const TOOL thes_tool = { t_owns, t_msg, t_click, t_key, t_close_tool, t_docgone };

/* for the demo script */
void find_set(const char *what, const char *with)
{
    strncpy(f_what, what, 40); f_what[40] = 0;
    strncpy(f_with, with, 40); f_with[40] = 0;
    tw_redraw(&fw);
}

/* ================================================================= */
/*  Import and Export                                                 */
/* ================================================================= */

/* Two windows that stay open while you work: pick the format and its
 * options, then Import... or Export... asks for the file. Export acts on
 * the document used last; its name is shown in the window. */

static void set_on(TWIN *t, short item, int on)
{
    short o = t->gp->it[item].obj;
    if (on) t->gp->o[o].ob_state |= OS_SELECTED; else t->gp->o[o].ob_state &= ~OS_SELECTED;
}

static void fit_status(char *out, int text, const char *name)
{
    char s[120];
    sprintf(s, L(text), name);
    s[46] = 0;
    strcpy(out, s);
}

/* ---- Import ------------------------------------------------------------- */

static TWIN iw;
static int ix_fmt = 0, ix_cs = CS_AUTO, ix_join = 0, ix_into = 0;   /* ix_fmt 0: automatic */
static short ix_f[6], ix_c[5], ix_j[2], ix_i[2], ix_go, ix_close, ix_stat;
static char ix_status[48];

static void ix_read(void)
{
    int i;
    for (i = 0; i < 6; i++) if (dlg_on(iw.gp, ix_f[i])) ix_fmt = i;
#ifdef EDLITE
    if (ix_fmt == 1 + FT_MD || ix_fmt == 1 + FT_PT) ix_fmt = 0;
#endif
    for (i = 0; i < 5; i++) if (dlg_on(iw.gp, ix_c[i])) ix_cs = i;
    ix_join = dlg_on(iw.gp, ix_j[1]);
    ix_into = dlg_on(iw.gp, ix_i[1]);
}

static void ix_enable(void)
{
    int i, text = ix_fmt == 0 || ix_fmt == 1 + FT_TEXT, chars = text || ix_fmt == 1 + FT_MD;
    for (i = 0; i < 5; i++) set_disabled(&iw, ix_c[i], !chars);
    for (i = 0; i < 2; i++) set_disabled(&iw, ix_j[i], !text);
    set_disabled(&iw, ix_i[1], !live_doc(NULL));
#ifdef EDLITE
    set_disabled(&iw, ix_f[1 + FT_MD], 1);      /* EdWord Lite: RTF, 1st Word Plus, text */
    set_disabled(&iw, ix_f[1 + FT_PT], 1);
#endif
}

static int ix_build(void)
{
    DLG *g;
    int i;
    if (!tw_tree(&iw, RT_IMPORT)) return 0;
    g = iw.gp;
    for (i = 0; i < 6; i++) { ix_f[i] = (short)(WIX_F0 + i); dlg_set(g, ix_f[i], ix_fmt == i); }
    for (i = 0; i < 5; i++) { ix_c[i] = (short)(WIX_C0 + i); dlg_set(g, ix_c[i], ix_cs == (i ? i : CS_AUTO)); }
    ix_j[0] = WIX_J0; ix_j[1] = WIX_J1;
    dlg_set(g, ix_j[0], !ix_join); dlg_set(g, ix_j[1], ix_join);
    ix_i[0] = WIX_I0; ix_i[1] = WIX_I1;
    dlg_set(g, ix_i[0], !ix_into); dlg_set(g, ix_i[1], ix_into);
    ix_stat = WIX_STATUS; ix_close = WIX_CLOSE; ix_go = WIX_GO;
    ix_status[0] = 0;
    dlg_str(g, ix_stat, ix_status);
    dlg_tree_end(g);
    iw.def = ix_go;
    ix_enable();
    return 1;
}

static void ix_changed(short it)
{
    (void)it;
    ix_read();
    if (!live_doc(NULL)) { ix_into = 0; set_on(&iw, ix_i[0], 1); set_on(&iw, ix_i[1], 0); }
    ix_enable();
    tw_redraw(&iw);
}

static void ix_topped(void) { ix_changed(-1); }

static void ix_act(short it, int clicks)
{
    char path[256];
    const char *base;
    DOC *into;
    (void)clicks;
    if (it == ix_close) { tw_close(&iw); return; }
    if (it != ix_go) return;
    ix_read();
    into = ix_into ? live_doc(NULL) : NULL;
    if (!ask_file(L(S_FS_IMPORT), "*.*", NULL, path)) return;
    pump_redraws();
    base = strrchr(path, '\\');
    base = base ? base + 1 : path;
    if (read_into(path, ix_fmt ? ix_fmt - 1 : FT_AUTO, ix_cs, ix_join, into, 0))
        fit_status(ix_status, S_XF_READ, base);
    else fit_status(ix_status, S_XF_FAILED, "");
    if (iw.open) { ix_enable(); tw_redraw(&iw); }
}

void import_open(void)
{
    iw.act = ix_act;
    iw.build = ix_build;
    iw.changed = ix_changed;
    iw.topped = ix_topped;
    if (iw.open) { ix_changed(-1); tw_open(&iw, S_IMPORT, 0); return; }
    tw_open(&iw, S_IMPORT, 0);
}

static int  i_owns(short wh) { return iw.open && wh == iw.wh; }
static void i_msg(short *m) { tw_msg(&iw, m); }
static void i_click(short x, short y, short c) { tw_click(&iw, x, y, c); }
static void i_key(short ks, short k) { tw_key(&iw, ks, k); }
static void i_close_tool(void) { tw_close(&iw); }
static void i_docgone(DOC *d) { (void)d; if (iw.open) { ix_changed(-1); } }
const TOOL import_tool = { i_owns, i_msg, i_click, i_key, i_close_tool, i_docgone };

#ifndef EDLITE
/* ---- Export ------------------------------------------------------------- */

static TWIN ew;
static int ex_fmt = FT_RTF, ex_crlf = 1, ex_cs = CS_ATARI;
static short ex_f[6], ex_e[2], ex_c[4], ex_p[NPDFRES], ex_pt, ex_go, ex_close, ex_doc, ex_stat;
static char ex_docline[48], ex_status[48];

static void ex_read(void)
{
    int i;
    for (i = 0; i < 6; i++) if (dlg_on(ew.gp, ex_f[i])) ex_fmt = i;
    ex_crlf = dlg_on(ew.gp, ex_e[0]);
    for (i = 0; i < 4; i++) if (dlg_on(ew.gp, ex_c[i])) ex_cs = i + 1;
    for (i = 0; i < NPDFRES; i++) if (dlg_on(ew.gp, ex_p[i])) pdf_scale = i + 1;
    pdf_text = dlg_on(ew.gp, ex_pt);
}

static void ex_name(void)
{
    DOC *d = live_doc(NULL);
    if (d) { strncpy(ex_docline, d->base, 46); ex_docline[46] = 0; }
    else fit_status(ex_docline, S_XF_NODOC, "");
}

static void ex_enable(void)
{
    int i;
    DOC *d = live_doc(NULL);
    for (i = 0; i < 2; i++) set_disabled(&ew, ex_e[i], ex_fmt != FT_TEXT && ex_fmt != FT_MD);
    for (i = 0; i < 4; i++) set_disabled(&ew, ex_c[i], ex_fmt != FT_TEXT && ex_fmt != FT_MD);
#ifdef EDLITE
    if (ex_fmt == FT_PDF) { ex_fmt = FT_RTF; set_on(&ew, ex_f[FT_RTF], 1); set_on(&ew, ex_f[FT_PDF], 0); }
    set_disabled(&ew, ex_f[FT_PDF], 1);
    for (i = 0; i < NPDFRES; i++) set_disabled(&ew, ex_p[i], 1);
    set_disabled(&ew, ex_pt, 1);
#else
    for (i = 0; i < NPDFRES; i++) set_disabled(&ew, ex_p[i], ex_fmt != FT_PDF);
    set_disabled(&ew, ex_pt, ex_fmt != FT_PDF);
#endif
    set_disabled(&ew, ex_go, !d);
    if (ex_fmt == FT_TEXT && !ex_status[0]) strcpy(ex_status, L(S_XF_STYLES));
    else if (ex_fmt != FT_TEXT && !strcmp(ex_status, L(S_XF_STYLES))) ex_status[0] = 0;
    ex_name();
}

static int ex_build(void)
{
    DLG *g;
    int i;
    if (!tw_tree(&ew, RT_EXPORT)) return 0;
    g = ew.gp;
    for (i = 0; i < 6; i++) { ex_f[i] = (short)(WEX_F0 + i); dlg_set(g, ex_f[i], ex_fmt == i); }
    ex_e[0] = WEX_E0; ex_e[1] = WEX_E1;
    dlg_set(g, ex_e[0], ex_crlf); dlg_set(g, ex_e[1], !ex_crlf);
    for (i = 0; i < 4; i++) { ex_c[i] = (short)(WEX_C0 + i); dlg_set(g, ex_c[i], ex_cs == i + 1); }
    for (i = 0; i < NPDFRES; i++) { ex_p[i] = (short)(WEX_P0 + i); dlg_set(g, ex_p[i], pdf_scale == i + 1); }
    ex_pt = WEX_PT;
    dlg_set(g, ex_pt, pdf_text);
    ex_doc = WEX_DOC; ex_stat = WEX_STATUS; ex_close = WEX_CLOSE; ex_go = WEX_GO;
    ex_docline[0] = 0;
    dlg_str(g, ex_doc, ex_docline);
    ex_status[0] = 0;
    dlg_str(g, ex_stat, ex_status);
    dlg_tree_end(g);
    ew.def = ex_go;
    ex_enable();
    return 1;
}

static void ex_changed(short it)
{
    (void)it;
    ex_read();
    ex_enable();
    tw_redraw(&ew);
}

static void ex_topped(void) { ex_enable(); tw_redraw(&ew); }

static void ex_act(short it, int clicks)
{
    char name[40];
    DOC *d = live_doc(NULL);
    (void)clicks;
    if (it == ex_close) { tw_close(&ew); return; }
    if (it != ex_go) return;
    ex_read();
    if (!d) { ex_enable(); tw_redraw(&ew); return; }
    name[0] = 0;
    if (export_doc(d, ex_fmt, ex_crlf, ex_cs, name)) fit_status(ex_status, S_XF_DONE, name);
    else if (name[0]) fit_status(ex_status, S_XF_FAILED, "");
    else return;                           /* the file selector was cancelled */
    if (ew.open) { ex_enable(); tw_redraw(&ew); }
}

void export_open(void)
{
    ew.act = ex_act;
    ew.build = ex_build;
    ew.changed = ex_changed;
    ew.topped = ex_topped;
    if (ew.open) { ex_enable(); tw_redraw(&ew); }
    tw_open(&ew, S_EXPORT, 0);
}

static int  e_owns(short wh) { return ew.open && wh == ew.wh; }
static void e_msg(short *m) { tw_msg(&ew, m); }
static void e_click(short x, short y, short c) { tw_click(&ew, x, y, c); }
static void e_key(short ks, short k) { tw_key(&ew, ks, k); }
static void e_close_tool(void) { tw_close(&ew); }
static void e_docgone(DOC *d) { (void)d; if (ew.open) { ex_enable(); tw_redraw(&ew); } }
const TOOL export_tool = { e_owns, e_msg, e_click, e_key, e_close_tool, e_docgone };
#else
/* EdWord Lite saves only its own files: no Export window */
void export_open(void) {}
static int  e_owns(short wh) { (void)wh; return 0; }
static void e_msg(short *m) { (void)m; }
static void e_click(short x, short y, short c) { (void)x; (void)y; (void)c; }
static void e_key(short ks, short k) { (void)ks; (void)k; }
static void e_none(void) {}
static void e_docgone(DOC *d) { (void)d; }
const TOOL export_tool = { e_owns, e_msg, e_click, e_key, e_none, e_docgone };
#endif

/* the document used last changed, or closed: keep the windows up to date */
void xfer_refresh(void)
{
#ifndef EDLITE
    if (ew.open) {
        char old[48];
        int dis = (ew.gp->o[ew.gp->it[ex_go].obj].ob_state & OS_DISABLED) != 0;
        strcpy(old, ex_docline);
        ex_enable();
        if (strcmp(old, ex_docline) || dis != ((ew.gp->o[ew.gp->it[ex_go].obj].ob_state & OS_DISABLED) != 0))
            tw_redraw(&ew);
    }
#endif
    if (iw.open) {
        int dis = (iw.gp->o[iw.gp->it[ix_i[1]].obj].ob_state & OS_DISABLED) != 0;
        if (dis != !live_doc(NULL)) ix_changed(-1);
    }
}

/* ================================================================= */
/*  Preferences and the colour theme, in windows of their own         */
/* ================================================================= */

/* A dialog made for a modal run, in a tool window: its title goes to the
 * window's title bar and the window has the frame */
static void tw_untitle(TWIN *t, short title)
{
    DLG *g = t->gp;
    short i, dy = (short)(hchar + hchar / 2);
    if (title > 0 && title < g->n) {
        g->o[title].ob_flags |= OF_HIDETREE;
        for (i = g->o[0].ob_head; i > 0; i = g->o[i].ob_next) if (i != title) g->o[i].ob_y -= dy;
        g->o[0].ob_height -= dy;
    }
    g->o[0].ob_state &= ~OS_OUTLINED;
    g->o[0].ob_spec.index &= ~0x00FF0000L;
    for (i = g->o[0].ob_head; i > 0; i = g->o[i].ob_next) g->o[i].ob_y += hchar / 4;
    g->o[0].ob_height += hchar / 2;
    g->w = g->o[0].ob_width;
    g->h = g->o[0].ob_height;
}

/* ---- Preferences: two pages under tabs ------------------------------- */

void docdir_changed(void);
static TWIN pw;
static char pw_dl[NDATEFMT_ST][32], pw_mins[3], pw_dd[41];
static int  pw_lang, pw_keep;
static const int pw_order[NDATEFMT_ST] = { DT_SHORT, DT_DOTS, DT_US, DT_ISO, DT_LONG, DT_DAYLONG };

/* the edit fields of a page usable or not (a hidden field mustn't take
 * the text cursor); first: the first one */
static void pw_edits(short obj, int on, short *first)
{
    DLG *g = pw.gp;
    short c;
    for (c = g->o[obj].ob_head; c > 0 && c != obj; c = g->o[c].ob_next) {
        if (g->o[c].ob_type == G_FTEXT || g->o[c].ob_type == G_FBOXTEXT) {
            if (on) { g->o[c].ob_flags |= OF_EDITABLE; if (first && !*first) *first = c; }
            else g->o[c].ob_flags &= ~OF_EDITABLE;
        }
        if (g->o[c].ob_head > 0) pw_edits(c, on, first);
    }
}

static void pw_page(int n)
{
    DLG *g = pw.gp;
    short first = 0, show = n ? PF_PAGE1 : PF_PAGE0, hide = n ? PF_PAGE0 : PF_PAGE1;
    tw_cursor(&pw, 0);
    g->o[hide].ob_flags |= OF_HIDETREE;
    pw_edits(hide, 0, NULL);
    g->o[show].ob_flags &= ~OF_HIDETREE;
    pw_edits(show, 1, &first);
    dlg_set(g, PF_TAB0, n == 0);
    dlg_set(g, PF_TAB1, n == 1);
    pw.ed = first ? first : -1;
    pw.idx = 0;
}

static const short prt_dpis[5] = { 0, 150, 300, 600, 1200 };   /* Print resolution's buttons */

static int pw_build(void)
{
    DLG *g;
    int i;
    for (i = 0; i < NDATEFMT_ST; i++) fmt_now(pw_dl[i], pw_order[i]);
    sprintf(pw_mins, "%d", pref_asmin);
    strncpy(pw_dd, pref_docdir, 40);
    pw_dd[40] = 0;
    if (!tw_tree(&pw, RT_PREFS)) return 0;
    g = pw.gp;
    for (i = 0; i < NLANG; i++) dlg_set(g, (short)(PF_LANG0 + i), ui_lang == i);
    for (i = 0; i < NDATEFMT_ST; i++) { dlg_str(g, (short)(PF_DATE0 + i), pw_dl[i]); dlg_set(g, (short)(PF_DATE0 + i), pref_date == pw_order[i]); }
    for (i = 0; i < NPAPER; i++) dlg_set(g, (short)(PF_PAPER0 + i), pref_paper == i);
    dlg_set(g, PF_PORTRAIT, !pref_land);
    dlg_set(g, PF_LAND, pref_land);
    dlg_set(g, PF_TOOLBAR, pref_toolbar);
    dlg_set(g, PF_COLOURS, colour_on);
    for (i = 0; i < 4; i++) dlg_set(g, (short)(PF_DISP0 + i), pref_display == i);
    dlg_set(g, PF_ASON, pref_autosave);
    dlg_edtext(g, PF_ASMIN, pw_mins);
    dlg_set(g, PF_ASCOPY, !pref_asmode);
    dlg_set(g, PF_ASDOC, pref_asmode);
    for (i = 0; i < 3; i++) dlg_set(g, (short)(PF_KEEP0 + i), lay_keep == i);
    for (i = 0; i < NLANG; i++) dlg_set(g, (short)(PF_DICT0 + i), spell_lang == i);
    dlg_set(g, PF_LIVE, pref_live);
    for (i = 0; i < NPDFRES; i++) dlg_set(g, (short)(PF_PDF1 + i), pdf_scale == i + 1);
    dlg_set(g, PF_PDFTXT, pdf_text);
    dlg_edtext(g, PF_DOCDIR, pw_dd);
    dlg_set(g, PF_BGPRINT, pref_bgprint);
    for (i = 0; i < 5; i++) dlg_set(g, (short)(PF_PRT0 + i), pref_prtdpi == prt_dpis[i]);
    dlg_set(g, PF_FSSYS, !fsel_own());
    dlg_set(g, PF_FSOWN, fsel_own());
    dlg_tree_end(g);
    tw_untitle(&pw, PF_TITLE);
#ifdef EDLITE
    /* EdWord Lite: the system's file selector, and no PDF */
    set_disabled(&pw, (short)item_of(&pw, PF_FSSYS), 1);
    set_disabled(&pw, (short)item_of(&pw, PF_FSOWN), 1);
    for (i = 0; i < NPDFRES; i++) set_disabled(&pw, (short)item_of(&pw, (short)(PF_PDF1 + i)), 1);
    set_disabled(&pw, (short)item_of(&pw, PF_PDFTXT), 1);
#endif
    pw.def = (short)item_of(&pw, PF_OK);
    pw_lang = ui_lang;
    pw_keep = lay_keep;
    pw_page(0);
    return 1;
}

/* the Preferences window's page n (0, 1), as clicking its tab does */
void prefs_page(int n)
{
    if (!pw.open) return;
    pw_page(n);
    tw_redraw(&pw);
}

static void pw_changed(short it)
{
    short o = it >= 0 ? pw.gp->it[it].obj : -1;
    if (o != PF_TAB0 && o != PF_TAB1) return;
    pw_page(o == PF_TAB1);
    tw_redraw(&pw);
}

static void pw_act(short it, int clicks)
{
    DLG *g = pw.gp;
    short o = it >= 0 ? g->it[it].obj : -1;
    int i, v;
    (void)clicks;
    if (o != PF_OK) { tw_close(&pw); return; }
    for (i = 0; i < 4; i++) if (dlg_on(g, (short)(PF_DISP0 + i))) pref_display = i;
    pref_autosave = dlg_on(g, PF_ASON);
    v = atoi(pw_mins);
    pref_asmin = v < 1 ? 1 : v > 99 ? 99 : v;
    pref_asmode = dlg_on(g, PF_ASDOC);
    for (i = 0; i < NDATEFMT_ST; i++) if (dlg_on(g, (short)(PF_DATE0 + i))) pref_date = pw_order[i];
    for (i = 0; i < NPAPER; i++) if (dlg_on(g, (short)(PF_PAPER0 + i))) pref_paper = i;
    pref_land = dlg_on(g, PF_LAND);
    pref_toolbar = dlg_on(g, PF_TOOLBAR);
    colour_on = dlg_on(g, PF_COLOURS);
    for (i = 0; i < 3; i++) if (dlg_on(g, (short)(PF_KEEP0 + i))) lay_keep = i;
    pref_live = dlg_on(g, PF_LIVE);
    for (i = 0; i < NPDFRES; i++) if (dlg_on(g, (short)(PF_PDF1 + i))) pdf_scale = i + 1;
    pdf_text = dlg_on(g, PF_PDFTXT);
    pref_bgprint = dlg_on(g, PF_BGPRINT);
    for (i = 0; i < 5; i++) if (dlg_on(g, (short)(PF_PRT0 + i))) pref_prtdpi = prt_dpis[i];
    pref_fsel = dlg_on(g, PF_FSOWN);
    for (i = 0; i < NLANG; i++)
        if (dlg_on(g, (short)(PF_DICT0 + i)) && i != spell_lang) {   /* another dictionary: loaded when next needed */
            spell_unload_main();
            spell_lang = i;
        }
    if (strncmp(pw_dd, pref_docdir, 40)) {
        strncpy(pref_docdir, pw_dd, sizeof pref_docdir - 1);
        docdir_changed();
    }
    tw_close(&pw);
    for (i = 0; i < NLANG; i++) if (dlg_on(g, (short)(PF_LANG0 + i)) && i != ui_lang) set_language(i);
    prefs_done(pw_lang, pw_keep);
}

void prefs_open(void)
{
    pw.act = pw_act;
    pw.build = pw_build;
    pw.changed = pw_changed;
    tw_open(&pw, S_PREFS_TITLE, 0);
}

static int  pw_owns(short wh) { return pw.open && wh == pw.wh; }
static void pw_msg(short *m) { tw_msg(&pw, m); }
static void pw_click(short x, short y, short c) { tw_click(&pw, x, y, c); }
static void pw_key(short ks, short k) { tw_key(&pw, ks, k); }
static void pw_close_tool(void) { tw_close(&pw); }
static void pw_docgone(DOC *d) { (void)d; }
const TOOL prefs_tool = { pw_owns, pw_msg, pw_click, pw_key, pw_close_tool, pw_docgone };

#ifndef EDLITE
/* ---- the colour theme ---------------------------------------------------
 * It can be for the top document's window alone ("This document") or for
 * every window that has none of its own ("All documents", the choice the
 * window opens with). On a palette screen a document's own theme shows
 * while it is on top. While the window
 * is open, theme_id and theme_rgb hold the theme being edited (the
 * picture shows them); the one for all is kept aside and put back unless
 * OK or Apply made it the new one. */

static TWIN thw;
static const short th_fo[TH_NROLES][3] = {
    { DTH_R0, DTH_G0, DTH_B0 }, { DTH_R1, DTH_G1, DTH_B1 }, { DTH_R2, DTH_G2, DTH_B2 },
    { DTH_R3, DTH_G3, DTH_B3 }, { DTH_R4, DTH_G4, DTH_B4 }, { DTH_R5, DTH_G5, DTH_B5 } };
static char th_f[TH_NROLES][3][4], th_pick[24];
static USERBLK th_pv;
static unsigned char th_grgb[TH_NROLES][3], th_wrgb[TH_NROLES][3];
static int th_gid, th_per, th_slot, th_wid, th_shown, th_kept, th_gsys;

/* the fields and the popup's text from theme_id and theme_rgb */
static void ct_fields(void)
{
    int i, k;
    for (i = 0; i < TH_NROLES; i++)
        for (k = 0; k < 3; k++) sprintf(th_f[i][k], "%d", theme_rgb[i][k]);
    sprintf(th_pick, "%.17s", theme_id == THEME_CUSTOM ? L(S_THEME_CUSTOM) : theme_name(theme_id));
    dlg_str(thw.gp, DTH_PICK, th_pick);
    /* the Atari theme is the system's own colours: nothing to theme */
    if (theme_id == 0 || !theme_sys_possible()) thw.gp->o[DTH_SYSPENS].ob_state |= OS_DISABLED;
    else thw.gp->o[DTH_SYSPENS].ob_state &= ~OS_DISABLED;
}

static int ct_build(void)
{
    DLG *g;
    DOC *d = top_doc();
    int i, k;
    if (!theme_possible()) return 0;
    th_gid = theme_id;
    th_gsys = theme_sys;
    th_per = theme_per_window() && d;
    th_slot = d ? d->slot : -1;
    th_wid = th_per ? theme_window(th_slot, th_wrgb) : -1;
    th_shown = th_kept = 0;
    memcpy(th_grgb, theme_rgb, sizeof th_grgb);
    if (!tw_tree(&thw, RT_THEME)) return 0;
    g = thw.gp;
    theme_userdef(&g->o[DTH_PREVIEW], &th_pv, 2);   /* the picture of it */
    if (th_wid >= 0) { theme_id = th_wid; memcpy(theme_rgb, th_wrgb, sizeof th_wrgb); }   /* this window's own */
    dlg_set(g, DTH_THISDOC, 0);                  /* All documents unless chosen */
    dlg_set(g, DTH_ALLDOCS, 1);
    if (!th_per) {                               /* no document: the theme for all */
        /* shown as chosen (not greyed out, which looked as if neither
           applied), and it can't be changed */
        g->o[DTH_THISDOC].ob_state |= OS_DISABLED;
        g->o[DTH_THISDOC].ob_flags &= ~OF_SELECTABLE;
        g->o[DTH_ALLDOCS].ob_flags &= ~(OF_SELECTABLE | OF_TOUCHEXIT | OF_EXIT);
    }
    dlg_set(g, DTH_SYSPENS, theme_sys && theme_sys_possible());
    theme_preview_pens();
    for (i = 0; i < TH_NROLES; i++)
        for (k = 0; k < 3; k++) dlg_edtext(g, th_fo[i][k], th_f[i][k]);
    ct_fields();
    dlg_tree_end(g);
    tw_untitle(&thw, DTH_TITLE);
    thw.def = (short)item_of(&thw, DTH_OK);
    return 1;
}

/* closing without OK: the theme as it was (on screen too, if Apply or
 * the popup showed another) */
/* everything drawn again in the new colours: on a palette screen the pens
 * change on the screen by themselves, but in high and true colour what is
 * there keeps its colours - the windows, the menu bar and the desktop
 * (the system pens) are redrawn */
static void theme_redraw_all(void)
{
    form_dial(FMD_FINISH, 0, 0, 0, 0, desk.g_x, desk.g_y, desk.g_w, desk.g_h);
    menu_bar_redraw();
}

static void ct_closed(void)
{
    if (th_kept) return;
    theme_id = th_gid;
    theme_sys = th_gsys;
    memcpy(theme_rgb, th_grgb, sizeof th_grgb);
    if (th_per) theme_set_window(th_slot, th_wid, th_wid >= 0 ? th_wrgb : NULL);
    theme_apply();
    if (th_shown) theme_redraw_all();
}

static void ct_act(short it, int clicks)
{
    DLG *g = thw.gp;
    short o = it >= 0 ? g->it[it].obj : -1, x, y;
    unsigned char erg[TH_NROLES][3];
    int i, k, v, eid;
    (void)clicks;
    if (o == DTH_PICK) {
        objc_offset(g->o, DTH_PICK, &x, &y);
        v = popup_rsc(RT_POPTHEME, theme_id < NTHEMES ? theme_id : -1, x, (short)(y + g->o[DTH_PICK].ob_height));
        if (v >= 0 && v < NTHEMES) { theme_pick(v); theme_preview_pens(); ct_fields(); tw_redraw(&thw); }
        return;
    }
    if (o != DTH_APPLY && o != DTH_OK) { tw_close(&thw); return; }
    if (!(g->o[DTH_SYSPENS].ob_state & OS_DISABLED)) theme_sys = dlg_on(g, DTH_SYSPENS);
    /* the colours as typed: a theme of its own if they're not one */
    for (i = 0; i < TH_NROLES; i++)
        for (k = 0; k < 3; k++) {
            v = atoi(th_f[i][k]);
            v = v < 0 ? 0 : v > 255 ? 255 : v;
            if (v != theme_rgb[i][k]) { theme_rgb[i][k] = (unsigned char)v; theme_id = THEME_CUSTOM; }
        }
    /* this window's, or everyone's (and then this window follows it) */
    eid = theme_id;
    memcpy(erg, theme_rgb, sizeof erg);
    if (th_per && dlg_on(g, DTH_THISDOC)) {
        theme_set_window(th_slot, eid, erg);
        th_wid = eid;
        memcpy(th_wrgb, erg, sizeof erg);
        theme_id = th_gid;
        memcpy(theme_rgb, th_grgb, sizeof th_grgb);
    } else {
        if (th_per) theme_set_window(th_slot, -1, NULL);
        th_wid = -1;
        th_gid = eid;
        memcpy(th_grgb, erg, sizeof erg);
    }
    theme_apply();
    if (o == DTH_OK) {
        th_kept = 1;
        th_gsys = theme_sys;
        tw_close(&thw);
        theme_done();
        menu_bar_redraw();
        return;
    }
    /* Apply: seen on the screen, the window stays for more */
    th_shown = 1;
    theme_redraw_all();
    theme_id = eid;                              /* still editing it */
    memcpy(theme_rgb, erg, sizeof erg);
    theme_preview_pens();
    ct_fields();
}

void theme_open(void)
{
    thw.act = ct_act;
    thw.build = ct_build;
    thw.closed = ct_closed;
    tw_open(&thw, S_THEME_TITLE, 0);
}

static int  ct_owns(short wh) { return thw.open && wh == thw.wh; }
static void ct_msg(short *m) { tw_msg(&thw, m); }
static void ct_click(short x, short y, short c) { tw_click(&thw, x, y, c); }
static void ct_key(short ks, short k) { tw_key(&thw, ks, k); }
static void ct_close_tool(void) { tw_close(&thw); }
static void ct_docgone(DOC *d) { (void)d; }
const TOOL theme_tool = { ct_owns, ct_msg, ct_click, ct_key, ct_close_tool, ct_docgone };
#else
/* EdWord Lite: no colour themes */
void theme_open(void) {}
const TOOL theme_tool = { e_owns, e_msg, e_click, e_key, e_none, e_docgone };
#endif
