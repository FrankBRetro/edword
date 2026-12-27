/* The dialogs that the commands of the EdWord above wait for: what they ask is the same. Copyright (c) 2026 Francis C Bullen.
 * SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "FORMS.H"
#include <easy.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tos.h>
#include "BRIDGE.H"

/* ---- lengths ---- millimetres on the screen, points in the document. What has not been changed keeps its exact value */

static int to_mm(int points)
{
    return (int)((points * 254L + (points >= 0 ? 360 : -360)) / 720);
}

static int points_of(CONTROL *c, int before)
{
    int mm = (int)ctl_value(c);
    return mm == to_mm(before) ? before : (int)((mm * 720L + (mm >= 0 ? 127 : -127)) / 254);
}

static int page_of_cursor(DOC *d)
{
    return d->nlines ? d->lines[doc_find_line(d, d->cursor)].page : 0;
}

static int ask_number(const char *question, int *value, int low, int high)
{
    char b[12];
    int v;
    sprintf(b, "%d", *value);
    if (!app_ask(question, b, sizeof b))
    {
        return 0;
    }
    v = atoi(b);
    *value = v < low ? low : v > high ? high : v;
    return 1;
}

int dlg_wrapcol(DOC *d)
{
    int v = PS(d).wrapcol;
    if (!ask_number("Wrap after so many letters (0: only at the margin):", &v, 0, 250))
    {
        return 0;
    }
    PS(d).wrapcol = v;
    d->dirty = 1;
    return 1;
}

int dlg_size(int *size)
{
    return ask_number("Size in points, 4 to 150:", size, 4, 150);
}

int dlg_goto(DOC *d, int *page)
{
    char b[60];
    int v = *page + 1;
    sprintf(b, "Page, 1 to %d:", doc_npages(d));
    if (!ask_number(b, &v, 1, doc_npages(d)))
    {
        return 0;
    }
    *page = v - 1;
    return 1;
}

/* ---- the page ---- */

int dlg_page(DOC *d)
{
    PAGESET *p = &PS(d);
    PGFMT m;
    int page = page_of_cursor(d), what = d->a.novr ? 1 : 0, i, turned;
    if (answering(&frm_sheet))
    {
        return 0;
    }
    page_fmt(d, page, &m);
    for (i = 0; i < d->a.novr; i++)
    {
        PGOVR *o = &d->a.ovr[i];
        if (o->page == page)
        {
            what = o->following ? 2 : 1;
            break;
        }
        if (o->page < page && o->following)
        {
            what = 2;
        }
    }
    ctl_set(&sheet_paper, p->paper);
    ctl_set(&sheet_across, p->landscape != 0);
    ctl_set(&sheet_top, to_mm(m.mt));
    ctl_set(&sheet_bottom, to_mm(m.mb));
    ctl_set(&sheet_left, to_mm(m.ml));
    ctl_set(&sheet_right, to_mm(m.mr));
    ctl_set(&sheet_columns, m.cols);
    ctl_set(&sheet_gap, to_mm(m.colgap));
    ctl_set(&sheet_wrap, p->wrapcol);
    ctl_set(&sheet_what, what);
    if (!answer_of(&frm_sheet, d))
    {
        return 0;
    }
    turned = (int)ctl_value(&sheet_across);
    if (ctl_value(&sheet_paper) != p->paper || turned != (p->landscape != 0))
    {
        page_set_paper(p, (int)ctl_value(&sheet_paper), turned);
    }
    m.mt = points_of(&sheet_top, m.mt);
    m.mb = points_of(&sheet_bottom, m.mb);
    m.ml = points_of(&sheet_left, m.ml);
    m.mr = points_of(&sheet_right, m.mr);
    m.cols = (short)ctl_value(&sheet_columns);
    m.colgap = points_of(&sheet_gap, m.colgap);
    p->wrapcol = (short)ctl_value(&sheet_wrap);
    what = (int)ctl_value(&sheet_what);
    if (what)
    {
        page_ovr_set(d, page, what == 2, &m);
    }
    else
    {
        p->mt = m.mt;
        p->mb = m.mb;
        p->ml = m.ml;
        p->mr = m.mr;
        p->cols = m.cols;
        p->colgap = m.colgap;
        page_ovr_clear(d);
    }
    if (p->ml + p->mr > p->w - 85)              /* three centimetres of text at least */
    {
        p->ml = p->mr = (p->w - 85) / 2;
    }
    if (p->mt + p->mb > p->h - 85)
    {
        p->mt = p->mb = (p->h - 85) / 2;
    }
    d->dirty = 1;
    return 1;
}

