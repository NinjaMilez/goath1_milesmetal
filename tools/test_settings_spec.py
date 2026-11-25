"""GOAT H1's Settings screen's rows (tools/settings_spec.py): settings_spec.inc
is the one the spec writes, each row one of the model's, and the C is C89's."""
import json
import re
from pathlib import Path
from xml.etree import ElementTree

from tools import settings_spec


def test_inc_is_the_specs():
    source, report = settings_spec.written()
    written = settings_spec.INC.read_bytes().replace(b"\r\n", b"\n")
    assert written == source.encode("ascii"), "run tools/settings_spec.py"
    assert [line for line in report.splitlines() if line.startswith("ERROR ")] == []


def test_rows_are_the_models():
    """each row's screen and keys are the model's, and its setting
    config.toml's or the menus' own"""
    rows, _report = settings_spec.build()
    config = settings_spec.config_types(settings_spec.CONFIG)
    model = {}
    for screen in ElementTree.parse(settings_spec.MODEL).getroot().iter("screen"):
        for row in screen.iter("row"):
            model[(screen.get("name"), row.get("key"))] = row.get("setting", "")
    for row in rows:
        for key in row["row"].split():
            assert (row["screen"], key) in model, row["id"]
            setting = model[(row["screen"], key)]
            assert not setting or setting in config or settings_spec.MODEL_SETTINGS.fullmatch(setting), row["id"]


def test_inc_is_c89():
    text = settings_spec.INC.read_text(encoding="ascii")
    assert "//" not in re.sub(r'"(?:[^"\\]|\\.)*"', '""', text)
    for literal in re.findall(r'"((?:[^"\\]|\\.)*)"', text):
        assert len(literal) <= settings_spec.LITERAL_BYTES
    assert all(32 <= ord(c) < 127 or c in "\t\n" for c in text)


def test_c_string():
    assert settings_spec.c_string('a "b" \\') == r'"a \"b\" \\"'
    # (an escape is three digits, so a digit after it is its own)
    assert settings_spec.c_string("›1") == r'"\342\200\2721"'
    assert len(settings_spec.literal_cut("word " * 200)) <= settings_spec.LITERAL_BYTES


MODEL = """<menus>
	<screen name="a/video_screen" tab="VIDEO" title="VIDEO">
		<row key="mode" kind="choice" setting="display.mode" label="WINDOW"/>
		<row key="aa" kind="choice" setting="display.aa" label="ANTI-ALIASING"/>
		<row key="aa_android" kind="choice" setting="display.aa" label="ANTI-ALIASING" when="android"/>
		<row key="fov" kind="slider" setting="display.fov" label="FIELD OF VIEW"/>
		<row key="look" kind="slider" setting="profile.look_sensitivity" label="LOOK"/>
		<row key="keys" kind="link" label="KEY BINDINGS ›" open="a/keys_screen"/>
	</screen>
	<screen name="a/keys_screen" title="KEY BINDINGS">
		<row key="command_1" kind="binding" label=""/>
		<row key="command_2" kind="binding" label=""/>
		<row key="calibrate" kind="status" label="CALIBRATE" run="port calibrate"/>
	</screen>
	<screen name="a/other_screen" title="OTHER">
		<row key="mode" kind="choice" setting="display.mode" label="WINDOW"/>
	</screen>
</menus>
"""

CONFIG = """
	{ "display.mode", _config_string, "\\"window\\"", ...
	{ "display.aa", _config_string, "\\"off\\"", ...
	{ "display.fov", _config_integer, "70", ...
	{ "display.vsync", _config_boolean, "true", ...
	{ "display.render_scale", _config_real, "1", ...
"""


def row(id, key="", control="cycler", old_screen="VIDEO", label="", **more):
    item = {"id": id, "origin": "menu", "tab": "VIDEO", "section": "S", "old_screen": old_screen, "label": label,
        "key": key, "control": control, "typed_entry": "", "restart_required": False, "keep_revert": False,
        "risky": False, "greyed_by": [], "greyed_state": "", "hidden_by": [], "hidden_state": "", "keywords": "",
        "tags": [], "value_tags": []}
    item.update(more)
    return item


def built(tmp_path: Path, rows: list, quick=()):
    spec = tmp_path / "spec.json"
    spec.write_text(json.dumps({"tabs": ["QUICK", "VIDEO"], "quick": list(quick), "rows": rows}), encoding="utf-8")
    model = tmp_path / "settings.xml"
    model.write_text(MODEL, encoding="utf-8")
    config = tmp_path / "port_config.c"
    config.write_text(CONFIG, encoding="utf-8")
    found, report = settings_spec.build(spec, model, config)
    return {item["id"]: item for item in found}, report


def test_enabled(tmp_path):
    # (GOAT's own condition, BACKLOG B3: written only where a row has one)
    found, _report = built(tmp_path, [row("A", "display.mode", enabled="vsync=true"), row("B", "display.mode")])
    assert found["A"]["enabled"] == "vsync=true" and found["B"]["enabled"] == ""
    source = settings_spec.c_source(list(found.values()), ["QUICK", "VIDEO"], [])
    assert source.count('"vsync=true" },') == 1
    assert source.count('"", "" },') == 1


