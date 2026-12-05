"""Offline summary of AirScan aggregate snapshots; no network or dependencies."""
import argparse
import html
from pathlib import Path

FIELDS = ("channels", "hops", "hop_ms", "timeouts", "gain", "list")
LIMITS = (32, 65535, 999999, 65535, 3, 24)

def parse(line):
    parts = line.strip().split(",")
    if len(parts) != 7 or parts[0] != "AIRSCAN1":
        return None
    if any(not x.isascii() or not x.isdecimal() or len(x) > 6 for x in parts[1:]):
        return None
    values = tuple(map(int, parts[1:]))
    if any(v > limit for v, limit in zip(values, LIMITS)):
        return None
    return dict(zip(FIELDS, values))

def render(rows):
    header = "".join(f"<th>{html.escape(x)}</th>" for x in FIELDS)
    body = "".join("<tr>" + "".join(f"<td>{r[k]}</td>" for k in FIELDS) + "</tr>" for r in rows)
    return ('<!doctype html><html lang="cs"><meta charset="utf-8"><meta name="viewport" content="width=device-width">'
            '<title>AirScan CZ – diagnostika</title><style>body{font:16px system-ui;max-width:60rem;margin:2rem auto;padding:1rem}'
            'table{border-collapse:collapse;width:100%}td,th{padding:.5rem;border-bottom:1px solid #ccc;text-align:right}</style>'
            '<h1>AirScan CZ – agregovaná diagnostika</h1><p>Interval přeladění zahrnuje čekání na signál; nejde o kalibrovaný RF parametr.</p>'
            f'<p>Platné snímky: {len(rows)}</p><table><thead><tr>{header}</tr></thead><tbody>{body}</tbody></table></html>')

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("capture", type=Path)
    p.add_argument("output", type=Path)
    a = p.parse_args()
    with a.capture.open(encoding="utf-8", errors="replace") as source:
        rows = [r for line in source if (r := parse(line)) is not None]
    a.output.write_text(render(rows), encoding="utf-8")

if __name__ == "__main__":
    main()