int dlg_headfoot(DOC *d)
{
    HEADFOOT *h = &HF(d);
    if (answering(&frm_headfoot))
    {
        return 0;
    }
    ctl_set_text(&headfoot_head, h->text[0]);
    ctl_set_text(&headfoot_foot, h->text[1]);
    ctl_set(&headfoot_headside, h->just[0] % 3);
    ctl_set(&headfoot_footside, h->just[1] % 3);
    ctl_set(&headfoot_size, h->size);
    ctl_set(&headfoot_first, h->first);
    if (!answer_of(&frm_headfoot, d))
    {
        return 0;
    }
    if (strncmp(ctl_text(&headfoot_head), h->text[0], 56))
    {
        strcpy(h->text[0], ctl_text(&headfoot_head));
    }
    if (strncmp(ctl_text(&headfoot_foot), h->text[1], 56))
    {
        strcpy(h->text[1], ctl_text(&headfoot_foot));
    }
    h->just[0] = (unsigned char)ctl_value(&headfoot_headside);
    h->just[1] = (unsigned char)ctl_value(&headfoot_footside);
    h->size = (unsigned char)ctl_value(&headfoot_size);
    h->first = (unsigned char)ctl_value(&headfoot_first);
    d->dirty = 1;
    return 1;
}

int dlg_pagenum(DOC *d)
{
    int where = 1, looks = 1, side = 1, found = hf_pagenum_find(d, &where, &looks);
    if (answering(&frm_pagenum))
    {
        return 0;
    }
    if (found)
    {
        side = HF(d).just[where];
    }
    ctl_set(&pagenum_where, where);
    ctl_set(&pagenum_side, side);
    ctl_set(&pagenum_looks, looks);
    ctl_set(&pagenum_first, HF(d).first);
    ctl_enable(&pagenum_remove, found);
    if (!answer_of(&frm_pagenum, d))
    {
        return 0;
    }
    if (&frm_pagenum.ctl[frm_pagenum.result - 1] == &pagenum_remove)
    {
        hf_pagenum_clear(d);
        return 1;
    }
    hf_pagenum_set(d, (int)ctl_value(&pagenum_where), (int)ctl_value(&pagenum_side), (int)ctl_value(&pagenum_looks), L(S_PN_PAGE), L(S_PN_OF));
    HF(d).first = (unsigned char)ctl_value(&pagenum_first);
    d->dirty = 1;
    return 1;
}

int dlg_indents(DOC *d, int *left, int *first)
{
    int l, f;
    if (answering(&frm_indents))
    {
        return 0;
    }
    (void)d;
    ctl_set(&indents_left, to_mm(*left));
    ctl_set(&indents_first, to_mm(*first));
    if (!answer_of(&frm_indents, d))
    {
        return 0;
    }
    l = points_of(&indents_left, *left);
    f = points_of(&indents_first, *first);
    l = l < 0 ? 0 : l > 400 ? 400 : l;
    f = f < -l ? -l : f > 400 ? 400 : f;
    *left = l;
    *first = f;
    return 1;
}

/* ---- tables ---- */

static CONTROL *const wide[MAX_COLS] = { &tabset_w0, &tabset_w1, &tabset_w2, &tabset_w3, &tabset_w4, &tabset_w5, &tabset_w6, &tabset_w7, &tabset_w8, &tabset_w9, &tabset_w10, &tabset_w11 };

