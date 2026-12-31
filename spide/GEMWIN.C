/* The page view of the EdWord above: drawing, scrolling, the caret, typing, the mouse. Its windows are those of BRIDGE.C.
 * Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "OLD.H"
#define update_menu ew_update_menu
#include "../gemwin.c"

/* what lies above the page view in the old window: the status line, and in the preview its tool bar. Here both are the form's */
int view_above(DOC *d)
{
    return SBH + (d->toolbar || d->view == VIEW_PREVIEW ? TBH : 0);
}

/* clip: a part of the page view that can be seen */
void view_draw(DOC *d, GRECT *clip)
{
    look_again();                               /* LOOK.C: the theme may be another */
    draw_window(d, clip);
}
