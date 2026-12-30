"""End-to-end checks for the CDAY command-line tools."""

import os
from pathlib import Path
import subprocess
import tempfile
import termios
import unittest
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parent


class CommandTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.directory = Path(tmp.name)
        self.library = self.directory / 'test.own'
        self.xml = self.directory / 'test.xml'

    def run_tool(self, tool, *args, **kwargs):
        return subprocess.run([ROOT / tool, *args], cwd=self.directory,
                              capture_output=True, text=True, **kwargs)

    def test_dates(self):
        self.library.write_text(
            'R0809     August reminder\n'
            'R01010809 January to August\n'
            'R01010839 Invalid end day\n'
            'R010109   Partial range\n'
            'S0809    7123 on Sunday\n'
            'S0809    1Only on Monday\n')
        result = self.run_tool('cday', '-d', '09-08-2026', self.library, check=True)
        self.assertIn('August reminder', result.stdout)
        self.assertIn('January to August', result.stdout)
        self.assertIn('123 on Sunday', result.stdout)
        self.assertNotIn('Only on Monday', result.stdout)
        self.assertNotIn('Invalid end day', result.stdout)
        self.assertNotIn('Partial range', result.stdout)
        for date in ('29-02-2023', '10-11-2026junk', '09-', ''):
            with self.subTest(date=date):
                self.assertNotEqual(self.run_tool('cday', '-d', date).returncode, 0)

    def test_xml(self):
        self.library.write_bytes(
            b'Xlanguage=en&"test"\nB01011999 Caf\xe9 & <friends>\r\n'
            b'B01011999Ccontinued\nS0809     ' + b'x' * 2000 +
            b'\nR08090910 A & B')
        self.run_tool('text2xml', self.library, self.xml, check=True)
        events = ET.parse(self.xml).getroot()
        self.assertEqual(len(events), 3)
        self.assertEqual(events[0].find('message').get('language'), 'en&"test"')
        self.assertEqual(events[0].findtext('message'), 'Café & <friends> continued')
        self.assertEqual(events[1].findtext('message'), 'x' * 2000)
        self.assertEqual(events[2].findtext('message'), 'A & B')
        self.assertEqual(events[2].findall('date')[1].get('month'), '9')

    def test_conversion_failures(self):
        for data in (b'', b'Xcharset=unknown-encoding\nS0101     Test',
                     b'Xcharset=UTF-8\nS0101     bad \xff'):
            with self.subTest(data=data):
                self.library.write_bytes(data)
                result = self.run_tool('text2xml', self.library, self.xml)
                self.assertNotEqual(result.returncode, 0)
        self.library.write_text('S0101     Test')
        for output in (self.directory, Path('/dev/full')):
            if output.exists():
                result = self.run_tool('text2xml', self.library, output)
                self.assertNotEqual(result.returncode, 0)

    @unittest.skipUnless(hasattr(termios, 'tcsetwinsize'), 'needs terminal sizing')
    def test_narrow_terminal(self):
        self.library.write_text('S01011999 Café continued\n')
        master, slave = os.openpty()
        self.addCleanup(os.close, master)
        self.addCleanup(os.close, slave)
        for columns in (8, 10, 13, 80):
            with self.subTest(columns=columns):
                termios.tcsetwinsize(slave, (24, columns))
                result = self.run_tool('cday', '-d', '01-01-2026', self.library,
                                       stdin=slave, check=True)
                self.assertIn('In 1999 Café continued', ' '.join(result.stdout.split()))

    def test_calendar_descriptions(self):
        for date, expected in (
                ('29-02-2024', 'Thursday, February 29, AD 2024'),
                ('30-09-2026', 'Wednesday, September 30, AD 2026'),
                ('22-06-2026', 'Highdei 1 Lithe 7490'),
                ('23-06-2026', "Midyear's day 7490")):
            with self.subTest(date=date):
                result = self.run_tool('cday', '-h', 'events', '-d', date, check=True)
                self.assertIn(expected, result.stdout)

    def test_once_daily(self):
        def run_daily():
            return self.run_tool('cday', '--once-daily', '-h', 'events',
                                 env=dict(os.environ, HOME=str(self.directory)),
                                 check=True).stdout

        marker = self.directory / '.cday' / 'last-run'
        self.assertTrue(run_daily())
        self.assertEqual(run_daily(), '')
        marker.write_text('preserve this')
        os.utime(marker, (1, 1))
        self.assertTrue(run_daily())
        self.assertEqual(run_daily(), '')
        self.assertEqual(marker.read_text(), 'preserve this')

    def test_legacy_daily_marker(self):
        marker = self.directory / '.cday'
        marker.write_text('legacy')
        os.utime(marker, (1, 1))
        env = dict(os.environ, HOME=str(self.directory))
        self.assertTrue(self.run_tool('cday', '-o', '-h', 'events', env=env,
                                      check=True).stdout)
        self.assertEqual(self.run_tool('cday', '-o', '-h', 'events', env=env,
                                       check=True).stdout, '')
        self.assertEqual(marker.read_text(), 'legacy')


if __name__ == '__main__':
    unittest.main()
