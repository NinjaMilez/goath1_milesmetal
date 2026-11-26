"""Checks that GOAT settings rows have useful help in the menu model."""

import os
import re
from pathlib import Path
from xml.etree import ElementTree


HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
MODEL_PATH = Path(os.environ.get("GOAT_MODEL", ROOT / "port" / "assets" / "menus" / "model" / "settings.xml"))
SPEC_PATH = Path(os.environ.get("GOAT_SPEC_INC", ROOT / "port" / "linux" / "game" / "settings_spec.inc"))


_SPEC_ENTRY = re.compile(
    r'\{\s*"(?P<id>S\d+)"\s*,\s*'
    r'[^,]+,\s*"[^"\\]*(?:\\.[^"\\]*)*"\s*,\s*'
    r'"[^"\\]*(?:\\.[^"\\]*)*"\s*,\s*'
    r'"(?P<screen>[^"\\]*(?:\\.[^"\\]*)*)"\s*,\s*'
    r'"(?P<keys>[^"\\]*(?:\\.[^"\\]*)*)"',
    re.MULTILINE,
)


def read_spec(path=SPEC_PATH):
    """Return (id, screen, keys) for each settings_spec.inc row."""
    text = path.read_text(encoding="ascii")
    return [match.groupdict() for match in _SPEC_ENTRY.finditer(text)]


def model_rows(path=MODEL_PATH):
    """Index model rows by their screen and key."""
    root = ElementTree.parse(path).getroot()
    return {
        (screen.get("name"), row.get("key")): row
        for screen in root.iter("screen")
        for row in screen.iter("row")
    }


def help_text(row):
    """Get meaningful help from either the child element or row attribute."""
    element = row.find("help")
    if element is not None:
        text = " ".join("".join(element.itertext()).split())
        if text:
            return text
    return " ".join((row.get("help") or "").split())


def test_spec_rows_have_help():
    entries = read_spec()
    assert len(entries) >= 100, f"expected at least 100 settings entries, found {len(entries)}"
    rows = model_rows()
    missing = []
    for entry in entries:
        for key in entry["keys"].split():
            row = rows.get((entry["screen"], key))
            if row is None or not help_text(row):
                missing.append(f'{entry["id"]}/{entry["screen"]}/{key}')
    assert not missing, "settings rows without help: " + ", ".join(missing)


def test_page_held_choices():
    root = ElementTree.parse(MODEL_PATH).getroot()
    missing = []
    for screen in root.iter("screen"):
        for row in screen.iter("row"):
            if row.get("kind") == "choice" and not row.get("setting"):
                if len(row.findall("choice")) < 2 or not help_text(row):
                    missing.append(f'{screen.get("name")}/{row.get("key")}')
    assert not missing, "page-held choices without two choices and help: " + ", ".join(missing)
