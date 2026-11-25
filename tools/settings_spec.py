"""GOAT H1's Settings screen's rows (display.goat_menus; docs/menu_screens.md,
"GOAT H1's Settings"): port/linux/game/settings_spec.inc, written from the
screen's spec, tools/settings_spec.json (the design's settings-v1.json: its
tabs, the rows of each in order, their labels and the controls they are drawn
as).

The table is an overlay on the menu engine's settings model
(port/assets/menus/model/settings.xml, which tools/port_settings.py writes):
each of its rows names the model's row it shows (its screen and key), so the
values, ranges, conditions and help stay the model's. A spec row is matched to
the model's:

- a row of a config.toml setting (key=) by the model's rows of that setting,
  the one on the spec's old_screen preferred where there are more;
- a button (no key) by the model's rows of no setting with its label;
- a template's (template="command_1..CONTROL_ROWS") by the first of the model's
  rows its prefix names, which opens the page that has them all.

Rows the design adds that no page has yet (origin "config" or "proposed") are
left out until the model has a row of their setting (display.safe_area's, a
row of GOAT H1's alone: when="goat"). What is left out and why, and each choice among several, is in the
report this prints; --check fails on an error (a row the model does not have)
or on a settings_spec.inc that is not the one this would write.
"""

import argparse
import difflib
import json
import re
import sys
import xml.etree.ElementTree as ElementTree
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SPEC = ROOT / "tools/settings_spec.json"
MODEL = ROOT / "port/assets/menus/model/settings.xml"
CONFIG = ROOT / "port/linux/src/port_config.c"
INC = ROOT / "port/linux/game/settings_spec.inc"

CONTROLS = ("switch", "segmented", "slider", "cycler", "dropdown", "action", "keybind", "path", "list")
# (the model's settings that are not config.toml's: menu_functions.c's own,
# shown and written by it: the profile's, the held weapon's, the render scale's)
MODEL_SETTINGS = re.compile(r"(profile|weapon)\.\w+|display\.render_resolution")
# (the model's row kinds a slider can be drawn over: their values are numbers)
SLIDER_KINDS = ("slider", "stepped")
# (C89's least string literal a compiler has to take, after escaping)
LITERAL_BYTES = 509
# (a row's help, the panel's (B20: R202, R539, conflict 111): under this many
# words, present tense, a sentence's capital and full stop; its label capitals)
HELP_WORDS = 50
HELP_FUTURE = re.compile(r"\bwill\b|\w'll\b", re.IGNORECASE)
HELP_END = (".", "!", "?", ")")


def words(text: str) -> str:
    """a label to compare: its words, in one case, without a link's arrow"""
    return " ".join(text.replace("›", " ").split()).casefold()


def screen_names(screen: dict) -> set:
    """the names a spec's old_screen may give a model's screen: its tab, its
    title, its widget's name with or without "_screen", its folder's"""
    parts = screen["name"].split("/")
    names = {screen["tab"], screen["title"], parts[-1], re.sub(r"_screen$", "", parts[-1])}
    if len(parts) > 1:
        names.add(parts[-2])
    return {words(name) for name in names if name}


def config_types(path: Path) -> dict:
    """config_settings[]'s settings: their names and types"""
    text = path.read_text(encoding="utf-8")
    return dict(re.findall(r'\{ "([^"]+)", (_config_\w+),', text))


def model_rows(path: Path) -> list:
    """the model's rows, in its order, each with its screen's names"""
    rows = []
    for screen in ElementTree.parse(path).getroot().iter("screen"):
        names = screen_names({"name": screen.get("name", ""), "tab": screen.get("tab", ""),
            "title": screen.get("title", "")})
        for row in screen.iter("row"):
            rows.append({"screen": screen.get("name", ""), "names": names, "key": row.get("key", ""),
                "kind": row.get("kind", ""), "setting": row.get("setting", ""),
                "label": row.get("label", ""), "help": (row.findtext("help") or "").strip()})
    return rows


