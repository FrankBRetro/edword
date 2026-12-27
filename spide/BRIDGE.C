/* What the EdWord above gets instead of its own windows, alerts, popup menus and progress bars: those of this program's forms.
 * A document's page view is the canvas "page" in a copy of MAIN.FRM. Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "FORMS.H"
#include <formlow.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tos.h>
#include "BRIDGE.H"

int vsprintf(char *s, const char *format, va_list args);
clock_t clock(void);

enum { GAP = 12 };                              /* PGAP of the page view */

static int jobs;                                /* long work is being done */

/* ---- windows ---- */

/* the document or the drawing in a window; NULL: another program's, or one of the dialogs */
static FORM *view_of(int win)
{
    FORM *f = win > 0 ? _form_window(win) : NULL;
    return f && f->data ? f : NULL;
}

int ui_window(int win)
{
    FORM *f = win > 0 ? _form_window(win) : NULL;
    return f && !f->data;
}

/* the inside of a canvas, on the screen */
static void inside(FORM *f, GRECT *r)
{
    CONTROL *c = f == &frm_drawing ? &drawing_page : form_control(f, "page");
    ctl_rect(c, r);
    r->x++;
    r->y++;
    r->w -= 2;
    r->h -= 2;
}

static int overlap(const GRECT *a, GRECT *b)
{
    int x = a->x > b->x ? a->x : b->x, y = a->y > b->y ? a->y : b->y;
    int x2 = a->x + a->w < b->x + b->w ? a->x + a->w : b->x + b->w, y2 = a->y + a->h < b->y + b->h ? a->y + a->h : b->y + b->h;
    b->x = x;
    b->y = y;
    b->w = x2 - x;
    b->h = y2 - y;
    return x2 > x && y2 > y;
}

/* the old page view asks for the inside of its window and for the parts that can be seen */
short ew_wind_get(int win, int what, short *a, short *b, short *c, short *d)
{
    FORM *f = view_of(win);
    GRECT r, in;
    if (!f || f->iconified || (what != WF_WORKXYWH && what != WF_FIRSTXYWH && what != WF_NEXTXYWH))
    {
        return wind_get(win, what, a, b, c, d);
    }
    inside(f, &in);
    if (what == WF_WORKXYWH)
    {
        r = in;
        if (f != &frm_drawing)
        {
            int above = view_above(f->data);
            r.y -= above;
            r.h += above;
        }
    }
    else
    {
        do
        {
            wind_rect(win, what, &r);
            what = WF_NEXTXYWH;
            if (r.w <= 0 || r.h <= 0)
            {
                r.w = r.h = 0;
                break;
            }
        }
        while (!overlap(&in, &r));
    }
    *a = r.x;
    *b = r.y;
    *c = r.w;
    *d = r.h;
    return 1;
}

short ew_wind_set(int win, int what, int a, int b, int c, int d)
{
    FORM *f = view_of(win);
    if (f && what == WF_TOP)
    {
        form_front(f);
        return 1;
    }
    return wind_set(win, what, a, b, c, d);
}

short ew_wind_name(int win, int what, const char *name)
{
    FORM *f = view_of(win);
    if (f && what == WF_NAME && f != &frm_drawing)
    {
        while (*name == ' ')
        {
            name++;
        }
        form_title(f, name);
        return 1;
    }
    return 1;
}

static const char *place_name(DOC *d)
{
    static char k[40];
    const char *p = *d->path ? d->path : d->base, *b = strrchr(p, '\\');
    sprintf(k, "D:%.36s", b ? b + 1 : p);
    return k;
}

int ew_open_window(DOC *d)
{
    FORM *f = form_new(&frm_main);
    short x, y, w, h;
    int slot = d->slot % 8, k;
    long want;
    if (!f)
    {
        alert(1, 3, AL_NO_WINDOWS, AB_OK);
        doc_free(d);
        d->used = 0;
        return 0;
    }
    f->data = d;
    main_lists(f);
    if (d->zoom == 100 && page_w_px(d) + 2 * GAP + 40 > desk.g_w * 5L / 4)
    {
        for (k = NZOOM - 1; k > 0; k--)
        {
            if (zooms[k] <= 100 && page_w_px(d) * zooms[k] / 100 + 2 * GAP + 40 <= desk.g_w)
            {
                break;
            }
        }
        d->zoom = zooms[k];
    }
    want = page_w_px(d) * d->zoom / 100 + 2 * GAP + 40;
    want = want < 98L * app_cw ? 98L * app_cw : want;
    x = desk.g_x + slot * 16;
    y = desk.g_y + slot * 16;
    w = want > desk.g_w - slot * 16 ? desk.g_w - slot * 16 : want;
    h = desk.g_h - slot * 16;
    if (winpos_get(place_name(d), &x, &y, &w, &h))
    {
        w = w > desk.g_w ? desk.g_w : w;
        h = h > desk.g_h ? desk.g_h : h;
        winpos_clamp(&x, &y, w, h);
    }
    form_title(f, d->base);
    form_place(f, x, y, w, h);
    d->wh = -1;
    if (!form_show(f) || f->win <= 0)
    {
        alert(1, 3, AL_NO_WINDOWS, AB_OK);
        doc_free(d);
        d->used = 0;
        return 0;
    }
    d->wh = f->win;
    d->vsz = d->vpos = d->hsz = d->hpos = -1;
    d->info[0] = 0;
    set_name(d);
    doc_sync_ins(d);
    clamp_scroll(d);
    set_sliders(d);
    set_info(d);
    ew_update_menu(d);
    update_winmenu();
    return 1;
}

