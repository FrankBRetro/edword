/* The windows beside the documents: find and replace, spelling, thesaurus, import, export, fonts. What they do with a document is as in the EdWord
 * above. Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "FORMS.H"
#include <formlow.h>
#include <easy.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BRIDGE.H"

/* a document whose codes were edited gets them first */
static DOC *ready(DOC *d)
{
    if (d && d->view != VIEW_DOC && d->view != VIEW_PREVIEW && d->cv.dirty)
    {
        apply_codes(d);
    }
    return d && !d->iconified ? d : NULL;
}

static void show(DOC *d)
{
    if (d && d->used)
    {
        ui_sync(d);
    }
}

/* a file that belongs to EdWord: in this program's folder, or in the one above it, where the other EdWord is */
static void own_file(char *path, const char *name)
{
    int n;
    sprintf(path, "%s%s", progdir, name);
    if (file_exists(path))
    {
        return;
    }
    n = strlen(progdir) - 1;
    while (n > 0 && progdir[n - 1] != '\\')
    {
        n--;
    }
    if (n > 0)
    {
        sprintf(path + n, "%s", name);
        if (file_exists(path))
        {
            return;
        }
    }
    sprintf(path, "%s%s", progdir, name);
}

/* the first time at the bottom right, so that the text it is about can be seen; after that where it was */
static void show_low(FORM *f)
{
    char n[40];
    int w = f->w * app_cw / 8 + 8, h = f->h * app_ch / 16 + 2 * app_ch;
    sprintf(n, "window %s", f->name);
    if (!f->win && !setting_text(n, NULL))
    {
        form_place(f, desk.g_x + desk.g_w - w - 24, desk.g_y + desk.g_h - h - 2 * app_ch, w, h);
    }
    form_show(f);
}

/* ---- find and replace ---- */

static int flags(void)
{
    return (ctl_value(&seek_case) ? FIND_CASE : 0) | (ctl_value(&seek_word) ? FIND_WORD : 0) | (ctl_value(&seek_back) ? FIND_BACK : 0);
}

/* from the cursor or behind what is picked, and once around the end */
static int find_from_here(DOC *d, int how)
{
    const char *what = ctl_text(&seek_what);
    long from = d->cursor, a, b, s, e;
    if (!*what)
    {
        return 0;
    }
    if (doc_sel(d, &a, &b))
    {
        from = how & FIND_BACK ? a : b;
    }
    s = find_next(d, from, what, how, &e);
    if (s < 0)
    {
        s = find_next(d, how & FIND_BACK ? d->len : 0, what, how, &e);
    }
    ctl_set_text(&seek_status, s < 0 ? L(S_NOT_FOUND) : "");
    if (s < 0)
    {
        return 0;
    }
    select_range(d, s, e);
    show(d);
    return 1;
}

void find_open(DOC *d)
{
    long a, b;
    char s[41];
    int n = 0;
    if (!frm_seek.win && doc_sel(d, &a, &b) && b - a < 40)
    {
        while (a < b && !ISEND(d->text[a].ch))
        {
            s[n++] = d->text[a++].ch;
        }
        s[n] = 0;
        ctl_set_text(&seek_what, s);
    }
    show_low(&frm_seek);
    ctl_focus(&seek_what);
}

void find_again_dir(DOC *d, int back)
{
    if (!*ctl_text(&seek_what))
    {
        find_open(d);
        return;
    }
    if (!find_from_here(d, (flags() & ~FIND_BACK) | (back ? FIND_BACK : 0)) && !frm_seek.win)
    {
        app_say(L(S_NOT_FOUND));
    }
}

void find_again(DOC *d)
{
    find_again_dir(d, 0);
}

void on_find_next(FORM *f, CONTROL *c)
{
    DOC *d = ready(active_doc());
    (void)f;
    (void)c;
    if (d)
    {
        engine_input();
        find_from_here(d, flags());
    }
}