def search_words(item: dict) -> str:
    """a row's search words: its keywords, tags and values' tags, lower case,
    each once"""
    found = []
    for text in [item.get("keywords", "")] + list(item.get("tags", [])) + list(item.get("value_tags", [])):
        for word in text.lower().split():
            if word not in found:
                found.append(word)
    return " ".join(found)


def c_string(text: str) -> str:
    """text as a C89 string literal: ASCII, other bytes as octal escapes"""
    out = '"'
    for byte in text.encode("utf-8"):
        if byte in (0x22, 0x5c):
            out += "\\" + chr(byte)
        elif 0x20 <= byte < 0x7f:
            out += chr(byte)
        else:
            # (three digits: an octal escape stops at three, so the next
            # character, a digit or not, never extends it)
            out += "\\%03o" % byte
    return out + '"'


def literal_cut(text: str) -> str:
    """text cut at a word so that its literal is at most LITERAL_BYTES"""
    kept = []
    for word in text.split():
        if len(c_string(" ".join(kept + [word]))) - 2 > LITERAL_BYTES:
            break
        kept.append(word)
    return " ".join(kept)


class Report:
    """what build() decided: errors, warnings and notes, by spec row"""

    def __init__(self):
        self.lines = []
        self.dropped = {}

    def add(self, level: str, row_id: str, text: str):
        self.lines.append("%s %s: %s" % (level, row_id, text))

    def drop(self, level: str, row_id: str, reason: str, text: str):
        self.add(level, row_id, text)
        self.dropped[reason] = self.dropped.get(reason, 0) + 1

    def errors(self) -> list:
        return [line for line in self.lines if line.startswith("ERROR ")]

    def text(self, rows: list, tabs: list) -> str:
        order = {"ERROR": 0, "WARN": 1, "INFO": 2}
        lines = sorted(self.lines, key=lambda line: order[line.split(" ", 1)[0]])
        lines.append("SUMMARY rows: " + ", ".join("%s %d" % (tab, sum(row["tab"] == tab for row in rows))
            for tab in tabs))
        lines.append("SUMMARY left out: " + (", ".join("%s %d" % (reason, count)
            for reason, count in sorted(self.dropped.items())) or "none"))
        return "\n".join(lines) + "\n"


def prefer(candidates: list, item: dict, report: Report) -> list:
    """of the model's rows that would do, those on the spec's old screen (or,
    none there, on the first's screen): the row and its variants, of which the
    game shows the first whose condition holds (when=: a platform's, an
    add-on's)"""
    old = words(item.get("old_screen", ""))
    preferred = [row for row in candidates if old in row["names"]] or candidates
    chosen = [row for row in preferred if row["screen"] == preferred[0]["screen"]]
    if len(chosen) < len(candidates):
        report.add("WARN", item["id"], "%s chosen of %s" % (" ".join(row["key"] for row in chosen),
            ", ".join(row["screen"].rsplit("/", 1)[-1] + "/" + row["key"] for row in candidates)))
    return chosen


def wording(item: dict, found: list, report: Report):
    """a row's label and its help as the panel shows them (B20): its label in
    capitals; its help (the part before a "|" note) under HELP_WORDS words, in
    the present tense, a sentence's capital and stop; an ERROR each"""
    if item["label"] != item["label"].upper():
        report.add("ERROR", item["id"], "label %r not in capitals" % item["label"])
    for help_text in {row["help"].partition("|")[0].strip() for row in found if row["help"]}:
        if len(help_text.split()) >= HELP_WORDS:
            report.add("ERROR", item["id"], "help of %d words, not under %d" % (len(help_text.split()), HELP_WORDS))
        if HELP_FUTURE.search(help_text):
            report.add("ERROR", item["id"], "help not in the present tense: %r" % HELP_FUTURE.search(help_text).group())
        if not help_text[0].isupper() and not help_text[0].isdigit():
            report.add("ERROR", item["id"], "help not starting a sentence")
        if not help_text.endswith(HELP_END):
            report.add("ERROR", item["id"], "help not ending a sentence")


