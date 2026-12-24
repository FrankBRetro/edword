/*
 * fcolour.c - FCOLOUR.CPX: the system's colours, with EdWord's themes.
 *
 * A Control Panel extension (XControl, COPS, MagiC's) in the place of
 * Atari's Color Setup:
 *   - 16 pens at a time (a bank slider for the 256 of a 256-colour or true
 *     colour screen), red, green and blue sliders in the screen's own steps
 *     (0-63 on the Falcon, 0-15 on the STE, TT and the Falcon's ST modes,
 *     0-7 on the ST); colours are kept in the VDI's 0-1000
 *   - Theme: Atari puts back the 16 colours TOS 4 starts with (the VDI's
 *     own); EdWord's themes give pens 8, 9 and 0 (the 3D face, its
 *     dark and light edges) the theme's colours, so menus, dialogs and
 *     window furniture match
 *   - Save keeps every pen (and the theme) in the CPX itself; they are put
 *     back when the computer starts
 *   - on a true colour screen a pen's colour only counts for what is drawn
 *     after, so the whole screen is drawn again when it changed
 *
 * Built with gcc -mshort (Turbo C's 16-bit int, as XControl calls us) and
 * no C library. MIT licence, (c) 2026 Francis C Bullen
 */
#include "gemlite.h"

/* -------------------------------------------------- XControl's structures */

typedef struct {
    WORD handle, booting, reserved, SkipRshFix;
    void *reserve1, *reserve2;
    void (*rsh_fix)(void);
    void (*rsh_obfix)(OBJECT *tree, WORD curob);
    WORD (*Popup)(char *items[], WORD num_items, WORD default_item, WORD font_size,
                  GRECT *button, GRECT *world);
    void (*Sl_size)(void);
    void (*Sl_x)(void);
    void (*Sl_y)(void);
    void (*Sl_arrow)(void);
    void (*Sl_dragx)(void);
    void (*Sl_dragy)(void);
    WORD (*Xform_do)(OBJECT *tree, WORD start_field, WORD puntmsg[]);
    void *(*GetFirstRect)(GRECT *prect);
    void *(*GetNextRect)(void);
    void (*Set_Evnt_Mask)(WORD mask, MOBLK *m1, MOBLK *m2, LONG time);
    WORD (*XGen_Alert)(WORD id);
    WORD (*CPX_Save)(void *ptr, LONG num);
    void *(*Get_Buffer)(void);
    WORD (*getcookie)(LONG cookie, LONG *p_value);
    WORD Country_Code;
    void (*MFsave)(WORD saveit, void *mf);
} XCPB;

typedef struct {
    WORD (*cpx_call)(GRECT *work);
    void (*cpx_draw)(GRECT *clip);
    void (*cpx_wmove)(GRECT *work);
    void (*cpx_timer)(WORD *event);
    void (*cpx_key)(WORD kstate, WORD key, WORD *event);
    void (*cpx_button)(MRETS *mrets, WORD nclicks, WORD *event);
    void (*cpx_m1)(MRETS *mrets, WORD *event);
    void (*cpx_m2)(MRETS *mrets, WORD *event);
    WORD (*cpx_hook)(WORD event, WORD *msg, MRETS *mrets, WORD *key, WORD *nclicks);
    void (*cpx_close)(WORD flag);
} CPXINFO;

#define SAVE_DEFAULTS 0                  /* XGen_Alert: "Save defaults?" */
#define WM_REDRAW     20
#define WM_CLOSED     22
#define AC_CLOSE      41
#define CT_KEY        53

/* what Save keeps: the start of the DATA segment (cpxstart.S) */
#define SAVE_MAGIC 0x545A
typedef struct {
    WORD magic, npens, theme;
    WORD rgb[256][3];
} SAVED;
extern SAVED save_area;

/* ----------------------------------------------------------- the themes */