def test_left_out(tmp_path):
    found, report = built(tmp_path, [row("A", "display.mode", origin="config"), row("B", origin="proposed")])
    assert found == {}
    assert "left out: config 1, proposed 1" in report


def test_setting_prefers_the_old_screen(tmp_path):
    found, report = built(tmp_path, [row("A", "display.mode", old_screen="OTHER"), row("B", "display.mode")])
    assert found["A"]["screen"] == "a/other_screen"
    assert found["B"]["screen"] == "a/video_screen"
    assert "WARN A: mode chosen of" in report


def test_variants(tmp_path):
    found, _report = built(tmp_path, [row("A", "display.aa")])
    assert found["A"]["row"] == "aa aa_android"


def test_renamed_setting(tmp_path):
    found, report = built(tmp_path, [row("A", "display.vsinc"), row("B", "display.vsync")])
    assert found == {}
    assert "ERROR A: display.vsinc is not a setting (renamed or removed?); nearest display.vsync" in report
    assert "ERROR B: display.vsync is no page's setting" in report


def test_menus_own_setting(tmp_path):
    found, _report = built(tmp_path, [row("A", "profile.look_sensitivity", control="slider")])
    assert found["A"]["row"] == "look"


def test_buttons(tmp_path):
    found, report = built(tmp_path, [row("A", control="action", label="Key  bindings"),
        row("B", control="action", label="CALIBRATE", old_screen="KEY BINDINGS"),
        row("C", control="action", label="NOWHERE")])
    assert found["A"]["row"] == "keys"
    assert found["B"]["row"] == "calibrate"
    assert "ERROR C: no button labelled NOWHERE" in report


def test_template(tmp_path):
    found, report = built(tmp_path, [row("A", control="keybind", label="KEY", old_screen="controls",
        template="command_1..CONTROL_ROWS"), row("B", control="keybind", template="pad_1..REMAP_ROWS")])
    assert found["A"]["row"] == "command_1" and found["A"]["screen"] == "a/keys_screen"
    assert "ERROR B: no model rows pad_<n>" in report


def test_controls(tmp_path):
    found, report = built(tmp_path, [row("A", "display.mode", control="slider"),
        row("B", "display.fov", control="slider"), row("C", "display.fov", control="switch")])
    assert list(found) == ["B"]
    assert "ERROR A: a slider over a choice row (mode)" in report
    assert "ERROR C: a switch over display.fov's _config_integer" in report


def test_conditions_and_quick(tmp_path):
    found, report = built(tmp_path, [row("A", "display.mode", hidden_by=["B", "Z"]), row("B", "display.fov",
        control="slider")], quick=["B", "Y"])
    assert found["A"]["hidden_by"] == ["B"]
    assert "WARN A: hidden_by Z left out: no such row" in report
    assert "WARN Y: on QUICK, but no such row" in report


def test_c_source_order_and_flags(tmp_path):
    rows = [row("A", "display.fov", control="slider", typed_entry="number", restart_required=True),
        row("B", "display.mode", label='say "hi"')]
    spec = tmp_path / "spec.json"
    spec.write_text(json.dumps({"tabs": ["QUICK", "VIDEO"], "quick": ["B"], "rows": rows}), encoding="utf-8")
    (tmp_path / "settings.xml").write_text(MODEL, encoding="utf-8")
    (tmp_path / "port_config.c").write_text(CONFIG, encoding="utf-8")
    found, _report = settings_spec.build(spec, tmp_path / "settings.xml", tmp_path / "port_config.c")
    source = settings_spec.c_source(found, ["QUICK", "VIDEO"], ["B"])
    assert "SETTINGS_SPEC_RESTART | SETTINGS_SPEC_TYPED_NUMBER" in source
    assert r'"say \"hi\""' in source
    assert "settings_spec_quick[] =\n{\n\t1,\n};" in source

def test_wording():
    """B20: a label in capitals; a help under 50 words, in the present tense,
    a sentence (the part before a "|" note)"""
    report = settings_spec.Report()
    settings_spec.wording(row("A", label="Mode"), [{"help": "shows it"}, {"help": "It will show. |a note"}], report)
    settings_spec.wording(row("B", label="MODE"), [{"help": " ".join(["Word"] * 50) + "."}], report)
    settings_spec.wording(row("C", label="MODE"), [{"help": "Shows it. 2 is less.|note"}, {"help": ""}], report)
    lines = report.lines
    assert "ERROR A: label 'Mode' not in capitals" in lines
    assert "ERROR A: help not starting a sentence" in lines
    assert "ERROR A: help not ending a sentence" in lines
    assert "ERROR A: help not in the present tense: 'will'" in lines
    assert "ERROR B: help of 50 words, not under 50" in lines
    assert not [line for line in lines if line.startswith("ERROR C")]
