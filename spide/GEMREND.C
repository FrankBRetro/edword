/* Fonts, pages on the screen, PDF and printing of the EdWord above. Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "OLD.H"

/* A letter of a bitmap font, for PDF files and printers: the old source reads the font's data through Line-A and in supervisor mode. Here the VDI
 * draws it in a corner of the screen, and it is copied from there */
static long letter_from_vdi(void);
#define Supexec(routine) letter_from_vdi()
#include "../gemrend.c"
#undef Supexec

/* a part of the screen into memory, or back */
static void screen_copy(short x, short y, short w, short h, void *memory, int planes, int back)
{
    MFDB screen, m;
    short p[8];
    memset(&screen, 0, sizeof screen);
    memset(&m, 0, sizeof m);
    m.fd_addr = memory;
    m.fd_wdwidth = (w + 15) / 16;
    m.fd_w = m.fd_wdwidth * 16;
    m.fd_h = h;
    m.fd_nplanes = planes;
    p[0] = back ? 0 : x;
    p[1] = back ? 0 : y;
    p[2] = p[0] + w - 1;
    p[3] = p[1] + h - 1;
    p[4] = back ? x : 0;
    p[5] = back ? y : 0;
    p[6] = p[4] + w - 1;
    p[7] = p[5] + h - 1;
    vro_cpyfm(vhandle, S_ONLY, p, back ? &m : &screen, back ? &screen : &m);
}

/* fills in lg for lg.id, lg.size and lg.ch */
static long letter_from_vdi(void)
{
    const METRICS *m;
    short out[57], box[4], x = desk.g_x, y = desk.g_y, w, h;
    unsigned char *was, *paper, *ink;
    long line, size, r, c, k;
    char text[2];
    int font, planes;
    lg.ok = 0;
    for (font = 0; font < nfonts - 1 && fonts[font].id != lg.id; font++)
    {
    }
    m = get_metrics(font, lg.size, 0);
    w = m->w[lg.ch];
    h = m->asc + m->desc;
    if (w <= 0 || h <= 0 || w > LG_RB * 8 || h > LG_ROWS || w > scr_w || h > scr_h)
    {
        return 0;
    }
    vq_extnd(vhandle, 1, out);
    planes = out[4];
    line = (w + 15) / 16 * 2L * planes;
    size = line * h;
    was = malloc(3 * size);
    if (!was)
    {
        return 0;
    }
    paper = was + size;
    ink = paper + size;
    wind_update(BEG_UPDATE);
    graf_mouse(M_OFF, NULL);
    screen_copy(x, y, w, h, was, planes, 0);
    box[0] = x;
    box[1] = y;
    box[2] = x + w - 1;
    box[3] = y + h - 1;
    vs_clip(vhandle, 1, box);
    vswr_mode(vhandle, MD_REPLACE);
    vsf_interior(vhandle, FIS_SOLID);
    vsf_color(vhandle, 0);
    vr_recfl(vhandle, box);
    screen_copy(x, y, w, h, paper, planes, 0);
    vswr_mode(vhandle, MD_TRANS);
    style_reset();
    set_text_style(font, lg.size, 0, 0);
    text[0] = lg.ch;
    text[1] = 0;
    v_gtext(vhandle, x, y + m->asc, text);
    vswr_mode(vhandle, MD_REPLACE);
    screen_copy(x, y, w, h, ink, planes, 0);
    vs_clip(vhandle, 0, box);
    screen_copy(x, y, w, h, was, planes, 1);
    graf_mouse(M_ON, NULL);
    wind_update(END_UPDATE);
    memset(lg.bits, 0, sizeof lg.bits);
    for (r = 0; r < h; r++)
    {
        for (c = 0; c < w; c++)
        {
            int other = 0;
            if (planes <= 8)                    /* a word of each plane for sixteen dots */
            {
                for (k = 0; k < planes; k++)
                {
                    long at = r * line + ((c >> 4) * planes + k) * 2 + (c >> 3 & 1);
                    other |= (paper[at] ^ ink[at]) & 128 >> (c & 7);
                }
            }
            else
            {
                for (k = 0; k < planes / 8; k++)
                {
                    long at = r * line + c * (planes / 8) + k;
                    other |= (paper[at] ^ ink[at]) & 0x80;      /* smoothed letters: from about the middle on */
                }
            }
            if (other)
            {
                lg.bits[r * LG_RB + (c >> 3)] |= 128 >> (c & 7);
            }
        }
    }
    free(was);
    lg.fsize = lg.size;                         /* it is as large as it was asked for */
    lg.fid = lg.id;
    lg.top = m->asc;
    lg.rows = h;
    lg.cols = w;
    lg.ok = 1;
    return 0;
}
#include "BRIDGE.H"

void sample_text(int font, int size, int attr, int x, int y, int h, const short *corners)
{
    const METRICS *m = get_metrics(font, size, attr);
    vs_clip(vhandle, 1, (short *)corners);
    vswr_mode(vhandle, MD_TRANS);
    set_text_style(font, size, attr, 0);
    v_gtext(vhandle, x, y + (h - m->asc - m->desc) / 2 + m->asc, fonts[font].name);
    vswr_mode(vhandle, MD_REPLACE);
    vs_clip(vhandle, 0, (short *)corners);
    style_reset();
}