void on_find_one(FORM *f, CONTROL *c)
{
    DOC *d = ready(active_doc());
    const char *what = ctl_text(&seek_what), *with = ctl_text(&seek_with);
    long a, b, e;
    (void)f;
    (void)c;
    if (!d || !*what)
    {
        return;
    }
    engine_input();
    if (doc_sel(d, &a, &b) && find_next(d, a, what, flags() & ~FIND_BACK, &e) == a && e == b)
    {
        doc_replace(d, a, b, with);
        d->cursor = a + strlen(with);
        d->anchor = -1;
        after_edit(d, a);
    }
    find_from_here(d, flags());
}

void on_find_all(FORM *f, CONTROL *c)
{
    DOC *d = ready(active_doc());
    const char *what = ctl_text(&seek_what);
    char b[80];
    int n;
    (void)f;
    (void)c;
    if (!d || !*what)
    {
        return;
    }
    engine_input();
    busy_ptr(1);
    n = find_replace_all(d, what, ctl_text(&seek_with), flags(), 0);
    busy_ptr(0);
    if (n)
    {
        doc_changed(d);
    }
    sprintf(b, L(S_N_REPLACED), n);
    ctl_set_text(&seek_status, b);
    show(d);
}

/* ---- spelling ---- */

static struct
{
    DOC *d;
    long at, end, from, start;                  /* the word; where to go on; where it all began */
    int guesses, around, done;
    char word[WORDMAX], guess[6][WORDMAX];
} sp;

int spell_ensure(int quiet)
{
    char path[300];
    int ok;
    if (!spell_main_loaded())
    {
        own_file(path, spell_dic_name(spell_lang));
        busy_begin(L(S_LOADING_DIC));
        ok = spell_load_main(path);
        busy_end();
        if (!ok)
        {
            if (!quiet)
            {
                alert(1, 3, AL_NO_DIC, AB_OK);
            }
            if (!spell_nuser)
            {
                return 0;
            }
        }
    }
    if (!spell_nuser)
    {
        own_file(path, "USER.UDC");
        spell_user_load(path, 1);
        update_menu(top_doc());
    }
    return 1;
}

DOC *spell_doc(void)
{
    return frm_spl.win ? sp.d : NULL;
}

void spell_close(void)
{
    if (frm_spl.win)
    {
        form_close(&frm_spl);
    }
}

static void can_change(int on)
{
    ctl_enable(&spl_change, on);
    ctl_enable(&spl_skip, on);
    ctl_enable(&spl_never, on);
    ctl_enable(&spl_learn, on && spell_active >= 0);
}

/* the next word that is not in the dictionaries. From the end it goes on at the beginning, up to where it started */
static void next_word(void)
{
    char b[6 * WORDMAX + 60], *o = b;
    long at, end = 0;
    int i;
    busy_ptr(1);
    at = spell_next(sp.d, sp.from, &end, sp.word);
    if (at < 0 && !sp.around && sp.start > 0)
    {
        sp.around = 1;
        at = spell_next(sp.d, 0, &end, sp.word);
    }
    if (sp.around && at >= sp.start)
    {
        at = -1;
    }
    busy_ptr(0);
    *b = 0;
    if (at < 0)
    {
        sp.done = 1;
        ctl_set_text(&spl_status, L(S_SPELL_DONE));
        ctl_set_text(&spl_word, "");
        ctl_set_text(&spl_guess, "");
        can_change(0);
        return;
    }
    sp.at = at;
    sp.end = end;
    select_range(sp.d, at, end);
    show(sp.d);
    busy_ptr(1);
    sp.guesses = spell_suggest(sp.word, sp.guess, 6);
    busy_ptr(0);
    for (i = 0; i < sp.guesses; i++)
    {
        o += sprintf(o, "%s%s", i ? "\n" : "", sp.guess[i]);
    }
    ctl_set_text(&spl_guess, b);
    ctl_set_text(&spl_word, sp.guesses ? sp.guess[0] : sp.word);
    sprintf(b, "%s  %.31s", L(S_NOT_IN_DIC), sp.word);
    ctl_set_text(&spl_status, b);
    can_change(1);
}