/* 1: yes, 0: no, or the command of a button for a row, a column or the table */
int dlg_table(DOC *d, int insert, int *rows, int *cols, short *w, int *border)
{
    CONTROL *by;
    int i;
    if (answering(insert ? &frm_newtab : &frm_tabset))
    {
        return 0;
    }
    if (insert)
    {
        ctl_set(&newtab_rows, *rows);
        ctl_set(&newtab_columns, *cols);
        ctl_set(&newtab_grid, *border);
        if (!answer_of(&frm_newtab, d))
        {
            return 0;
        }
        *rows = (int)ctl_value(&newtab_rows);
        *cols = (int)ctl_value(&newtab_columns);
        *border = (int)ctl_value(&newtab_grid);
        return 1;
    }
    ctl_set(&tabset_rows, *rows);
    ctl_set(&tabset_columns, *cols);
    ctl_set(&tabset_grid, *border);
    for (i = 0; i < MAX_COLS; i++)
    {
        ctl_hide(wide[i], i >= *cols);
        if (i < *cols)
        {
            ctl_set(wide[i], to_mm(w[i]));
        }
    }
    if (!answer_of(&frm_tabset, d))
    {
        return 0;
    }
    by = &frm_tabset.ctl[frm_tabset.result - 1];
    if (by != &tabset_ok)
    {
        return by == &tabset_rowins ? C_ROWINS : by == &tabset_rowdel ? C_ROWDEL : by == &tabset_colins ? C_COLINS : by == &tabset_coldel ? C_COLDEL : C_TBLDEL;
    }
    for (i = 0; i < *cols && i < MAX_COLS; i++)
    {
        int v = points_of(wide[i], w[i]);
        w[i] = v < 12 ? 12 : v;
    }
    *rows = (int)ctl_value(&tabset_rows);
    *cols = (int)ctl_value(&tabset_columns);
    *border = (int)ctl_value(&tabset_grid);
    return 1;
}

/* ---- pictures and drawings ---- */

int objprops_anchor;

static void length_out(CONTROL *c, long *twips, long least)
{
    int before = (int)(*twips / TWIPS), v;
    if (ctl_value(c) != to_mm(before))
    {
        v = points_of(c, before);
        *twips = (v < least ? least : v) * (long)TWIPS;
    }
}

/* 0: no, 1: yes, 2: delete it, 3: edit the drawing */
int dlg_objprops(DOC *d, OBJ *o)
{
    CONTROL *by;
    int page, drawn = o->type == OB_DRAW;
    if (answering(&frm_objprop))
    {
        return 0;
    }
    form_title(&frm_objprop, drawn ? "Drawing" : "Picture");
    ctl_set_text(&objprop_wrap, drawn ? "Goes over it\nGoes around its box\nGoes around its shape" : "Goes over it\nGoes around it");
    ctl_set(&objprop_left, to_mm((int)(o->x / TWIPS)));
    ctl_set(&objprop_top, to_mm((int)(o->y / TWIPS)));
    ctl_set(&objprop_wide, to_mm((int)(o->w / TWIPS)));
    ctl_set(&objprop_high, to_mm((int)(o->h / TWIPS)));
    ctl_set(&objprop_page, o->page + 1);
    ctl_set(&objprop_wrap, o->wrap == WR_NONE ? 0 : drawn && o->wrap == WR_SHAPE ? 2 : 1);
    ctl_set(&objprop_frame, o->border != 0);
    ctl_set(&objprop_moves, o->aid != 0);
    ctl_hide(&objprop_edit, !drawn);
    if (!answer_of(&frm_objprop, d))
    {
        return 0;
    }
    by = &frm_objprop.ctl[frm_objprop.result - 1];
    if (by == &objprop_remove)
    {
        return 2;
    }
    length_out(&objprop_left, &o->x, 0);
    length_out(&objprop_top, &o->y, 0);
    length_out(&objprop_wide, &o->w, 6);
    length_out(&objprop_high, &o->h, 6);
    page = (int)ctl_value(&objprop_page) - 1;
    o->page = page < 0 ? 0 : page > doc_npages(d) ? doc_npages(d) : page;
    o->wrap = ctl_value(&objprop_wrap) == 0 ? WR_NONE : ctl_value(&objprop_wrap) == 2 ? WR_SHAPE : WR_BOX;
    o->border = (short)ctl_value(&objprop_frame);
    objprops_anchor = (int)ctl_value(&objprop_moves);
    return by == &objprop_edit ? 3 : 1;
}

