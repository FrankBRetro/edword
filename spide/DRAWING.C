/* The window for a drawing. What happens in it is that of the EdWord above: see GEMOBJ.C. Copyright (c) 2026 Francis C Bullen.
 * SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "FORMS.H"
#include <formlow.h>
#include <stdio.h>
#include <string.h>
#include "BRIDGE.H"

static void state(void)
{
    static int fill = -1, width = -1;
    static const char *const fills[] = { "None", "White", "Grey", "Solid" };
    DRAWSTATE s;
    char b[200];
    int i;
    drawing_state(&s);
    ctl_set(&drawing_tools, s.tool);
    for (i = 0; i < 7; i++)
    {
        if (toolbar_down(&drawing_tools, i) != (i == s.tool))
        {
            toolbar_press(&drawing_tools, i, i == s.tool);
        }
    }
    if (fill != s.fill || width != s.width)
    {
        fill = s.fill;
        width = s.width;
        sprintf(b, "%s:None;White;Grey;Solid\nLine %d:0;1;2;3;4;5\nColour:Black;Red;Green;Blue;Cyan;Magenta;Yellow;Grey", fills[fill & 3], width);
        ctl_set_text(&drawing_looks, b);
    }
    toolbar_enable(&drawing_order, 0, s.picked);
    toolbar_enable(&drawing_order, 1, s.picked);
}

int drawing_show(const char *name)
{
    char b[60];
    sprintf(b, "Drawing - %.40s", name);
    form_title(&frm_drawing, b);
    frm_drawing.data = &frm_drawing;            /* not one of the dialogs: BRIDGE.C looks for it */
    if (!form_show(&frm_drawing))
    {
        return -1;
    }
    return frm_drawing.win;
}

void drawing_ready(void)
{
    state();
    ctl_redraw(&drawing_page);
}

void drawing_hide(void)
{
    if (frm_drawing.win)
    {
        form_close(&frm_drawing);
    }
}

void on_drawing_close(FORM *f, CONTROL *c)
{
    (void)c;
    f->data = NULL;
    drawing_gone();
}

void on_drawing_draw(FORM *f, CONTROL *c)
{
    GRECT r;
    int x, y, w, h, ox, oy;
    (void)f;
    (void)c;
    draw_area(&x, &y, &w, &h);
    draw_origin(&ox, &oy);
    r.x = x + ox;
    r.y = y + oy;
    r.w = w;
    r.h = h;
    drawing_draw(&r);
}

void on_drawing_click(FORM *f, CONTROL *c)
{
    (void)c;
    drawing_click(_click_x, _click_y, f->clicks);
    if (f->win)
    {
        state();
    }
}

void on_drawing_tool(FORM *f, CONTROL *c)
{
    (void)f;
    drawing_tool((int)ctl_value(c));
    state();
}

void on_drawing_style(FORM *f, CONTROL *c)
{
    (void)f;
    drawing_style((int)ctl_value(c), toolbar_choice(c));
    state();
}

void on_drawing_order(FORM *f, CONTROL *c)
{
    (void)f;
    drawing_arrange((int)ctl_value(c));
    state();
}