/* 0: the text is another one by now, so it looks again */
static int still_there(void)
{
    long i, n = strlen(sp.word);
    int same = sp.d && sp.d->used && !sp.done;
    if (!same)
    {
        return 0;
    }
    same = sp.end <= sp.d->len && sp.end - sp.at == n;
    for (i = 0; same && i < n; i++)
    {
        same = sp.d->text[sp.at + i].ch == (unsigned char)sp.word[i];
    }
    if (!same)
    {
        sp.from = sp.at <= sp.d->len ? sp.at : sp.d->len;
        next_word();
    }
    return same;
}

void spell_run(DOC *d)
{
    long a, b;
    if (!spell_ensure(0) || !ready(d))
    {
        return;
    }
    sp.d = d;
    sp.around = sp.done = 0;
    sp.start = sp.from = doc_sel(d, &a, &b) ? a : d->cursor;
    show_low(&frm_spl);
    next_word();
}

void on_spell_guess(FORM *f, CONTROL *c)
{
    int i = (int)ctl_value(c);
    (void)f;
    if (i >= 0 && i < sp.guesses)
    {
        ctl_set_text(&spl_word, sp.guess[i]);
    }
}

void on_spell_change(FORM *f, CONTROL *c)
{
    const char *with = ctl_text(&spl_word);
    long more;
    (void)f;
    (void)c;
    engine_input();
    if (!still_there())
    {
        return;
    }
    if (strcmp(with, sp.word))
    {
        more = (long)strlen(with) - (sp.end - sp.at);
        doc_replace(sp.d, sp.at, sp.end, with);
        sp.d->cursor = sp.at + strlen(with);
        sp.d->anchor = -1;
        after_edit(sp.d, sp.at);
        sp.start += sp.at < sp.start ? more : 0;
        sp.end += more;
    }
    sp.from = sp.end;
    next_word();
}

static void leave_word(int how)
{
    engine_input();
    if (!still_there())
    {
        return;
    }
    if (how == 1)
    {
        spell_ignore(sp.word);
    }
    if (how == 2)
    {
        spell_user_add(sp.word);
        update_menu(sp.d);
    }
    if (how)
    {
        refresh_text(sp.d);
    }
    sp.from = sp.end;
    next_word();
}

void on_spell_skip(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    leave_word(0);
}

void on_spell_always(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    leave_word(1);
}

void on_spell_learn(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    leave_word(2);
}

/* the menu of an underlined word */
void live_popup(DOC *d, long a, long b, short mx, short my)
{
    char word[WORDMAX], guess[6][WORDMAX];
    const char *items[10];
    int n, i, k = 0;
    if (b - a >= WORDMAX)
    {
        return;
    }
    for (i = 0; i < b - a; i++)
    {
        word[i] = d->text[a + i].ch;
    }
    word[b - a] = 0;
    busy_ptr(1);
    n = spell_suggest(word, guess, 6);
    busy_ptr(0);
    for (i = 0; i < n; i++)
    {
        items[k++] = guess[i];
    }
    if (!n)
    {
        items[k++] = L(S_NO_SUGGESTIONS);
    }
    items[k] = "-";
    items[k + 1] = L(S_IGNORE_ALL);
    items[k + 2] = L(S_ADD_TO_DIC);
    i = popup(items, k + 3, -1, mx, my + hchar);
    if (i >= 0 && i < n)
    {
        doc_replace(d, a, b, guess[i]);
        d->cursor = a + strlen(guess[i]);
        d->anchor = -1;
        after_edit(d, a);
    }
    else if (i == k + 1)
    {
        spell_ignore(word);
        refresh_text(d);
    }
    else if (i == k + 2)
    {
        if (spell_active < 0)
        {
            spell_ensure(1);
        }
        spell_user_add(word);
        refresh_text(d);
        update_menu(d);
    }
}

/* ---- thesaurus ---- */

static struct
{
    DOC *d;
    long a, b;
    THSRES r;
} th;