/* ---- about the document and the program ---- */

void dlg_summary(DOC *d)
{
    static CONTROL *const value[] = { &summary_v0, &summary_v1, &summary_v2, &summary_v3, &summary_v4, &summary_v5, &summary_v6, &summary_v7 };
    DSTATS s;
    long v[8];
    char b[50];
    int i;
    if (answering(&frm_summary))
    {
        return;
    }
    doc_layout(d);
    doc_stats(d, &s);
    v[0] = s.pages;
    v[1] = s.words;
    v[2] = s.chars;
    v[3] = s.chars_ns;
    v[4] = s.paras;
    v[5] = s.lines;
    v[6] = s.tables;
    v[7] = s.objects;
    sprintf(b, "%.31s", d->base);
    ctl_set_text(&summary_file, b);
    for (i = 0; i < 8; i++)
    {
        sprintf(b, "%ld", v[i]);
        ctl_set_text(value[i], b);
    }
    answer_of(&frm_summary, d);
}

void dlg_about(void)
{
    form_modal(&frm_about);
}

/* ---- text files ---- */

int dlg_textimport(int eol, int det, int *cs, int *join)
{
    static const int ends[] = { S_EOL_NONE, S_EOL_LF, S_EOL_CRLF, S_EOL_CR, S_EOL_MIXED };
    static const char *const set[] = { "", "Atari ST", "Windows", "UTF-8", "UTF-16" };
    char b[100];
    if (answering(&frm_asktext))
    {
        return 0;
    }
    sprintf(b, L(S_FOUND), L(ends[eol]), set[det]);
    ctl_set_text(&asktext_found, b);
    ctl_set(&asktext_letters, 0);
    ctl_set(&asktext_lines, 0);
    if (!answer_of(&frm_asktext, NULL))
    {
        return 0;
    }
    *cs = (int)ctl_value(&asktext_letters);     /* the list has them in the order of CS_AUTO, CS_ATARI... */
    *join = (int)ctl_value(&asktext_lines);
    return 1;
}

/* only a script asks for this one; the Export window has the choice for everybody else */
int dlg_textexport(int *crlf, int *cs)
{
    *crlf = 1;
    *cs = CS_ATARI;
    return 1;
}

/* ---- printing ---- */

int dlg_print(DOC *d, const char *printer, unsigned char *sel, int *copies, int *colour)
{
    int n = doc_npages(d), page = page_of_cursor(d), i;
    char b[60];
    if (answering(&frm_prn))
    {
        return 0;
    }
    sprintf(b, "%.42s", printer);
    ctl_set_text(&prn_printer, b);
    ctl_set(&prn_all, 1);
    ctl_set(&prn_from, 1);
    ctl_set(&prn_to, n);
    ctl_set(&prn_copies, *copies > 0 ? *copies : 1);
    ctl_set(&prn_colour, *colour);
    for (;;)
    {
        if (!answer_of(&frm_prn, d))
        {
            return 0;
        }
        memset(sel, 0, n);
        if (ctl_value(&prn_all))
        {
            memset(sel, 1, n);
        }
        else if (ctl_value(&prn_this))
        {
            sel[page < n ? page : n - 1] = 1;
        }
        else if (ctl_value(&prn_some))
        {
            page_list(ctl_text(&prn_list), n, sel);
        }
        else
        {
            for (i = (int)ctl_value(&prn_from); i <= ctl_value(&prn_to) && i <= n; i++)
            {
                sel[i - 1] = 1;
            }
        }
        for (i = 0; i < n && !sel[i]; i++)
        {
        }
        if (i < n)
        {
            break;
        }
        alert(1, 1, AL_NO_PAGES, AB_OK);
    }
    *copies = (int)ctl_value(&prn_copies);
    *colour = (int)ctl_value(&prn_colour);
    return 1;
}

/* ---- templates ---- */

