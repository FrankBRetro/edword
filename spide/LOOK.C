/* The colours around the pages: those of this program's theme, and not the old one's own. Copyright (c) 2026 Francis C Bullen.
 * SPDX-License-Identifier: MIT (see ../LICENSE) */
#include <port.h>
#include <formlow.h>
#include <theme.h>
#include "../gemui.h"

int theme_id = -1, theme_sys;

int theme_on(void)
{
    return app_colours >= 16;
}

/* With 16 or 32 bits a dot each VDI workstation has colours of its own: the theme's are only in the forms' one, and the pages have another. So each
 * pen that is used is given the same colour there, once in every drawing */
static short known[TH_NROLES];

void look_again(void)
{
    memset(known, 0, sizeof known);
}

static int same_colour(int role, int pen)
{
    static int own = -1;
    short c[57];
    if (own < 0)
    {
        vq_extnd(vhandle, 1, c);
        own = c[4] > 8;
    }
    if (own && role >= 0 && role < TH_NROLES && known[role] != pen + 1)
    {
        vq_color(app_vdi, pen, 0, c);
        vs_color(vhandle, pen, c);
        known[role] = pen + 1;
    }
    return pen;
}

static int pen_for(int role)
{
    switch (role)
    {
        case TH_FACE:
            return app_face;
        case TH_LIGHT:
            return app_light;
        case TH_DARK:
            return app_dark;
        case TH_TEXT:
            return app_ink;
        case TH_MARGIN:
            return app_dark;
    }
    return app_desk;
}

int theme_pen(int role)
{
    return same_colour(role, pen_for(role));
}

int page_white(void)
{
    return 0;
}

int theme_possible(void)
{
    return 0;
}

int theme_tints_gem(void)
{
    return 0;
}

int theme_top(int slot)
{
    (void)slot;
    return 0;
}

void theme_for(int slot)
{
    (void)slot;
}

void theme_global(void)
{
}

void theme_load(const char *key, const char *val)
{
    (void)key;
    (void)val;
}

void theme_save(void *f)
{
    (void)f;
}

void theme_set_window(int slot, int id, unsigned char rgb[TH_NROLES][3])
{
    (void)slot;
    (void)id;
    (void)rgb;
}

void theme_userdef(OBJECT *o, USERBLK *ub, long parm)
{
    (void)o;
    (void)ub;
    (void)parm;
}

void theme_open(void)
{
    theme_choose(NULL, NULL);
}
