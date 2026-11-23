"""Keep/revert countdown unit and its deliberate negative controls."""
import sys
from pathlib import Path
import pytest
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import build, mutated, read, run, CHECK_FAILED

CASES = ['waiting', 'guard', 'choices', 'other', 'timeout', 'extend', 'label', 'off_lost', 'sticky_valid']
CONTROLS = [('now >= keep_revert->deadline', 'now > keep_revert->deadline', 'timeout'),
            ('input == GOAT_KEEP_REVERT_DISPLAY_LOST', '0', 'off_lost'),
            ('now - keep_revert->landed_at < GOAT_KEEP_REVERT_GUARD_MS', '0', 'guard'),
            ('remaining + 999L', 'remaining', 'label')]

def generated(fault=None):
    code = read('port/linux/game/goat_keep_revert.inc')
    if fault: code = mutated(code, fault[0], fault[1])
    return (('under_test.inc', code),)

@pytest.mark.parametrize('case', CASES)
def test_case(case):
    status, output = run(build('goat_keep_revert', generated()), case)
    assert status == 0, output

@pytest.mark.parametrize('fault', CONTROLS)
def test_negative(fault):
    status, output = run(build('goat_keep_revert', generated(fault)), fault[2])
    assert status == CHECK_FAILED, output