int dlg_template(int *kind)
{
    if (answering(&frm_template))
    {
        return 0;
    }
    ctl_set(&template_kind, *kind);
    ctl_set_text(&template_name, tpl_name);
    ctl_set_text(&template_a1, tpl_addr[0]);
    ctl_set_text(&template_a2, tpl_addr[1]);
    ctl_set_text(&template_a3, tpl_addr[2]);
    ctl_set_text(&template_title, tpl_title);
    if (!answer_of(&frm_template, NULL))
    {
        return 0;
    }
    *kind = (int)ctl_value(&template_kind);
    strcpy(tpl_name, ctl_text(&template_name));
    strcpy(tpl_addr[0], ctl_text(&template_a1));
    strcpy(tpl_addr[1], ctl_text(&template_a2));
    strcpy(tpl_addr[2], ctl_text(&template_a3));
    strcpy(tpl_title, ctl_text(&template_title));
    return 1;
}

/* ---- preferences ---- */

void docdir_changed(void);

void prefs_open(void)
{
    static const int order[NDATEFMT_ST] = { DT_SHORT, DT_DOTS, DT_US, DT_ISO, DT_LONG, DT_DAYLONG };
    static const short dpi[] = { 0, 150, 300, 600, 1200 };
    char b[NDATEFMT_ST * 40], folder[42], *o = b;
    int i, keep = lay_keep;
    if (answering(&frm_setup))
    {
        return;
    }
    for (i = 0; i < NDATEFMT_ST; i++)
    {
        if (i)
        {
            *o++ = '\n';
        }
        fmt_now(o, order[i]);
        o += strlen(o);
    }
    ctl_set_text(&setup_date, b);
    for (i = 0; i < NDATEFMT_ST; i++)
    {
        if (order[i] == pref_date)
        {
            ctl_set(&setup_date, i);
        }
    }
    sprintf(folder, "%.40s", pref_docdir);
    ctl_set(&setup_display, pref_display);
    ctl_set(&setup_colours, colour_on);
    ctl_set_text(&setup_folder, folder);
    ctl_set(&setup_backup, pref_autosave);
    ctl_set(&setup_minutes, pref_asmin);
    ctl_set(pref_asmode ? &setup_itself : &setup_copy, 1);
    ctl_set(&setup_paper, pref_paper);
    ctl_set(&setup_across, pref_land);
    ctl_set(&setup_keep, lay_keep);
    ctl_set(&setup_dictionary, spell_lang);
    ctl_set(&setup_live, pref_live);
    ctl_set(&setup_text, pdf_text);
    ctl_set(&setup_pdf, pdf_scale - 1);
    for (i = 0; i < 5; i++)
    {
        if (dpi[i] == pref_prtdpi)
        {
            ctl_set(&setup_dpi, i);
        }
    }
    ctl_set(&setup_behind, pref_bgprint);
    if (!answer_of(&frm_setup, NULL))
    {
        return;
    }
    pref_date = order[ctl_value(&setup_date) < 0 ? 0 : ctl_value(&setup_date)];
    pref_display = (int)ctl_value(&setup_display);
    colour_on = (int)ctl_value(&setup_colours);
    pref_autosave = (int)ctl_value(&setup_backup);
    pref_asmin = (int)ctl_value(&setup_minutes);
    pref_asmode = (int)ctl_value(&setup_itself);
    pref_paper = (int)ctl_value(&setup_paper);
    pref_land = (int)ctl_value(&setup_across);
    lay_keep = (int)ctl_value(&setup_keep);
    pref_live = (int)ctl_value(&setup_live);
    pdf_text = (int)ctl_value(&setup_text);
    pdf_scale = (int)ctl_value(&setup_pdf) + 1;
    pref_prtdpi = dpi[ctl_value(&setup_dpi) < 0 ? 0 : ctl_value(&setup_dpi)];
    pref_bgprint = (int)ctl_value(&setup_behind);
    if (strcmp(folder, ctl_text(&setup_folder)))
    {
        strcpy(pref_docdir, ctl_text(&setup_folder));
        docdir_changed();
    }
    if (ctl_value(&setup_dictionary) != spell_lang)
    {
        spell_unload_main();
        spell_lang = (int)ctl_value(&setup_dictionary);
    }
    prefs_done(ui_lang, keep);
}
