"""Settings submenu unit and deliberate negative controls."""
import sys
from pathlib import Path
import pytest
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import build, mutated, read, run, CHECK_FAILED

CASES = ['tab_page', 'first_shown', 'submenu_page', 'cross_tab', 'most', 'enter', 'refocus', 'leave', 'member']
CONTROLS = [('rows[i].tab != tab || !rows[i].shown', 'rows[i].tab != tab || 0', 'tab_page'),
            ('if (goat_submenu_seen(seen, used, rows[i].submenu))', 'if (0 && goat_submenu_seen(seen, used, rows[i].submenu))', 'tab_page'),
            ('if (goat_submenu_empty(rows[i].submenu))', 'if (1)', 'tab_page'),
            ('s->back = 0;', 's->back = 1;', 'refocus'),
            ('rows[i].tab != tab || !rows[i].shown', '0 || !rows[i].shown', 'cross_tab')]

def generated(fault=None):
    code = read('port/linux/game/goat_submenu.inc')
    if fault:
        code = mutated(code, fault[0], fault[1])
    return (('under_test.inc', code),)

@pytest.mark.parametrize('case', CASES)
def test_case(case):
    status, output = run(build('goat_submenu', generated()), case)
    assert status == 0, output

@pytest.mark.parametrize('fault', CONTROLS)
def test_negative(fault):
    status, output = run(build('goat_submenu', generated(fault)), fault[2])
    assert status == CHECK_FAILED, output