static void meaning(int m)
{
    char b[THS_SYN * WORDMAX + 1], *o = b;
    int i;
    *b = 0;
    if (m >= 0 && m < th.r.nsense)
    {
        for (i = 0; i < th.r.nsyn[m]; i++)
        {
            o += sprintf(o, "%s%s", i ? "\n" : "", th.r.syn[m][i]);
        }
        if (th.r.nsyn[m])
        {
            ctl_set_text(&thesaur_with, th.r.syn[m][0]);
        }
    }
    ctl_set_text(&thesaur_same, b);
}

static void look_up(void)
{
    static const char kinds[] = "nvar";
    static const int name[] = { S_POS_N, S_POS_V, S_POS_A, S_POS_R };
    char b[THS_SENSES * 70 + 1], *o = b, path[300];
    const char *k;
    int i;
    if (!thes_ready())
    {
        own_file(path, "EDWORD.THS");
        if (!thes_open(path))
        {
            alert(1, 3, AL_NO_THS, AB_OK);
            return;
        }
    }
    busy_ptr(1);
    thes_lookup(ctl_text(&thesaur_word), &th.r);
    busy_ptr(0);
    *b = 0;
    for (i = 0; i < th.r.nsense; i++)
    {
        k = strchr(kinds, th.r.pos[i]);
        o += sprintf(o, "%s%s %.39s", i ? "\n" : "", k && *k ? L(name[k - kinds]) : "", th.r.gloss[i]);
    }
    ctl_set_text(&thesaur_means, b);
    *b = 0;
    if (!th.r.nsense)
    {
        sprintf(b, L(S_TH_NONE), ctl_text(&thesaur_word));
        ctl_set_text(&thesaur_with, "");
    }
    else if (strcmp(th.r.word, ctl_text(&thesaur_word)))
    {
        sprintf(b, L(S_TH_BASE), th.r.word);
    }
    ctl_set_text(&thesaur_status, b);
    if (th.r.nsense)
    {
        ctl_set(&thesaur_means, 0);
    }
    meaning(0);
}

void thes_run(DOC *d)
{
    long a, b, at;
    char w[WORDMAX];
    if (!ready(d))
    {
        return;
    }
    at = doc_sel(d, &a, &b) ? a : d->cursor;
    if (!word_at(d, at, &a, &b, w, WORDMAX) && !(at > 0 && word_at(d, at - 1, &a, &b, w, WORDMAX)))
    {
        a = b = at;
        *w = 0;
    }
    th.d = d;
    th.a = a;
    th.b = b;
    if (b > a)
    {
        select_range(d, a, b);
    }
    ctl_set_text(&thesaur_word, w);
    ctl_set_text(&thesaur_with, "");
    ctl_set_text(&thesaur_status, "");
    ctl_set_text(&thesaur_means, "");
    ctl_set_text(&thesaur_same, "");
    show_low(&frm_thesaur);
    if (*w)
    {
        look_up();
    }
}

void on_thes_look(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    look_up();
}

void on_thes_meaning(FORM *f, CONTROL *c)
{
    (void)f;
    meaning((int)ctl_value(c));
}

void on_thes_word(FORM *f, CONTROL *c)
{
    char b[WORDMAX];
    (void)f;
    ctl_set_text(&thesaur_with, ctl_line(c, b, sizeof b));
}

void on_thes_again(FORM *f, CONTROL *c)         /* a double click: what is there for this one? */
{
    char b[WORDMAX];
    (void)f;
    ctl_set_text(&thesaur_word, ctl_line(c, b, sizeof b));
    look_up();
}

void on_thes_use(FORM *f, CONTROL *c)
{
    char w[WORDMAX];
    DOC *d = th.d;
    unsigned char first;
    (void)c;
    strcpy(w, ctl_text(&thesaur_with));
    if (!d || !d->used || !*w || th.b <= th.a || th.b > d->len)
    {
        return;
    }
    engine_input();
    first = d->text[th.a].ch;
    if (st_isalpha(first) && st_upper(first) == first)
    {
        *w = st_upper(*w);
    }
    doc_replace(d, th.a, th.b, w);
    th.b = th.a + strlen(w);
    d->cursor = th.b;
    d->anchor = th.a;
    after_edit(d, th.a);
    form_close(f);
}