/* EdWord's (gemtheme.c), 0-255: the 3D face, its light and dark edges */
#define NTHEMES 17
static const char *const theme_name[NTHEMES] = {
    "Atari", "Aubergine", "Blush", "Classic", "Damson", "Drizzle", "Dune",
    "Harvest", "Lagoon", "Lavender", "Nautical", "Pine", "Shale", "Squash",
    "Sycamore", "Tempest", "Terracotta"
};
static const unsigned char theme_rgb[NTHEMES][3][3] = {
    { { 255, 255, 255 }, { 255, 255, 255 }, { 128, 128, 128 } },   /* (the INF's) */
    { { 144, 176, 168 }, { 200, 216, 212 }, {  72, 104,  96 } },
    { { 207, 175, 183 }, { 231, 215, 219 }, { 140,  96, 108 } },
    { { 192, 192, 192 }, { 255, 255, 255 }, { 128, 128, 128 } },
    { { 168, 152, 144 }, { 212, 204, 200 }, {  96,  80,  72 } },
    { { 136, 144, 168 }, { 196, 200, 212 }, {  72,  80, 104 } },
    { { 213, 204, 187 }, { 234, 230, 221 }, { 162, 141, 104 } },
    { { 216, 216, 168 }, { 236, 236, 212 }, { 144, 144,  96 } },
    { { 176, 208, 208 }, { 224, 240, 240 }, {  64, 128, 128 } },
    { { 174, 168, 217 }, { 216, 213, 236 }, {  88,  80, 160 } },
    { { 136, 192, 184 }, { 196, 224, 220 }, {  64, 120, 112 } },
    { { 162, 200, 169 }, { 208, 228, 212 }, {  88, 128,  96 } },
    { { 145, 168, 169 }, { 200, 212, 212 }, {  80, 100, 100 } },
    { { 227, 186, 100 }, { 241, 220, 176 }, { 150, 110,  30 } },
    { { 227, 210, 170 }, { 241, 232, 212 }, { 160, 128,  64 } },
    { { 192, 192, 192 }, { 255, 255, 255 }, { 128, 128, 128 } },
    { { 194, 191, 165 }, { 225, 224, 210 }, { 130, 123,  99 } }
};
#define TH_FACE 0
#define TH_LIGHT 1
#define TH_DARK 2

/* the VDI's own 16 colours, as TOS 4 starts: the Atari theme. (The #c
   line of NEWDESK.INF is the old ST Control Panel's palette, which TOS 4
   doesn't use.) */
static const WORD vdi16[16][3] = {
    { 1000, 1000, 1000 }, {    0,    0,    0 }, { 1000,    0,    0 }, {    0, 1000,    0 },
    {    0,    0, 1000 }, {    0, 1000, 1000 }, { 1000, 1000,    0 }, { 1000,    0, 1000 },
    {  667,  667,  667 }, {  400,  400,  400 }, { 1000,  600,  600 }, {  600, 1000,  600 },
    {  600,  600, 1000 }, {  600, 1000, 1000 }, { 1000, 1000,  600 }, { 1000,  600, 1000 }
};

/* ------------------------------------------------------------ the state */

CPXINFO *cpx_ret;                       /* cpxstart.S hands this back */
static XCPB *xcpb;
static WORD vh;                         /* XControl's VDI workstation */
static WORD npens;                      /* 2, 4, 16 or 256 */
static WORD levels;                     /* steps of a colour gun: 8, 16, 64 */
static WORD direct;                     /* true colour: pens drawn, not shown */
static WORD nbanks, bank, pen, theme;
static WORD cur[256][3], orig[256][3];
static WORD orig_theme, changed;
static WORD cw, ch;                     /* character cell */

/* ------------------------------------------------------------- helpers */

static WORD to_level(WORD v)
{
    long l = ((long)v * (levels - 1) + 500) / 1000;
    return (WORD)(l < 0 ? 0 : l >= levels ? levels - 1 : l);
}

static WORD to_vdi(WORD l)
{
    return (WORD)(((long)l * 1000 + (levels - 1) / 2) / (levels - 1));
}

