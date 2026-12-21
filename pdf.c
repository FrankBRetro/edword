/* Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see LICENSE) */
/*
 * pdf.c - write a document as PDF 1.4, one bitmap image per page
 *
 * The platform layer draws each page (in bands) with the same GDOS fonts
 * used on screen, so the PDF looks exactly like the screen. Pages that
 * only use black text become 1-bit images; pages with coloured text
 * become 4-bit indexed images. Images are RunLength compressed and
 * streamed band by band, so memory use stays small.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "wp.h"

#ifndef EDLITE
static void plog(PDFOUT *o, const char *fmt, ...)
{
    char buf[160];
    va_list ap;
    if (!o->log) return;
    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    o->log(o->ctx, buf);
}

static void rle_row(FILE *f, const unsigned char *s, long n, long *cnt)
{
    long i = 0;
    while (i < n) {
        long r = 1;
        while (i + r < n && r < 128 && s[i + r] == s[i]) r++;
        if (r >= 2) {
            fputc((int)(257 - r), f);
            fputc(s[i], f);
            *cnt += 2;
            i += r;
        } else {
            long j = i + 1;
            while (j < n && j - i < 128 && !(j + 1 < n && s[j] == s[j + 1])) j++;
            fputc((int)(j - i - 1), f);
            fwrite(s + i, 1, j - i, f);
            *cnt += 1 + j - i;
            i = j;
        }
    }
}

#endif
/* the printer's inks for colour pictures, if the page has one */
unsigned page_inks(DOC *d, int page)
{
    int i;
    for (i = 0; i < d->a.nobj; i++) {
        OBJ *o = &d->a.objs[i];
        if (o->page == page && o->type == OB_IMG && o->img >= 0 && o->img < d->nimg &&
            (d->imgs[o->img].rgb || (d->imgs[o->img].link && d->imgs[o->img].colour))) return PRT_INKS;
    }
    return 0;
}

/* which colours does a page use? bit c set for colour c */
unsigned page_colours(DOC *d, int page)
{
    unsigned m = 0;
    long li, k;
    int i;
    for (li = 0; li < d->nlines; li++) {
        LINE *ln = &d->lines[li];
        if (ln->page != page) continue;
        if (ln->mark && ln->len) {
            CELL *c = &d->text[ln->start];
            if (c->color < NCOLORS) m |= 1u << c->color;
        }
        for (k = ln->start; k < ln->start + ln->len; k++) {
            CELL *c = &d->text[k];
            if ((c->ch > ' ' || c->ch == '\t') && c->color < NCOLORS) m |= 1u << c->color;
        }
    }
    for (li = 0; li < d->nrows; li++)
        if (d->rows[li].page == page) m |= 1;              /* table lines */
    for (i = 0; i < d->a.nobj; i++) {
        OBJ *o = &d->a.objs[i];
        if (o->page != page) continue;
        if (o->type == OB_IMG || o->border) m |= 1;
        for (k = 0; k < o->nsh; k++) if (o->sh[k].color < NCOLORS) m |= 1u << o->sh[k].color;
    }
    if (hf_visible(d, 0, page) || hf_visible(d, 1, page)) m |= 1;   /* black */
    for (i = 0; i < d->a.ntbl; i++)                                   /* charts */
        if (CHARTS && d->a.tbls[i].chart && d->cbox[i].page == page) {
            static CHDATA cd;
            int n = 0, k2;
            if (chart_data(d, i, &cd))
                n = d->a.tbls[i].chart == CH_PIE || d->a.tbls[i].chart == CH_PIE3D ? cd.ncat : cd.nser;
            m |= 1;
            for (k2 = 0; k2 < n; k2++) m |= 1u << chart_color(k2);
        }
    return m;
}

#ifndef EDLITE
/* colour pictures go in as images of their own, under the page */
static int rgb_obj(DOC *d, const OBJ *ob)
{
    if (ob->type != OB_IMG || ob->img < 0 || ob->img >= d->nimg) return 0;
    if (d->imgs[ob->img].link && !d->imgs[ob->img].bits) return d->imgs[ob->img].colour;    /* (let go for now) */
    return d->imgs[ob->img].rgb != NULL;
}

static void write_rgb_image(FILE *f, int num, const IMG *im, long *cnt)
{
    static const unsigned char white[3] = { 255, 255, 255 };
    long y;
    if (!im->rgb) {                             /* its file has gone: a white dot */
        fprintf(f, "%d 0 obj\n<< /Type /XObject /Subtype /Image /Width 1 /Height 1 /ColorSpace /DeviceRGB "
                   "/BitsPerComponent 8 /Length %d 0 R >>\nstream\n", num, num + 1);
        fwrite(white, 1, 3, f);
        fputs("\nendstream\nendobj\n", f);
        *cnt = 3;
        return;
    }
    fprintf(f, "%d 0 obj\n<< /Type /XObject /Subtype /Image /Width %d /Height %d /ColorSpace /DeviceRGB "
               "/BitsPerComponent 8 /Filter /RunLengthDecode /Length %d 0 R >>\nstream\n", num, im->w, im->h, num + 1);
    *cnt = 0;
    for (y = 0; y < im->h; y++) rle_row(f, im->rgb + y * (long)im->w * 3, (long)im->w * 3, cnt);
    fputc(128, f);
    (*cnt)++;
    fputs("\nendstream\nendobj\n", f);
}