/* ---- import and export ---- */

static void import_state(void)
{
    int type = (int)ctl_value(&imp_type), text = type == 0 || type == 1 + FT_TEXT;
    ctl_enable(&imp_letters, text || type == 1 + FT_MD);
    ctl_enable(&imp_lines, text);
    if (!active_doc())
    {
        ctl_set(&imp_into, 0);
    }
    ctl_enable(&imp_into, active_doc() != NULL);
}

void import_open(void)
{
    form_show(&frm_imp);
    import_state();
}

void on_import_type(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    import_state();
}

void on_import_front(FORM *f, CONTROL *c)
{
    (void)c;
    if (f->in_front)
    {
        import_state();
    }
}

static const char *leaf(const char *path)
{
    const char *s = strrchr(path, '\\');
    return s ? s + 1 : path;
}

void on_import_go(FORM *f, CONTROL *c)
{
    char path[256], b[120];
    int type = (int)ctl_value(&imp_type);
    DOC *into = ctl_value(&imp_into) ? ready(active_doc()) : NULL;
    (void)f;
    (void)c;
    if (!ask_file(L(S_FS_IMPORT), "*.*", NULL, path))
    {
        return;
    }
    if (read_into(path, type ? type - 1 : FT_AUTO, (int)ctl_value(&imp_letters), (int)ctl_value(&imp_lines), into, 0))
    {
        sprintf(b, L(S_XF_READ), leaf(path));
    }
    else
    {
        strcpy(b, L(S_XF_FAILED));
    }
    b[38] = 0;
    ctl_set_text(&imp_status, b);
    show(into);
}

static void export_state(void)
{
    int type = (int)ctl_value(&exp_type), text = type == FT_TEXT || type == FT_MD;
    DOC *d = active_doc();
    char b[40];
    ctl_enable(&exp_letters, text);
    ctl_enable(&exp_lines, text);
    ctl_enable(&exp_dpi, type == FT_PDF);
    ctl_enable(&exp_text, type == FT_PDF);
    ctl_enable(&exp_go, d != NULL);
    sprintf(b, "%.38s", d ? d->base : L(S_XF_NODOC));
    ctl_set_text(&exp_doc, b);
}

void export_open(void)
{
    if (!frm_exp.win)
    {
        ctl_set(&exp_dpi, pdf_scale - 1);
        ctl_set(&exp_text, pdf_text);
        ctl_set_text(&exp_status, "");
    }
    form_show(&frm_exp);
    export_state();
}

void on_export_type(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    ctl_set_text(&exp_status, ctl_value(&exp_type) == FT_TEXT ? L(S_XF_STYLES) : "");
    export_state();
}

void on_export_front(FORM *f, CONTROL *c)
{
    (void)c;
    if (f->in_front)
    {
        export_state();
    }
}

void on_export_go(FORM *f, CONTROL *c)
{
    char name[40], b[120];
    DOC *d = ready(active_doc());
    (void)f;
    (void)c;
    if (!d)
    {
        return;
    }
    *name = 0;
    pdf_scale = (int)ctl_value(&exp_dpi) + 1;
    pdf_text = (int)ctl_value(&exp_text);
    if (export_doc(d, (int)ctl_value(&exp_type), !ctl_value(&exp_lines), (int)ctl_value(&exp_letters) + CS_ATARI, name))
    {
        sprintf(b, L(S_XF_DONE), name);
    }
    else if (*name)
    {
        strcpy(b, L(S_XF_FAILED));
    }
    else
    {
        return;
    }
    b[38] = 0;
    ctl_set_text(&exp_status, b);
}

void xfer_refresh(void)
{
}

/* ---- fonts ---- */

static int fonts_filled;