void ew_close_window(DOC *d)
{
    FORM *f = view_of(d->wh);
    if (f)
    {
        winpos_save(place_name(d), d->wh);
        f->data = NULL;
        form_close(f);
    }
    d->wh = -1;
}

/* its box, a message from the system or a script. The message does the work, so that the form knows it too */
static void tell(DOC *d, int what, const short *rect)
{
    short m[8];
    GRECT r;
    memset(m, 0, sizeof m);
    wind_rect(d->wh, WF_CURRXYWH, &r);
    m[0] = what;
    m[3] = d->wh;
    m[4] = rect ? rect[0] : r.x;
    m[5] = rect ? rect[1] : r.y;
    m[6] = rect ? rect[2] : r.w;
    m[7] = rect ? rect[3] : r.h;
    _form_message(m);
}

void ew_iconify(DOC *d, short *rect)
{
    short r[4];
    if (d->iconified || !native_iconify)
    {
        return;
    }
    wind_rect(d->wh, WF_CURRXYWH, (GRECT *)&d->ic_x);
    r[0] = r[1] = r[2] = r[3] = -1;
    tell(d, WM_ICONIFY, rect ? rect : r);
}

void ew_uniconify(DOC *d, short *rect)
{
    if (d->iconified)
    {
        tell(d, WM_UNICONIFY, rect ? rect : &d->ic_x);
    }
}

void ew_tile(int how)
{
    if (how == 2)
    {
        win_cascade();
    }
    else
    {
        win_tile();
    }
}

/* ---- the form's events ---- */

void on_page_draw(FORM *f, CONTROL *c)
{
    GRECT r, in;
    int x, y, w, h, ox, oy;
    DOC *d = f->data;
    (void)c;
    if (!d || d->iconified || pump_defer)
    {
        return;
    }
    d->wh = f->win;
    draw_area(&x, &y, &w, &h);
    draw_origin(&ox, &oy);
    r.x = x + ox;
    r.y = y + oy;
    r.w = w;
    r.h = h;
    inside(f, &in);
    if (overlap(&in, &r))
    {
        view_draw(d, &r);
    }
}

void on_page_click(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    int keys = _form_shift, x = _click_x, y = _click_y, clicks = f->clicks;
    (void)c;
    if (!d)
    {
        return;
    }
    engine_input();
    ui_doc = d;
    if (keys & 4)                               /* Control: the menu that the right button has elsewhere */
    {
        win_rclick(d, x, y);
    }
    else
    {
        win_click(d, x, y, keys, clicks);
    }
    engine_input();
    if (d->used)
    {
        ui_sync(d);
    }
}

void on_main_resize(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    (void)c;
    if (d && d->used && d->wh > 0 && !f->iconified)
    {
        d->vsz = d->vpos = d->hsz = d->hpos = -1;
        win_resized(d);
        ui_sync(d);
    }
}

void on_main_iconify(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    (void)c;
    if (!d || !d->used)
    {
        return;
    }
    if (f->iconified && d->view != VIEW_DOC && d->cv.dirty)
    {
        apply_codes(d);
    }
    d->iconified = f->iconified;
    set_name(d);
    if (!f->iconified)
    {
        d->info[0] = 0;
        d->vsz = d->vpos = d->hsz = d->hpos = -1;
        clamp_scroll(d);
        set_sliders(d);
        set_info(d);
    }
    ew_update_menu(d);
    update_winmenu();
}

void on_main_front(FORM *f, CONTROL *c)
{
    DOC *d = f->data;
    (void)c;
    if (d && d->used && f->in_front)
    {
        ew_update_menu(d);
        update_winmenu();
    }
}

/* ---- messages and keys, before the forms get them ---- */

static int (*first_before)(short *msg);

static void leave(void)
{
    if (quit_now)
    {
        app_quit();
    }
}

