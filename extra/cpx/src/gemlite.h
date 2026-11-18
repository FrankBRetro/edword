/* gemlite.h - the few AES, VDI and XBIOS calls FCOLOUR.CPX makes, without
 * a C library (built with -mshort: int is 16 bits, as in Turbo C).
 * MIT licence, (c) 2026 Francis C Bullen */
#ifndef GEMLITE_H
#define GEMLITE_H

typedef short WORD;
typedef long  LONG;

typedef struct { WORD g_x, g_y, g_w, g_h; } GRECT;

typedef struct {
    char *te_ptext, *te_ptmplt, *te_pvalid;
    WORD te_font, te_junk1, te_just, te_color, te_junk2, te_thickness, te_txtlen, te_tmplen;
} TEDINFO;

struct PARMBLK;
typedef struct {
    WORD (*ub_code)(struct PARMBLK *pb);
    LONG ub_parm;
} USERBLK;

typedef struct OBJECT {
    WORD ob_next, ob_head, ob_tail;
    unsigned short ob_type, ob_flags, ob_state;
    union { LONG index; char *free_string; TEDINFO *tedinfo; USERBLK *userblk; } ob_spec;
    WORD ob_x, ob_y, ob_width, ob_height;
} OBJECT;

typedef struct PARMBLK {
    OBJECT *pb_tree;
    WORD pb_obj, pb_prevstate, pb_currstate;
    WORD pb_x, pb_y, pb_w, pb_h;
    WORD pb_xc, pb_yc, pb_wc, pb_hc;
    LONG pb_parm;
} PARMBLK;

typedef struct { WORD x, y, buttons, kstate; } MRETS;
typedef struct { WORD m_out, m_x, m_y, m_w, m_h; } MOBLK;

/* object types, flags and states */
#define G_BOX       20
#define G_TEXT      21
#define G_BOXTEXT   22
#define G_PROGDEF   24
#define G_IBOX      25
#define G_BUTTON    26
#define G_BOXCHAR   27
#define G_STRING    28
#define SELECTABLE  0x0001
#define DEFAULT     0x0002
#define EXIT        0x0004
#define LASTOB      0x0020
#define TOUCHEXIT   0x0040
#define HIDETREE    0x0080
#define FL3DIND     0x0200
#define FL3DBAK     0x0400
#define FL3DACT     0x0600
#define SELECTED    0x0001
#define DISABLED    0x0008
#define SHADOWED    0x0020

/* AES */
WORD objc_draw(OBJECT *tree, WORD start, WORD depth, WORD x, WORD y, WORD w, WORD h);
WORD objc_offset(OBJECT *tree, WORD obj, WORD *x, WORD *y);
WORD graf_handle(WORD *wchar, WORD *hchar, WORD *wbox, WORD *hbox);
WORD graf_mkstate(WORD *x, WORD *y, WORD *b, WORD *k);
WORD graf_slidebox(OBJECT *tree, WORD parent, WORD obj, WORD vertical);
WORD graf_mouse(WORD form, void *mf);
WORD evnt_timer(WORD lo, WORD hi);
WORD form_dial(WORD flag, WORD x1, WORD y1, WORD w1, WORD h1, WORD x2, WORD y2, WORD w2, WORD h2);
WORD wind_update(WORD mode);
WORD wind_get(WORD h, WORD field, WORD *a, WORD *b, WORD *c, WORD *d);
WORD shel_get(char *buf, WORD len);
#define FMD_FINISH 3
#define BEG_UPDATE 1
#define END_UPDATE 0
#define WF_WORKXYWH 4

/* VDI, on XControl's workstation */
void vs_color(WORD h, WORD pen, const WORD rgb[3]);
WORD vq_color(WORD h, WORD pen, WORD flag, WORD rgb[3]);
void vq_extnd(WORD h, WORD flag, WORD out[57]);
void vsf_color(WORD h, WORD c);
void vsf_interior(WORD h, WORD s);
void vsf_perimeter(WORD h, WORD on);
void vswr_mode(WORD h, WORD m);
void vr_recfl(WORD h, WORD pxy[4]);
void vs_clip(WORD h, WORD on, WORD pxy[4]);
void vsl_color(WORD h, WORD c);
void vsl_width(WORD h, WORD w);
void vsl_type(WORD h, WORD t);
void v_pline(WORD h, WORD n, WORD pxy[]);

/* XBIOS */
WORD vsetmode(WORD mode);              /* Falcon only */

#endif