static int points(void)
{
    char b[8];
    int n = atoi(ctl_line(&fnt_size, b, sizeof b));
    return n ? n : 12;
}

void fontsel_sync(void)
{
}

void fontsel_open(void)
{
    static const short in_list[] = { 6, 8, 9, 10, 11, 12, 14, 16, 18, 20, 24, 28, 36, 48, 72 };
    DOC *d = active_doc();
    char *b, *o;
    int i;
    if (!fonts_filled && (b = o = malloc(nfonts * 36 + 1)) != NULL)
    {
        *b = 0;
        for (i = 0; i < nfonts; i++)
        {
            o += sprintf(o, "%s%s", i ? "\n" : "", fonts[i].name);
        }
        ctl_set_text(&fnt_font, b);
        free(b);
        fonts_filled = 1;
    }
    if (d)
    {
        ctl_set(&fnt_font, d->ins.font);
        for (i = 0; i < 14 && in_list[i] < d->ins.size; i++)
        {
        }
        ctl_set(&fnt_size, i);
        ctl_set(&fnt_bold, (d->ins.attr & A_BOLD) != 0);
        ctl_set(&fnt_italic, (d->ins.attr & A_ITALIC) != 0);
        ctl_set(&fnt_under, (d->ins.attr & A_UNDER) != 0);
    }
    form_show(&frm_fnt);
}

void on_fonts_look(FORM *f, CONTROL *c)
{
    (void)f;
    (void)c;
    ctl_redraw(&fnt_sample);
}

static int attributes(void)
{
    return (ctl_value(&fnt_bold) ? A_BOLD : 0) | (ctl_value(&fnt_italic) ? A_ITALIC : 0) | (ctl_value(&fnt_under) ? A_UNDER : 0);
}

void on_fonts_draw(FORM *f, CONTROL *c)
{
    GRECT r;
    int x, y, w, h, ox, oy, font = (int)ctl_value(&fnt_font);
    short corner[4];
    (void)f;
    if (font < 0 || font >= nfonts)
    {
        return;
    }
    ctl_rect(c, &r);
    draw_area(&x, &y, &w, &h);
    draw_origin(&ox, &oy);
    corner[0] = x + ox;
    corner[1] = y + oy;
    corner[2] = x + ox + w - 1;
    corner[3] = y + oy + h - 1;
    sample_text(font, points(), attributes(), r.x + 8, r.y, r.h, corner);
}

void on_fonts_use(FORM *f, CONTROL *c)
{
    DOC *d = ready(active_doc());
    int font = (int)ctl_value(&fnt_font);
    (void)f;
    (void)c;
    if (!d || font < 0)
    {
        return;
    }
    engine_input();
    apply_style(d, AP_FONT, font);
    apply_style(d, AP_SIZE, points());
    apply_style(d, AP_ATTRS, attributes());
    show(d);
}

/* ---- what the documents ask about these windows ---- */

static int is_ours(short win)
{
    return ui_window(win);
}

static void no_message(short *msg)
{
    (void)msg;
}

static void no_click(short x, short y, short clicks)
{
    (void)x;
    (void)y;
    (void)clicks;
}

static void no_key(short ks, short key)
{
    (void)ks;
    (void)key;
}

static void shut(void)
{
}

static void doc_gone(DOC *d)
{
    if (sp.d == d)
    {
        spell_close();
        sp.d = NULL;
    }
    if (th.d == d)
    {
        th.d = NULL;
        if (frm_thesaur.win)
        {
            form_close(&frm_thesaur);
        }
    }
}

static void nothing_gone(DOC *d)
{
    (void)d;
}

static int none(short win)
{
    (void)win;
    return 0;
}

const TOOL spell_tool = { is_ours, no_message, no_click, no_key, shut, doc_gone };
const TOOL find_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
const TOOL thes_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
const TOOL import_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
const TOOL export_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
const TOOL fontsel_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
const TOOL prefs_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
const TOOL theme_tool = { none, no_message, no_click, no_key, shut, nothing_gone };
