"""EdWord for SpriNTtoMac on the simulated Atari of the spasm project: run.py SPASM EDWORD.PRG [test...]"""
import re, glob, os, shutil, subprocess, sys, tempfile, unittest

SPASM, PRG = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
NAME = os.path.basename(PRG)
WORK = tempfile.mkdtemp(prefix='gem')
EMU = os.path.join(WORK, 'emu68')


class App(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.mkdtemp(dir=WORK)
        os.mkdir(os.path.join(self.d, 'CLIPBRD'))
        shutil.copy(PRG, os.path.join(self.d, NAME))

    def put(self, n, s):
        p = os.path.join(self.d, n)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(s if isinstance(s, bytes) else s.replace('\n', '\r\n').encode('latin-1'))

    def get(self, n, how='latin-1'):
        with open(os.path.join(self.d, n), 'rb') as f:
            s = f.read()
        return s.decode(how).replace('\r\n', '\n') if how else s

    def there(self, n):
        return os.path.exists(os.path.join(self.d, n))

    def run_(self, script, *args, multi=True, limit=9000, **env):
        self.put('../s', script)
        e = dict(os.environ, EMU_LONG='1', **{k: str(v) for k, v in env.items()})
        if multi:
            e.update(EMU_MULTI='1', EMU_MINT='1')
        r = subprocess.run([EMU, '-max', str(limit), '-gem', '../s', NAME, *args], cwd=self.d, env=e, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=300)
        out = r.stdout.decode('latin-1')
        for p in glob.glob(os.path.join(self.d, '*.ppm')):
            if os.environ.get('SHOTS'):
                shutil.copy(p, os.path.join(os.environ['SHOTS'], self._testMethodName + '-' + os.path.basename(p)))
            os.remove(p)
        self.assertEqual(r.returncode, 0, out)
        self.assertNotIn('left open', out)
        return out

    MODES = {}, {'EMU_MONO': 1}, {'EMU_FONT': '8x8'}, {'EMU_FONT': '10x20'}


HERE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


class Tests(App):
    def setUp(self):
        super().setUp()
        shutil.copy(os.path.join(HERE, 'dict', 'EDWORD.DIC'), self.d)
        shutil.copy(os.path.join(HERE, 'dict', 'EDWORD.THS'), self.d)
        shutil.copy(os.path.join(HERE, 'test', 'sample.rtf'), os.path.join(self.d, 'SAMPLE.RTF'))

    def go(self, script, *args, **env):         # it says first that there is no GDOS
        e = dict(EMU_LOOSE=1, EMU_COLOURS=256)
        e.update(env)
        return self.run_('expect GDOS is not loaded\nkey Return\nidle\n' + script, *args, limit=60000, **e)

    SAVE = 'key ^S\nidle\nkey Esc\ntype %s\nkey Return\nidle 2\n'

    def test_type(self):                        # typing, looks, saving, and the same again from the file
        self.go('type Dear \nkey ^B\ntype Atari\nkey ^B\ntype  owner\nkey Return\ntype In the middle\nkey ^E\nidle\nexpect [Edited]\nshot a.ppm\n' + self.SAVE % 'L.EWR' + 'expect [Saved]\nkey ^Q\n')
        t = self.get('L.EWR')
        self.assertIn('Atari', t)
        self.assertIn('\\b', t)
        self.assertIn('\\qc', t)
        self.go('expect L.EWR\nexpect Dear\nexpect middle\nkey ^Q\n', 'L.EWR')

    def test_recent(self):                      # what is opened, imported and saved comes into the desktop's list, and nothing else
        out = self.go('idle 3\n' + self.SAVE % 'L.EWR' + 'expect [Saved]\nidle 3\nkey ^Q\n', 'C:\\SAMPLE.RTF', EMU_GLASS=100)
        self.assertEqual(re.findall(r'RECENT (\S+)', out), ['C:\\SAMPLE.RTF', 'C:\\L.EWR'])
        self.assertNotIn('RECENT', self.go('type Words\nidle 3\nkey ^Q\nexpect Save the changes\nclicktext Discard\n', EMU_GLASS=100))

    def test_close(self):                       # nothing is lost without a question
        self.go('type Words\nkey ^U\nexpect Save the changes\nclicktext Cancel\nidle\nexpect Words\nkey ^Q\nexpect Save the changes\nclicktext Discard\n')

    def test_beside(self):                      # the documents can be used while a dialog is open; what it is about cannot be closed
        self.go('type Dear \nmenu Tools|Preferences\nidle\nexpect Save by itself\nclicktext Dear\nidle\ntype Atari\nidle\nexpect Atari\nshot b.ppm\nmenu Tools|Preferences\nidle\nkey Return\nidle\nabsent Save by itself\n'
                'menu File|Page layout\nidle\nexpect Columns\nclicktext Dear\nkey ^U\nidle\nexpect Columns\nkey ^Q\nidle\nexpect Columns\nclicktext Cancel\nidle\nabsent Columns\nexpect Atari\n'
                'menu Tools|Preferences\nidle\nmenu File|Page layout\nidle\nclicktext Cancel\nidle\nexpect Save by itself\nkey Undo\nidle\nabsent Save by itself\nkey ^Q\nclicktext Discard\n')

    def test_undo(self):
        self.go('type Words\nidle\nkey ^A\nkey ^X\nidle\nabsent Words\nkey Undo\nidle\nexpect Words\nkey ^A\nkey ^C\nkey Right\nkey ^V\nidle\nexpect WordsWords\nkey ^U\nclicktext Discard\nkey ^Q\n')

    def test_find(self):
        self.go('key ^F\nidle\ntype Paragraph\nkey Tab\ntype Section\nkey Return\nidle\nclicktext Replace 1\nidle\nclicktext All\nidle\nexpect replaced\nshot f.ppm\nkey Undo\nidle\nkey ^Q\nclicktext Discard\n', 'SAMPLE.RTF')

    def test_spelling(self):
        self.go('type The housse is grean.\nkey ^A\nkey Left\nkey ^K\nidle 2\nexpect housse\nexpect house\nshot s.ppm\nclicktext Change 1\nidle\nexpect grean\nkey Return\nidle 2\nexpect finished\nkey ^U\nidle\n' + self.SAVE % 'S.EWR' + 'key ^Q\n')
        self.assertIn('The houses is groan.', self.get('S.EWR'))         # the dictionary's first guesses

    def test_thesaurus(self):
        self.go('type happy\nmenu Tools|Thesaurus\nidle 2\nexpect Look up\nshot t.ppm\nkey ^U\nkey ^Q\nclicktext Discard\n')

    def test_tables(self):
        self.go('menu Insert|Table...\nkey Return\nidle\ntype 12\nkey Tab\ntype 34\nidle\nmenu Insert|Table settings\nclicktext Insert a row\nidle\nexpect 12\nexpect 34\n' + self.SAVE % 'T.EWR' + 'key ^Q\n')
        self.assertEqual(self.get('T.EWR').count('\\row\n') or self.get('T.EWR').count('\\row'), 4)

    def test_chart(self):
        self.go('menu Insert|Table...\nkey Return\nidle\ntype Jan\nkey Tab\ntype 12\nidle\nmenu Insert|Chart\nclicktext Bar chart\nidle 2\n' + self.SAVE % 'C.EWR' + 'key ^Q\n')
        self.assertIn('chart', self.get('C.EWR').lower())

    def test_drawing(self):
        self.go('type A drawing\nmenu Insert|Drawing\nidle 2\nclicktext Oval\ndrag 200 200 300 260\nidle\nshot d.ppm\nkey ^U\nidle\n' + self.SAVE % 'D.EWR' + 'key ^Q\n')
        self.assertGreater(len(self.get('D.EWR')), 300)

    def test_dialogs(self):                     # each one opens, and does nothing when it is cancelled
        for m, w in (('File|Page layout', 'Margins'), ('File|Header', 'Footer:'), ('File|New from', 'Newsletter'), ('Insert|Page numbers', 'Looks:'), ('Paragraph|Indents', 'first line'), ('Tools|Preferences', 'Page colours'),
                     ('Paragraph|Wrap', 'Wrap after'), ('View|Go to page', 'Page, 1 to 5')):
            with self.subTest(m):
                self.go('menu %s\nidle\nkey Undo\nidle\nabsent [Edited]\nkey ^Q\n' % m, 'SAMPLE.RTF')

    def test_page(self):                        # what a dialog sets is in the file
        self.go('type Words\nmenu File|Header\nidle\ntype Top of it\nkey Return\nidle\nexpect Top of it\nmenu Insert|Page numbers\nkey Return\nidle\n' + self.SAVE % 'P.EWR' + 'key ^Q\n')
        self.assertIn('Top of it', self.get('P.EWR'))

    def test_preferences(self):                 # they are kept
        self.go('menu Tools|Preferences\nidle\nclicktext Save by itself\nkey Return\nidle\nkey ^Q\n')
        self.assertIn('autosave=1', self.get('SETTINGS.INF'))

    def test_views(self):                       # on every kind of screen
        for env in self.MODES + ({'EMU_COLOURS': 256},):
            with self.subTest(**env):
                self.run_('key Return\nidle\nexpect SAMPLE.RTF\nshot a.ppm\nkey F5\nidle 2\nexpect [Centre]\nshot b.ppm\nkey F6\nidle\nkey F4\nidle\nmenu View|Rulers\nmenu View|Two panes\nidle\nshot c.ppm\nmenu View|Two panes\nmenu File|Print preview\n'
                          'idle 2\nshot d.ppm\nmenu File|Print preview\nmenu View|Whole page\nidle\nkey ^Q\n', 'SAMPLE.RTF', limit=60000, EMU_LOOSE=1, **env)

    def test_export(self):
        for i, (kind, name, has) in enumerate((('Text', 'E.TXT', 'Test Document'), ('Markdown', 'E.MD', '**bold**'), ('Protext', 'E.PRO', 'Document'))):
            with self.subTest(kind):
                self.go('menu File|Export\nidle\nclicktext RTF\nclicktext %s\nidle\nclicktext Export...\nidle\nkey Esc\ntype %s\nkey Return\nidle 2\nkey ^U\nkey ^Q\n' % (kind, name), 'SAMPLE.RTF')
                self.assertIn(has, self.get(name))

    def test_pdf(self):                         # with text as text, and as pictures of the letters
        self.go('rexx 0 PDF A.PDF TEXT\nrexx 0 PDF B.PDF PICTURES SCREEN\nkey ^Q\n', 'SAMPLE.RTF', EMU_REXX=1)
        a, b = self.get('A.PDF', None), self.get('B.PDF', None)
        self.assertTrue(a.startswith(b'%PDF') and b.startswith(b'%PDF'))
        self.assertGreater(len(b), 5000)

    def test_port(self):                        # the commands of the other EdWord
        self.go('rexx 0 VERSION\nresult EdWord 3.\nrexx 0 NEW\nrexx 0 TEXT Written by a script\nrexx 0 NEWLINE\nrexx 0 FONTSIZE 24\nrexx 0 TEXT Large\nidle\nexpect Large\nrexx 0 SELECTALL\nrexx 0 MENU BOLD\nrexx 0 SAVEAS R.EWR\nrexx 0 FILENAME\nresult R.EWR\nrexx 5 FINDTEXT nothing\nrexx 0 QUIT\n', EMU_REXX=1)
        self.assertIn('Written by a script', self.get('R.EWR'))

    def test_windows(self):
        self.go('key ^N\ntype Second\nidle\nmenu Window|1 \nidle\nmenu Window|Tile\nidle\nexpect Second\nmenu Window|Next\nidle\nshot w.ppm\nkey ^Q\nclicktext Discard\n', 'SAMPLE.RTF')


if __name__ == '__main__':
    subprocess.run(['cc', '-O2', '-w', '-o', EMU, *glob.glob(SPASM + '/tests/emu/*.c'), '-lm'], check=True)
    names = [a if '.' in a else 'Tests.' + a for a in sys.argv[3:]]
    del sys.argv[1:]
    try:
        r = unittest.TextTestRunner(verbosity=1).run(unittest.defaultTestLoader.loadTestsFromNames(names or ['Tests'], sys.modules['__main__']))
    finally:
        shutil.rmtree(WORK, True)
    sys.exit(not r.wasSuccessful())
