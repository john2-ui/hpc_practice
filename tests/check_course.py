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
assert all(i["ready"] for i in items)
assert [sum(i["id"].startswith(f"{stage:02}.") for i in labs) for stage in range(1,13)] == [8,12,12,10,12,12,10,10,14,12,14,10]
assert set(ids)-set(i["id"] for i in labs)=={f"P{i:02}" for i in range(1,13)}|{"C01"}
index=(root/"docs/index.md").read_text()
for item in items:
    key=item["id"]
    assert index.count(f"[{key} ")==1 and f"](../{item['path']})" in index
    if key not in {"P01","04.03","09.07"} and not key.startswith("01."):
        src=root/"solutions"/key
        driver=root/"tests"/"cases"/(key+".cpp")
        assert driver.is_file() and "solutions/" not in driver.read_text()
        assert "TODO" not in (src/"solution.hpp").read_text()
        stage=int(key[:2]) if "." in key else 12 if key=="C01" else int(key[1:])
        if stage>=9:
            assert (src/"build.sh").is_file()
        else:
            assert (root/item["path"]).with_name("solution.hpp").is_file()

    assert (root/item["path"]).is_file(), item
    if item["pre"] in ids:
        assert item["pre"] < item["id"] and ids[item["pre"]]["platform"]=="ARM64"
    if item["ready"]:
        folder=(root/item["path"]).parent
        assert (folder/"report.md").is_file()
        assert (folder/"README.md").read_text().count("<details>")==5
        assert (root/"solutions"/item["id"]).is_dir()
documents=[root/"README.md"]
for folder in ["labs","docs","projects","solutions"]:
    documents.extend((root/folder).rglob("*.md"))
for md in documents:
    for link in re.findall(r"\]\(([^)]+)\)",md.read_text()):
        if not link.startswith(("https:", "http:", "#")):
            assert (md.parent/link.split("#")[0]).exists(), (md, link)
print("149 tasks: metadata, local links, hints, reports and solution folders OK")
