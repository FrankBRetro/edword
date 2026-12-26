/* From the dialogs of the EdWord above only names of files, folders and window places are used. Copyright (c) 2026 Francis C Bullen.
 * SPDX-License-Identifier: MIT (see ../LICENSE) */
#include "OLD.H"
#define alert old_alert
#define ask_file old_ask_file
#define busy_begin old_busy_begin
#define busy_end old_busy_end
#define busy_ptr old_busy_ptr
#define busy_ptr_track old_busy_ptr_track
#define dlg_about old_dlg_about
#define dlg_goto old_dlg_goto
#define dlg_headfoot old_dlg_headfoot
#define dlg_indents old_dlg_indents
#define dlg_objprops old_dlg_objprops
#define dlg_open_for old_dlg_open_for
#define dlg_page old_dlg_page
#define dlg_pagenum old_dlg_pagenum
#define dlg_print old_dlg_print
#define dlg_size old_dlg_size
#define dlg_summary old_dlg_summary
#define dlg_table old_dlg_table
#define dlg_template old_dlg_template
#define dlg_textexport old_dlg_textexport
#define dlg_textimport old_dlg_textimport
#define dlg_wrapcol old_dlg_wrapcol
#define gauge_cancelable old_gauge_cancelable
#define gauge_cancelled old_gauge_cancelled
#define gauge_close old_gauge_close
#define gauge_msg old_gauge_msg
#define gauge_open old_gauge_open
#define gauge_set old_gauge_set
#define objprops_anchor old_objprops_anchor
#define popup old_popup
#define popup2 old_popup2
#define popup_rsc old_popup_rsc
#include "../gemdlg.c"
#undef alert
#undef ask_file
#undef busy_begin
#undef busy_end
#undef busy_ptr
#undef busy_ptr_track
#undef dlg_about
#undef dlg_goto
#undef dlg_headfoot
#undef dlg_indents
#undef dlg_objprops
#undef dlg_open_for
#undef dlg_page
#undef dlg_pagenum
#undef dlg_print
#undef dlg_size
#undef dlg_summary
#undef dlg_table
#undef dlg_template
#undef dlg_textexport
#undef dlg_textimport
#undef dlg_wrapcol
#undef gauge_cancelable
#undef gauge_cancelled
#undef gauge_close
#undef gauge_msg
#undef gauge_open
#undef gauge_set
#undef objprops_anchor
#undef popup
#undef popup2
#undef popup_rsc
int alert(int def, int icon, int text, int buttons, ...);

int file_pick(char *path, const char *title, const char *mask);

int ask_file(const char *title, const char *pattern, const char *defname, char *out)
{
    char path[400], *s;
    seldir_init();
    strcpy(path, seldir);
    s = strrchr(path, '\\');
    if (s)
    {
        s[1] = 0;
    }
    strncat(path, defname ? defname : "", 120);
    if (!file_pick(path, title, pattern) || !*path)
    {
        return 0;
    }
    s = strrchr(path, '\\');
    if (!s || !s[1])
    {
        return 0;
    }
    strcpy(out, path);
    s[1] = 0;
    strcpy(seldir, path);
    strcat(seldir, "*.*");
    return 1;
}
