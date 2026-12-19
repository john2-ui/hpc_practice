"""Check course and starter integrity, with no reference code loaded."""
from pathlib import Path
import json
import re

root = Path(__file__).resolve().parents[1]
items = json.loads((root/"docs/catalog.json").read_text())
ids = {i["id"]:i for i in items}
assert len(ids)==len(items)==149
labs = [i for i in items if "." in i["id"]]
assert [sum(i["platform"]==p for i in labs) for p in ("ARM64","macOS","Linux")] == [108,14,14]
for item in items:
    assert (root/item["path"]).is_file(), item
    if item["pre"] in ids:
        assert item["pre"] < item["id"] and ids[item["pre"]]["platform"]=="ARM64"
    if item["ready"]:
        folder=(root/item["path"]).parent
        assert (folder/"report.md").is_file()
        assert (folder/"README.md").read_text().count("<details>")==5
        assert (root/"solutions"/item["id"]).is_dir()
for folder in ["labs","docs","projects","solutions"]:
    for md in (root/folder).rglob("*.md"):
        for link in re.findall(r"\]\(([^)]+)\)",md.read_text()):
            if not link.startswith(("https:", "http:", "#")):
                assert (md.parent/link.split("#")[0]).exists(), (md, link)
print("149 tasks: metadata, local links, hints, reports and solution folders OK")