static void num(char *s, WORD v)        /* v (0-999) as text */
{
    char t[6];
    WORD n = 0;
    do {
        t[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v && n < 5);
    while (n)
        *s++ = t[--n];
    *s = 0;
}

static void scopy(char *d, const char *s, WORD max)
{
    while (*s && --max > 0)
        *d++ = *s++;
    *d = 0;
}

static void set_pen(WORD p)
{
    vs_color(vh, p, cur[p]);
}

/* ------------------------------------------------------ the machine */

static void probe(void)
{
    WORD out[57];
    LONG vdo = 0;
    WORD planes;
    vq_extnd(vh, 0, out);
    npens = out[13];
    vq_extnd(vh, 1, out);
    planes = out[4];
    direct = planes > 8 || !out[5];      /* no colour lookup table */
    if (npens > 256 || npens <= 0 || direct)
        npens = 256;                     /* true colour: the VDI's 256 pens */
    if (planes == 1 && !direct)
        npens = 2;
    nbanks = npens > 16 ? npens / 16 : 1;
    levels = 8;                          /* the ST */
    if (xcpb->getcookie(0x5F56444FL, &vdo)) {       /* _VDO */
        WORD m = (WORD)(vdo >> 16);
        if (m == 3)                      /* Falcon: 6 bits a gun... */
            levels = (vsetmode(-1) & 0x80) ? 16 : 64;    /* ...but STE in ST modes */
        else if (m >= 1)
            levels = 16;                 /* STE, TT */
    }
    if (direct)
        levels = 64;                     /* 5-6 bits a gun in 16-bit colour */
}

static void read_pens(void)
{
    WORD i;
    for (i = 0; i < npens; i++)
        vq_color(vh, i, 0, cur[i]);
}

static void apply_theme(WORD t)
{
    WORD i, k;
    if (t == 0) {                        /* the colours TOS 4 starts with */
        for (i = 0; i < 16 && i < npens; i++) {
            for (k = 0; k < 3; k++)
                cur[i][k] = vdi16[i][k];
            set_pen(i);
        }
    } else if (npens > 9) {
        /* as EdWord's "Theme system pens": the 3D face in pen 8, its dark
           edge in 9, its light edge in 0 - which TOS 4 also draws the
           menus (and everything white) in */
        for (k = 0; k < 3; k++) {
            cur[8][k] = (WORD)((long)theme_rgb[t][TH_FACE][k] * 1000 / 255);
            cur[9][k] = (WORD)((long)theme_rgb[t][TH_DARK][k] * 1000 / 255);
            cur[0][k] = (WORD)((long)theme_rgb[t][TH_LIGHT][k] * 1000 / 255);
        }
        set_pen(8);
        set_pen(9);
        set_pen(0);
    }
    theme = t;
    changed = 1;
}

/* which theme the pens are in now: its light edge, face and dark edge in
   pens 0, 8 and 9 (at the screen's own steps); the one chosen last if it
   still fits (Classic and Tempest share their colours), -1 if none does */
static WORD fits(WORD t)
{
    static const WORD role[3] = { TH_LIGHT, TH_FACE, TH_DARK }, at[3] = { 0, 8, 9 };
    WORD i, k;
    if (npens <= 9)
        return 0;
    for (i = 0; i < 3; i++)
        for (k = 0; k < 3; k++) {
            WORD want = t == 0 ? vdi16[at[i]][k] :
                        (WORD)((long)theme_rgb[t][role[i]][k] * 1000 / 255);
            if (to_level(cur[at[i]][k]) != to_level(want))
                return 0;
        }
    return 1;
}

static WORD which_theme(void)
{
    WORD t;
    if (theme >= 0 && theme < NTHEMES && fits(theme))
        return theme;
    for (t = 0; t < NTHEMES; t++)
        if (fits(t))
            return t;
    return -1;
}

static void apply_saved(void)
{
    WORD i, k, n = save_area.npens;
    if (save_area.magic != SAVE_MAGIC)
        return;
    if (n > npens)
        n = npens;
    for (i = 0; i < n; i++) {
        for (k = 0; k < 3; k++)
            cur[i][k] = save_area.rgb[i][k];
        set_pen(i);
    }
    theme = save_area.theme >= 0 && save_area.theme < NTHEMES ? save_area.theme : 0;
}

/* ------------------------------------------------------------ the tree */

/* Laid out as Atari's Falcon "Colour Setup" (VDI Colour), 32 x 11
   characters with pixel offsets, as its resource has them:

     [   Theme: Name   ] [R] [G] [B]
     [^] [] [] [] []     [^] [^] [^]
     [0] [] [] [] []     [63][63][63]   <- knobs show the value
     [:] [] [] [] []     [:] [:] [:]
     [v] [] [] [] []     [v] [v] [v]
     [Save] [ Ok ] [Cancel] [Reload]

   The title bar is the theme popup. 2- and 4-colour screens get two or
   four big swatches, as Atari's.                                       */
#define NOBJ 64
static OBJECT tree[NOBJ];
static WORD nobj;
static USERBLK ub[16];
static TEDINFO ted[10];
static WORD grey;                       /* 0x1178 grey (pen 8), or white */

static WORD SW0, THPOP, BUP, BTRACK, BKNOB, BDOWN, SAVEB, OKB, CANCELB, RELOADB;
static WORD GUP[3], GTRACK[3], GKNOB[3], GDOWN[3];
static char valtxt[3][6], banktxt[6], themetxt[24];
static const char *const glab[3] = { "R", "G", "B" };

static WORD add(WORD parent, WORD type, WORD flags, LONG spec, WORD x, WORD y, WORD w, WORD h)
{
    OBJECT *o = &tree[nobj];
    o->ob_next = o->ob_head = o->ob_tail = -1;
    o->ob_type = type;
    o->ob_flags = flags;
    o->ob_state = 0;
    o->ob_spec.index = spec;
    o->ob_x = x;
    o->ob_y = y;
    o->ob_width = w;
    o->ob_height = h;
    if (parent >= 0) {
        if (tree[parent].ob_tail < 0)
            tree[parent].ob_head = nobj;
        else
            tree[tree[parent].ob_tail].ob_next = nobj;
        tree[parent].ob_tail = nobj;
        o->ob_next = parent;
    }
    return nobj++;
}

/* a centred text in a box (a TEDINFO of our own) */
static WORD nted;

static WORD addtext(WORD parent, WORD flags, char *text, WORD x, WORD y, WORD w, WORD h, WORD thick,
                    WORD colour)
{
    TEDINFO *t = &ted[nted++];
    t->te_ptext = text;
    t->te_ptmplt = "";
    t->te_pvalid = "";
    t->te_font = 3;                      /* the system font */
    t->te_just = 2;                      /* centred */
    t->te_color = colour;                /* frame and text 1, opaque, a fill */
    t->te_thickness = thick;
    t->te_txtlen = 6;
    t->te_tmplen = 1;
    return add(parent, G_BOXTEXT, flags, (LONG)t, x, y, w, h);
}

/* character cells with pixel offsets, as a resource file's */
#define PX(c, p) ((c) * cw + (p))
#define PY(c, p) ((c) * ch + (p))

static WORD draw_swatch(PARMBLK *pb);

static void build(void)
{
    WORD i, c, root, frame, left, grid, right, bottom, rbox;
    cw = 8;     /* a page is 256 x 176 in every resolution */
    ch = 16;
    /* as Atari's: buttons, arrows and knobs grey boxes with a black frame
       (not TOS 4's 3D objects, which draw past their boxes) */
    /* frame and text 1, text drawn transparent (opaque gives each letter a
       white background), a solid fill: grey pen 8, or white */
    grey = npens > 8 ? 0x1178 : 0x1170;
    nobj = 0;
    nted = 0;
    root = add(-1, G_BOX, 0, 0x00001121L, 0, 0, PX(32, 0), PY(10, 16));
    frame = add(root, G_BOX, 0, 0x00FF1101L, PX(0, 1), 0, PX(31, 6), PY(9, 6));
    left = add(frame, G_BOX, 0, 0x00FF1100L, 0, PY(0, 1), PX(17, 6), PY(9, 5));
    THPOP = addtext(left, TOUCHEXIT, themetxt, 0, 0, PX(17, 6), PY(1, 0), -1, 0x1180);
    grid = add(left, G_IBOX, 0, 0x00001100L, PX(3, 4), PY(1, 1), PX(14, 0), PY(8, 4));
    for (i = 0; i < 16; i++) {
        static const WORD gx[4][2] = { { 0, 5 }, { 4, 0 }, { 7, 3 }, { 10, 6 } };
        static const WORD gy[4][2] = { { 0, 7 }, { 2, 6 }, { 4, 5 }, { 6, 4 } };
        WORD x = PX(gx[i & 3][0], gx[i & 3][1]), y = PY(gy[i >> 2][0], gy[i >> 2][1]);
        WORD w = PX(2, 4), h = PY(1, 8);
        ub[i].ub_code = draw_swatch;
        ub[i].ub_parm = i;
        if (npens == 2 && i < 2) {           /* two big ones */
            x = i ? PX(7, 6) : PX(1, 0);
            y = PY(2, 6);
            w = PX(5, 1);
            h = PY(3, 7);
        } else if (npens == 4 && i < 4) {    /* four */
            x = (i & 1) ? PX(7, 7) : PX(1, 3);
            y = (i & 2) ? PY(4, 10) : PY(1, 6);
            w = PX(5, 0);
            h = PY(2, 4);
        }
        c = add(grid, G_PROGDEF, TOUCHEXIT, (LONG)&ub[i], x, y, w, h);
        if (i >= npens)
            tree[c].ob_flags |= HIDETREE;
        if (!i)
            SW0 = c;
    }
    /* the bank: up, a track with the first pen's number in its knob, down */
    BUP = add(left, G_BOXCHAR, TOUCHEXIT, 0x01FF0000L | grey, 0, PY(1, 1), PX(3, 3), PY(1, 1));
    BTRACK = add(left, G_BOX, TOUCHEXIT, 0x00FF1111L, 0, PY(2, 2), PX(3, 3), PY(6, 1));
    BKNOB = addtext(BTRACK, TOUCHEXIT, banktxt, 0, 0, PX(3, 3), PY(1, 0), -1, grey);
    BDOWN = add(left, G_BOXCHAR, TOUCHEXIT, 0x02FF0000L | grey, 0, PY(8, 4), PX(3, 3), PY(1, 0));
    if (nbanks <= 1) {
        tree[BKNOB].ob_flags |= HIDETREE;
        tree[BUP].ob_state |= DISABLED;
        tree[BDOWN].ob_state |= DISABLED;
    }
    /* red, green and blue: the value in the knob */
    right = add(frame, G_BOX, 0, 0x00FF1100L, PX(17, 5), PY(0, 1), PX(14, 1), PY(9, 5));
    for (c = 0; c < 3; c++) {
        static const WORD rx[3][2] = { { 0, 1 }, { 4, 7 }, { 9, 5 } };
        WORD x = PX(rx[c][0], rx[c][1]), w = PX(4, 4);
        add(right, G_BOXCHAR, 0, ((LONG)glab[c][0] << 24) | 0x00FF1100L, x, 0, w, PY(1, 0));
        GUP[c] = add(right, G_BOXCHAR, TOUCHEXIT, 0x01FF0000L | grey, x, PY(1, 1), w, PY(1, 0));
        GTRACK[c] = add(right, G_BOX, TOUCHEXIT, 0x00FF1111L, x, PY(2, 2), w, PY(6, 2));
        GKNOB[c] = addtext(GTRACK[c], TOUCHEXIT, valtxt[c], 0, 0, w, PY(1, 0), -1, grey);
        GDOWN[c] = add(right, G_BOXCHAR, TOUCHEXIT, 0x02FF0000L | grey, x, PY(8, 4), w, PY(1, 0));
    }
    /* the buttons */
    bottom = add(root, G_BOX, 0, 0x00FF1100L, PX(0, 1), PY(9, 6), PX(31, 6), PY(1, 10));
    SAVEB = addtext(bottom, SELECTABLE | EXIT, "Save", PX(0, 5), PY(0, 5), PX(6, 1), PY(1, 0), -1, grey);
    OKB = addtext(bottom, SELECTABLE | EXIT | DEFAULT, "Ok", PX(7, 6), PY(0, 5), PX(7, 3), PY(1, 0), -2, grey);
    CANCELB = addtext(bottom, SELECTABLE | EXIT, "Cancel", PX(16, 1), PY(0, 5), PX(7, 3), PY(1, 0), -1, grey);
    rbox = add(bottom, G_IBOX, 0, 0L, PX(24, 2), 0, PX(7, 4), PY(1, 10));
    RELOADB = addtext(rbox, SELECTABLE | EXIT, "Reload", PX(0, 3), PY(0, 5), PX(6, 6), PY(1, 0), -1, grey);
    tree[nobj - 1].ob_flags |= LASTOB;
}

/* a pen's box: its colour, a frame, the chosen one with a thicker one */
static WORD draw_swatch(PARMBLK *pb)
{
    WORD i = (WORD)pb->pb_parm, p = bank * 16 + i, r[4], clip[4], l[10], k;
    clip[0] = pb->pb_xc; clip[1] = pb->pb_yc;
    clip[2] = pb->pb_xc + pb->pb_wc - 1; clip[3] = pb->pb_yc + pb->pb_hc - 1;
    vs_clip(vh, 1, clip);
    vswr_mode(vh, 1);
    vsf_perimeter(vh, 0);
    r[0] = pb->pb_x; r[1] = pb->pb_y;
    r[2] = pb->pb_x + pb->pb_w - 1; r[3] = pb->pb_y + pb->pb_h - 1;
    if (p < npens) {
        vsf_interior(vh, 1);
        vsf_color(vh, p);
        vr_recfl(vh, r);
    }
    vsl_type(vh, 1);
    vsl_width(vh, 1);
    vsl_color(vh, 1);
    for (k = 0; k < (p == pen ? 3 : 1); k++) {   /* the one being set: 3 frames */
        l[0] = r[0] + k; l[1] = r[1] + k; l[2] = r[2] - k; l[3] = r[1] + k;
        l[4] = r[2] - k; l[5] = r[3] - k; l[6] = r[0] + k; l[7] = r[3] - k;
        l[8] = r[0] + k; l[9] = r[1] + k;
        v_pline(vh, 5, l);
    }
    vs_clip(vh, 0, clip);
    return 0;
}

/* r cut down to the CPX's own area (the root): the TOS 4 3D objects are
   drawn a few pixels outside their boxes, and outside the root XControl
   never draws over them again. 0 if nothing is left. */
static WORD in_root(GRECT *r)
{
    WORD x1 = tree[0].ob_x, y1 = tree[0].ob_y;
    WORD x2 = x1 + tree[0].ob_width, y2 = y1 + tree[0].ob_height;
    WORD rx2 = r->g_x + r->g_w, ry2 = r->g_y + r->g_h;
    if (r->g_x < x1) r->g_x = x1;
    if (r->g_y < y1) r->g_y = y1;
    if (rx2 > x2) rx2 = x2;
    if (ry2 > y2) ry2 = y2;
    r->g_w = rx2 - r->g_x;
    r->g_h = ry2 - r->g_y;
    return r->g_w > 0 && r->g_h > 0;
}

/* an object again, with the 3D edge around it, but not past the root */
static void redraw(WORD obj)
{
    GRECT r;
    objc_offset(tree, obj, &r.g_x, &r.g_y);
    r.g_x -= 3;
    r.g_y -= 3;
    r.g_w = tree[obj].ob_width + 6;
    r.g_h = tree[obj].ob_height + 6;
    if (in_root(&r))
        objc_draw(tree, 0, 8, r.g_x, r.g_y, r.g_w, r.g_h);
}

/* the knobs and their values, the bank and the theme's name */
static void place(WORD draw)
{
    WORD c;
    for (c = 0; c < 3; c++) {
        WORD lv = to_level(cur[pen][c]);
        WORD room = tree[GTRACK[c]].ob_height - tree[GKNOB[c]].ob_height;
        tree[GKNOB[c]].ob_y = (WORD)((long)(levels - 1 - lv) * room / (levels - 1));
        num(valtxt[c], lv);
        if (draw)
            redraw(GTRACK[c]);
    }
    if (nbanks > 1) {
        WORD room = tree[BTRACK].ob_height - tree[BKNOB].ob_height;
        tree[BKNOB].ob_y = (WORD)((long)bank * room / (nbanks - 1));
    }
    num(banktxt, bank * 16);
    theme = which_theme();               /* from the pens: set by hand, too */
    scopy(themetxt, "Theme: ", 8);
    scopy(themetxt + 7, theme >= 0 ? theme_name[theme] : "Custom", sizeof themetxt - 7);
    if (draw) {
        if (nbanks > 1)
            redraw(BTRACK);
        redraw(THPOP);
    }
}

/* (cpxstart.S) call one of XControl's functions that return a pointer */
extern void *xcall_p(void *fn, void *arg);

/* the tree drawn in area, in each visible part of XControl's window */
static void redraw_area(GRECT *area)
{
    GRECT *r = (GRECT *)xcall_p((void *)xcpb->GetFirstRect, area);
    WORD n = 0;
    while (r && n++ < 64) {
        GRECT c = *r;
        if (in_root(&c))
            objc_draw(tree, 0, 8, c.g_x, c.g_y, c.g_w, c.g_h);
        r = (GRECT *)xcall_p((void *)xcpb->GetNextRect, 0);
    }
}

static void redraw_swatches(void)
{
    WORD i;
    for (i = 0; i < 16 && i < npens; i++)
        redraw(SW0 + i);
}

/* one gun of the pen being set to level lv */
static void set_gun(WORD c, WORD lv)
{
    if (lv < 0) lv = 0;
    if (lv > levels - 1) lv = levels - 1;
    if (lv == to_level(cur[pen][c]))
        return;
    cur[pen][c] = to_vdi(lv);
    set_pen(pen);
    changed = 1;
    place(1);
    redraw(SW0 + (pen & 15));
}


static WORD button_held(void)
{
    WORD x, y, b, k;
    graf_mkstate(&x, &y, &b, &k);
    return b & 1;
}

/* an arrow: one step, then more while the button is held */
static void arrow_gun(WORD c, WORD step)
{
    WORD n = 0;
    do {
        set_gun(c, to_level(cur[pen][c]) + step);
        evnt_timer(n++ ? 40 : 250, 0);
    } while (button_held());
}

static void track_gun(WORD c)
{
    WORD mx, my, b, k, tx, ty, room, kh = tree[GKNOB[c]].ob_height;
    graf_mkstate(&mx, &my, &b, &k);
    objc_offset(tree, GTRACK[c], &tx, &ty);
    room = tree[GTRACK[c]].ob_height - kh;
    if (room > 0)
        set_gun(c, levels - 1 - (WORD)((long)(my - ty - kh / 2) * (levels - 1) / room));
}

static void drag_gun(WORD c)
{
    WORD pos = graf_slidebox(tree, GTRACK[c], GKNOB[c], 1);     /* 0 top .. 1000 */
    set_gun(c, (WORD)(((long)(1000 - pos) * (levels - 1) + 500) / 1000));
    place(1);
}

static void set_bank(WORD b)
{
    if (b < 0) b = 0;
    if (b > nbanks - 1) b = nbanks - 1;
    if (b == bank)
        return;
    bank = b;
    pen = bank * 16 + (pen & 15);
    place(1);
    redraw_swatches();
}

static void choose_pen(WORD i)
{
    WORD was = pen;
    if (bank * 16 + i >= npens)
        return;
    pen = bank * 16 + i;
    redraw(SW0 + (was & 15));
    redraw(SW0 + i);
    place(1);
}

static void popup_theme(void)
{
    static char items[NTHEMES][16];
    static char *list[NTHEMES];
    GRECT b, w;
    WORD i, k, r;
    /* each one the same width, the name after room for the tick, so the
       popup lists them left-aligned */
    for (i = 0; i < NTHEMES; i++) {
        scopy(items[i], "  ", 3);
        scopy(items[i] + 2, theme_name[i], 12);
        for (k = 2; items[i][k]; k++)
            ;
        while (k < 13)
            items[i][k++] = ' ';
        items[i][k] = 0;
        list[i] = items[i];
    }
    objc_offset(tree, THPOP, &b.g_x, &b.g_y);
    b.g_w = tree[THPOP].ob_width;
    b.g_h = tree[THPOP].ob_height;
    /* the whole screen to open in, so more than three show at once */
    wind_get(0, WF_WORKXYWH, &w.g_x, &w.g_y, &w.g_w, &w.g_h);
    r = xcpb->Popup(list, NTHEMES, theme, 3, &b, &w);
    if (r >= 0 && r < NTHEMES) {
        apply_theme(r);
        place(1);
        redraw_swatches();
    }
}

static void save(void)
{
    WORD i, k;
    if (!xcpb->XGen_Alert(SAVE_DEFAULTS))
        return;
    save_area.magic = SAVE_MAGIC;
    save_area.npens = npens;
    save_area.theme = theme;
    for (i = 0; i < npens; i++)
        for (k = 0; k < 3; k++)
            save_area.rgb[i][k] = cur[i][k];
    xcpb->CPX_Save(&save_area, 6L + (long)npens * 6);
}

/* true colour: what is on screen keeps the old colours until it is drawn
   again - all of it */
static void redraw_screen(void)
{
    WORD x, y, w, h;
    if (!direct || !changed)
        return;
    wind_get(0, WF_WORKXYWH, &x, &y, &w, &h);
    form_dial(FMD_FINISH, 0, 0, 0, 0, x, y, w, h);
}

static WORD cpx_call(GRECT *work)
{
    WORD msg[8], obj, i, c, done = 0, ok = 0;
    tree[0].ob_x = work->g_x;
    tree[0].ob_y = work->g_y;
    read_pens();
    for (i = 0; i < npens; i++)
        for (c = 0; c < 3; c++)
            orig[i][c] = cur[i][c];
    orig_theme = theme;
    changed = 0;
    if (pen >= npens)
        pen = bank = 0;
    place(0);
    redraw_area(work);                   /* Xform_do doesn't: the CPX does */
    while (!done) {
        obj = xcpb->Xform_do(tree, 0, msg);
        if (obj == -1) {
            if (msg[0] == WM_REDRAW)
                redraw_area((GRECT *)&msg[4]);
            else if (msg[0] == WM_CLOSED)
                done = ok = 1;
            else if (msg[0] == AC_CLOSE)
                done = 1;
            continue;
        }
        obj &= 0x7FFF;
        if (obj >= SW0 && obj < SW0 + 16)
            choose_pen(obj - SW0);
        else if ((obj == BUP || obj == BDOWN) && nbanks > 1) {
            WORD n = 0;
            do {
                set_bank(bank + (obj == BUP ? -1 : 1));
                evnt_timer(n++ ? 80 : 250, 0);
            } while (button_held());
        } else if (obj == BKNOB && nbanks > 1) {
            WORD pos = graf_slidebox(tree, BTRACK, BKNOB, 1);
            set_bank((WORD)(((long)pos * (nbanks - 1) + 500) / 1000));
            place(1);
        } else if (obj == BTRACK && nbanks > 1) {
            WORD mx, my, b, k, tx, ty;
            graf_mkstate(&mx, &my, &b, &k);
            objc_offset(tree, BKNOB, &tx, &ty);
            set_bank(bank + (my < ty ? -1 : 1));
        } else if (obj == THPOP)
            popup_theme();
        else if (obj == SAVEB) {
            save();
            tree[SAVEB].ob_state &= ~SELECTED;
            redraw(SAVEB);
        } else if (obj == RELOADB) {
            if (save_area.magic == SAVE_MAGIC) {
                apply_saved();
                changed = 1;
                place(1);
                redraw_swatches();
            }
            tree[RELOADB].ob_state &= ~SELECTED;
            redraw(RELOADB);
        } else if (obj == OKB)
            done = ok = 1;
        else if (obj == CANCELB)
            done = 1;
        else
            for (c = 0; c < 3; c++) {
                if (obj == GUP[c])
                    arrow_gun(c, 1);
                else if (obj == GDOWN[c])
                    arrow_gun(c, -1);
                else if (obj == GKNOB[c])
                    drag_gun(c);
                else if (obj == GTRACK[c])
                    track_gun(c);
            }
    }
    tree[OKB].ob_state &= ~SELECTED;
    tree[CANCELB].ob_state &= ~SELECTED;
    if (!ok) {                           /* Cancel: as they were */
        for (i = 0; i < npens; i++) {
            for (c = 0; c < 3; c++)
                cur[i][c] = orig[i][c];
            set_pen(i);
        }
        theme = orig_theme;
    }
    redraw_screen();
    return 0;                            /* XControl takes the window back */
}

static CPXINFO info;

/* XControl doesn't clear a CPX's BSS when it loads it again: nothing may
   count on a variable starting at 0 - everything is set here */
CPXINFO *cpx_init(XCPB *x)
{
    xcpb = x;
    vh = x->handle;
    probe();
    if (x->booting) {                    /* start-up: the saved colours */
        apply_saved();
        cpx_ret = (CPXINFO *)1L;
        return cpx_ret;
    }
    bank = pen = 0;
    changed = 0;
    build();                             /* every time: the tree is in the BSS */
    theme = save_area.magic == SAVE_MAGIC && save_area.theme > 0 && save_area.theme < NTHEMES ?
            save_area.theme : 0;
    {
        WORD i;
        char *b = (char *)&info;
        for (i = 0; i < (WORD)sizeof info; i++)
            b[i] = 0;
    }
    info.cpx_call = cpx_call;
    cpx_ret = &info;
    return cpx_ret;
}