#endif
const char *const pdf_res_name[NPDFRES] = { "", "150", "300", "600", "1200" };
static const short pdf_res_dpi[NPDFRES] = { 0, 150, 300, 600, 1200 };

/* the whole multiple of the screen's pixels nearest the chosen dpi: the
 * pages are drawn at that and the pictures kept at it */
int pdf_res_scale(int choice)
{
    long dpi, s;
    if (choice < 2 || choice > NPDFRES || dev_pixw <= 0) return 1;
    dpi = pdf_res_dpi[choice - 1];
    s = (dpi * dev_pixw + 12700L) / 25400L;
    return s < 1 ? 1 : s > 16 ? 16 : (int)s;
}


#ifndef EDLITE /* EdWord Lite: PDF comes from printing to XGDOS */
#include "pdfw.h"

/* ---- the text as text -------------------------------------------------------
 *
 * Each word is placed where the layout put it, in the standard PDF font
 * nearest its GDOS font (Helvetica, Times or Courier, which every PDF
 * reader has), stretched or squeezed (Tz) to the width it has on screen,
 * so nothing moves however different the two fonts' widths are. Lines,
 * underlines, bullets and leaders are drawn as lines; pictures, drawings
 * and charts stay pictures. Positions are in 1/100 point. */

static FILE *cf;                        /* the content stream ...          */
static long clen;                       /* ... and its length so far       */
static int  cur_font, cur_size, cur_rgb, colour_on_pdf;
static long cur_tz, page_hc;            /* Tz in 1/10 %; page height       */
static signed char fam[MAX_FONTS];      /* 0 Helvetica, 1 Times, 2 Courier */

static const char *const base14[12] = {
    "Helvetica", "Helvetica-Bold", "Helvetica-Oblique", "Helvetica-BoldOblique",
    "Times-Roman", "Times-Bold", "Times-Italic", "Times-BoldItalic",
    "Courier", "Courier-Bold", "Courier-Oblique", "Courier-BoldOblique"
};

static long cx(long px) { return px * dev_pixw * 36L / 127L; }   /* pixels to 1/100 pt */
static long cy(long px) { return px * dev_pixh * 36L / 127L; }

static void cput(const char *s) { fputs(s, cf); clen += (long)strlen(s); }

static void cnum(long v)                /* "12.34 " */
{
    char b[24];
    int neg = v < 0;
    if (neg) v = -v;
    if (v % 100) sprintf(b, "%s%ld.%02ld ", neg ? "-" : "", v / 100, v % 100);
    else sprintf(b, "%s%ld ", neg ? "-" : "", v / 100);
    cput(b);
}

static int family(int font)
{
    static const char *const mono[] = { "courier", "mono", "typewriter", "fixed", "system", "terminal", "monaco",
                                        "gothic", "pica", "elite", NULL };
    static const char *const serif[] = { "times", "roman", "dutch", "serif", "garamond", "baskerville", "palatino",
                                         "century", "book", "bodoni", "georgia", "schoolbook", "caslon", "goudy",
                                         "bembo", "souvenir", "charter", "cooper", NULL };
    char n[40];
    int i;
    if (font < 0 || font >= nfonts) return 0;
    for (i = 0; fonts[font].name[i] && i < 39; i++) {
        char c = fonts[font].name[i];
        n[i] = (char)(c >= 'A' && c <= 'Z' ? c + 32 : c);
    }
    n[i] = 0;
    if (fonts[font].id == 1) return 2;                      /* the system font */
    for (i = 0; mono[i]; i++) if (strstr(n, mono[i])) return 2;
    if (strstr(n, "sans")) return 0;
    for (i = 0; serif[i]; i++) if (strstr(n, serif[i])) return 1;
    return 0;
}

static int font_index(int font, int attr)
{
    int f = font >= 0 && font < MAX_FONTS ? fam[font] : 0;
    return f * 4 + (attr & A_BOLD ? 1 : 0) + (attr & A_ITALIC ? 2 : 0);
}

static int char_w(int fi, unsigned char c)  /* 1/1000 em */
{
    int t, w;
    if (fi >= 8 || c < 32) return 600;
    t = fi < 4 ? (fi & 1) : 2 + (fi & 3);
    w = pdf_w[t][c - 32] * 4;
    return w ? w : 500;
}

