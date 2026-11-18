/* gemlite.c - AES, VDI and XBIOS traps for FCOLOUR.CPX (no C library).
 * Built with -mshort -ffixed-d2 -ffixed-a2: the traps may change D2/A2
 * and gcc keeps nothing there.  MIT licence, (c) 2026 Francis C Bullen */
#include "gemlite.h"

/* ------------------------------------------------------------- AES */

static WORD control[5], global[15], int_in[16], int_out[7];
static void *addr_in[3], *addr_out[1];
static void *aespb[6] = { control, global, int_in, int_out, addr_in, addr_out };

static WORD aes(WORD op, WORD nin, WORD nout, WORD nain, WORD naout)
{
    control[0] = op;
    control[1] = nin;
    control[2] = nout;
    control[3] = nain;
    control[4] = naout;
    __asm__ volatile ("move.l %0,%%d1\n\t"
                      "move.w #200,%%d0\n\t"
                      "trap #2"
                      : : "g"((long)aespb) : "d0", "d1", "a0", "a1", "memory", "cc");
    return int_out[0];
}

WORD objc_draw(OBJECT *tree, WORD start, WORD depth, WORD x, WORD y, WORD w, WORD h)
{
    int_in[0] = start; int_in[1] = depth;
    int_in[2] = x; int_in[3] = y; int_in[4] = w; int_in[5] = h;
    addr_in[0] = tree;
    return aes(42, 6, 1, 1, 0);
}

WORD objc_offset(OBJECT *tree, WORD obj, WORD *x, WORD *y)
{
    WORD r;
    int_in[0] = obj;
    addr_in[0] = tree;
    r = aes(44, 1, 3, 1, 0);
    *x = int_out[1];
    *y = int_out[2];
    return r;
}

WORD graf_handle(WORD *wchar, WORD *hchar, WORD *wbox, WORD *hbox)
{
    WORD r = aes(77, 0, 5, 0, 0);
    *wchar = int_out[1]; *hchar = int_out[2];
    *wbox = int_out[3]; *hbox = int_out[4];
    return r;
}

WORD graf_mkstate(WORD *x, WORD *y, WORD *b, WORD *k)
{
    WORD r = aes(79, 0, 5, 0, 0);
    *x = int_out[1]; *y = int_out[2];
    *b = int_out[3]; *k = int_out[4];
    return r;
}

WORD graf_slidebox(OBJECT *tree, WORD parent, WORD obj, WORD vertical)
{
    int_in[0] = parent; int_in[1] = obj; int_in[2] = vertical;
    addr_in[0] = tree;
    return aes(76, 3, 1, 1, 0);
}

WORD graf_mouse(WORD form, void *mf)
{
    int_in[0] = form;
    addr_in[0] = mf;
    return aes(78, 1, 1, 1, 0);
}

WORD evnt_timer(WORD lo, WORD hi)
{
    int_in[0] = lo; int_in[1] = hi;
    return aes(24, 2, 1, 0, 0);
}

WORD form_dial(WORD flag, WORD x1, WORD y1, WORD w1, WORD h1, WORD x2, WORD y2, WORD w2, WORD h2)
{
    int_in[0] = flag;
    int_in[1] = x1; int_in[2] = y1; int_in[3] = w1; int_in[4] = h1;
    int_in[5] = x2; int_in[6] = y2; int_in[7] = w2; int_in[8] = h2;
    return aes(51, 9, 1, 0, 0);
}

WORD wind_update(WORD mode)
{
    int_in[0] = mode;
    return aes(107, 1, 1, 0, 0);
}

WORD wind_get(WORD h, WORD field, WORD *a, WORD *b, WORD *c, WORD *d)
{
    WORD r;
    int_in[0] = h; int_in[1] = field;
    r = aes(104, 2, 5, 0, 0);
    *a = int_out[1]; *b = int_out[2]; *c = int_out[3]; *d = int_out[4];
    return r;
}

WORD shel_get(char *buf, WORD len)
{
    int_in[0] = len;
    addr_in[0] = buf;
    return aes(122, 1, 1, 1, 0);
}

/* ------------------------------------------------------------- VDI */

static WORD contrl[12], intin[16], ptsin[16], intout[64], ptsout[16];
static void *vdipb[5] = { contrl, intin, ptsin, intout, ptsout };

static void vdi(WORD op, WORD nptsin, WORD nintin, WORD h)
{
    contrl[0] = op;
    contrl[1] = nptsin;
    contrl[3] = nintin;
    contrl[5] = 0;
    contrl[6] = h;
    __asm__ volatile ("move.l %0,%%d1\n\t"
                      "moveq #115,%%d0\n\t"
                      "trap #2"
                      : : "g"((long)vdipb) : "d0", "d1", "a0", "a1", "memory", "cc");
}

void vs_color(WORD h, WORD pen, const WORD rgb[3])
{
    intin[0] = pen;
    intin[1] = rgb[0]; intin[2] = rgb[1]; intin[3] = rgb[2];
    vdi(14, 0, 4, h);
}

WORD vq_color(WORD h, WORD pen, WORD flag, WORD rgb[3])
{
    intin[0] = pen;
    intin[1] = flag;
    vdi(26, 0, 2, h);
    rgb[0] = intout[1]; rgb[1] = intout[2]; rgb[2] = intout[3];
    return intout[0];
}

void vq_extnd(WORD h, WORD flag, WORD out[57])
{
    WORD i;
    intin[0] = flag;
    vdi(102, 0, 1, h);
    for (i = 0; i < 45; i++)
        out[i] = intout[i];
    for (i = 0; i < 12; i++)
        out[45 + i] = ptsout[i];
}

void vsf_color(WORD h, WORD c)    { intin[0] = c; vdi(25, 0, 1, h); }
void vsf_interior(WORD h, WORD s) { intin[0] = s; vdi(23, 0, 1, h); }
void vsf_perimeter(WORD h, WORD on) { intin[0] = on; vdi(104, 0, 1, h); }
void vswr_mode(WORD h, WORD m)    { intin[0] = m; vdi(32, 0, 1, h); }
void vsl_color(WORD h, WORD c)    { intin[0] = c; vdi(17, 0, 1, h); }
void vsl_type(WORD h, WORD t)     { intin[0] = t; vdi(15, 0, 1, h); }

void vsl_width(WORD h, WORD w)
{
    ptsin[0] = w;
    ptsin[1] = 0;
    vdi(16, 1, 0, h);
}

void vr_recfl(WORD h, WORD pxy[4])
{
    WORD i;
    for (i = 0; i < 4; i++)
        ptsin[i] = pxy[i];
    vdi(114, 2, 0, h);
}

void vs_clip(WORD h, WORD on, WORD pxy[4])
{
    WORD i;
    intin[0] = on;
    for (i = 0; i < 4; i++)
        ptsin[i] = pxy[i];
    vdi(129, 2, 1, h);
}

void v_pline(WORD h, WORD n, WORD pxy[])
{
    WORD i;
    for (i = 0; i < 2 * n && i < 16; i++)
        ptsin[i] = pxy[i];
    vdi(6, n, 0, h);
}

/* ------------------------------------------------------------- XBIOS */

WORD vsetmode(WORD mode)
{
    register long r __asm__("d0");
    __asm__ volatile ("move.w %1,-(%%sp)\n\t"
                      "move.w #88,-(%%sp)\n\t"
                      "trap #14\n\t"
                      "addq.l #4,%%sp"
                      : "=r"(r) : "d"(mode) : "d1", "a0", "a1", "memory", "cc");
    return (WORD)r;
}