static int message(short *m)
{
    FORM *f;
    DOC *d;
    if (first_before && first_before(m))
    {
        return 1;
    }
    if (m[0] == AP_TERM)
    {
        if (!jobs && !form_waiting())
        {
            command(C_QUIT);
        }
        if (!quit_now)
        {
            short t[8];
            memset(t, 0, sizeof t);
            t[0] = AP_TFAIL;
            shel_write(10, 0, 0, (char *)t, NULL);
        }
        return 1;
    }
    if (!jobs && !form_waiting() && engine_message(m))
    {
        return 1;
    }
    f = m[0] >= WM_REDRAW && m[0] < AC_OPEN ? view_of(m[3]) : NULL;
    if (!f || f == &frm_drawing || !(d = f->data)->used)
    {
        return 0;
    }
    switch (m[0])
    {
        case WM_CLOSED:
            if (!jobs && !form_waiting())
            {
                engine_input();
                close_doc(d);
                leave();
            }
            return 1;
        case WM_ARROWED:
        case WM_VSLID:
        case WM_HSLID:
            if (!jobs)
            {
                engine_input();
                win_msg(d, m);
                if (d->used)
                {
                    ui_sync(d);
                }
            }
            return 1;
        case WM_SIZED:                          /* so much that a line of text and some buttons can be seen */
            m[6] = m[6] < 57 * app_cw ? 57 * app_cw : m[6];
            m[7] = m[7] < 14 * app_ch ? 14 * app_ch : m[7];
            break;
        case WM_ICONIFY:
            wind_rect(d->wh, WF_CURRXYWH, (GRECT *)&d->ic_x);
    }
    return 0;
}

/* a document in front gets every key itself, since many of them mean something else there than in a form: Tab, Shift Control S, F10 */
static int keys(int key, int ks)
{
    FORM *f = form_top();
    int scan = key >> 8 & 255, digit = scan >= 0x78 && scan <= 0x81;
    if (jobs || !f)
    {
        return 0;
    }
    if (ks & 4 && (key & 255) == 21 && (!f->data || f == &frm_drawing))         /* Control U closes what is in front */
    {
        form_close(f);
        return 1;
    }
    if (!f->data)
    {
        return 0;
    }
    if (f == &frm_drawing)
    {
        return drawing_key(ks, key);
    }
    if (scan == 0x62 || (ks & 8 && !(key & 255) && !digit))                     /* Help, and the menus with Alternate */
    {
        return 0;
    }
    engine_input();
    ui_doc = f->data;
    handle_key(ks, key);
    leave();
    if (f->win && f->data)
    {
        ui_sync(f->data);
    }
    return 1;
}

void command(int cmd)
{
    engine_input();
    do_cmd(cmd);
    engine_input();
    leave();
    if (top_doc())
    {
        ui_sync(top_doc());
    }
}

static void between(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    if (!jobs)
    {
        hook_ms = engine_idle(form_waiting() != NULL);
        leave();
    }
}

void bridge_start(void)
{
    first_before = hook_first;
    hook_first = message;
    hook_keys = keys;
    hook_end = engine_end;
    app_every(100, between);
}

/* ---- alerts and popup menus ---- */

int alert(int def, int icon, int text, int buttons, ...)
{
    char t[300], a[400];
    va_list ap;
    int r;
    va_start(ap, buttons);
    vsprintf(t, L(text), ap);
    va_end(ap);
    sprintf(a, "[%d][%s][%s]", icon, t, L(buttons));
    r = app_alert(def, a);
    return r;
}

/* cur, cur2: these are ticked */
int popup2(const char **items, int n, int cur, int cur2, short x, short y)
{
    char *b, *o;
    GRECT r;
    int i, size = 1, many = _popup_ends;
    for (i = 0; i < n; i++)
    {
        size += strlen(items[i]) + 30;
    }
    b = o = malloc(size);
    if (!b)
    {
        return -1;
    }
    *b = 0;
    for (i = 0; i < n; i++)
    {
        if (!strcmp(items[i], "-"))
        {
            o += sprintf(o, "%s\1------------------", i ? "\n" : "");
        }
        else
        {
            o += sprintf(o, "%s%s%s", i ? "\n" : "", i == cur || i == cur2 ? "\10 " : "  ", *items[i] == 8 ? items[i] + 1 : items[i]);
        }
    }
    r.x = x;
    r.y = y - 1;
    r.w = 1;
    r.h = 1;
    _popup_ends = 1;                            /* a longer one, like a menu */
    i = _popup(&r, b, -1);
    _popup_ends = many;
    free(b);
    return i < 0 ? -1 : i;
}

int popup(const char **items, int n, int cur, short x, short y)
{
    return popup2(items, n, cur, -1, x, y);
}

int popup_rsc(int tree, int cur, short x, short y)                  /* only the old tool bar has these */
{
    (void)tree;
    (void)cur;
    (void)x;
    (void)y;
    return -1;
}

/* ---- long work ---- the progress window comes up only when it takes a while */

static int can_stop, stopped, last, gauge_up;

