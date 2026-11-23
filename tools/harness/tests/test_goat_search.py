"""Differential tests for the GOAT settings-search C port.

Install goat_search.c and goat_search.h as generated includes beside this
driver: generated() below deliberately supplies those two names.  The harness
driver itself is tools/harness/tests/goat_search_driver.c, while its quoted include
resolves to the generated matcher source.
"""

import csv
import importlib.util
import os
import random
import subprocess
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import build, mutated, read  # noqa: E402


def generated(fault=None):
    """The caller installs the port at these generated-include source paths."""
    source = read("port/linux/game/goat_search.c")
    if fault:
        source = mutated(source, *fault)
    return (("goat_search.c", source),
            ("goat_search.h", read("port/linux/game/goat_search.h")))


def executable(fault=None):
    return build("goat_search_driver", generated(fault))


def write_data(tmp_path, rows, symptoms, queries):
    def pieces(items):
        return "\x1f".join(items)

    data = []
    for row in rows:
        data.append("\t".join(("R", row["id"], row["label"], row.get("layperson", ""),
                               pieces(row["tags"]), pieces(row.get("values", [])))))
    for symptom in symptoms:
        data.append("\t".join(("S", symptom["symptom"], pieces(symptom["phrases"]), pieces(symptom["ids"]))))
    (tmp_path / "data.txt").write_text("\n".join(data) + "\n", encoding="utf-8")
    (tmp_path / "queries.txt").write_text("\n".join(queries) + "\n", encoding="utf-8")
    return tmp_path / "data.txt", tmp_path / "queries.txt"


def c_search(exe, tmp_path, rows, symptoms, queries, mode="run"):
    data, query_file = write_data(tmp_path, rows, symptoms, queries)
    command = [str(exe), *( [mode] if mode != "run" else []), str(data), str(query_file)]
    result = subprocess.run(command, encoding="utf-8", capture_output=True, check=True, timeout=120)
    if mode == "bench":
        return result.stdout
    found, query = {}, None
    for line in result.stdout.splitlines():
        kind, *bits = line.split("\t")
        if kind == "Q":
            query = bits[0]
            found[query] = {"results": [], "did_you_mean": [], "values": [], "fixes": []}
        elif kind == "r": found[query]["results"].append((bits[0], int(bits[1])))
        elif kind == "d": found[query]["did_you_mean"].append((bits[0], int(bits[1])))
        elif kind == "v": found[query]["values"].append((bits[0], bits[1], int(bits[2])))
        elif kind == "f": found[query]["fixes"].append((bits[0], bits[2].split(",") if bits[2] else [], int(bits[1])))
    return [found[q] for q in queries]


