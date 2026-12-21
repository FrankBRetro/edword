#!/usr/bin/env python3
# Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see LICENSE)
"""mkmd.py - a manual's source as Markdown, for EdWord to make the manual itself

    python3 manual/mkmd.py LANG OUTDIR       (from the EdWord source folder)

writes OUTDIR/MANUALxx.MD and OUTDIR/MANUALxx.CFG for manual/MKMANUAL.REX:

- the menu and dialog names ({M_PREFS} and so on) filled in from
  lang/strings.txt, in bold, as the PDF manual has them;
- a cover (title and subtitle, marked @@T1@@ and @@T2@@ for the script to
  make big, introduction, note on the screenshots), a page
  break, "@@TOC@@" where the contents go, and a page break before each
  chapter;
- each screenshot as a paragraph "@@PIC:name@@ caption" (the caption in
  italics): the script puts the picture there; "![name@set]" in the source
  (@falcon, @magic) gives "@@PIC:name@set@@", a picture from the screenshots
  in SHOTS' subfolder of that name (colour ones) instead of SHOTS itself;
- tables with the header row Markdown wants.

The .CFG has lines name=value (title, pdftitle) in the ST's characters.
"""
import os
import re
import sys

LANGS = ('en', 'de', 'es', 'it', 'fr')


def load_strings(lang):
    text, cur = {}, None
    for line in open('lang/strings.txt', encoding='utf-8'):
        line = line.rstrip('\n')
        if line.startswith('@'):
            cur = line[1:].strip()
            text[cur] = {}
        elif cur and re.match(r'\w\w: ?', line):
            text[cur][line[:2]] = line[4:] if len(line) > 3 else ''
    out = {}
    for k, v in text.items():
        s = v.get(lang, v.get('en', ''))
        s = s.replace('\\n', ' ').strip()
        if s.endswith('...'):
            s = s[:-3]
        if s.endswith(':'):
            s = s[:-1]
        out[k] = s
    return out


def st_bytes(s):
    """s in the Atari ST character set (charset.c's table), '?' if it has no such letter"""
    t = open('charset.c').read()
    t = t[t.index('static const unsigned short st_uni[128]'):]
    t = t[t.index('{') + 1:t.index('}')]
    uni = [int(x, 16) for x in re.findall(r'0x([0-9A-Fa-f]+)', t)]
    m = {u: 0x80 + i for i, u in enumerate(uni)}
    return bytes(ord(c) if ord(c) < 128 else m.get(ord(c), ord('?')) for c in s)


def version():
    m = re.search(r'#define ED_VERSION "([^"]+)"', open('gemui.h').read())
    return m.group(1)


def inline(s, ui, bold=True):
    # a UI name in bold (in italics as they are: a caption)
    b = '**' if bold else ''
    return re.sub(r'\{([A-Z][A-Z0-9_]+)\}', lambda m: b + ui.get(m.group(1), m.group(0)) + b, s)


def build(lang, outdir, shots='st'):
    ui = load_strings(lang)
    src = open('manual/src/%s.txt' % lang, encoding='utf-8').read().split('\n')
    meta = {'title': 'EdWord', 'subtitle': 'Manual', 'intro': '', 'shotnote': '', 'contents': 'Contents'}
    out = []                        # blocks of lines, a blank line between them
    para, rows, items = [], [], []
    started = False

    def flush():
        nonlocal para, rows, items
        if para:
            out.append([inline(' '.join(para), ui)])
            para = []
        if items:
            out.append(['- ' + inline(t, ui) for t in items])
            items = []
        if rows:
            n = len(rows[0])
            lines = ['| ' + ' | '.join(inline(c, ui) for c in rows[0]) + ' |', '|' + '---|' * n]
            for r in rows[1:]:
                r = (r + [''] * n)[:n]
                lines.append('| ' + ' | '.join(inline(c, ui) for c in r) + ' |')
            out.append(lines)
            rows = []

    for line in src:
        if line.startswith('@'):
            k, _, v = line[1:].partition(' ')
            meta[k] = v.strip().replace('{VERSION}', version())
            continue
        if not started and line.startswith('#'):
            started = True
            out.append(['@@T1@@**' + meta['title'] + '**'])
            out.append(['@@T2@@**' + meta['subtitle'] + '**'])
            out.append([inline(meta['intro'], ui)])
            note = meta.get('shotnote_' + shots, meta['shotnote'])    # what the shots in SHOTS are
            out.append(['*' + inline(note, ui, False) + '*'])
            out.append(['\\pagebreak'])
            out.append(['@@TOC@@'])
            first = True
        if not line.strip():
            flush()
            continue
        if line.startswith('## '):
            flush()
            out.append(['## ' + inline(line[3:], ui)])
            continue
        if line.startswith('# '):
            flush()
            out.append(['\\pagebreak'])
            out.append(['# ' + inline(line[2:], ui)])
            continue
        m = re.match(r'!\[(\w+)(@\w+)?\]\s*(.*)$', line)     # name, or name@set (FALCON, MAGIC...)
        if m:
            flush()
            out.append(['@@PIC:%s%s@@ *%s*' % (m.group(1), (m.group(2) or '').lower(), inline(m.group(3), ui, False))])
            continue
        if line.startswith('|'):
            if para or items:
                flush()
            rows.append([c.strip() for c in line.strip().strip('|').split('|')])
            continue
        if line.startswith('- '):
            if para or rows:
                flush()
            items.append(line[2:])
            continue
        if rows or items:
            flush()
        para.append(line.strip())
    flush()

    u = lang.upper()
    with open(os.path.join(outdir, 'MANUAL%s.MD' % u), 'w', encoding='utf-8', newline='\r\n') as f:
        f.write('\n\n'.join('\n'.join(b) for b in out) + '\n')
    # in the ST's own characters, as the script hands them to EdWord
    with open(os.path.join(outdir, 'MANUAL%s.CFG' % u), 'wb') as f:
        f.write(st_bytes('title=%s\r\npdftitle=%s - %s\r\n' %
                         (meta['title'], meta['title'], meta['subtitle'])))


if __name__ == '__main__':
    # falcon: SHOTS holds the Falcon's 256-colour screenshots, not the ST's
    if len(sys.argv) not in (3, 4) or (sys.argv[1] not in LANGS and sys.argv[1] != 'all') or \
       (len(sys.argv) == 4 and sys.argv[3] not in ('st', 'falcon')):
        sys.exit('usage: mkmd.py en|de|es|it|fr|all OUTDIR [st|falcon]')
    os.makedirs(sys.argv[2], exist_ok=True)
    for lang in LANGS if sys.argv[1] == 'all' else (sys.argv[1],):
        build(lang, sys.argv[2], sys.argv[3] if len(sys.argv) == 4 else 'st')
