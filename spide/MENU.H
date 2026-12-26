/* The entries of the menu bar, and the commands of the EdWord above that they stand for. EDWORD.PRJ has their texts.
 * Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see ../LICENSE) */
#define COMMANDS(X) \
    X(new, C_NEW) X(template, C_TEMPLATE) X(clone, C_CLONE) X(open, C_OPEN) X(import, C_IMPORT) X(close, C_CLOSE) X(save, C_SAVE) X(save_as, C_SAVEAS) \
    X(export, C_EXPORT) X(pdf, C_PDF) X(layout, C_PAGE) X(headfoot, C_HEADFOOT) X(preview, C_PREVIEW) X(print, C_PRINT) X(quit, C_QUIT) \
    X(undo, C_UNDO) X(redo, C_REDO) X(cut, C_CUT) X(copy, C_COPY) X(paste, C_PASTE) X(cut_slot, C_CUTSLOT) X(copy_slot, C_COPYSLOT) \
    X(paste_slot, C_PASTESLOT) X(all, C_SELALL) X(columns, C_COLSEL) X(find, C_FIND) X(find_next, C_FINDNEXT) X(find_prev, C_FINDPREV) \
    X(date, C_INSDATE) X(time, C_INSTIME) X(page_break, C_PGBRK) X(column_break, C_COLBRK) X(page_numbers, C_PAGENUM) X(set_mark, C_INSBM) \
    X(table, C_TBLINS) X(table_set, C_TBLPROP) X(chart, C_CHART) X(picture, C_PICTURE) X(drawing, C_DRAWING) X(contents, C_TOC) X(file, C_INSFILE) \
    X(object, C_OBJPROP) \
    X(fonts, C_MOREFONTS) X(plain, C_PLAIN) X(bold, C_BOLD) X(italic, C_ITALIC) X(under, C_UNDER) X(black, C_COLOR0) X(red, C_COLOR0 + 1) \
    X(green, C_COLOR0 + 2) X(blue, C_COLOR0 + 3) X(cyan, C_COLOR0 + 4) X(magenta, C_COLOR0 + 5) X(yellow, C_COLOR0 + 6) X(grey, C_COLOR0 + 7) \
    X(left, C_JLEFT) X(centre, C_JCENTRE) X(right, C_JRIGHT) X(full, C_JFULL) X(space1, C_SP1) X(space15, C_SP15) X(space2, C_SP2) \
    X(indents, C_INDENTS) X(hanging, C_HANGING) X(bullets, C_BULLETS) X(numbers, C_NUMBERS) X(wrap, C_WRAPCOL) \
    X(spell, C_SPELL) X(live, C_LIVESPELL) X(thesaurus, C_THES) X(summary, C_SUMMARY) X(repaginate, C_REPAG) X(slots, C_SLOTS) X(no_slots, C_CLEARSLOTS) \
    X(ud_load, C_UDLOAD) X(ud_new, C_UDNEW) X(ud1, C_UD0) X(ud2, C_UD0 + 1) X(ud3, C_UD0 + 2) X(ud4, C_UD0 + 3) X(prefs, C_PREFS) \
    X(view_doc, C_VDOC) X(view_both, C_SPLIT) X(view_codes, C_VCODES) X(view_split, C_SPLITWIN) X(zoom_in, C_ZOOMIN) X(zoom_out, C_ZOOMOUT) \
    X(zoom_width, C_ZOOMFIT) X(zoom_page, C_ZOOMPAGE) X(rulers, C_RULERS) X(guides, C_GUIDES) X(prev_page, C_PREVPAGE) X(next_page, C_NEXTPAGE) \
    X(go_page, C_GOTOPAGE) X(go_mark, C_GOTOBM) \
    X(win1, C_WIN0) X(win2, C_WIN0 + 1) X(win3, C_WIN0 + 2) X(win4, C_WIN0 + 3) X(win5, C_WIN0 + 4) X(win6, C_WIN0 + 5) X(win7, C_WIN0 + 6) \
    X(win8, C_WIN0 + 7) X(win9, C_WIN0 + 8)