def redesign():
    root = Path(os.environ.get("GOAT_REDESIGN", ""))
    if not root.is_dir() or not (root / "Design/search_match.py").is_file():
        pytest.skip("GOAT_REDESIGN with data/ and Design/search_match.py is not set")
    spec = importlib.util.spec_from_file_location("search_match", root / "Design/search_match.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    sheet = list(csv.DictReader((root / "data/spec-sheet.csv").open(encoding="utf-8")))
    rows = [dict(id=row["id"], label="" if row["label"].startswith("(") else row["label"].rstrip(":"),
                 tags=[x.strip() for x in row["tags"].split(";") if x.strip()], layperson=row["layperson"],
                 values=[x for x in row.get("value_tags", "").split("; ") if x]) for row in sheet]
    symptoms = [dict(symptom=row["symptom"], phrases=[x for x in row["phrases"].split("; ") if x],
                     ids=[x for x in row["ids"].split("; ") if x])
                for row in csv.DictReader((root / "data/spec-symptoms.csv").open(encoding="utf-8"))]
    tests = list(csv.DictReader((root / "data/search-tests.csv").open(encoding="utf-8")))
    return module, rows, symptoms, tests


def assert_same(exe, tmp_path, module, rows, symptoms, queries):
    actual = c_search(exe, tmp_path, rows, symptoms, queries)
    def cut(query):
        return query.encode("utf-8")[:127].decode("utf-8", "ignore")
    expected = [module.search(cut(query), rows, 20, symptoms=symptoms) for query in queries]
    assert actual == expected
    return actual


def test_real_180_and_differential_fuzz(tmp_path):
    module, rows, symptoms, tests = redesign()
    assert len(tests) == 180
    exe = executable()
    queries = [test["query"] for test in tests]
    actual = assert_same(exe, tmp_path, module, rows, symptoms, queries)
    by_id = {row["id"]: row for row in rows}

    def same(found, expected):
        return found == expected or bool(by_id[found]["label"] and by_id[found]["label"] == by_id[expected]["label"])

    failed = []
    for test, out in zip(tests, actual):
        # check_spec_search.py's rule for one query
        where, expected = test["where"], test["expected"]
        results = [item[0] for item in out["results"]]
        dym = [item[0] for item in out["did_you_mean"]]
        values = [item[0] for item in out["values"]]
        fix_ids = list(out["fixes"][0][1]) if out["fixes"] else []
        why = []
        if where == "values":
            if not values or not same(values[0], expected):
                why.append("values")
        elif where == "fixes":
            if not fix_ids or fix_ids[0] != expected:
                why.append("fixes")
        elif where == "results":
            if not results or not same(results[0], expected):
                why.append("results")
        elif not ((results and same(results[0], expected)) or (dym and same(dym[0], expected))):
            why.append("any")
        if len(results) > int(test["max_results"]):
            why.append("too many results")
        pool = fix_ids if where == "fixes" else values + results if where == "values" else results
        if [i for i in test["must_include"].split(";") if i and i not in pool]:
            why.append("missing")
        bad_pool = fix_ids if where == "fixes" else values if where == "values" else results + dym
        if [i for i in test["must_exclude"].split(";") if i and i in bad_pool]:
            why.append("excluded shown")
        if len(results) > 20 or len(dym) > 20:
            why.append("over the cap")
        if why:
            failed.append((test["query"], why))
    assert not failed, failed
    assert len(tests) - len(failed) == 180
    words = [word for row in rows for word in (row["label"] + " " + " ".join(row["tags"]) + " " + row["layperson"]).split()]
    random.seed(81723)
    fuzz = ["", "-", '"', 'unmatched "', "don\u2019t", "caf\u00e9", "\u212a", "\u0130", "\u4e2d", "x" * 200,
            "disİplay", "İsync", "vsyKc", "syncİ"]
    for _ in range(3000):
        word = random.choice(words)
        fuzz.append(random.choice((word, word[:random.randrange(1, len(word) + 1)], "-" + word,
                                   '"' + word + '"', word + " OR " + random.choice(words), word.upper(),
                                   word[:-1] + "z", "  " + word + "  ")))
    assert_same(exe, tmp_path, module, rows, symptoms, fuzz)


def test_made_up_and_noalloc(tmp_path):
    rows = [dict(id="label", label="Display Sync", tags=["vertical refresh"], layperson="plain words", values=["On"]),
            dict(id="tag", label="Other", tags=["display sync"], layperson="display synchronization", values=[]),
            dict(id="desc", label="Third", tags=[], layperson="display only description word", values=[]),
            dict(id="cafe", label="Cafe Mode", tags=["cafeteria"], layperson="coffee style", values=[])]
    symptoms = [dict(symptom="Screen tears", phrases=["display sync"], ids=["label", "tag"])]
    out = c_search(executable(), tmp_path, rows, symptoms,
                   ["display sync", "disp", "displaz", "disply", "dipslay", "-display sync", "display OR cafe",
                    '"display sync"', "dont", "don't", "don\u2019t", "caf\u00e9", "\u212a", "description"], "noalloc")
    assert out[0]["results"][0][0] == "label" and out[0]["results"][1][0] == "tag"
    assert out[1]["results"][0][1] == 80
    assert not out[5]["results"] and not out[5]["did_you_mean"]
    assert out[7]["results"][0][0] == "label"
    assert out[-1]["results"] == [("desc", 72)]
    assert "microseconds per query" in c_search(executable(), tmp_path, rows, symptoms, ["display"], "bench")


@pytest.mark.parametrize("fault, query", [
    (("return length < 4 ? 0 : length < 8 ? 1 : 2;", "return 0;"), "disply"),
    (("if (!out->result_count)", "if (0)"), "description"),
    (("out[place - 1].row > row", "out[place - 1].row < row"), "display sync"),
])
def test_negative_controls_are_caught(tmp_path, fault, query):
    rows = [dict(id="a", label="Display Sync", tags=[], layperson="description only", values=[]),
            dict(id="b", label="Display Sync", tags=[], layperson="", values=[]),
            dict(id="c", label="Other", tags=[], layperson="description only", values=[])]
    good = c_search(executable(), tmp_path, rows, [], [query])[0]
    bad = c_search(executable(fault), tmp_path, rows, [], [query])[0]
    assert bad != good