def match(item: dict, model: list, config: dict, report: Report):
    """the model's rows a spec row shows (a row and its variants), or None
    (and why, in the report)"""
    template = item.get("template") or ""
    if template:
        prefix = re.sub(r"\d+$", "", template.split("..", 1)[0])
        candidates = [row for row in model if re.fullmatch(re.escape(prefix) + r"\d+", row["key"])]
        if not candidates:
            report.drop("ERROR", item["id"], "no model row", "no model rows %s<n> (%s)" % (prefix, template))
            return None
        # (the first: the page that has them all, which the row opens)
        return candidates[:1]
    if item.get("key"):
        candidates = [row for row in model if row["setting"] == item["key"]]
        if not candidates:
            if item["key"] in config:
                text = "%s is no page's setting" % item["key"]
            else:
                near = difflib.get_close_matches(item["key"], list(config), n=3)
                text = "%s is not a setting (renamed or removed?); nearest %s" % (item["key"],
                    ", ".join(near) or "none")
            report.drop("ERROR", item["id"], "no model row", text)
            return None
        return prefer(candidates, item, report)
    candidates = [row for row in model if not row["setting"] and row["kind"] != "section" and row["label"]
        and words(row["label"]) == words(item["label"])]
    if not candidates:
        report.drop("ERROR", item["id"], "no model row", "no button labelled %s" % item["label"])
        return None
    return prefer(candidates, item, report)


def checked(item: dict, row: dict, config: dict, report: Report) -> bool:
    """whether the model's row can be drawn as the spec's control"""
    setting = row["setting"]
    if setting and setting not in config and not MODEL_SETTINGS.fullmatch(setting):
        report.drop("ERROR", item["id"], "not a setting", "%s is neither config.toml's nor the menus' own"
            % setting)
        return False
    if item["control"] == "slider" and row["kind"] not in SLIDER_KINDS:
        report.drop("ERROR", item["id"], "control", "a slider over a %s row (%s)" % (row["kind"], row["key"]))
        return False
    if item["control"] == "switch" and setting in config and config[setting] not in ("_config_boolean",
            "_config_string"):
        report.drop("ERROR", item["id"], "control", "a switch over %s's %s" % (setting, config[setting]))
        return False
    return True


def build(spec_path: Path = SPEC, model_path: Path = MODEL, config_path: Path = CONFIG):
    """the table's rows (in the spec's tab order, then its row order) and the
    report of how they were matched"""
    spec = json.loads(spec_path.read_text(encoding="utf-8"))
    model = model_rows(model_path)
    config = config_types(config_path)
    report = Report()
    rows = []
    for item in spec["rows"]:
        if item["origin"] in ("config", "proposed") and not (item.get("key") and
                any(row["setting"] == item["key"] for row in model)):
            report.drop("INFO", item["id"], item["origin"], "left out: origin %s" % item["origin"])
            continue
        if item["control"] not in CONTROLS:
            report.drop("ERROR", item["id"], "control", "no control %s" % item["control"])
            continue
        if item["tab"] not in spec["tabs"]:
            report.drop("ERROR", item["id"], "tab", "no tab %s" % item["tab"])
            continue
        found = match(item, model, config, report)
        if found is None or not all(checked(item, row, config, report) for row in found):
            continue
        wording(item, found, report)
        search = search_words(item)
        if search != literal_cut(search):
            search = literal_cut(search)
            report.add("WARN", item["id"], "search words cut to %d bytes" % LITERAL_BYTES)
        rows.append({"id": item["id"], "tab": item["tab"], "section": item.get("section", ""),
            "label": item["label"], "screen": found[0]["screen"],
            "row": " ".join(row["key"] for row in found), "control": item["control"],
            "restart": bool(item.get("restart_required")), "keep_revert": bool(item.get("keep_revert")),
            "typed": item.get("typed_entry", ""), "risky": bool(item.get("risky")),
            "greyed_by": list(item.get("greyed_by") or []), "greyed_state": item.get("greyed_state", ""),
            "hidden_by": list(item.get("hidden_by") or []), "hidden_state": item.get("hidden_state", ""),
            "search": search, "submenu": item.get("submenu", ""), "enabled": item.get("enabled", "")})
    rows.sort(key=lambda row: spec["tabs"].index(row["tab"]))
    shown = {row["id"] for row in rows}
    for row in rows:
        for field in ("greyed_by", "hidden_by"):
            for missing in [other for other in row[field] if other not in shown]:
                report.add("WARN", row["id"], "%s %s left out: no such row" % (field, missing))
            row[field] = [other for other in row[field] if other in shown]
    for missing in [quick for quick in spec["quick"] if quick not in shown]:
        report.add("WARN", missing, "on QUICK, but no such row")
    return rows, report.text(rows, spec["tabs"])


