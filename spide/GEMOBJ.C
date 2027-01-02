/* Pictures and drawings of the EdWord above. Its drawing window works in the canvas of DRAWING.FRM: the buttons are a tool bar there.
 * Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "OLD.H"
#include "BRIDGE.H"

/* its drawing window is the form. There are no buttons in the canvas, so they get no room */
#undef wind_calc
#define wind_calc(type, kind, x, y, w, h, ox, oy, ow, oh) (*(ox) = 0, *(oy) = 0, *(ow) = (w), *(oh) = (h))
#undef wind_create
#define wind_create(kind, x, y, w, h) drawing_show(dw.d->base)
#undef wind_open
#define wind_open(win, x, y, w, h) (memset(dw.bt, 0, sizeof dw.bt), dw.barh = 0, drawing_ready())
#undef wind_close
#define wind_close(win) drawing_hide()
#undef wind_delete
#define wind_delete(win) ((void)0)
#undef winpos_save
#define winpos_save(name, win) ((void)0)
#include "../gemobj.c"

/* ---- for DRAWING.C ---- */
void drawing_gone(void)
{
    dw.open = 0;
    dw.wh = -1;
    dw.d = NULL;
    graf_mouse(ARROW, NULL);                    /* not the drawing tools' cross */
}

void drawing_draw(GRECT *clip)
{
    if (dw.open)
    {
        dw_draw(clip);
    }
}

void drawing_click(int x, int y, int clicks)
{
    if (dw.open)
    {
        dw_click(x, y, clicks);
    }
}

int drawing_key(int ks, int key)
{
    int scan = key >> 8 & 255;
    if (!dw.open || ks & (4 | 8) || (scan != 0x53 && scan != 0x0e && scan != 0x0f && scan != 0x48 && scan != 0x50 && scan != 0x4b && scan != 0x4d))
    {
        return 0;
    }
    dw_key(ks, key);
    return 1;
}

void drawing_state(DRAWSTATE *s)
{
    SHAPE *p = cur_shape();
    s->tool = dw.tool;
    s->picked = p != NULL;
    s->fill = p ? p->fill : dw.fill;
    s->width = p ? p->lw : dw.lw;
    s->color = p ? p->color : dw.color;
}

void drawing_tool(int tool)
{
    GRECT r;
    memset(&r, 0, sizeof r);
    button(tool, &r);
}

void drawing_arrange(int remove)
{
    GRECT r;
    memset(&r, 0, sizeof r);
    button(remove ? B_DELETE : B_FRONT, &r);
}

void drawing_style(int what, int value)
{
    SHAPE *p = cur_shape();
    switch (what)
    {
        case 0:
            dw.fill = value;
            if (p)
            {
                p->fill = value;
            }
            break;
        case 1:
            dw.lw = value;
            if (p)
            {
                p->lw = value;
            }
            break;
        default:
            dw.color = value;
            if (p)
            {
                p->color = value;
            }
    }
    if (p)
    {
        dw_changed();
    }
}