void gauge_cancelable(void)
{
    can_stop = 1;
}

void gauge_open(const char *title, const GRECT *over)
{
    (void)over;
    jobs++;
    stopped = 0;
    last = -1;
    gauge_up = 1;
    ctl_hide(&progress_stop, !can_stop);
    can_stop = 0;
    form_title(&frm_progress, title);
    ctl_set(&progress_bar, 0);
    form_show(&frm_progress);
    graf_mouse(BUSYBEE, NULL);
    pump_redraws();
}

void gauge_set(long done, long total)
{
    int v = total > 0 ? (int)(done / 100 * 100 >= 20000000L ? done / (total / 100) : done * 100 / total) : 0;
    if (!gauge_up)
    {
        return;
    }
    v = v > 100 ? 100 : v < 0 ? 0 : v;
    pump_redraws();
    if (v != last)
    {
        last = v;
        ctl_set(&progress_bar, v);
    }
}

int gauge_cancelled(void)
{
    short m[8], x, y, b, ks, key, n;
    int e;
    if (!gauge_up || progress_stop.flags & CF_HIDDEN)
    {
        return 0;
    }
    if (!stopped)
    {
        e = evnt_multi(MU_KEYBD | MU_BUTTON | MU_TIMER, 1, 1, 1, 0, NULL, 0, NULL, m, 0, &x, &y, &b, &ks, &key, &n);
        if (e & MU_KEYBD && ((key & 255) == 27 || (key >> 8 & 255) == 0x61))
        {
            stopped = 1;
        }
        if (e & MU_BUTTON && wind_find(x, y) == frm_progress.win && _form_at(&frm_progress, x, y) == &progress_stop)
        {
            stopped = 1;
        }
    }
    return stopped;
}

void gauge_close(void)
{
    if (!gauge_up)
    {
        return;
    }
    gauge_up = 0;
    jobs--;
    form_close(&frm_progress);
    graf_mouse(ARROW, NULL);
}

int gauge_msg(short *msg)
{
    (void)msg;
    return 0;
}

static const char *job_title;
static long job_start;
static int job_deep, job_shown;

static long job_clock(void)
{
    return clock();
}

static void job_progress(long done, long total)
{
    if (!job_shown)
    {
        if (job_clock() - job_start < CLOCKS_PER_SEC / 3 || done > 600)
        {
            return;
        }
        pump_defer = 1;                         /* the document is half made: its page is drawn afterwards */
        job_shown = 1;
        gauge_open(job_title, NULL);
    }
    gauge_set(done, total);
}

void busy_ptr_track(void)
{
}

void busy_ptr(int on)
{
    graf_mouse(on ? BUSYBEE : ARROW, NULL);
}

void busy_begin(const char *title)
{
    if (job_deep++)
    {
        return;
    }
    job_title = title;
    job_start = job_clock();
    job_shown = 0;
    prog_part(0, 1000);
    prog_hook = job_progress;
    busy_ptr(1);
}

void busy_end(void)
{
    int i;
    if (!job_deep || --job_deep)
    {
        return;
    }
    prog_hook = NULL;
    if (job_shown)
    {
        gauge_close();
        pump_defer = 0;
        for (i = 0; i < MAX_DOCS; i++)
        {
            if (DOC_USED(i) && docs[i]->wh > 0 && !docs[i]->iconified && docs[i]->nlines)
            {
                refresh_all(docs[i]);
            }
        }
    }
    job_shown = 0;
    busy_ptr(0);
}

/* ---- dialogs that wait, while the documents can be used ---- */

static struct
{
    FORM *form;
    DOC *about;
} asked[16];

int answering(FORM *f)
{
    if (f->win > 0)
    {
        form_front(f);
        return 1;
    }
    return 0;
}

int answer_of(FORM *f, DOC *d)
{
    int i, r;
    for (i = 0; i < 15 && asked[i].form; i++)
    {
    }
    asked[i].form = f;
    asked[i].about = d;
    r = form_wait(f);
    asked[i].form = NULL;
    return r;
}

/* a document cannot be closed as long as a dialog is about it, and EdWord not with any (NULL): that one comes to the front */
int dlg_open_for(DOC *d)
{
    int i;
    for (i = 0; i < 16; i++)
    {
        if (asked[i].form && (!d || asked[i].about == d))
        {
            form_front(asked[i].form);
            return 1;
        }
    }
    return 0;
}

int fsel_for(DOC *d)
{
    (void)d;
    return 0;
}

void fsel_top(DOC *d)
{
    (void)d;
}

void fsel_follow(DOC *d)
{
    (void)d;
}

int rsc_load(int lang, int force)               /* there is no resource file */
{
    (void)lang;
    (void)force;
    return 0;
}

OBJECT *rsc_tree(int tree)
{
    (void)tree;
    return NULL;
}
