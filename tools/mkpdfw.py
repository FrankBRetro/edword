#!/usr/bin/env python3
# Copyright (c) 2026 Francis C Bullen. SPDX-License-Identifier: MIT (see LICENSE)
# pdfw.h: widths of the PDF's standard fonts for WinAnsi codes 32-255, in
# units of 4/1000 em (one byte each), from ReportLab's copy of Adobe's AFMs
from reportlab.pdfbase.pdfmetrics import stringWidth
fonts = ['Helvetica', 'Helvetica-Bold', 'Times-Roman', 'Times-Bold', 'Times-Italic', 'Times-BoldItalic']
out = ['/* made by tools/mkpdfw.py: the standard fonts\' widths for WinAnsi 32-255, in 4/1000 em */',
       'static const unsigned char pdf_w[6][224] = {']
for f in fonts:
    row = []
    for c in range(32, 256):
        try: ch = bytes([c]).decode('cp1252')
        except UnicodeDecodeError: row.append(0); continue
        row.append(min(255, int(round(stringWidth(ch, f, 1000) / 4))))
    out.append('    { /* %s */' % f)
    for i in range(0, 224, 16): out.append('      ' + ','.join('%3d' % v for v in row[i:i + 16]) + ',')
    out.append('    },')
out.append('};')
open('pdfw.h', 'w').write('\n'.join(out) + '\n')