def flags(row: dict) -> str:
    """a row's SETTINGS_SPEC_ flags"""
    names = [name for name, on in (("RESTART", row["restart"]), ("KEEP_REVERT", row["keep_revert"]),
        ("TYPED_NUMBER", row["typed"] == "number"), ("KEY_CAPTURE", row["typed"] == "key capture"),
        ("RISKY", row["risky"])) if on]
    return " | ".join("SETTINGS_SPEC_" + name for name in names) or "0"


def c_source(rows: list, tabs: list, quick: list) -> str:
    """settings_spec.inc, the table's C (C89), as LF lines"""
    lines = [
        "/* settings_spec.inc: GOAT H1's Settings screen's rows (settings_spec.h), made by",
        "tools/settings_spec.py from tools/settings_spec.json. Do not edit: run the script again. */",
        "",
        "struct settings_spec_row const settings_spec_rows[] =",
        "{",
    ]
    for row in rows:
        lines.append("\t{ %s, %d, %s, %s," % (c_string(row["id"]), tabs.index(row["tab"]),
            c_string(row["section"]), c_string(row["label"])))
        lines.append("\t\t%s," % c_string(row["screen"]))
        lines.append("\t\t%s, SETTINGS_SPEC_%s, %s," % (c_string(row["row"]), row["control"].upper(),
            flags(row)))
        lines.append("\t\t%s, %s, %s, %s," % (c_string(" ".join(row["greyed_by"])),
            c_string(row["greyed_state"]), c_string(" ".join(row["hidden_by"])),
            c_string(row["hidden_state"])))
        lines.append("\t\t%s, %s%s }," % (c_string(row["search"]), c_string(row["submenu"]),
            ", " + c_string(row["enabled"]) if row.get("enabled") else ""))
    lines += ["};", "", "char const *const settings_spec_tabs[] =", "{"]
    lines += ["\t%s," % c_string(tab) for tab in tabs]
    index = {row["id"]: number for number, row in enumerate(rows)}
    shown = [index[item] for item in quick if item in index]
    lines += ["};", "", "/* (QUICK's rows, of settings_spec_rows) */", "short const settings_spec_quick[] =",
        "{"]
    lines += ["\t%d," % number for number in shown] or ["\t-1"]
    lines += ["};", "",
        "short const settings_spec_tab_count = %d;" % len(tabs),
        "short const settings_spec_row_count = %d;" % len(rows),
        "short const settings_spec_quick_count = %d;" % len(shown), ""]
    return "\n".join(lines)


def written(spec_path: Path = SPEC) -> tuple:
    """settings_spec.inc as this would write it, and the report"""
    spec = json.loads(spec_path.read_text(encoding="utf-8"))
    rows, report = build(spec_path)
    return c_source(rows, spec["tabs"], spec["quick"]), report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n", 1)[0])
    parser.add_argument("--check", action="store_true",
        help="write nothing; fail on an error or a settings_spec.inc not written from the spec")
    arguments = parser.parse_args()
    source, report = written()
    sys.stdout.write(report)
    errors = [line for line in report.splitlines() if line.startswith("ERROR ")]
    if arguments.check:
        # (as checked out: git's core.autocrlf may give it CRLF)
        stale = not INC.exists() or INC.read_bytes().replace(b"\r\n", b"\n") != source.encode("ascii")
        if stale:
            print("settings_spec.inc is not tools/settings_spec.py's: run it")
        return 1 if errors or stale else 0
    INC.write_text(source, encoding="ascii")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