static void set_rgb(int c)
{
    char b[48];
    int i, v[3];
    if (!colour_on_pdf || c < 0 || c >= NCOLORS) c = 0;
    if (c == cur_rgb) return;
    cur_rgb = c;
    for (i = 0; i < 3; i++) v[i] = color_rgb[c][i] * 1000 / 255;
    sprintf(b, "%d.%03d %d.%03d %d.%03d", v[0] / 1000, v[0] % 1000, v[1] / 1000, v[1] % 1000, v[2] / 1000, v[2] % 1000);
    cput(b); cput(" rg "); cput(b); cput(" RG\n");
}

/* a filled rectangle: x, y from the page's top left, all in 1/100 pt */
static void rect_c(long x, long y, long w, long h)
{
    if (w <= 0 || h <= 0) return;
    cnum(x); cnum(page_hc - y - h); cnum(w); cnum(h); cput("re f\n");
}

static void circle_c(long x, long y, long r)        /* filled, centre x, y */
{
    long k = r * 5523L / 10000L;
    y = page_hc - y;
    cnum(x + r); cnum(y); cput("m ");
    cnum(x + r); cnum(y + k); cnum(x + k); cnum(y + r); cnum(x); cnum(y + r); cput("c ");
    cnum(x - k); cnum(y + r); cnum(x - r); cnum(y + k); cnum(x - r); cnum(y); cput("c ");
    cnum(x - r); cnum(y - k); cnum(x - k); cnum(y - r); cnum(x); cnum(y - r); cput("c ");
    cnum(x + k); cnum(y - r); cnum(x + r); cnum(y - k); cnum(x + r); cnum(y); cput("c f\n");
}

/* n characters (WinAnsi) in one style, w pixels wide at x, on the baseline */
static void put_text(int fi, int size, int color, const unsigned char *s, int n, long x, long base, long w)
{
    char b[16];
    long wp = 0, tz;
    int i;
    if (n <= 0) return;
    for (i = 0; i < n; i++) wp += char_w(fi, s[i]);
    wp = wp * size / 10;                                    /* 1/100 pt */
    tz = wp > 0 && w > 0 ? cx(w) * 1000L / wp : 1000;
    if (tz < 500) tz = 500;
    if (tz > 2000) tz = 2000;
    if (tz > 985 && tz < 1015) tz = 1000;
    set_rgb(color);
    if (fi != cur_font || size != cur_size) {
        sprintf(b, "/F%d %d Tf\n", fi, size);
        cput(b);
        cur_font = fi; cur_size = size;
    }
    if (tz != cur_tz) {
        sprintf(b, "%ld.%ld Tz\n", tz / 10, tz % 10);
        cput(b);
        cur_tz = tz;
    }
    cput("1 0 0 1 "); cnum(cx(x)); cnum(page_hc - cy(base)); cput("Tm (");
    for (i = 0; i < n; i++) {
        unsigned char c = s[i];
        if (c == '(' || c == ')' || c == '\\') { b[0] = '\\'; b[1] = (char)c; b[2] = 0; }
        else if (c < 32 || c >= 127) sprintf(b, "\\%03o", c);
        else { b[0] = (char)c; b[1] = 0; }
        cput(b);
    }
    cput(") Tj\n");
}

/* a string in the ST character set in a cell's style, its width measured */
static void put_str(const CELL *st, const char *s, long x, long base)
{
    const METRICS *m = get_metrics(st->font, st->size, st->attr);
    unsigned char buf[128];
    long w = 0;
    int n = 0;
    for (; *s && n < 127; s++) {
        w += m->w[(unsigned char)*s];
        buf[n++] = uni_to_1252(st_to_uni((unsigned char)*s));
    }
    put_text(font_index(st->font, st->attr), st->size, st->color, buf, n, x, base, w);
}

/* the header (i 0) or footer (1) of a page, in its parts */
static void put_hf(DOC *d, int i, int page, int datefmt)
{
    static char part[3][120];
    const METRICS *m;
    CELL st;
    PGFMT f;
    long tw, mx, mt, mb, ph, lh, w, base;
    int j, k;
    if (!hf_visible(d, i, page)) return;
    memset(&st, 0, sizeof st);
    st.font = (unsigned char)default_font();
    st.size = HF(d).size;
    m = get_metrics(st.font, st.size, 0);
    page_fmt(d, page, &f);
    tw = text_w_px(d, page); mx = pt2px_x(f.ml); mt = pt2px_y(f.mt); mb = pt2px_y(f.mb);
    ph = page_h_px(d); lh = m->asc + m->desc;
    hf_parts(d, i, page, doc_npages(d), datefmt, part);
    if (i == 0) base = mt > lh ? (mt - lh) / 2 + m->asc : m->asc;
    else base = ph - (mb > lh ? (mb + lh) / 2 - m->asc : lh) + m->asc;
    for (j = 0; j < 3; j++) {
        if (!part[j][0]) continue;
        for (w = 0, k = 0; part[j][k]; k++) w += m->w[(unsigned char)part[j][k]];
        put_str(&st, part[j], mx + (j == J_CENTRE ? (tw - w) / 2 : j == J_RIGHT ? tw - w : 0), base);
    }
}

