"""GOAT Settings M7 slider-corner easing and folder-tab width geometry."""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, mutated, read, run


def generated(fault=None):
    code = read('port/linux/game/goat_menu_geometry.inc')
    if fault == 'threshold':
        code = mutated(code, '0.95f', '0.90f')
    if fault == 'end':
        code = mutated(code, 'if (along >= 1.0f)', 'if (along >= 1.2f)')
    if fault == 'linear':
        code = mutated(code, 'radius * along * along * (3.0f - 2.0f * along)', 'radius * along')
    if fault == 'dot':
        code = mutated(code, '(marked ? dot : 0)', '0')
    return (('under_test.inc', code),)


@pytest.mark.parametrize('case', [
    'range_0_1', 'range_0_1000', 'range_fov', 'range_reversed',
    'monotonic', 'empty_and_zero_radius', 'tabs',
])
def test_case(case):
    status, output = run(build('goat_menu_geometry', generated()), case)
    assert status == 0, output


@pytest.mark.parametrize('fault,case', [
    ('threshold', 'range_0_1'), ('end', 'range_0_1'),
    ('linear', 'monotonic'), ('dot', 'tabs'),
])
def test_negative(fault, case):
    status, output = run(build('goat_menu_geometry', generated(fault)), case)
    assert status == CHECK_FAILED, output
