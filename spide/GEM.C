/* The commands, documents, keyboard and script commands of the EdWord above, without its menu bar, windows and main loop.
 * Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "OLD.H"
#define main old_main
#define open_window ew_open_window
#define close_window ew_close_window
#define iconify ew_iconify
#define uniconify ew_uniconify
#define tile_windows ew_tile
#define fopen ew_fopen
FILE *ew_fopen(const char *path, const char *mode);
#define file_detect ew_detect
#include "../gem.c"
#undef file_detect
int file_detect(const char *path, int text);
#undef open_window
#undef close_window
#undef iconify
#undef uniconify
#undef tile_windows
#undef fopen
#include "BRIDGE.H"

enum { DOCUMENTS = 9, LETTERS = 28 };           /* open documents in the Window menu; how long a name in a menu may be */

static OBJECT items[NCMD + 1];                  /* stands for the menu bar's tree: an entry's number is its command's */
static char labels[NCMD + 1][LETTERS + 1];

/* EDWORD.INF is what SpIDE's library keeps for this program: windows, theme. The settings of the EdWord above have a file of their own */
FILE *ew_fopen(const char *path, const char *mode)
{
    char p[300], *s;
    strcpy(p, path);
    s = strstr(p, "EDWORD.INF");
    if (s)
    {
        strcpy(s, "SETTINGS.INF");
    }
    return fopen(p, mode);
}

/* the desktop's list of recent documents: the EdWord above keeps the path of its own files only, so for others it is the one that was looked at
 * last and has become a document of that name */
static char picked[256];

int ew_detect(const char *path, int text)
{
    sprintf(picked, "%.255s", path);
    return file_detect(path, text);
}

void app_recent(const char *path);
static void recent_tick(void)
{
    static unsigned long seen[MAX_DOCS];
    int i;
    for (i = 0; i < MAX_DOCS; i++)
    {
        DOC *d = docs[i];
        unsigned long sum = 0;
        const char *s;
        if (!d || d->wh <= 0)
        {
            seen[i] = 0;
            continue;
        }
        for (s = d->path; *s; s++)
        {
            sum = sum * 31 + (unsigned char)*s;
        }
        if (sum && sum != seen[i])
        {
            app_recent(d->path);
        }
        seen[i] = sum;
        s = strrchr(picked, '\\');
        if (s && !*d->path && !strcmp(d->base, s + 1))
        {
            app_recent(picked);
            *picked = 0;
        }
    }
}

/* ---- the menu ---- the old one looks at the tree's states, and calls these when one has to change */

short ew_menu_icheck(void *tree, int item, int on)
{
    (void)tree;
    items[item].ob_state = on ? items[item].ob_state | OS_CHECKED : items[item].ob_state & ~OS_CHECKED;
    ui_menu(item, !(items[item].ob_state & OS_DISABLED), on);
    return 1;
}

short ew_menu_ienable(void *tree, int item, int on)
{
    (void)tree;
    items[item].ob_state = on ? items[item].ob_state & ~OS_DISABLED : items[item].ob_state | OS_DISABLED;
    ui_menu(item, on, (items[item].ob_state & OS_CHECKED) != 0);
    return 1;
}

const char *engine_label(int cmd)
{
    static char b[LETTERS + 1];
    int n;
    strcpy(b, labels[cmd] + 2);
    for (n = strlen(b); n > 0 && b[n - 1] == ' '; n--)
    {
        b[n - 1] = 0;
    }
    return b;
}

int engine_flag(int cmd)
{
    return ((items[cmd].ob_state & OS_CHECKED) != 0) | (items[cmd].ob_state & OS_DISABLED ? 0 : 2);
}

static void make_items(void)
{
    int i;
    mtree = items;
    for (i = 1; i < NCMD; i++)
    {
        cmdobj[i] = i;
        items[i].ob_type = G_STRING;
        items[i].ob_spec.free_string = labels[i];
        memset(labels[i], ' ', LETTERS);
    }
    win_items = DOCUMENTS;
    font_items = 0;
}

/* called after each move of the cursor */
void ew_update_menu(DOC *d)
{
    update_menu(d);
    ui_sync(d);
}

/* ---- from main() of the old one ---- */