/* the page's text, lines and markers */
static void page_text(DOC *d, int page, int datefmt)
{
    long li, a, e, r;
    int pass, i;
    if (page >= d->npages) return;
    a = d->pgline[page];
    e = d->pgline[page + 1];
    cur_rgb = -1;
    /* pass 0: lines and dots; pass 1: the text */
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            set_rgb(0);
            for (r = 0; r < d->nrows; r++) {                    /* table borders */
                TROW *t = &d->rows[r];
                const TBL *T;
                long x, y0, y1, k, th = 50;
                if (t->page != page || t->tbl < 0 || t->tbl >= d->a.ntbl) continue;
                T = &d->a.tbls[t->tbl];
                if (!T->border) continue;
                y0 = cy(t->y); y1 = cy(t->y + t->h);
                x = cx(t->x);
                for (k = t->x, i = 0; i < T->ncols; i++) k += pt2px_x(T->w[i]);
                k = cx(k);
                rect_c(x - th / 2, y0 - th / 2, k - x + th, th);
                rect_c(x - th / 2, y1 - th / 2, k - x + th, th);
                rect_c(x - th / 2, y0 - th / 2, th, y1 - y0 + th);
                for (k = t->x, i = 0; i < T->ncols; i++) {
                    k += pt2px_x(T->w[i]);
                    rect_c(cx(k) - th / 2, y0 - th / 2, th, y1 - y0 + th);
                }
            }
        } else {
            cput("BT\n");
            cur_font = -1;
            cur_tz = 1000;
        }
        for (li = a; li < e; li++) {
            LINE *ln = &d->lines[li];
            LWALK w;
            long base = ln->py + ln->asc, lx = ln->x;
            if (ln->mark && ln->len) {                          /* list marker */
                CELL st = d->text[ln->start];
                const METRICS *m = get_metrics(st.font, st.size, st.attr);
                if (pass == 0 && ln->mark < 0) {
                    long rr = m->asc / 6 + 1;
                    set_rgb(st.color);
                    circle_c(cx(ln->markx + rr + 1), cy(base - m->asc / 3), cx(rr));
                } else if (pass == 1 && ln->mark > 0) {
                    char num[12];
                    st.attr &= ~A_UNDER;
                    doc_marker(d, li, num);
                    put_str(&st, num, doc_marker_x(d, li), base);
                }
            }
            lw_init(&w, d, li);
            while (w.k < w.end) {
                CELL *c = &d->text[w.k];
                if (ISEND(c->ch)) break;
                if (pass == 0) {
                    if (c->ch == '\t' && w.k - ln->start == ln->tabk && ln->tabw > 12) {
                        /* dot leader: round dots every 6 pixels */
                        long x0 = cx(lx + w.x) + 150, x1 = cx(lx + w.x + ln->tabw) - 150, yb = page_hc - cy(base) + 60;
                        set_rgb(c->color);
                        cput("q [0 "); cnum(cx(6)); cput("] 0 d 1 J 0.8 w ");
                        cnum(x0); cnum(yb); cput("m "); cnum(x1); cnum(yb); cput("l S Q\n");
                    }
                    if (c->attr & A_UNDER) {                    /* underline, unbroken under spaces */
                        long ux = w.x, uy, t;
                        int col = c->color;
                        const METRICS *m = get_metrics(c->font, c->size, c->attr);
                        uy = cy(base + m->desc / 2 + 1);
                        t = c->size * 6L;                       /* 0.06 em */
                        if (t < 40) t = 40;
                        while (w.k < w.end && !ISEND(d->text[w.k].ch) && (d->text[w.k].attr & A_UNDER) &&
                               d->text[w.k].color == col)
                            lw_step(&w);
                        set_rgb(col);
                        rect_c(cx(lx + ux), uy, cx(lx + w.x) - cx(lx + ux), t);
                        continue;
                    }
                    lw_step(&w);
                } else {
                    CELL st = *c;
                    unsigned char buf[128];
                    long x0 = w.x;
                    int n = 0;
                    if (c->ch <= ' ') { lw_step(&w); continue; }
                    while (w.k < w.end && n < 127) {
                        CELL *q = &d->text[w.k];
                        if (q->ch <= ' ' || q->font != st.font || q->size != st.size ||
                            ((q->attr ^ st.attr) & (A_BOLD | A_ITALIC)) || q->color != st.color) break;
                        buf[n++] = uni_to_1252(st_to_uni(q->ch));
                        lw_step(&w);
                    }
                    put_text(font_index(st.font, st.attr), st.size, st.color, buf, n, lx + x0, base, w.x - x0);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) put_hf(d, i, page, datefmt);       /* header, footer */
    cput("ET\n");
}

/* the colours of what is still drawn as a picture on a page (pictures in
 * black and white, drawings, frames and charts); 0 if nothing is */
static unsigned raster_colours(DOC *d, int page)
{
    unsigned m = 0;
    int i, k;
    for (i = 0; i < d->a.nobj; i++) {
        OBJ *ob = &d->a.objs[i];
        if (ob->page != page) continue;
        if ((ob->type == OB_IMG && !rgb_obj(d, ob)) || ob->border) m |= 1;
        for (k = 0; k < ob->nsh; k++) if (ob->sh[k].color < NCOLORS) m |= 1u << ob->sh[k].color;
    }
    for (i = 0; i < d->a.ntbl; i++)
        if (CHARTS && d->a.tbls[i].chart && d->cbox[i].page == page) {
            static CHDATA cd;
            int n = 0;
            if (chart_data(d, i, &cd))
                n = d->a.tbls[i].chart == CH_PIE || d->a.tbls[i].chart == CH_PIE3D ? cd.ncat : cd.nser;
            m |= 1;
            for (k = 0; k < n; k++) m |= 1u << chart_color(k);
        }
    return m;
}

/* ---- the file -------------------------------------------------------------- */

static void put_u16(FILE *f, const char *s)     /* ST characters, as UTF-16 */
{
    fputs("<FEFF", f);
    for (; *s; s++) fprintf(f, "%04lX", st_to_uni((unsigned char)*s) & 0xFFFFL);
    fputc('>', f);
}

/* one page drawn by the platform layer as an image: 1-bit, or 4-bit if
 * it uses colours; mask: white is see-through. Returns 0 on failure. */
static int put_image(FILE *f, int num, DOC *d, int p, PDFOUT *o, unsigned used, int mask,
                     long W, long H, long band, unsigned char *bits, unsigned char *nib, long *cntp)
{
    long rb1 = (W + 7) / 8, rb4 = (W + 1) / 2, y0, cnt = 0, nb = (H + band - 1) / band;
    int colour = (used & ~1u) != 0, i;
    fprintf(f, "%d 0 obj\n<< /Type /XObject /Subtype /Image /Width %ld /Height %ld ", num, W, H);
    if (colour) {
        fputs("/ColorSpace [/Indexed /DeviceRGB 8 <FFFFFF", f);
        for (i = 0; i < NCOLORS; i++)
            fprintf(f, " %02X%02X%02X", color_rgb[i][0], color_rgb[i][1], color_rgb[i][2]);
        fputs(">] /BitsPerComponent 4", f);
        if (mask) fputs(" /Mask [0 0]", f);                 /* white shows what's under it */
    } else if (mask)
        fputs("/ImageMask true /BitsPerComponent 1 /Decode [1 0]", f);
    else
        fputs("/ColorSpace /DeviceGray /BitsPerComponent 1 /Decode [1 0]", f);
    fprintf(f, " /Filter /RunLengthDecode /Length %d 0 R >>\nstream\n", num + 1);
    for (y0 = 0; y0 < H; y0 += band) {
        long h = H - y0 < band ? H - y0 : band, r, x;
        if (!colour) {
            memset(bits, 0, rb1 * h);
            if (!o->render(o->ctx, d, p, o->colour ? 0 : -1, y0, h, W, bits, rb1)) {
                plog(o, "pdf: drawing rows %ld-%ld failed", y0, y0 + h - 1);
                return 0;
            }
            for (r = 0; r < h; r++) rle_row(f, bits + r * rb1, rb1, &cnt);
        } else {
            memset(nib, 0, rb4 * h);
            for (i = 0; i < NCOLORS; i++) {
                if (!(used & (1u << i))) continue;
                memset(bits, 0, rb1 * h);
                if (!o->render(o->ctx, d, p, i, y0, h, W, bits, rb1)) {
                    plog(o, "pdf: drawing rows %ld-%ld in colour %d failed", y0, y0 + h - 1, i);
                    return 0;
                }
                for (r = 0; r < h; r++) {
                    unsigned char *b = bits + r * rb1, *q = nib + r * rb4;
                    for (x = 0; x < W; x++)
                        if (b[x >> 3] & (0x80 >> (x & 7))) {
                            if (x & 1) q[x >> 1] = (unsigned char)((q[x >> 1] & 0xF0) | (i + 1));
                            else q[x >> 1] = (unsigned char)((q[x >> 1] & 0x0F) | ((i + 1) << 4));
                        }
                }
            }
            for (r = 0; r < h; r++) rle_row(f, nib + r * rb4, rb4, &cnt);
        }
        if (o->progress) o->progress(o->ctx, (int)(p * nb + (y0 + h + band - 1) / band), (int)(doc_npages(d) * nb));
    }
    fputc(128, f);                                          /* end of data */
    cnt++;
    fputs("\nendstream\nendobj\n", f);
    *cntp = cnt;
    return 1;
}

/* the destination of a heading: its page, a little above its top */
static void put_dest(FILE *f, DOC *d, long pos, int pg0, long hc)
{
    long li = doc_find_line(d, pos), y;
    int page = 0;
    if (li >= 0 && li < d->nlines) page = d->lines[li].page;
    y = hc - (li >= 0 && li < d->nlines ? cy(d->lines[li].py) : 0) + 600;
    if (y > hc) y = hc;
    fprintf(f, "[%d 0 R /XYZ 0 %ld null]", pg0 + 5 * page, y / 100);
}

#define MAX_HEADS 400              /* bookmarks */

int pdf_export(DOC *d, const char *path, PDFOUT *o)
{
    enum { O_FONTS = 3, O_INFO = 16, O_PAGE0 = 17 };
    FILE *f;
    long *off, xref, W, H, rb1, rb4, band, hc, nb;
    long tocs[2], *links = NULL;
    int npages, nobj, i, p, err = 0, scale = o->scale < 1 ? 1 : o->scale, nrgb = 0, rgbnext;
    int nh = 0, nl = 0, o_outl, o_link;
    unsigned char *bits = NULL, *nib = NULL;
    HEAD *hd = NULL;
    int *parent = NULL, *first = NULL, *last = NULL, *prev = NULL, *next = NULL, *count = NULL;

    doc_layout(d);
    npages = doc_npages(d);
    W = pt2px_x(PS(d).w) * scale;
    H = pt2px_y(PS(d).h) * scale;
    hc = page_hc = (long)PS(d).h * 100;
    rb1 = (W + 7) / 8;
    rb4 = (W + 1) / 2;
    band = o->max_band < 1 ? 64 : o->max_band;
    if (band > H) band = H;
    nb = (H + band - 1) / band;
    colour_on_pdf = o->colour;
    for (i = 0; i < nfonts && i < MAX_FONTS; i++) fam[i] = (signed char)family(i);

    plog(o, "pdf: %d pages of %ldx%ld pixels, text as %s, bands of %ld rows, buffers %ld + %ld bytes",
         npages, W, H, o->text ? "text" : "pictures", band, rb1 * band, rb4 * band);
    if (o->colour)
        for (i = 0; i < d->a.nobj; i++) if (d->a.objs[i].page < npages && rgb_obj(d, &d->a.objs[i])) nrgb++;

    /* the headings, for bookmarks, and the contents' entries that link to them */
    hd = (HEAD *)malloc(MAX_HEADS * sizeof(HEAD));
    if (hd) nh = doc_headings(d, hd, MAX_HEADS);
    if (nh && toc_find(d, &tocs[0], &tocs[1])) {
        long k = tocs[0], e;
        links = (long *)malloc(nh * sizeof(long));
        while (links && k < tocs[1] && nl < nh) {
            e = doc_para_end(d, k);
            if (PARA_OF(d, &d->text[e < d->len ? e : d->len - 1])->tocent == TOCE_ENTRY) links[nl++] = k;
            k = e + 1;
        }
    }
    if (nh) {   /* the outline as a tree: each heading under the last one above its level */
        int stk[4], sp = 0;
        parent = (int *)calloc(6 * (long)nh, sizeof(int));
        if (!parent) nh = 0;
        else {
            first = parent + nh; last = first + nh; prev = last + nh; next = prev + nh; count = next + nh;
            for (i = 0; i < 5 * nh; i++) first[i] = -1;
            for (i = 0; i < nh; i++) count[i] = 0;
        }
        for (i = 0; i < nh; i++) {
            int up;
            while (sp > 0 && hd[stk[sp - 1]].level >= hd[i].level) sp--;
            up = sp > 0 ? stk[sp - 1] : -1;
            parent[i] = up;
            if (up >= 0) {
                int j;
                if (first[up] < 0) first[up] = i;
                else { next[last[up]] = i; prev[i] = last[up]; }
                last[up] = i;
                for (j = up; j >= 0; j = parent[j]) count[j]++;
            } else {
                int j;
                for (j = i - 1; j >= 0 && parent[j] != -1; j--) ;
                if (j >= 0) { next[j] = i; prev[i] = j; }
            }
            if (sp < 4) stk[sp++] = i;
        }
    }

    rgbnext = O_PAGE0 + 5 * npages;
    o_outl = rgbnext + 2 * nrgb;
    o_link = o_outl + (nh ? 1 + nh : 0);
    nobj = o_link + nl - 1;
    off = (long *)calloc(nobj + 1, sizeof(long));
    bits = (unsigned char *)malloc(rb1 * band);
    nib = (unsigned char *)malloc(rb4 * band);
    if (!off || !bits || !nib) {
        plog(o, "pdf: not enough memory for the band buffers");
        err = 1; goto out;
    }
    f = fopen(path, "wb");
    if (!f) { plog(o, "pdf: cannot create %s", path); err = 1; goto out; }
    plog(o, "pdf: file created, %d bookmarks, %d links", nh, nl);
    rs_skip_rgb = nrgb > 0;

    fputs("%PDF-1.4\n%\342\343\317\323\n", f);
    off[1] = ftell(f);
    fputs("1 0 obj\n<< /Type /Catalog /Pages 2 0 R", f);
    if (nh) fprintf(f, " /Outlines %d 0 R /PageMode /UseOutlines", o_outl);
    fputs(" >>\nendobj\n", f);
    off[2] = ftell(f);
    fprintf(f, "2 0 obj\n<< /Type /Pages /Count %d /Kids [", npages);
    for (p = 0; p < npages; p++) fprintf(f, " %d 0 R", O_PAGE0 + 5 * p);
    fputs(" ] >>\nendobj\n", f);
    off[O_FONTS] = ftell(f);
    fprintf(f, "%d 0 obj\n<<", O_FONTS);
    for (i = 0; i < 12; i++) fprintf(f, " /F%d %d 0 R", i, O_FONTS + 1 + i);
    fputs(" >>\nendobj\n", f);
    for (i = 0; i < 12; i++) {
        off[O_FONTS + 1 + i] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /%s /Encoding /WinAnsiEncoding >>\nendobj\n",
                O_FONTS + 1 + i, base14[i]);
    }
    off[O_INFO] = ftell(f);
    fprintf(f, "%d 0 obj\n<< /Title ", O_INFO);
    put_u16(f, o->title && *o->title ? o->title : nh ? hd[0].text : d->base);
    if (o->author && *o->author) { fputs(" /Author ", f); put_u16(f, o->author); }
    fprintf(f, " /Creator (%s) /Producer (EdWord) >>\nendobj\n", o->creator ? o->creator : "EdWord");

    for (p = 0; p < npages && !err; p++) {
        int ob = O_PAGE0 + 5 * p, first_pic = rgbnext, k;
        unsigned used = o->text ? raster_colours(d, p) : o->colour ? page_colours(d, p) : 1;
        long cnt = 0;
        int haspics = 0, image = !o->text || used;
        if (!o->colour && used) used = 1;

        plog(o, "pdf: page %d, colours %x, %s", p + 1, used, image ? (used & ~1u) ? "4-bit image" : "1-bit image" : "no image");
        if (o->progress) o->progress(o->ctx, (int)(p * nb), (int)(npages * nb));
        for (i = 0; i < d->a.nobj && nrgb; i++)
            if (d->a.objs[i].page == p && rgb_obj(d, &d->a.objs[i])) haspics = 1;

        /* the page */
        off[ob] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %d %d] /Contents %d 0 R "
                   "/Resources << /Font %d 0 R /XObject <<", ob, PS(d).w, PS(d).h, ob + 1, O_FONTS);
        if (image) fprintf(f, " /Im0 %d 0 R", ob + 3);
        for (i = 0, k = 0; i < d->a.nobj && nrgb; i++)
            if (d->a.objs[i].page == p && rgb_obj(d, &d->a.objs[i])) { fprintf(f, " /Pc%d %d 0 R", k, first_pic + 2 * k); k++; }
        fputs(" >> >>", f);
        for (i = 0, k = 0; i < nl; i++) {
            long li = doc_find_line(d, links[i]);
            if (li < 0 || li >= d->nlines || d->lines[li].page != p) continue;
            fputs(k++ ? " " : " /Annots [", f);
            fprintf(f, "%d 0 R", o_link + i);
        }
        if (k) fputs("]", f);
        fputs(" >>\nendobj\n", f);

        /* its contents: colour pictures, the image over them, then lines and text */
        off[ob + 1] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Length %d 0 R >>\nstream\n", ob + 1, ob + 2);
        cf = f; clen = 0;
        for (i = 0, k = 0; i < d->a.nobj && nrgb; i++) {
            const OBJ *pob = &d->a.objs[i];
            long v[4];
            int j;
            if (pob->page != p || !rgb_obj(d, pob)) continue;
            v[0] = pob->w; v[1] = pob->h; v[2] = pob->x; v[3] = (long)PS(d).h * TWIPS - pob->y - pob->h;
            cput("q ");
            for (j = 0; j < 4; j++) { cnum((v[j] < 0 ? 0 : v[j]) * 5); if (j == 0) cput("0 0 "); }
            {
                char b[24];
                sprintf(b, "cm /Pc%d Do Q\n", k++);
                cput(b);
            }
        }
        if (image) {
            char b[64];
            sprintf(b, "q 0 g %d 0 0 %d 0 0 cm /Im0 Do Q\n", PS(d).w, PS(d).h);
            cput(b);
        }
        if (o->text) page_text(d, p, o->datefmt);
        fputs("\nendstream\nendobj\n", f);
        off[ob + 2] = ftell(f);
        fprintf(f, "%d 0 obj\n%ld\nendobj\n", ob + 2, clen);

        /* the image: in picture mode the whole page, else only what isn't text */
        off[ob + 3] = ftell(f);
        if (image) {
            pd_graphics_only = o->text;
            if (!put_image(f, ob + 3, d, p, o, used, o->text || haspics, W, H, band, bits, nib, &cnt)) err = 1;
            pd_graphics_only = 0;
        } else {
            fprintf(f, "%d 0 obj\nnull\nendobj\n", ob + 3);
            if (o->progress) o->progress(o->ctx, (int)((p + 1) * nb), (int)(npages * nb));
        }
        off[ob + 4] = ftell(f);
        fprintf(f, "%d 0 obj\n%ld\nendobj\n", ob + 4, cnt);
        for (i = 0; i < d->a.nobj && nrgb; i++) {
            const OBJ *pob = &d->a.objs[i];
            if (pob->page != p || !rgb_obj(d, pob) || rgbnext >= o_outl) continue;
            off[rgbnext] = ftell(f);
            img_ready(d, pob->img);
            write_rgb_image(f, rgbnext, &d->imgs[pob->img], &cnt);
            off[rgbnext + 1] = ftell(f);
            fprintf(f, "%d 0 obj\n%ld\nendobj\n", rgbnext + 1, cnt);
            rgbnext += 2;
        }
        if (ferror(f)) { plog(o, "pdf: write error on page %d", p + 1); err = 1; }
        plog(o, "pdf: page %d written", p + 1);
    }
    while (rgbnext < o_outl) {                  /* (none, unless a page was missed) */
        off[rgbnext] = ftell(f);
        fprintf(f, "%d 0 obj\nnull\nendobj\n", rgbnext++);
    }

    /* bookmarks */
    if (nh) {
        int top = 0, ltop = -1, ftop = -1;
        for (i = 0; i < nh; i++) if (parent[i] < 0) { top++; if (ftop < 0) ftop = i; ltop = i; }
        off[o_outl] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Type /Outlines /First %d 0 R /Last %d 0 R /Count %d >>\nendobj\n",
                o_outl, o_outl + 1 + ftop, o_outl + 1 + ltop, nh);
        for (i = 0; i < nh; i++) {
            off[o_outl + 1 + i] = ftell(f);
            fprintf(f, "%d 0 obj\n<< /Title ", o_outl + 1 + i);
            put_u16(f, hd[i].text);
            fprintf(f, " /Parent %d 0 R", parent[i] < 0 ? o_outl : o_outl + 1 + parent[i]);
            if (prev[i] >= 0) fprintf(f, " /Prev %d 0 R", o_outl + 1 + prev[i]);
            if (next[i] >= 0) fprintf(f, " /Next %d 0 R", o_outl + 1 + next[i]);
            if (first[i] >= 0) fprintf(f, " /First %d 0 R /Last %d 0 R /Count %d", o_outl + 1 + first[i],
                                      o_outl + 1 + last[i], count[i]);
            fputs(" /Dest ", f);
            put_dest(f, d, hd[i].pos, O_PAGE0, hc);
            fputs(" >>\nendobj\n", f);
        }
    }
    /* the contents' entries, each a link to its heading */
    for (i = 0; i < nl; i++) {
        long li = doc_find_line(d, links[i]);
        LINE *ln = li >= 0 && li < d->nlines ? &d->lines[li] : NULL;
        off[o_link + i] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Type /Annot /Subtype /Link /Border [0 0 0] /Rect [", o_link + i);
        if (ln) fprintf(f, "%ld %ld %ld %ld", cx(ln->x) / 100, (hc - cy(ln->py + ln->asc + ln->desc)) / 100,
                        (cx(ln->x + ln->w) + 99) / 100, (hc - cy(ln->py) + 99) / 100);
        else fputs("0 0 0 0", f);
        fputs("] /Dest ", f);
        put_dest(f, d, hd[i].pos, O_PAGE0, hc);
        fputs(" >>\nendobj\n", f);
    }

    xref = ftell(f);
    fprintf(f, "xref\n0 %d\n0000000000 65535 f \n", nobj + 1);
    for (i = 1; i <= nobj; i++) fprintf(f, "%010ld 00000 n \n", off[i]);
    fprintf(f, "trailer\n<< /Size %d /Root 1 0 R /Info %d 0 R >>\nstartxref\n%ld\n%%%%EOF\n", nobj + 1, O_INFO, xref);

    if (ferror(f)) { plog(o, "pdf: write error at the end"); err = 1; }
    fclose(f);
    rs_skip_rgb = 0;
    plog(o, "pdf: file closed, %ld bytes", xref);
out:
    free(bits);
    free(nib);
    free(off);
    free(hd);
    free(links);
    free(parent);
    return !err;
}
#endif /* EDLITE */