int engine_start(void)
{
    short in[11], out[57], a, b, c, e;
    long room;
    char in_cmd[256], in_tail[256];
    int i;
    in_cmd[0] = 0;
    ap_id = aes_info(2);
    progdir[0] = 'A' + Dgetdrv();
    progdir[1] = ':';
    Dgetpath(progdir + 2, 0);
    if (progdir[strlen(progdir) - 1] != '\\')
    {
        strcat(progdir, "\\");
    }
    if (shel_read(in_cmd, in_tail) && (in_cmd[1] == ':' || in_cmd[0] == '\\') && strrchr(in_cmd, '\\') && strlen(in_cmd) < sizeof progdir && Fattrib(in_cmd, 0, 0) >= 0)
    {
        strrchr(in_cmd, '\\')[1] = 0;          /* where the program is, whatever folder it was started in */
        strcpy(progdir, in_cmd);
    }
    pref_fsel = 0;
    load_prefs();
    pref_toolbar = 0;                           /* the form has its own */
    if (pref_date == DT_DOTS && pref_lang < 0)
    {
        pref_date = DT_SHORT;
    }
    set_language(LANG_EN);
    spell_lang = pref_spell >= 0 ? pref_spell : LANG_EN;
    phys_handle = graf_handle(&wchar, &hchar, &wbox, &hbox);
    vhandle = phys_handle;
    for (i = 0; i < 10; i++)
    {
        in[i] = 1;
    }
    in[10] = 2;
    has_gdos = vq_gdos() != 0;
    if (has_gdos)
    {
        in[0] = Getrez() + 2;
    }
    v_opnvwk(in, &vhandle, out);
    if (!vhandle)
    {
        alert(1, 3, AL_NO_VDI, AB_QUIT);
        return 0;
    }
    scr_w = out[0] + 1;
    scr_h = out[1] + 1;
    npens = out[13];
    dev_pixw = out[3] > 0 ? out[3] : 372;       /* thousandths of a millimetre; not every driver says it */
    dev_pixh = out[4] > 0 ? out[4] : 372;
    room = (long)Malloc(-1L);
    img_rgb_max = 0;
    if (tc_init())
    {
        img_rgb_max = room / 3 > 8000000L ? 8000000L : room / 3;
    }
    else if (room >= 2000000L && pal_init())
    {
        img_rgb_max = room / 4 > 8000000L ? 8000000L : room / 4;
    }
    img_lazy = 1;
    img_budget = room / 3 > 256000L ? room / 3 : 256000L;
    sys_asc = hchar >= 16 ? 13 : 6;
    if (appl_getinfo(AES_WINDOW, &a, &b, &c, &e) == 1)
    {
        native_bottom = (a & 0x0040) != 0;
        native_iconify = (a & 0x0080) && (c & 0x0001);
    }
    busy_ptr(1);
    fonts_load();
    vst_alignment(vhandle, 0, 0, &a, &a);
    vst_color(vhandle, 1);
    wind_get(0, WF_WORKXYWH, &desk.g_x, &desk.g_y, &desk.g_w, &desk.g_h);
    make_items();
    update_menu(NULL);
    busy_ptr(0);
    if (!has_gdos)
    {
        alert(1, 1, AL_NO_GDOS, AB_OK);
    }
    if (pref_live)
    {
        spell_ensure(1);
    }
    av_init();
    rx_port = rxs_open("EDWORD", ap_id, rexx_command, NULL);
    slots_clear();
    last_input = clock();
    return 1;
}

void engine_open(const char *path)
{
    open_path(path, ends_with(path, ".TXT") || ends_with(path, ".ASC"));
}

void engine_input(void)
{
    blink_wake();
    last_input = clock();
}

long engine_idle(int busy)
{
    long since = (long)(clock() - last_input) * 1000L / CLOCKS_PER_SEC;
    if (quit_now)
    {
        return 100;
    }
    rxs_idle(rx_port);
    if (bgprint_active())
    {
        bgprint_idle(since >= 300 ? 150 : 40);
    }
    if (!busy)
    {
        pictures_work();
        if (idle_work(0) && since >= 380)
        {
            idle_work(1);
        }
        blink_tick();
        autosave_tick();
        recent_tick();
    }
    return bgprint_active() || pictures_busy() ? 10 : 100;
}

int engine_message(short *msg)
{
    switch (msg[0])
    {
        case VA_START:
        case VA_DRAGACCWIND:
        case VA_PROTOSTATUS:
        case AP_DRAGDROP:
        case FONT_CHANGED:
            handle_msg(msg);
            return 1;
    }
    return 0;
}

void engine_bookmark(DOC *d, int n, int set)
{
    if (set)
    {
        bm_set(d, n);
    }
    else
    {
        bm_goto(d, n);
    }
}

void engine_end(void)
{
    if (vhandle <= 0 || vhandle == phys_handle)
    {
        return;
    }
    bgprint_finish();
    slots_clear();
    av_exit();
    display_restore();
    spell_free_all();
    thes_close();
    doc_clip_free();
    fonts_unload();
    v_clsvwk(vhandle);
    vhandle = 0;
}
